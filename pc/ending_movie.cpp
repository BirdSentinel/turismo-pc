#include "ending_movie.hpp"
#include "formats.hpp"
#include "movie_stream.hpp"
#include "movie_audio.hpp"
#include "mdec.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" const std::uint8_t native_gt_vlc_table[3072];
namespace turismo {
MovieAction run_ending_movie(Platform& platform,const std::filesystem::path& data,const EndingMovieOptions& options){
    SystemData system(data);MovieClipReader reader(data/"STREAM.DAT",system.movie_clips.at(9));
    PrimitiveRenderer renderer;BitmapFont font(renderer,15);reset_ending_credits(font);
    platform.clear_audio();
    // GTEND main sets the CD gain to 0x7fff. Returning to GTOS restores its
    // saved BGM setting; the independent effect gain is never changed here.
    struct Cleanup{
        Platform& p;unsigned volume;
        ~Cleanup(){p.clear_audio();try{p.set_music_volume(volume);}catch(const std::exception& e){SDL_Log("Cannot restore ending music volume: %s",e.what());}}
    } cleanup{platform,platform.music_volume()};
    platform.set_music_volume(255);
    std::unique_ptr<MovieAudio> audio;
    if(std::filesystem::exists(resolve_data_path(data/"STREAM.XA")))audio=std::make_unique<MovieAudio>(data/"STREAM.XA",system.movie_clips.at(9));
    unsigned audio_remainder=0;
    auto next=reader.next();unsigned number=0,previous=0,show_delay=2;bool skipped=false;
    auto deadline=SDL_GetTicksNS();
    for(unsigned tick=1;;++tick){
        if(options.before_tick)options.before_tick(tick);
        if(!platform.poll())return MovieAction::Closed;
        unsigned buttons=platform.pad().buttons;bool skip=tick>1 && (buttons&~previous&Start);previous=buttons;
        skipped|=skip;
        if(audio && tick>15){
            audio_remainder+=44100*1001;unsigned frames=audio_remainder/30000;audio_remainder%=30000;
            auto pcm=audio->render(frames);
            if(platform.queued_music_frames()>4410)platform.clear_music();
            platform.queue_music(pcm);
            if(options.observe_audio)options.observe_audio(tick,pcm);
        }
        // GTEND starts CD playback after 15 updates. At double speed the disc
        // supplies 150 sectors/s; its ending frames start ten sectors apart.
        // Respect actual chunk completion (including non-video sectors), not
        // the faster 30000/1001-Hz credits update rate.
        if(tick>15 && next && std::uint64_t(next->ready_sector)*200<=std::uint64_t(tick-15)*1001){
            auto image=decode_gt_image(next->payload,native_gt_vlc_table);
            if(image.width!=256 || image.height!=160)throw std::runtime_error("Unsupported US ending dimensions");
            std::vector<std::uint16_t> pixels(image.pixels.size());
            std::transform(image.pixels.begin(),image.pixels.end(),pixels.begin(),[](auto p){return std::uint16_t(((p>>19)&31)|((p>>6)&992)|((p<<7)&31744));});
            renderer.upload(640,0,256,160,pixels);number=next->number;next=reader.next();
        }
        auto credits=advance_ending_credits(skip);
        std::uint32_t clear[]={0x60000000,0,640u|(480u<<16)};renderer.submit(clear);
        for(auto it=credits.boxes.rbegin();it!=credits.boxes.rend();++it){
            std::uint32_t box[]={0x60000000,(unsigned(it->x0)&65535)|(unsigned(it->y0)<<16),unsigned(it->x1-it->x0+1)|(unsigned(it->y1-it->y0+1)<<16)};renderer.submit(box);
        }
        if(number && !show_delay){
            int level=credits.remaining<64?credits.remaining*2:std::max(0,(number+1<16?int(number+1)*8:128)-credits.fade);
            unsigned color=unsigned(level)*0x010101;
            // Original textured_rect takes width/height, not a second corner.
            std::uint32_t quad[]={0x2c000000|color,32u|(48u<<16),0,542u|(48u<<16),255u|(0x32au<<16),32u|(366u<<16),159u<<8,542u|(366u<<16),255u|(159u<<8)};
            renderer.submit(quad);
        }else if(number)--show_delay;
        for(auto it=credits.text.rbegin();it!=credits.text.rend();++it)font.draw(it->font,it->x,it->y,it->text,it->color);
        platform.present_display(renderer,0,0,640,480);Image display;auto shown=[&]()->const Image&{if(display.pixels.empty())display=renderer.read_display(0,0,640,480);return display;};
        if(options.observe)options.observe(tick,number,credits,shown());
        if(credits.done)return skipped?MovieAction::Skipped:MovieAction::Finished;
        if(options.max_ticks && tick>=options.max_ticks)return MovieAction::TickLimit;
        if(!options.fast){deadline+=33366667;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
