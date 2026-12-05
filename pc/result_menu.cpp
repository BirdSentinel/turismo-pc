#include "result_menu.hpp"
#include "result_drawing.hpp"
#include "race_car_assets.hpp"
#include "showroom.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include "record_name.hpp"
#include <memory>
#include <numeric>
namespace turismo {
ResultMenuAction run_result_menu(Platform& platform,const std::filesystem::path& data,const RaceRequest& request,const ResultSummary& result,const ResultMenuOptions& options){
    BattleInputScope input_scope(platform,request.selection.mode==2);
    bool battle=request.selection.mode==2;
    bool speed=request.selection.mode==5;
    if(speed && (!options.simulation || request.selection.course<0 || request.selection.course>2))throw std::invalid_argument("Invalid speed-test result mode");
    if(!result.total || (!battle && !speed && (result.laps.empty() || std::accumulate(result.laps.begin(),result.laps.end(),std::uint64_t{})!=result.total)))
        throw std::invalid_argument("Result lap times do not match total");
    if(options.simulation && request.selection.mode!=1 && request.selection.mode!=3 && !speed)throw std::invalid_argument("Invalid Simulation result mode");
    if(request.selection.mode==3 && !options.simulation)throw std::invalid_argument("Championship results require Simulation name entry");
    ResultSequence sequence(speed?(request.selection.course==2?3:4):options.simulation?(request.selection.mode==3?5:7):request.selection.mode,result.record_mask,result.rank,battle || speed?1:static_cast<unsigned>(result.laps.size()));
    SystemData system(data);RaceCars cars(data,system);auto car=cars.load(request.car_id,system.course_car_banks.at(request.course_id));
    PrimitiveRenderer renderer;ResultDrawing drawing(renderer,data);
    car.texture.upload_color(renderer,21,0x4018,request.selection.color);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudio audio(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    auto play_sound=[&](unsigned sound){audio.play(sound);if(options.play_sound)options.play_sound(sound);};
    platform.clear_audio();struct Cleanup {Platform& platform;~Cleanup(){platform.clear_audio();}} cleanup{platform};
    RaceMusic music(data);music.request(sequence.music_track(),true);
    auto car_name=system.car_names.at(request.car_id),course_name=system.course_names.at(request.course_id);
    if(course_name.starts_with("ARCADE "))course_name.erase(0,7);
    std::array<std::uint16_t,2> previous{platform.pad(0).buttons,platform.pad(1).buttons};std::array<std::array<unsigned,16>,2> repeat{};
    auto deadline=SDL_GetTicksNS();
    std::unique_ptr<RecordNameEntry> name_entry;
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return ResultMenuAction::Closed;
        std::uint16_t repeated=0,pressed=0;
        for(unsigned player=0;player<(request.selection.mode==2?2u:1u);++player){auto pad=platform.pad(player);auto buttons=pad.buttons;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[player][i];if(!(buttons&bit)){hold=0;continue;}
            if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}
        pressed|=buttons&~previous[player];previous[player]=buttons;}
        ResultStep step;bool name_done=false;
        if(name_entry)name_done=name_entry->update(drawing.drawing,pressed,repeated,play_sound);
        else step=sequence.update(pressed,repeated);
        for(auto sound:step.sounds)play_sound(sound);
        if(name_done)play_sound(4);
        if(step.destination==ResultDestination::NameEntry)name_entry=std::make_unique<RecordNameEntry>(data,options.simulation,options.initial_name);
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        if(name_entry)name_entry->draw(drawing.drawing,frame);
        else drawing.draw(sequence,car_name,course_name,result.laps,result.total,result.best_lap,
            [&](int ot,int x,int y,int yaw,int focal){ShowroomOptions view;view.center_x=x;view.center_y=y;view.yaw=yaw;view.focal=focal;view.clear=false;
                drawing.drawing.enqueue(ot,[&renderer,&car,view]{draw_showroom(renderer,car.model,view);});});
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        auto music_pcm=music.render(static_cast<unsigned>(pcm.size()/2));
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,sequence.state(),shown());
        if(name_done){if(options.name_entered)options.name_entered(name_entry->name());return ResultMenuAction::Exit;}
        if(step.destination==ResultDestination::Exit)return ResultMenuAction::Exit;
        if(options.max_frames && frame>=options.max_frames)return ResultMenuAction::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
