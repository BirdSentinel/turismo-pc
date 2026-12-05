#include "setup_menu_screen.hpp"
#include "setup_drawing.hpp"
#include "menu_audio_scope.hpp"
#include "chart_drawing.hpp"
#include <algorithm>
#include <memory>
namespace turismo {
SetupMenuResult run_setup_menu(Platform& platform,const std::filesystem::path& data,CarSettings& car,const SetupMenuOptions& options){
    BattleInputScope input_scope(platform,false);CarDatabase database(data);
    PrimitiveRenderer renderer;SetupDrawing drawing(renderer,data);SetupNavigation navigation(car_setup_enabled(database,car));
    auto values=setup_page_values(database,car);std::unique_ptr<CarSetupEditor> editor;std::string title;
    ChartDrawing charts(data);std::optional<CarSettings> chart_settings;CarCharts measured{},bounds{};
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    MenuAudioScope audio_scope(platform,data,options.shared_audio);auto& audio=audio_scope.audio();
    auto play=[&](unsigned sound){audio.play(sound);if(options.play_sound)options.play_sound(sound);};
    auto buttons_now=[&]{auto pad=platform.pad(0);auto buttons=pad.buttons;
        if(pad.left_x<64)buttons|=Left;if(pad.left_x>192)buttons|=Right;
        if(pad.left_y<64)buttons|=Up;if(pad.left_y>192)buttons|=Down;return buttons;};
    std::uint16_t previous=buttons_now();std::array<unsigned,16> repeat{};auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return SetupMenuResult::Closed;
        auto buttons=buttons_now();auto pressed=static_cast<std::uint16_t>(buttons&~previous);previous=buttons;std::uint16_t repeated=0;
        for(unsigned i=0;i<16;++i){auto bit=1u<<i;auto& hold=repeat[i];if(!(buttons&bit)){hold=0;continue;}
            if(++hold==15)repeated|=bit;else if(hold==20){hold=15;repeated|=bit;}}
        std::optional<SetupMenuResult> result;
        if(editor){auto step=editor->update(pressed,buttons,repeated);for(auto sound:step.sounds)play(sound);
            if(step.action!=SetupSliderAction::None){editor.reset();values=setup_page_values(database,car);navigation.refresh(car_setup_enabled(database,car));repeat.fill(0);}
        }else{auto step=navigation.update(pressed,repeated);for(auto sound:step.sounds)play(sound);
            if(step.action==SetupNavigationAction::Open){title=drawing.setting_title(*step.kind);editor=std::make_unique<CarSetupEditor>(database,car,*step.kind);repeat.fill(0);chart_settings.reset();
                if(*step.kind==CarSetupKind::TurboBoost){auto maximum=car;auto row=editor->sliders().values()[0];short value=std::max<int>(row.min,row.max-1);
                    apply_car_setup_values(database,maximum,*step.kind,std::span(&value,1));bounds=car_charts(database,maximum);}}
            else if(step.action==SetupNavigationAction::Back)result=SetupMenuResult::Back;
            else if(step.action==SetupNavigationAction::ChangeParts)result=SetupMenuResult::ChangeParts;
        }
        const std::uint32_t clear[]={0x60000000,0,320|(240<<16)};renderer.submit(clear);
        if(editor)drawing.draw(editor->sliders(),title,frame);else drawing.draw_page(navigation,values,frame);
        if(editor && (editor->kind()==CarSetupKind::TurboBoost || editor->kind()==CarSetupKind::GearRatios)){
            auto draft=editor->preview();if(!chart_settings || *chart_settings!=draft){measured=car_charts(database,draft);chart_settings=draft;}
            if(editor->kind()==CarSetupKind::GearRatios)charts.gears(drawing.drawing,measured,static_cast<int>(editor->sliders().selected()));
            else{auto preview=measured;preview.dyno.max_rpm=std::max(preview.dyno.max_rpm,bounds.dyno.max_rpm);
                preview.dyno.max_power=std::max(preview.dyno.max_power,bounds.dyno.max_power);preview.dyno.max_torque=std::max(preview.dyno.max_torque,bounds.dyno.max_torque);
                charts.dyno(drawing.drawing,preview);}
        }
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        pump_menu_music(platform,options.shared_music,static_cast<unsigned>(pcm.size()/2),frame,options.observe_music);
        if(options.observe_audio)options.observe_audio(frame,pcm);platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};
        if(options.observe)options.observe(frame,navigation,editor?&editor->sliders():nullptr,shown());
        if(result)return *result;if(options.max_frames && frame>=options.max_frames)return SetupMenuResult::FrameLimit;
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
