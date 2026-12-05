#include "opening_movie.hpp"
#include "formats.hpp"
#include "movie_stream.hpp"
#include "movie_audio.hpp"
#include "mdec.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" const std::uint8_t native_gt_vlc_table[3072];
namespace turismo {
MovieAction run_opening_movie(Platform& platform,const std::filesystem::path& data,const OpeningMovieOptions& options){
    SystemData system(data);MovieClipReader reader(data/"STREAM.DAT",system.movie_clips.at(10));
    platform.clear_audio();
    std::unique_ptr<MovieAudio> audio;
    if(std::filesystem::exists(resolve_data_path(data/"STREAM.XA")))audio=std::make_unique<MovieAudio>(data/"STREAM.XA",system.movie_clips.at(10));
    unsigned audio_remainder=0;
    struct Cleanup {Platform& p;~Cleanup(){p.clear_audio();}} cleanup{platform};
    // US play_opening_movie decodes 320x192 RGB24 at y=24 into a 320x240
    // display. opening_movie_vsync flips once per two 60000/1001-Hz ticks.
    Image display{320,240,std::vector<std::uint32_t>(320*240,0xff000000)};
    platform.present(display);auto deadline=SDL_GetTicksNS();unsigned previous=0;
    for(unsigned tick=1;;++tick){
        if(options.before_tick)options.before_tick(tick);
        if(!platform.poll())return MovieAction::Closed;
        auto buttons=platform.pad().buttons;
        // pad_btn_clear sets edge_mask=0: the first update reports no edges.
        bool skip=tick>1 && (buttons&~previous&Start);previous=buttons;
        if(skip)return MovieAction::Skipped;
        if(audio){
            audio_remainder+=44100*1001;unsigned frames=audio_remainder/60000;audio_remainder%=60000;
            auto pcm=audio->render(frames);
            if(platform.queued_music_frames()>4410)platform.clear_music();
            platform.queue_music(pcm);
            if(options.observe_audio)options.observe_audio(tick,pcm);
        }
        if((tick&1)==0){
            auto frame=reader.next();if(!frame)return MovieAction::Finished;
            auto image=decode_gt_image(frame->payload,native_gt_vlc_table);
            if(image.width!=320 || image.height!=192)throw std::runtime_error("Unsupported US opening dimensions");
            std::copy(image.pixels.begin(),image.pixels.end(),display.pixels.begin()+24*320);
            platform.present(display);
            if(options.observe)options.observe(tick,frame->number,display);
        }
        if(options.max_ticks && tick>=options.max_ticks)return MovieAction::TickLimit;
        if(!options.fast){
            deadline+=16683333;auto now=SDL_GetTicksNS();
            if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;
        }
    }
}
}
