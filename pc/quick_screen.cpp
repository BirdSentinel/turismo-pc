#include "quick_screen.hpp"
#include "quick_drawing.hpp"
#include "race_car_assets.hpp"
#include "showroom.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include "grid_menu.hpp"
#include "ranking_menu.hpp"
#include "free_run_menu.hpp"
#include "speed_record_menu.hpp"
#include "generated/native/free_run_labels.hpp"
#include <memory>
// race_grid_menu_screen title: g_gtmain_str_menu_records+0x81 in the US locale bank.
static constexpr unsigned quick_offset_g_gtmain_str_menu_records_grid=free_run_offset_g_gtmain_str_menu_records+0x81;
namespace turismo {
QuickScreenResult run_quick_screen(Platform& platform,const std::filesystem::path& data,const RaceRequest& request,QuickMenu& menu,const QuickScreenOptions& options){
    BattleInputScope input_scope(platform,request.selection.mode==2);
    SystemData system(data);RaceCars cars(data,system);auto car=cars.load(request.car_id,system.course_car_banks.at(request.course_id));
    PrimitiveRenderer renderer;QuickDrawing drawing(renderer,data);
    car.texture.upload_color(renderer,21,0x4018,request.selection.color);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudio audio(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    platform.clear_audio();struct Cleanup {Platform& platform;~Cleanup(){platform.clear_audio();}} cleanup{platform};
    // Every original quick_menu_screens init requests song 22 with looping.
    RaceMusic music(data);music.request(22,true);
    auto buttons_now=[&](unsigned player){auto pad=platform.pad(player);auto buttons=pad.buttons;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;return buttons;};
    std::array<std::uint16_t,2> previous{buttons_now(0),buttons_now(1)};std::array<std::array<unsigned,16>,2> repeat{};
    auto deadline=SDL_GetTicksNS();
    std::unique_ptr<GridMenu> grid;
    std::unique_ptr<RankingMenu> rankings;
    std::unique_ptr<FreeRunMenu> time_records;
    std::unique_ptr<SpeedRecordMenu> speed_records;
    std::array<std::optional<CarAsset>,6> grid_cars;
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return {QuickScreenStatus::Closed};
        std::uint16_t pressed=0,repeated=0;
        for(unsigned player=0;player<(request.selection.mode==2?2u:1u);++player){auto buttons=buttons_now(player);
            pressed|=buttons&~previous[player];previous[player]=buttons;
            for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[player][i];if(!(buttons&bit)){hold=0;continue;}
                if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}}
        QuickStep step;
        if(speed_records){auto record_step=speed_records->update(pressed,repeated);step.sounds=std::move(record_step.sounds);if(record_step.back)speed_records.reset();}
        else if(time_records){auto record_step=time_records->update(pressed,repeated);step.sounds=std::move(record_step.sounds);
            if(record_step.back)time_records.reset();}
        else if(rankings){auto ranking_step=rankings->update(pressed,repeated);step.sounds=std::move(ranking_step.sounds);
            if(ranking_step.back)rankings.reset();}
        else if(grid){auto grid_step=grid->update(pressed,repeated);step.sounds=std::move(grid_step.sounds);
            if(grid_step.back){grid.reset();car.texture.upload_color(renderer,21,0x4018,request.selection.color);}}
        else step=menu.update(pressed,repeated);
        if(step.action==QuickAction::Grid && options.grid){grid=std::make_unique<GridMenu>(*options.grid);grid->update();step.action=QuickAction::None;}
        if(step.action==QuickAction::Rankings && !options.records.empty()){
            rankings=std::make_unique<RankingMenu>(data,system,options.records,request.selection.mode==6,request.selection.course);step.action=QuickAction::None;}
        if(step.action==QuickAction::TimeRecords && !options.simulation_records.empty()){
            time_records=std::make_unique<FreeRunMenu>(data,system,options.simulation_records,request.selection.course);step.action=QuickAction::None;}
        if(step.action==QuickAction::SpeedRecords && !options.speed_records.empty()){
            speed_records=std::make_unique<SpeedRecordMenu>(data,system,options.speed_records,menu.state().kind);step.action=QuickAction::None;}
        for(auto sound:step.sounds)audio.play(sound);
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        if(speed_records)speed_records->draw(drawing.drawing,frame);
        else if(time_records)time_records->draw(drawing.drawing,frame);
        else if(rankings)rankings->draw(drawing.drawing,frame);
        else if(grid)grid->draw(drawing.drawing,system,drawing.text(quick_offset_g_gtmain_str_menu_records_grid),frame,[&](int ot,int x,int y,int yaw,int focal,unsigned index){
            auto entry=options.grid->at(index);if(!grid_cars[index])grid_cars[index]=cars.load(entry.car_id,system.course_car_banks.at(request.course_id));
            auto& asset=*grid_cars[index];asset.texture.upload_color(renderer,21,0x4018,entry.color);
            ShowroomOptions view;view.center_x=x;view.center_y=y;view.yaw=yaw;view.focal=focal;view.clear=false;
            drawing.drawing.enqueue(ot,[&renderer,&asset,view]{draw_showroom(renderer,asset.model,view);});
        });
        else drawing.draw(menu,system.car_names.at(request.car_id),system.course_names.at(request.course_id),frame,
            [&](int ot,int x,int y,int yaw,int focal){ShowroomOptions view;view.center_x=x;view.center_y=y;view.yaw=yaw;view.focal=focal;view.clear=false;
                drawing.drawing.enqueue(ot,[&renderer,&car,view]{draw_showroom(renderer,car.model,view);});});
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        auto music_pcm=music.render(static_cast<unsigned>(pcm.size()/2));
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,menu.state(),shown());
        if(grid && options.observe_grid)options.observe_grid(frame,grid->selected(),shown());
        if(rankings && options.observe_rankings)options.observe_rankings(frame,rankings->course(),shown());
        if(time_records && options.observe_time_records)options.observe_time_records(frame,time_records->course(),image);
        if(speed_records && options.observe_speed_records)options.observe_speed_records(frame,speed_records->center_row(),image);
        if(step.action!=QuickAction::None)return {QuickScreenStatus::Command,step.action};
        if(options.max_frames && frame>=options.max_frames)return {QuickScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
