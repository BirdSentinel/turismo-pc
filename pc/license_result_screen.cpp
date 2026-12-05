#include "license_result_screen.hpp"
#include "race_car_assets.hpp"
#include "environment_map.hpp"
#include "menu_model.hpp"
#include "license_catalog.hpp"
#include "menu_audio.hpp"
#include "race_music.hpp"
#include "generated/native/prize_labels.hpp"
#include <algorithm>
#include <stdexcept>
namespace {thread_local turismo::MenuRenderer* drawing=nullptr;thread_local const turismo::CarAsset* medal_model=nullptr;thread_local const char* heading=nullptr;}
extern "C" {
char* native_lic_draw_g_gtmain_quick_menu_state=nullptr;
char* native_lic_draw_g_gtmain_str_press_any_button=nullptr;
char native_lic_draw_g_gtmain_car_staging_buf_1[1]{};
char native_lic_draw_g_gtmain_car_staging_buf_2[1]{};
char* native_lic_draw_license_acquired_titles[3]{};
char native_lic_draw_license_acquired_title_palettes[3][2]={{0,3},{6,3},{2,3}};
char native_lic_draw_k_gtmain_license_result_medal_palettes[8]={4,1,21,1,20,1,19,1};
short native_lic_draw_g_gtmain_title_anim_countdown=0;
extern char native_prize_pulse_phase[1];
int native_prize_menu_pulse_color(int),native_results_menu_palette_color_gtmain(int,int);
void bmp_font_select(int),bmp_font_set_color(unsigned),font_set_code(int);
int bmp_font_draw_string(int,int,int,const char*);
int native_lic_draw_license_result_draw(int,int,int,int,int);
int native_lic_draw_license_acquired_draw(int,int,int,int,int);
void native_lic_draw_font_set_face(int value){bmp_font_select(value);}
void native_lic_draw_font_set_mode(int value){font_set_code(value);}
void native_lic_draw_font_set_tint(unsigned value){bmp_font_set_color(value);}
int native_lic_draw_font_string_width(int font,const char* text){return drawing->font.width(font,text);}
int native_lic_draw_font_print_string(int ot,int x,int y,const char* text){return bmp_font_draw_string(ot,x,y,text);}
int native_lic_draw_menu_palette_color_gtmain(int index,int value){return native_results_menu_palette_color_gtmain(index,value);}
int native_lic_draw_menu_pulse_color(int value){return native_prize_menu_pulse_color(value);}
void native_lic_draw_draw_license_header(int ot,int x,int y,int brightness){
    auto* target=drawing;unsigned color=brightness&255;
    target->enqueue(ot,[target,x,y,color]{const std::uint32_t line[]={0x60000000u|color,unsigned(x)|(unsigned(y+41)<<16),320u|(1u<<16)};target->renderer.submit(line);});
    bmp_font_select(1);font_set_code(0);unsigned gray=brightness>>1;bmp_font_set_color(gray|(gray<<8)|(gray<<16));bmp_font_draw_string(ot,x+160,y+32,heading);
}
void native_lic_draw_spin_object_draw(turismo::ChampionPose* pose,int ot,int x,int y,int y_offset,int,int page,unsigned short clut,int env_page,unsigned short env_clut,int focal,int env_x,int env_y){
    auto copy=*pose;auto* target=drawing;auto* asset=medal_model;
    target->enqueue(ot,[copy,target,asset,x,y,y_offset,page,clut,env_page,env_clut,focal,env_x,env_y]{
        const auto& model=asset->model.lods.at(0);if(model.shift<0 || model.shift>30)throw std::runtime_error("Unsupported medal model scale");
        turismo::ModelView view;view.rotation=turismo::rotation_yxz(copy.rotation[1],copy.rotation[0],copy.rotation[2]);
        auto relative=turismo::menu_model_relative(view.rotation,{copy.position[0],copy.position[1],copy.position[2]},y_offset);
        auto level=turismo::menu_model_environment_level(relative,focal);
        auto reflected=turismo::environment_geometry(model,view,level,env_page|0x20,env_clut,env_x,env_y);
        auto projection=turismo::menu_model_view(view.rotation,{copy.position[0],copy.position[1],copy.position[2]},
            y_offset,model.shift,x,y,focal,page,clut);
        turismo::draw_menu_model(target->renderer,reflected,projection);
    });
}
}
namespace turismo {
LicenseResultScreenResult run_license_result_screen(Platform& platform,const std::filesystem::path& data,LicenseResultMenu& menu,const LicenseResultScreenOptions& options){
    if(menu.state().medal<=0)return {PrizeScreenStatus::Destination,LicenseResultDestination::Session};
    constexpr const char* license_models[]={"lplbn","lplan","lplin"};
    SystemData system(data);RaceCars cars(data,system);auto model=cars.load(system.car_index(menu.acquired()?license_models[menu.state().group]:"0logn"),0);
    PrimitiveRenderer renderer;MenuRenderer painter(renderer,read_file(data/"GAMEFONT.DAT"));auto messages=Archive(read_file(data/"MESSAGES.DAT")).extract(6);auto hud=Archive(read_file(data/"MESSAGES.DAT")).extract(0);
    auto text=[](Bytes& b,unsigned at){if(at>=b.size() || std::find(b.begin()+at,b.end(),0)==b.end())throw std::invalid_argument("Missing license result label");return reinterpret_cast<char*>(b.data()+at);};
    auto prompt=text(messages,prize_offset_g_gtmain_str_press_any_button);auto label=text(hud,0x13f);
    // Screen descriptors: g_gtmain_license_result_screen {0,license_title_buf,..,18}
    // and g_gtmain_license_award_screen {0x200,congratulations,..,0x12}.
    const char* groups[]={"B","A","IA"};
    auto license_title=std::string(text(hud,0x136))+"/"+groups[std::min<unsigned>(menu.state().group,2)]+"-"+std::to_string(menu.state().test+1);
    auto congratulations=text(messages,prize_offset_g_gtmain_str_congratulations);
    for(unsigned i=0;i<3;++i)native_lic_draw_license_acquired_titles[i]=text(messages,prize_offset_g_gtmain_str_congratulations+0x18+0x1a*i);
    auto medal=unsigned(menu.state().medal);unsigned clut=((medal*64+256)<<6)|20;
    // trophy_models_load: CLUT subtable begins at 0x5014; logo colors are 0,2,1.
    constexpr unsigned colors[]={0,2,1};
    if(menu.acquired()){
        model.texture.upload_color(renderer,9,0x4018,0);
        // The acquired screen retains refrect.tim from the exam's course VRAM.
        // Reload that exact texture into this screen's isolated native renderer.
        CarDatabase database(data);auto exam=license_definition(system,database,menu.state().group,menu.state().test);
        auto textures=Archive(read_file(data/"COURSE.DAT")).extract(exam.course_id*2);
        auto word=[&](std::size_t p){if(p>textures.size() || textures.size()-p<4)throw std::runtime_error("Truncated license course textures");return unsigned(textures[p])|(unsigned(textures[p+1])<<8)|(unsigned(textures[p+2])<<16)|(unsigned(textures[p+3])<<24);};
        auto count=word(0);if(count>(textures.size()-4)/20)throw std::runtime_error("Invalid license texture table");bool found=false;
        for(unsigned i=0;i<count;++i){auto at=4+i*20;auto first=textures.begin()+at;auto end=std::find(first,first+16,0);
            if(std::string(first,end)!="refrect.tim")continue;
            auto offset=word(at+16);if(offset<4+count*20 || offset>=textures.size())throw std::runtime_error("Invalid license reflection offset");
            renderer.upload_tim(std::span(textures).subspan(offset));found=true;break;
        }
        if(!found)throw std::runtime_error("Missing original license reflection texture");
    }else model.texture.upload_color(renderer,8,clut,colors[medal-1]);
    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
    std::unique_ptr<MenuAudio> owned_audio;
    if(!options.audio)owned_audio=std::make_unique<MenuAudio>(InstrumentSoundBank(Archive(read_file(data/"SOUND.DAT")).extract(0)),0x1999);
    auto& audio=options.audio?*options.audio:*owned_audio;
    std::unique_ptr<RaceMusic> owned_music;
    if(!options.music)owned_music=std::make_unique<RaceMusic>(data);
    auto& music=options.music?*options.music:*owned_music;
    // Both original init routines request a new song; acquired explicitly stops the old one.
    platform.clear_music();music.request(menu.music_track(),true);
    if(!options.audio)platform.clear_effects();struct Cleanup{Platform& platform;bool shared_audio,shared_music;~Cleanup(){if(!shared_audio)platform.clear_effects();if(!shared_music)platform.clear_music();drawing=nullptr;medal_model=nullptr;heading=nullptr;native_lic_draw_g_gtmain_quick_menu_state=nullptr;native_lic_draw_g_gtmain_str_press_any_button=nullptr;}}cleanup{platform,options.audio!=nullptr,options.music!=nullptr};
    auto previous=platform.pad().buttons;auto deadline=SDL_GetTicksNS();
    for(unsigned frame=1;;++frame){
        if(options.before_frame)options.before_frame(frame);if(!platform.poll())return {PrizeScreenStatus::Closed};
        auto buttons=platform.pad().buttons;auto step=menu.update(buttons&~previous);previous=buttons;for(auto id:step.sounds){audio.play(id);if(options.play_sound)options.play_sound(id);}
        auto state=menu.state();native_lic_draw_g_gtmain_quick_menu_state=reinterpret_cast<char*>(&state);native_lic_draw_g_gtmain_title_anim_countdown=state.title_countdown;native_prize_pulse_phase[0]=frame%16;native_lic_draw_g_gtmain_str_press_any_button=prompt;
        drawing=&painter;medal_model=&model;heading=label;
        const std::uint32_t clear[]={0x60000000u,0,320|(240<<16)};renderer.submit(clear);painter.render([&]{if(menu.acquired()){draw_menu_header(painter,congratulations,0x200,0x12);native_lic_draw_license_acquired_draw(32,0,0,0,255);}
            else{draw_menu_header(painter,license_title.c_str(),0,18);native_lic_draw_license_result_draw(32,0,0,0,255);}});
        auto pcm=audio.frame();if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);if(options.observe_audio)options.observe_audio(frame,pcm);
        auto music_pcm=music.render(static_cast<unsigned>(pcm.size()/2));
        if(platform.queued_music_frames()>4410)platform.clear_music();platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        platform.present_display(renderer,0,0,320,240);Image image;auto shown=[&]()->const Image&{if(image.pixels.empty())image=renderer.read_display(0,0,320,240);return image;};if(options.observe)options.observe(frame,menu.state(),shown());
        if(step.destination!=LicenseResultDestination::None)return {PrizeScreenStatus::Destination,step.destination};
        if(options.max_frames && frame>=options.max_frames)return {PrizeScreenStatus::FrameLimit};
        if(!options.fast){deadline+=16683333;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
