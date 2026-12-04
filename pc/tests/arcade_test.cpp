#include "arcade.hpp"
#include "sequence_player.hpp"
#include "time_attack_progress.hpp"
#include "menu.hpp"
#include "course.hpp"
#include "race_assets.hpp"
#include "course_renderer.hpp"
#include "sky.hpp"
#include "xa_player.hpp"
#include <set>
#include "../include/menu_input.h"
#include <iostream>
#include <stdexcept>
using namespace turismo;
extern "C" {
void arcade_xa_start(void),arcade_xa_stop(void);
extern ScrollMenu g_gtos_maker_scroll_menu_us;
extern signed char g_gtos_car_sel_color_idx[2],g_gtos_car_sel_color_count;
extern unsigned char g_gtos_menu_cmd_color_p1;
extern signed char g_gtos_menu_cmd_course,native_course_command,g_gtos_menu_cmd_mode;
extern unsigned char g_gtmain_arcade_records_bss[2332];
extern char g_gtos_arcade_tt_records[1440],g_gtos_arcade_hifi_records[540];
extern MenuList g_gtos_course_list_normal_west;
int course_select_enter(void),course_select_draw(int,int,int,int,int),menu_list_update(MenuList*,MenuInput*);
char* format_lap_time(char*,unsigned);
extern signed char g_gtos_menu_cmd_maker_p1,g_gtos_menu_cmd_model_p1,g_gtos_menu_cmd_setting_p1,g_gtos_menu_cmd_gear_p1,g_gtos_car_sel_step_p1;
}
void check(bool value,const char* message) {if(!value) throw std::runtime_error(message);}
void key(SDL_Scancode code,bool down) {
    SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;
    event.key.scancode=code;event.key.down=down;
    check(SDL_PushEvent(&event),"Keyboard injection failed");
}
int main(int argc,char** argv) {
    try {
        // This fixture injects its own keyboard timeline; live controllers
        // must not change its menu selections while the user is playing.
        for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
        check(argc>=2,"Need data path");Platform platform;
        if(std::filesystem::exists(std::filesystem::path(argv[1])/"MUSIC.XA")){
            SystemData system(argv[1]);XaMusicPlayer reference(std::filesystem::path(argv[1])/"MUSIC.XA",system.music_tracks);
            reference.play(23,true);unsigned remainder=0,observed=0;std::uint64_t energy=0;
            platform.set_effect_volume(0);platform.set_music_volume(123);
            check(platform.effect_volume()==0 && platform.music_volume()==123,"Music/effect gains not independent");
            ArcadeOptions idle;idle.fast=true;idle.max_frames=8;
            idle.before_frame=[&](unsigned frame){
                if(frame==4){arcade_xa_stop();reference.stop();}
                if(frame==6 || frame==8){arcade_xa_start();reference.play(23,true);}
            };
            idle.observe_music=[&](unsigned,std::span<const std::int16_t> pcm){
                remainder+=44100*1001;auto frames=remainder/60000;remainder%=60000;
                auto expected=reference.render(frames);
                check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Arcade music differs from selected original track/start-stop timing");
                for(auto sample:pcm)energy+=std::abs(int(sample));++observed;
            };
            check(run_arcade(platform,argv[1],idle)==ArcadeAction::FrameLimit && observed==8 && energy>0,"Live Arcade music absent");
            check(platform.queued_music_frames()==0,"Arcade music escaped its screen lifetime");
            platform.set_effect_volume(255);platform.set_music_volume(255);
        }
        ArcadeOptions options;options.fast=true;options.max_frames=60;
        unsigned observations=0;
        std::uint64_t audio_energy=0;unsigned audio_frames=0;
        options.observe_audio=[&](unsigned,std::span<const std::int16_t> pcm){
            check(pcm.size()==1470 || pcm.size()==1472,"Arcade audio refresh batch");
            ++audio_frames;for(auto sample:pcm)audio_energy+=std::abs(int(sample));
        };
        unsigned race_handoffs=0;ArcadeRaceSelection selected_race;
        options.race_selected=[&](const ArcadeRaceSelection& selection){++race_handoffs;selected_race=selection;};
        options.before_frame=[](unsigned f) {
            if(f==2 || f==3) key(SDL_SCANCODE_X,f==2);
            if(f==5 || f==6 || f==26 || f==27) key(SDL_SCANCODE_DOWN,f==5||f==26);
            if(f==28 || f==29 || f==52) key(SDL_SCANCODE_V,f!=29);
        };
        options.observe=[&](unsigned f,int depth,int cursor,const Image& image) {
            ++observations;check(image.width==320 && image.height==240,"Arcade native resolution");
            if(f==1) check(depth==0 && cursor==0,"Initial Arcade screen");
            if(f==24) check(depth==1 && cursor==1,"Transition swallowed input incorrectly");
            if(f==26) check(depth==1 && cursor==2,"Hard selection failed");
            if(f==50) check(depth==0 && cursor==0,"Return to top failed");
            if(argc>2 && (f==1 || f==12 || f==24)) {
                std::filesystem::create_directories(argv[2]);
                platform.save_frame(std::filesystem::path(argv[2])/("arcade-"+std::to_string(f)+".bmp"));
            }
        };
        check(run_arcade(platform,argv[1],options)==ArcadeAction::Back && observations==51,"Arcade cancel lifecycle");
        check(audio_frames>=observations && audio_energy>0,"Arcade navigation audio absent");
        check(platform.queued_audio_frames()==0,"Arcade exit retained audio queue");
        key(SDL_SCANCODE_V,false);platform.poll();
        for(unsigned item:{4u,5u}){
            ArcadeOptions storage_options;storage_options.fast=true;storage_options.max_frames=40;
            std::array<std::uint8_t,2332> saved_records{};
            store_time_attack_result(saved_records,{false,7,343,50000,101000});
            store_time_attack_result(saved_records,{true,2,342,52000,105000});
            storage_options.records=saved_records;
            storage_options.observe=[&](unsigned frame,int,int,const Image&){if(frame==1){
                check(std::equal(saved_records.begin()+320,saved_records.begin()+1760,reinterpret_cast<unsigned char*>(g_gtos_arcade_tt_records)),"Saved Time Attack rankings not loaded into course menu");
                check(std::equal(saved_records.begin()+1760,saved_records.begin()+2300,reinterpret_cast<unsigned char*>(g_gtos_arcade_hifi_records)),"Saved Hi-Fi rankings not loaded into course menu");
            }};
            storage_options.before_frame=[&](unsigned frame){
                if(frame>=2 && frame<=item*2+1)key(SDL_SCANCODE_DOWN,(frame&1)==0);
                if(frame==20)key(SDL_SCANCODE_X,true);
            };
            check(run_arcade(platform,argv[1],storage_options)==(item==4?ArcadeAction::LoadGame:ArcadeAction::SaveGame),"Original load/save menu handoff failed");
            key(SDL_SCANCODE_X,false);platform.poll();
        }
        int previous_color=-1,chosen_color=-1;
        options.max_frames=240;
        SequencePlayer selection_reference(SequenceBank(Archive(read_file(std::filesystem::path(argv[1])/"ARCADE.DAT")).extract(88)),InstrumentSoundBank(Archive(read_file(std::filesystem::path(argv[1])/"SOUND.DAT")).extract(2)),10922);
        int selection_song=-1;unsigned selection_frames=0;std::uint64_t selection_energy=0;
        options.observe_sequence=[&](unsigned,int id,std::span<const std::int16_t> pcm){
            if(id!=selection_song){selection_song=id;if(id<0)selection_reference.stop();else selection_reference.play(unsigned(id));}
            auto expected=selection_reference.render(static_cast<unsigned>(pcm.size()/2));
            check(std::equal(pcm.begin(),pcm.end(),expected.begin(),expected.end()),"Single-player selection music continuity");
            ++selection_frames;for(auto sample:pcm)selection_energy+=std::abs(int(sample));
        };
        options.observe=[&](unsigned f,int depth,int cursor,const Image&) {
            if(f==46) check(depth==2 && cursor==0 && g_gtos_maker_scroll_menu_us.count==6,"Initial manufacturer state");
            if(f==49) {
                check(depth==2 && cursor==1,"Manufacturer navigation");
            }
            if(f==152)check(depth==4 && cursor==0,"Course Selection entry");
            if(f==166)check(depth==4 && cursor==3,"Locked courses not skipped during reverse wrap");
            if(f==190)check(depth==3 && cursor==1,"Course cancellation lost car selection");
            if(f==228)check(depth==4 && cursor==1,"Course reentry navigation");
            if(f==72)check(depth==3 && cursor==0 && g_gtos_car_sel_step_p1==1,"Machine Selection entry");
            if(f==88)check(depth==3 && cursor==1,"Machine model navigation");
            if(f==89)previous_color=g_gtos_car_sel_color_idx[0];
            if(f==91){chosen_color=g_gtos_car_sel_color_idx[0];check(chosen_color==(previous_color+g_gtos_car_sel_color_count-1)%g_gtos_car_sel_color_count,"Machine color selection");}
            if(f==96)check(g_gtos_car_sel_step_p1==2,"Handling choice not opened");
            if(f==114)check(g_gtos_car_sel_step_p1==24,"Transmission choice not opened");
            if(argc>2 && (f==72 || f==92 || f==110 || f==128 || f==152 || f==166 || f==228))platform.save_frame(std::filesystem::path(argv[2])/("machine-"+std::to_string(f)+".bmp"));
            if(f==48 && argc>2) platform.save_frame(std::filesystem::path(argv[2])/"maker-48.bmp");
        };
        options.before_frame=[](unsigned f) {
            if(f==2 || f==3 || f==25 || f==26 || f==50 || f==51 || f==94 || f==95 || f==112 || f==113 || f==130 || f==131 || f==192 || f==193 || f==230) key(SDL_SCANCODE_X,f==2 || f==25 || f==50 || f==94 || f==112 || f==130 || f==192 || f==230);
            if(f==74 || f==75 || f==108 || f==109 || f==128 || f==129 || f==216 || f==217)key(SDL_SCANCODE_RIGHT,f==74 || f==108 || f==128 || f==216);
            if(f==154 || f==155)key(SDL_SCANCODE_LEFT,f==154);
            if(f==168 || f==169)key(SDL_SCANCODE_V,f==168);
            if(f==90 || f==91)key(SDL_SCANCODE_UP,f==90);
            if(f==47 || f==48) key(SDL_SCANCODE_DOWN,f==47);
        };
        check(run_arcade(platform,argv[1],options)==ArcadeAction::Race,"Course Selection race handoff");
        check(selection_frames>200 && selection_energy>0 && selection_song==-1 && platform.queued_music_frames()==0,"Single-player sequence start/stop/cleanup");
        options.observe_sequence={};
        check(g_gtos_menu_cmd_maker_p1==1,"Manufacturer not passed to model selection");
        check(g_gtos_menu_cmd_course==1 && native_course_command==1,"Race course command not retained");
        check(g_gtos_menu_cmd_color_p1==chosen_color,"Confirmed car color not retained");
        check(g_gtos_menu_cmd_model_p1==1 && g_gtos_menu_cmd_setting_p1==1 && g_gtos_menu_cmd_gear_p1==1,"Confirmed car settings not retained");
        check(race_handoffs==1 && selected_race.mode==0 && selected_race.difficulty==1 &&
            selected_race.maker==1 && selected_race.model==1 && selected_race.color==chosen_color &&
            selected_race.handling==1 && selected_race.gear==1 && selected_race.course==1,
            "Value-owned race handoff differs from confirmed settings");
        key(SDL_SCANCODE_X,false);platform.poll();
        std::vector<std::uint8_t> records(2332);
        for(unsigned maker=8;maker<12;++maker) for(unsigned level=0;level<3;++level) records[2284+maker*4+level]=1;
        options.records=records;options.max_frames=90;
        options.before_frame=[](unsigned f) {
            if(f==2 || f==3 || f==25 || f==26 || f==66 || f==67) key(SDL_SCANCODE_X,f!=3 && f!=26 && f!=67);
            if(f>=47 && f<=64) key(SDL_SCANCODE_DOWN,(f&1)!=0);
        };
        options.observe=[](unsigned f,int depth,int cursor,const Image&) {
            if(f==65) check(depth==2 && cursor==9 && g_gtos_maker_scroll_menu_us.count==10,"Unlocked maker scrolling");
        };
        check(run_arcade(platform,argv[1],options)==ArcadeAction::FrameLimit && g_gtos_menu_cmd_maker_p1==9,"Bonus manufacturer handoff");
        key(SDL_SCANCODE_X,false);platform.poll();
        options.records={};options.max_frames=101;
        options.before_frame=[](unsigned f) {
            if(f==2 || f==3 || f==25 || f==26 || f==48 || f==49)key(SDL_SCANCODE_X,f==2 || f==25 || f==48);
            if(f==74 || f==75)key(SDL_SCANCODE_V,f==74);
        };
        options.observe=[](unsigned f,int depth,int cursor,const Image&) {
            if(f==72)check(depth==3 && cursor==0,"Machine cancel entry");
            if(f==98)check(depth==2 && cursor==0,"Machine cancel did not return to maker");
        };
        check(run_arcade(platform,argv[1],options)==ArcadeAction::FrameLimit,"Machine cancel lifecycle");
        check(race_handoffs==1 && selected_race.course==1 && selected_race.model==1,
            "Cancelled menu emitted or mutated race handoff");
        {
            SystemData system{std::filesystem::path(argv[1])};
            CarDatabase car_database{std::filesystem::path(argv[1])};
            check(system.course_codes.size()==63 && system.car_codes.size()==344,"SYSTEM race database counts");
            std::set<unsigned> sky_ids(system.course_skies.begin(),system.course_skies.end());
            for(auto sky_id:sky_ids){SkyAssets sky(argv[1],sky_id);check(sky.models[0].primitives.size()==sky.models[1].primitives.size(),"Sky frame-list mismatch");}
            auto request=resolve_race(system,selected_race);
            check(request.car_code=="hprvn" && request.course_code=="arcade_mountain","Race identifiers differ from original tables");
            check(system.car_names[request.car_id].find("PRELUDE")!=std::string::npos,"Race car name lookup");
            for(int maker=0;maker<10;++maker)for(int model=0;model<(maker==4?2:maker>=8?3:4);++model) {
                auto selection=selected_race;selection.maker=maker;selection.model=model;
                auto resolved=resolve_race(system,selection);
                check(system.car_codes.at(resolved.car_id)==resolved.car_code,"Race car code lookup");
                for(int handling:{0,1})for(int gear:{0,1}) {
                    resolved.selection.handling=handling;resolved.selection.gear=gear;resolved.selection.color=3;
                    auto car=load_race_car_specification(car_database,resolved);
                    auto expected=car_database.settings(resolved.car_code,handling?2:1);
                    expected[1]|=0x30;expected[92]=0;expected[93]=gear;expected[94]=handling;
                    check(car.settings==expected,"Race settings handoff");
                    check(car.specification==car_database.specification(expected),"Race specification handoff");
                }
            }
            auto truncated=read_file(std::filesystem::path(argv[1])/"SYSTEM.DAT");truncated.resize(100);
            bool rejected=false;try{SystemData invalid(truncated);}catch(const std::runtime_error&){rejected=true;}
            check(rejected,"Truncated race database accepted");
            unsigned textures=0;bool scene_drawn=false,billboard_drawn=false;
            for(int mode:{0,6})for(int course=0;course<(mode==6?3:8);++course) {
                auto selection=selected_race;selection.mode=mode;selection.course=course;
                auto resolved=resolve_race(system,selection);
                RaceCourseAssets assets(argv[1],resolved.course_id);PrimitiveRenderer renderer;
                assets.upload_textures(renderer);textures+=static_cast<unsigned>(assets.texture_entries.size());
                auto check_billboards=[&](const RaceCourseAssets::Mesh& source,bool road) {
                    if(billboard_drawn || !source.billboard_count)return;
                    CarModelLod model;append_course_billboards(model,assets,source,0,road);
                    const auto& a=model.vertices[0];const auto& b=model.vertices[2];
                    ModelView camera;camera.focal=160;
                    camera.translation={-(int(a.x)+b.x)/2,-(int(a.y)+b.y)/2,
                        std::max(64,3*std::max(std::abs(int(a.x)-b.x),std::abs(int(a.y)-b.y)))-(int(a.z)+b.z)/2};
                    const std::uint32_t clip=0xe4000000u|319|(239<<10),clear[]={0x60000000,0,0x00f00140};
                    renderer.submit({&clip,1});renderer.submit(clear);draw_model_body(renderer,model,camera);
                    auto image=renderer.read_display(0,0,320,240);unsigned lit=0;for(auto pixel:image.pixels)lit+=(pixel&0xffffff)!=0;
                    if(lit>25){billboard_drawn=true;if(argc>2){platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/"race-billboards.bmp");}}
                };
                for(auto& block:assets.blocks)check_billboards(block.meshes[0],true);
                for(auto& mesh:assets.scene_meshes)check_billboards(mesh,false);
                check(!assets.geometry.empty() && !assets.texture_entries.empty() && !assets.blocks.empty(),"Empty race course");
                check(assets.model_table<assets.geometry.size(),"Missing course model table");
                check(!assets.models.empty() && !assets.scene_meshes.empty() && !assets.camera_events.empty(),"Course scene/camera sections missing");
                unsigned segments=0;for(auto& line:assets.driving_lines)segments+=static_cast<unsigned>(line.size());
                check(segments>0 && assets.line_table>assets.model_table,"Course driving lines missing");
                for(auto& mesh:assets.scene_meshes)check(mesh.header<mesh.vertices && mesh.vertices<=mesh.end && mesh.end<assets.line_table,"Scene mesh section bounds");
                for(auto& block:assets.blocks)for(auto& mesh:block.meshes)decode_road_mesh(assets,mesh);
                if(!scene_drawn)for(auto& list:assets.objects)for(auto& object:list) {
                    if(scene_drawn)break;
                    auto index=assets.models[object.model][0].mesh_index;if(index<0)continue;
                    auto mesh=decode_scene_mesh(assets,assets.scene_meshes[index]);if(mesh.primitives.empty() && !assets.scene_meshes[index].billboard_count)continue;
                    CourseView object_view;object_view.road_surface=false;object_view.position=object.position;object_view.position[2]-=0x200000;
                    const std::uint32_t clip=0xe4000000u|319|(239<<10),clear[]={0x60000000,0,0x00f00140};
                    renderer.submit({&clip,1});renderer.submit(clear);auto drawn=draw_road(renderer,assets,object_view);
                    auto image=renderer.read_display(0,0,320,240);unsigned lit=0;for(auto pixel:image.pixels)lit+=(pixel&0xffffff)!=0;
                    if(drawn.triangles && lit>100) {
                        scene_drawn=true;
                        if(argc>2){platform.present(image);platform.save_frame(std::filesystem::path(argv[2])/"race-objects.bmp");}
                    }
                }
                if(mode==0 && course==0) {
                    {
                        auto fixture=assets;fixture.geometry.assign(28,0);
                        auto put=[&](unsigned at,unsigned value){for(unsigned b=0;b<4;++b)fixture.geometry[at+b]=static_cast<std::uint8_t>(value>>(b*8));};
                        put(0,10|(20<<16));put(4,30);put(8,40|(60<<16));put(12,0x2c808080);
                        put(16,0);put(20,1);put(24,0x01010100);
                        RaceCourseAssets::Mesh record;record.billboard_count=1;
                        CarModelLod facing;append_course_billboards(facing,fixture,record,0,false);
                        check(facing.vertices[0].x==-10 && facing.vertices[0].y==80 && facing.vertices[0].z==30 && facing.vertices[2].x==30 && facing.vertices[2].y==20,"Billboard full-width/height placement");
                        check(facing.primitives[0].words[6]==0x01000101 && facing.primitives[0].average_depth,"Billboard UV corner/mean-depth conversion");
                        CarModelLod turned;append_course_billboards(turned,fixture,record,1024,false);
                        check(turned.vertices[0].x==10 && turned.vertices[0].z==50 && turned.vertices[2].z==10,"Billboard camera yaw");
                    }
                    CourseView view;view.position=assets.grid_origin;view.position[1]+=0x40000;
                    view.rotation=matrix_transpose(rotation_yxz(assets.grid_angle,0,0));
                    const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
                    SkyAssets sky(argv[1],system.course_skies[resolved.course_id]);sky.upload(renderer);assets.upload_textures(renderer);
                    ModelView sky_view;sky_view.rotation=view.rotation;sky_view.focal=view.focal;
                    sky_view.clip_planes=course_clip_planes(view);
                    draw_sky(renderer,sky,sky_view);
                    auto sky_image=renderer.read_display(0,0,320,240);
                    auto moved=sky_view;moved.translation={1000000,-500000,2000000};draw_sky(renderer,sky,moved);
                    check(sky_image.pixels==renderer.read_display(0,0,320,240).pixels,"Sky incorrectly follows camera translation");
                    auto tilted=sky_view;tilted.rotation=matrix_multiply(rotation_yxz(0,128,0),sky_view.rotation);draw_sky(renderer,sky,tilted);
                    check(sky_image.pixels!=renderer.read_display(0,0,320,240).pixels,"Sky ignores camera pitch");
                    draw_sky(renderer,sky,sky_view);
                    auto stats=draw_road(renderer,assets,view);check(stats.triangles>0,"Road rendered no triangles");
                    if(argc>2){platform.present(renderer.read_display(0,0,320,240));platform.save_frame(std::filesystem::path(argv[2])/"race-road.bmp");}

                }
            }
            check(textures>11,"Course texture catalog not loaded");
            check(scene_drawn,"Original scene objects did not render visibly");
            check(billboard_drawn,"Original course billboards did not render visibly");
            std::vector<RaceCourseAssets::Lod> lods={{0,0,100},{0,1,400}};
            check(select_scene_lod(lods,{9*16384,0,0},4096,160)==0,"Scene near LOD");
            check(select_scene_lod(lods,{10*16384,0,0},4096,160)==1,"Scene exact LOD boundary");
            check(select_scene_lod(lods,{20*16384,0,0},4096,160)==-1,"Scene distant LOD cull");
            // The same layout is used by reverse tracks and license stages;
            // verify every directory pair, not only the selectable Arcade set.
            for(unsigned course=0;course<system.course_codes.size();++course) {
                try {
                    RaceCourseAssets assets(argv[1],course);
                    for(auto& block:assets.blocks)for(auto& mesh:block.meshes){auto decoded=decode_road_mesh(assets,mesh);append_course_billboards(decoded,assets,mesh,0,true);}
                    for(auto& mesh:assets.scene_meshes){auto decoded=decode_scene_mesh(assets,mesh);append_course_billboards(decoded,assets,mesh,0,false);}
                }
                catch(const std::exception& e){throw std::runtime_error(system.course_codes[course]+": "+e.what());}
            }
        }
        {
            PrimitiveRenderer renderer;ArcadeMenuAssets assets(renderer,argv[1]);MenuRenderer drawing(renderer);CourseRuntime course(renderer,assets,argv[1]);
            check(course.car_names.size()==344 && !course.car_names[0].empty(),"SYSTEM car-name traversal");
            g_gtos_menu_cmd_mode=0;std::fill_n(g_gtmain_arcade_records_bss,2332,0);
            for(unsigned level=0;level<3;++level)g_gtmain_arcade_records_bss[2284+7*4+level]=1;
            course_select_enter();MenuInput input{};input.pressed=0x80;
            check(drawing.invoke([&]{return menu_list_update(&g_gtos_course_list_normal_west,&input);})==-3 && g_gtos_course_list_normal_west.selected==7,"Unlocked course not available");
            course_select_enter();g_gtmain_arcade_records_bss[0]='A';g_gtmain_arcade_records_bss[1]='B';g_gtmain_arcade_records_bss[2]='C';
            g_gtmain_arcade_records_bss[4]=0x40; // 64 ms, original car index zero
            const std::uint32_t clip=0xe4000000u|319|(239<<10);renderer.submit({&clip,1});
            drawing.render([&]{course_select_draw(32,0,0,0,255);});
            auto populated=renderer.read_display(0,0,320,240);
            const std::uint32_t clear[]={0x60000000,0,0x00f00140};renderer.submit(clear);g_gtmain_arcade_records_bss[4]=0;
            drawing.render([&]{course_select_draw(32,0,0,0,255);});
            check(populated.pixels!=renderer.read_display(0,0,320,240).pixels,"Populated record row not rendered");
            char time[32];check(std::string(format_lap_time(time,123456))==" 2:03:456","Original lap-time formatting");
            if(argc>2){platform.present(populated);platform.save_frame(std::filesystem::path(argv[2])/"course-record.bmp");}
        }
        std::cout<<"PASS: original Arcade/difficulty/manufacturer navigation, native slides, cancel, six default and ten unlocked manufacturers, original Machine Selection, model/color input, handling/transmission choices course unlocks/records/cancel and race handoff.\n";
    } catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}
}
