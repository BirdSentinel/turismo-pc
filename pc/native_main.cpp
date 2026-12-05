#include "boot.hpp"
#include "license_session.hpp"
#include "license_ui.hpp"
#include "simulation_time_trial.hpp"
#include "championship_session.hpp"
#include "speed_test_session.hpp"
#include "title.hpp"
#include "opening_movie.hpp"
#include "ending_movie.hpp"
#include "title_demo.hpp"
#include "menu_audio.hpp"
#include "arcade.hpp"
#include "race_assets.hpp"
#include "sky.hpp"
#include "race_car_setup.hpp"
#include "race.hpp"
#include "battle_runner.hpp"
#include "game_options.hpp"
#include "options_screen.hpp"
#include "simulation_screen.hpp"
#include "simulation_state.hpp"
#include "save_game.hpp"
#include "result_menu.hpp"
#include "record_name.hpp"
#include "quick_screen.hpp"
#include "replay_browser.hpp"
#include "user_paths.hpp"
#include "windows_console.hpp"
#include "memory_card.hpp"
#include <optional>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
#include <fstream>
#include "render_settings.hpp"

using namespace turismo;
namespace {
void check(bool value, const char* message) { if (!value) throw std::runtime_error(message); }
unsigned read32(const auto& bytes, std::size_t offset) {
    return bytes[offset] | (unsigned(bytes[offset+1]) << 8) | (unsigned(bytes[offset+2]) << 16) | (unsigned(bytes[offset+3]) << 24);
}
void composite_reference(Image& output, const Image& source, int intensity, bool semitransparent) {
    // Independent image-space reference, with no VRAM, packets, texture pages,
    // ordering tables or renderer state. Models the original 5-bit arithmetic.
    for (std::size_t i = 0; i < output.pixels.size(); ++i) {
        auto source_pixel = source.pixels[i];
        auto alpha = source_pixel >> 24;
        if (alpha == 0) continue;
        unsigned result = 0xff000000u;
        for (auto shift : {0, 8, 16}) {
            unsigned channel = (((source_pixel >> shift) & 255) >> 3) * intensity / 128;
            if (semitransparent && alpha == 128) channel += ((output.pixels[i] >> shift) & 255) >> 3;
            channel = std::min(channel, 31u);
            result |= ((channel << 3) | (channel >> 2)) << shift;
        }
        output.pixels[i] = result;
    }
}
void advance_reference(Image& output, const Image& sub, const Image& main, unsigned frame) {
    int timer = frame % 150;
    int amount = timer < 30 ? timer * 128 / 30 : 0;
    if (frame < 30) {
        std::fill(output.pixels.begin(), output.pixels.end(), 0xff000000u);
        composite_reference(output, sub, amount, false);
    } else if (frame < 180) {
        composite_reference(output, main, amount, false);
        composite_reference(output, sub, 128 - amount, true);
    } else composite_reference(output, main, 128 - amount, true);
}
void verify_state(const BootResult& boot) {
    check(boot.next_program == "GTOS", "Wrong BOOT handoff");
    check(boot.frames == 183, "Original BOOT frame count differs");
    check(read32(boot.state, 0) == 0x47546f73, "BOOT state magic");
    check(read32(boot.state, 0x40) == 3, "BOOT elapsed seconds");
    check(std::string(reinterpret_cast<const char*>(boot.state.data() + 0x2bac)) == "G.T.GOLD", "BOOT default gold record");
    check(read32(boot.state, 0x2bb8) == 0x87be, "BOOT default gold time");
    check(std::string(reinterpret_cast<const char*>(boot.state.data() + 0x2bc8)) == "G.T.SILVER", "BOOT default silver record");
    for (auto offset : {0x6cc0u, 0x6cd0u}) {
        check(boot.state[offset] == 0 && boot.state[offset+1] == 10, "BOOT shuffle header");
        std::set<unsigned> values;
        for (unsigned i = 0; i < 10; ++i) values.insert(boot.state[offset+2+i]);
        check(values.size() == 10 && *values.begin() == 0 && *values.rbegin() == 9, "BOOT shuffled playlist");
    }
    // Independent bitwise formulation of the state CRC and rolling sum.
    unsigned sum = 0xaaaa, crc = 0x3770;
    for (std::size_t i = 0; i < 0xb398; ++i) {
        auto b = boot.state[i];
        sum = (sum + b) ^ (unsigned(b) << 8);
        for (int bit = 7; bit >= 0; --bit) {
            bool carry = (crc & 0x8000) != 0;
            crc = (crc << 1) & 0xffff;
            if (carry) crc ^= 0x1021;
            // This game's CRC inserts the input bit with OR after reduction;
            // inserting it before XOR is a different checksum.
            crc |= (b >> bit) & 1;
        }
    }
    check(read32(boot.state, 0xb398) == ((sum << 16) | crc), "Native state handoff checksum");
}
}
namespace {
// turismo.exe has no console window (Windows GUI subsystem), so a startup
// error printed only to stderr ends up in turismo.log or the launching
// terminal. Interactive runs also show it in a message box.
bool interactive_run = true;
void report_fatal(const char* message) {
    std::cerr << "Error: " << message << '\n';
    if (interactive_run) SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Turismo", message, nullptr);
}
}
int main(int argc, char** argv) {
    setup_console_output();
    try {
        std::filesystem::path data, assets, capture, save_file,negcon_config,options_file;
        bool boot_test = false, smoke_test = false, arcade_smoke = false;
        bool list_controllers=false;
        std::optional<unsigned> license_test;
        std::optional<GeometryMode> geometry_override;
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--boot-test") boot_test = true;
            else if (arg == "--smoke-test") smoke_test = true;
            else if (arg == "--arcade-smoke-test") arcade_smoke = true;
            else if (arg == "--data" && i+1 < argc) data = argv[++i];
            else if (arg == "--assets" && i+1 < argc) assets = argv[++i];
            else if (arg == "--capture" && i+1 < argc) capture = argv[++i];
            else if (arg == "--save-file" && i+1 < argc) save_file = argv[++i];
            else if (arg == "--negcon-config" && i+1 < argc) negcon_config=argv[++i];
            else if (arg == "--list-controllers") list_controllers=true;
            else if (arg == "--geometry" && i+1 < argc){GeometryMode mode;if(!parse_geometry_mode(argv[++i],mode))throw std::invalid_argument("--geometry must be ps1 or fixed");geometry_override=mode;}
            else if (arg == "--license-test" && i+1 < argc){auto value=std::string(argv[++i]);std::size_t end=0;auto id=std::stoul(value,&end);if(end!=value.size() || id>=24)throw std::invalid_argument("License test index must be 0..23");license_test=static_cast<unsigned>(id);}
            else throw std::runtime_error("Usage: turismo [--data DIR] [--boot-test --assets DIR] [--smoke-test] [--arcade-smoke-test] [--capture DIR] [--save-file FILE] [--license-test 0..23] [--negcon-config FILE] [--list-controllers] [--geometry ps1|fixed]");
        }
        interactive_run=!(boot_test || smoke_test || arcade_smoke || list_controllers);
        const char* executable_directory=SDL_GetBasePath();
        if(!executable_directory)throw std::runtime_error(SDL_GetError());
        const auto executable_root=std::filesystem::u8path(executable_directory);
        auto game_root=executable_root;
        if(!std::filesystem::exists(resolve_data_path(game_root/"data"/"SYSTEM.DAT"))){
            // CMake development binaries live under pc/build[/Release].
            // Only recognize that repository layout, never the caller's cwd.
            for(const auto& relative:{"../../..","../.."}){
                auto candidate=(executable_root/relative).lexically_normal();
                if(std::filesystem::exists(candidate/"pc"/"CMakeLists.txt") &&
                   std::filesystem::exists(resolve_data_path(candidate/"data"/"SYSTEM.DAT"))){
                    game_root=candidate;break;
                }
            }
        }
        if(data.empty() && !std::filesystem::exists(resolve_data_path(game_root/"data"/"SYSTEM.DAT")))data=fallback_data_directory();
        if(data.empty())data=game_root/"data";
        if(assets.empty())assets=game_root/"pc"/"generated"/"assets";
        std::cout << "Turismo native development build: incomplete PC port; see pc/README.md for implemented features and remaining work.\n";
        Image sub, main, reference;
        if (boot_test) {
            sub = decode_tim(unpack_gtzip(read_file(assets / "boot_splash_sub_us.bin")), 0, true);
            main = decode_tim(unpack_gtzip(read_file(assets / "boot_splash_main.bin")), 0, true);
            reference = {640, 480, std::vector<std::uint32_t>(640*480, 0xff000000u)};
        }
        if (!capture.empty()) std::filesystem::create_directories(capture);
        // Smoke routes inject a fixed keyboard timeline. Physical controllers
        // must not change its menu selection while the user is playing.
        if(boot_test || smoke_test || arcade_smoke)
            for(auto hint:{SDL_HINT_JOYSTICK_HIDAPI,SDL_HINT_XINPUT_ENABLED,SDL_HINT_JOYSTICK_RAWINPUT,SDL_HINT_JOYSTICK_DIRECTINPUT,SDL_HINT_JOYSTICK_WGI})SDL_SetHint(hint,"0");
        // --geometry overrides graphics.cfg for this run.
        // All user files live in <game root>/saves (beside data/). Interactive
        // runs first copy anything still in the older places: graphics.cfg and
        // controllers.cfg beside the executable or game root, and the SDL
        // preference folder (us-game.sav, options.dat, replays/).
        const auto config_root=saves_directory(game_root);
        if(interactive_run){
            std::filesystem::path preference_root;
            if(char* preference=SDL_GetPrefPath("Turismo","Turismo")){preference_root=std::filesystem::u8path(preference);SDL_free(preference);}
            if(auto copied=migrate_user_files(config_root,{executable_root,game_root,preference_root}))
                std::cout<<"Copied "<<copied<<" user files into "<<config_root.string()<<'\n';
        }
        const auto graphics_config=config_root/"graphics.cfg";
        if(!std::filesystem::exists(graphics_config) && running_on_steam_deck()){
            // First run on a Steam Deck: fill the 1280x800 (16:10) panel.
            // Fullscreen, Vulkan and vsync are already the defaults.
            set_aspect_mode(AspectMode::Wide);
            set_race_resolution(0); // native: races render at the panel's 800 lines
        }
        load_render_settings(graphics_config);
        if(geometry_override)set_geometry_mode(*geometry_override);
        Platform platform("Gran Turismo");
        if(list_controllers){
            int count=0;auto ids=SDL_GetJoysticks(&count);
            for(int i=0;i<count;++i){auto joystick=SDL_OpenJoystick(ids[i]);if(!joystick)continue;
                SDL_UpdateJoysticks();
                char guid[33];SDL_GUIDToString(SDL_GetJoystickGUID(joystick),guid,sizeof(guid));
                auto name=SDL_GetJoystickName(joystick),serial=SDL_GetJoystickSerial(joystick);
                std::cout<<"Device "<<ids[i]<<": "<<(name?name:"")<<"\nGUID "<<guid<<"\nSerial "<<(serial?serial:"")<<"\nAxes";
                for(int axis=0;axis<SDL_GetNumJoystickAxes(joystick);++axis)std::cout<<" "<<axis<<":"<<SDL_GetJoystickAxis(joystick,axis);
                std::cout<<"\nButtons";for(int button=0;button<SDL_GetNumJoystickButtons(joystick);++button)std::cout<<" "<<button<<":"<<SDL_GetJoystickButton(joystick,button);
                std::cout<<"\nHats";for(int hat=0;hat<SDL_GetNumJoystickHats(joystick);++hat)std::cout<<" "<<hat<<":"<<int(SDL_GetJoystickHat(joystick,hat));
                std::cout<<"\n";SDL_CloseJoystick(joystick);
            }SDL_free(ids);return 0;
        }
        if(!negcon_config.empty())platform.configure_negcon(read_negcon_adapters(negcon_config));
        else {auto config=config_root/"controllers.cfg";if(std::filesystem::exists(config))platform.configure_negcon(read_negcon_adapters(config));}
        if(license_test){SystemData system(data);CarDatabase db(data);unsigned group=*license_test/8,test=*license_test%8;RaceOptions options;options.license=LicenseRace{group,test};
            options.license_completed=[](const LicenseRaceResult& result){std::cout<<"License outcome "<<result.outcome<<", medal "<<result.medal<<", time "<<result.time_ms<<" ms\n";};
            run_race(platform,data,resolve_license_race(system,db,group,test),options);return 0;}
        unsigned verified_images = 0;
        auto result = run_boot(platform, data, boot_test || smoke_test || arcade_smoke, [&](unsigned frame, const Image& image) {
            if (!capture.empty() && (frame == 15 || frame == 60 || frame == 165 || frame == 180))
                platform.save_frame(capture / ("boot-" + std::to_string(frame) + ".bmp"));
            if (boot_test) {
                advance_reference(reference, sub, main, frame);
                const auto& expected = reference;
                check(image.width == expected.width && image.height == expected.height, "BOOT framebuffer dimensions");
                if (image.pixels != expected.pixels) {
                    unsigned differences = 0;
                    for (std::size_t i = 0; i < image.pixels.size(); ++i) if (image.pixels[i] != expected.pixels[i]) {
                        if (differences < 5) std::cerr << "Frame " << frame << " pixel " << i << ": " << std::hex << image.pixels[i] << " != " << expected.pixels[i] << std::dec << '\n';
                        ++differences;
                    }
                    std::cerr << differences << " differing pixels\n";
                    throw std::runtime_error("Original BOOT textured sprite output differs from TIM image");
                }
                ++verified_images;
            }
        });
        if (boot_test) {
            verify_state(result);
            check(verified_images == 183, "BOOT image checkpoints missing");
            check(result.fade_frames == 35, "GTOS fade_to_black frame count differs");
            check(result.handoff_frame.width == 640 && result.handoff_frame.height == 480, "GTOS fade dimensions");
            for (auto pixel : result.handoff_frame.pixels) check((pixel & 0xffffffu) == 0, "GTOS fade_to_black did not reach black");
            if (!capture.empty()) { platform.present(result.handoff_frame); platform.save_frame(capture / "boot-faded.bmp"); }
            std::cout << "PASS: original BOOT C lifecycle, all 183 frames match independent compositing, default records, shuffled playlists, checksum, native GTOS handoff and GTOS fade_to_black.\n";
            return 0;
        }
        std::optional<MemoryCardSlots> memory_cards;
        if(!smoke_test && !arcade_smoke){
            if(save_file.empty())save_file=config_root/"us-game.sav";
            try{load_game_save(save_file,result.state);}
            catch(const std::exception& e){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Load Game",e.what(),nullptr);}
            options_file=save_file.parent_path()/"options.dat";
            // The two virtual memory cards sit beside the save; slot 1 mirrors it.
            memory_cards.emplace(save_file.parent_path(),save_file);
        }
        // Options and controller remaps live in options.dat (PC extension):
        // reapplied over any loaded game save, rewritten on every change.
        auto apply_options_file=[&]{
            if(options_file.empty())return;
            try{load_options_file(options_file,result.state);}
            catch(const std::exception& e){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Options",e.what(),nullptr);}
        };
        auto save_options_file=[&]{
            if(options_file.empty())return;
            try{write_options_file(options_file,result.state);}
            catch(const std::exception& e){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Options",e.what(),nullptr);}
        };
        apply_options_file();
        if(!license_test){
            OpeningMovieOptions movie;movie.fast=smoke_test || arcade_smoke;movie.max_ticks=movie.fast?4:0;
            if(run_opening_movie(platform,data,movie)==MovieAction::Closed)return 0;
        }
        TitleAssets title_assets(data);
        platform.set_effect_volume(GameOptions(result.state).effect_volume());platform.set_music_volume(GameOptions(result.state).music_volume());
        MenuAudio menu_audio(title_assets.sounds,10922);
        TitleOptions title_options;
        title_options.audio=&menu_audio;
        title_options.fast = smoke_test || arcade_smoke;
        title_options.max_frames = (smoke_test || arcade_smoke) ? 12 : 0;
        auto test_key=[](SDL_Scancode code,bool down) {
            SDL_Event event{};event.type=down?SDL_EVENT_KEY_DOWN:SDL_EVENT_KEY_UP;
            event.key.scancode=code;event.key.down=down;
            check(SDL_PushEvent(&event),"Could not inject integration-test key");
        };
        if(arcade_smoke) title_options.before_frame=[&](unsigned frame) {
            if(frame==2) test_key(SDL_SCANCODE_RETURN,true);
        };
        // US startup resolves the initial language marker (6) to English (0).
        // The original memory-card auto-load screen and opening movie still
        // require integration before this transition is feature-complete.
        result.state[0x3d] = 0;
        title_options.language = result.state[0x3d];
        title_options.observe = [&](unsigned frame, int, bool, const Image&) {
            if (!capture.empty() && (frame == 1 || frame == 6))
                platform.save_frame(capture / ("title-"+std::to_string(frame)+".bmp"));
        };
        auto action = run_title(platform,title_assets,title_options);
        if(arcade_smoke) {
            check(action==TitleAction::Arcade,"Startup did not select Arcade");
            test_key(SDL_SCANCODE_RETURN,false);
        }
        if (smoke_test) {
            check(action == TitleAction::FrameLimit, "Startup did not reach running native title menu");
            std::cout << "PASS: original BOOT through native opening playback to interactive title menu, with original TITLE.DAT images.\n";
            return 0;
        }
        unsigned demo_cycle=0;
        while(action==TitleAction::Arcade || action==TitleAction::Replay || action==TitleAction::Options || action==TitleAction::Simulation || action==TitleAction::Demo) {
            if(action==TitleAction::Demo){
                menu_audio.clear();platform.clear_audio();
                TitleDemoOptions demo;demo.music_state=result.state;
                if(run_title_demo(platform,data,demo_cycle,GameOptions(result.state),demo)==RaceAction::Closed)return 0;
                if(run_opening_movie(platform,data)==MovieAction::Closed)return 0;
                action=run_title(platform,title_assets,title_options);continue;
            }
            if(action==TitleAction::Simulation){
                menu_audio.clear();SimulationState simulation(result.state);simulation.enter();
                SimulationScreenOptions screen;
                screen.game=&simulation;
                if(memory_cards){
                    // SAVE/LOAD open the original GTMENU card pages; a checked
                    // record read from a card replaces the game as the SDL path did.
                    screen.memory_cards=&*memory_cards;
                    screen.game_loaded=[&](std::span<const std::uint8_t> save){
                        auto loaded=result.state;unpack_game_save(loaded,save);
                        SimulationState restored(loaded);restored.enter();
                        std::copy(loaded.begin(),loaded.end(),result.state.begin());
                        apply_options_file();
                        platform.set_effect_volume(GameOptions(result.state).effect_volume());platform.set_music_volume(GameOptions(result.state).music_volume());
                    };
                }
                bool championship_ending_finished=false;
                screen.event_returns_to_title=[&]{return championship_ending_finished;};
                screen.license=[&](const SimulationLicenseRequest& exam){
                    GameOptions settings(result.state);LicenseSessionOptions session;session.replay_directory=save_file.parent_path()/"replays";auto& attempt=session.attempt;
                    attempt.race.music_state=result.state;session.playback.music_state=result.state;attempt.race.controllers=settings.controllers;
                    attempt.race.camera_preset=settings.camera_preset();attempt.race.chase_view=settings.chase_view();attempt.race.vibration=settings.vibration_enabled();attempt.race.camera_focal=settings.view_focal();attempt.race.show_map=settings.map_visible();
                    return run_license_session(platform,data,simulation,exam.group,exam.test,session)==RaceAction::Closed;
                };
                screen.event=[&](const SimulationEventRequest& event,CarSettings){
                    if(event.group==SimulationEventGroup::SpecialEvent && event.event<3){
                        GameOptions settings(result.state);SpeedTestSessionOptions session;session.replay_directory=save_file.parent_path()/"replays";
                        session.race.music_state=result.state;session.playback.music_state=result.state;session.race.controllers=settings.controllers;session.race.camera_preset=settings.camera_preset();session.race.chase_view=settings.chase_view();session.race.vibration=settings.vibration_enabled();session.race.camera_focal=settings.view_focal();session.race.show_map=settings.map_visible();
                        return run_speed_test_session(platform,data,simulation,event.event,session)==RaceAction::Closed;
                    }
                    auto series=simulation_championship_series(event);
                    if(!series){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,"Simulation Event","This event is not implemented yet.",nullptr);return false;}
                    GameOptions settings(result.state);ChampionshipSessionOptions session;session.replay_directory=save_file.parent_path()/"replays";
                    session.ending_finished=[&]{championship_ending_finished=true;};
                    session.race.music_state=result.state;session.playback.music_state=result.state;session.race.controllers=settings.controllers;
                    session.race.camera_preset=settings.camera_preset();session.race.chase_view=settings.chase_view();session.race.vibration=settings.vibration_enabled();session.race.camera_focal=settings.view_focal();session.race.show_map=settings.map_visible();
                    return run_championship_session(platform,data,simulation,*series,session)==RaceAction::Closed;
                };
                screen.time_trial=[&](unsigned course,CarSettings car){
                    GameOptions settings(result.state);SimulationTimeTrialOptions trial;
                    trial.state=result.state;trial.race.music_state=result.state;trial.playback.music_state=result.state;
                    trial.replay_directory=save_file.parent_path()/"replays";
                    trial.race.controllers=settings.controllers;
                    trial.race.camera_preset=settings.camera_preset();trial.race.chase_view=settings.chase_view();trial.race.vibration=settings.vibration_enabled();trial.race.camera_focal=settings.view_focal();trial.race.show_map=settings.map_visible();
                    return run_simulation_time_trial(platform,data,course,car,trial)==RaceAction::Closed;
                };
                screen.command=[&](std::string_view command){
                    if(command!="LOAD" && command!="SAVE")return false;
                    platform.clear_audio();bool saving=command=="SAVE";
                    try{
                        if(saving)write_game_save(save_file,result.state);
                        else{
                            auto loaded=result.state;
                            if(!load_game_save(save_file,loaded))throw std::runtime_error("No saved game was found.");
                            SimulationState restored(loaded);restored.enter();
                            std::copy(loaded.begin(),loaded.end(),result.state.begin());
                            apply_options_file();
                        }
                        platform.set_effect_volume(GameOptions(result.state).effect_volume());platform.set_music_volume(GameOptions(result.state).music_volume());
                        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,saving?"Save Game":"Load Game",saving?"Game saved.":"Game loaded.",nullptr);
                    }catch(const std::exception& e){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Game Save",e.what(),nullptr);}
                    return true;
                };
                auto result_action=run_simulation_screen(platform,data,screen);
                if(result_action==SimulationScreenAction::Closed)return 0;
                action=run_title(platform,title_assets,title_options);continue;
            }
            if(action==TitleAction::Options){
                GameOptions settings(result.state);OptionsScreenOptions screen;screen.audio=&menu_audio;
                screen.language=title_options.language;
                screen.changed=[&](const GameOptions& updated){updated.commit(result.state);platform.set_effect_volume(updated.effect_volume());platform.set_music_volume(updated.music_volume());save_options_file();};
                auto result_action=run_options_screen(platform,data,settings,screen);settings.commit(result.state);save_options_file();
                if(result_action==OptionsAction::Closed)return 0;
                action=run_title(platform,title_assets,title_options);continue;
            }
            if(action==TitleAction::Replay){
                ReplayBrowserOptions browser;browser.audio=&menu_audio;
                auto selected=run_replay_browser(platform,data,save_file.parent_path()/"replays",nullptr,browser);
                if(selected.action==ReplayBrowserAction::Closed)return 0;
                if(selected.battle || selected.replay){menu_audio.clear();platform.clear_audio();}
                if(selected.battle){BattleOptions playback;playback.music_state=result.state;playback.chase_view=GameOptions(result.state).chase_view();playback.vibration=GameOptions(result.state).vibration_enabled();playback.replay=&*selected.battle;playback.laps=selected.battle->laps;
                    if(run_battle_race(platform,data,selected.battle->players,playback)==RaceAction::Closed)return 0;
                    continue;
                }
                if(selected.replay){RaceOptions playback;playback.music_state=result.state;playback.chase_view=GameOptions(result.state).chase_view();playback.vibration=GameOptions(result.state).vibration_enabled();playback.replay=&*selected.replay;
                    if(run_race(platform,data,selected.replay->request,playback)==RaceAction::Closed)return 0;
                    continue;
                }
                action=run_title(platform,title_assets,title_options);continue;
            }
            ArcadeOptions arcade_options;
            arcade_options.audio=&menu_audio;
            std::uint64_t transition_audio_energy=0;
            if(arcade_smoke)arcade_options.observe_audio=[&](unsigned frame,std::span<const std::int16_t> pcm){
                if(frame==1)for(auto sample:pcm)transition_audio_energy+=std::abs(int(sample));
            };
            std::optional<ArcadeRaceSelection> race_selection;
            std::optional<std::array<ArcadeRaceSelection,2>> battle_selection;
            arcade_options.battle_selected=[&](const std::array<ArcadeRaceSelection,2>& selected){battle_selection=selected;};
            arcade_options.race_selected=[&](const ArcadeRaceSelection& selected){race_selection=selected;};
            arcade_options.language=title_options.language;
            // Original US shared-state layout: 64-byte header + 25084-byte
            // save-game block precedes the Arcade record and unlock block.
            arcade_options.records=std::span<const std::uint8_t>(result.state).subspan(25148,2332);
            if(memory_cards){arcade_options.memory_cards=&*memory_cards;arcade_options.state=result.state;}
            arcade_options.fast=arcade_smoke;
            arcade_options.max_frames=arcade_smoke?80:0;
            if(arcade_smoke) arcade_options.before_frame=[&](unsigned frame) {
                if(frame==2 || frame==3 || frame==25 || frame==26 || frame==48 || frame==49) test_key(SDL_SCANCODE_X,frame!=3 && frame!=26 && frame!=49);
            };
            arcade_options.observe=[&](unsigned frame,int depth,int cursor,const Image&) {
                if(arcade_smoke && frame==80)check(depth==3 && cursor==0,"Machine Selection not active");
                if(!capture.empty() && (frame==1 || frame==24 || frame==80))
                    platform.save_frame(capture/("arcade-"+std::to_string(frame)+".bmp"));
            };
            auto arcade_action=run_arcade(platform,data,arcade_options);
            if(arcade_smoke) {
                check(arcade_action==ArcadeAction::FrameLimit,"Startup did not reach running Arcade machine selection");
                check(transition_audio_energy>0,"Title confirmation tail lost across Arcade transition");
                std::cout<<"PASS: native BOOT -> title -> Arcade -> normal difficulty -> interactive Machine Selection with original car preview.\n";
                return 0;
            }
            if(arcade_action==ArcadeAction::Closed) return 0;
            if(arcade_action==ArcadeAction::Ending){
                menu_audio.clear();
                if(run_ending_movie(platform,data)==MovieAction::Closed)return 0;
                // shell_main_loop retains title_next_action=1 when GTEND
                // returns, resuming the Arcade front end.
                continue;
            }
            if(arcade_action==ArcadeAction::TwoPlayer){
                menu_audio.clear();platform.clear_audio();check(battle_selection.has_value(),"Missing native battle selections");
                SystemData system(data);auto requests=resolve_battle_race(system,*battle_selection);
                for(;;){
                    std::optional<ResultSummary> result_summary;unsigned winner=0;
                    std::optional<BattleReplay> recording;
                    BattleOptions battle_options;battle_options.music_state=result.state;battle_options.laps=GameOptions(result.state).battle_laps();
                    battle_options.handicap=GameOptions(result.state).battle_handicap();battle_options.tire_damage=GameOptions(result.state).battle_tire_damage();
                    battle_options.controllers=GameOptions(result.state).controllers;
                    battle_options.camera_preset=GameOptions(result.state).camera_preset();battle_options.chase_view=GameOptions(result.state).chase_view();battle_options.vibration=GameOptions(result.state).vibration_enabled();battle_options.camera_focal=GameOptions(result.state).view_focal();
                    battle_options.completed=[&](const std::array<CarSlot,2>& cars){
                        // Original battle_result selects P1 on a tie; unfinished P2 cannot win.
                        winner=cars[1].phys.finished && (!cars[0].phys.finished || cars[1].finish_time<cars[0].finish_time)?1:0;
                        ResultSummary summary;summary.record_mask=winner;summary.total=cars[winner].finish_time;result_summary=summary;
                    };
                    battle_options.recorded=[&](BattleReplay replay){recording=std::move(replay);};
                    if(run_battle_race(platform,data,*battle_selection,battle_options)==RaceAction::Closed)return 0;
                    if(result_summary && run_result_menu(platform,data,requests[winner],*result_summary)==ResultMenuAction::Closed)return 0;
                    QuickMenu quick(2,recording.has_value(),battle_selection->at(0).course);
                    QuickScreenResult command{QuickScreenStatus::Command};
                    for(;;){command=run_quick_screen(platform,data,requests[0],quick);
                        if(command.status==QuickScreenStatus::Closed)return 0;
                        if(command.action==QuickAction::SaveReplay && recording){
                            if(run_battle_replay_browser(platform,data,save_file.parent_path()/"replays",*recording).action==ReplayBrowserAction::Closed)return 0;
                            continue;
                        }
                        if(command.action!=QuickAction::Replay || !recording)break;
                        BattleOptions playback;playback.music_state=result.state;playback.chase_view=GameOptions(result.state).chase_view();playback.vibration=GameOptions(result.state).vibration_enabled();playback.replay=&*recording;playback.laps=recording->laps;
                        if(run_battle_race(platform,data,recording->players,playback)==RaceAction::Closed)return 0;
                    }
                    if(command.action!=QuickAction::Retry)break;
                }
                continue;
            }
            if(arcade_action==ArcadeAction::SaveGame || arcade_action==ArcadeAction::LoadGame){
                if(memory_cards){
                    // The original memory-card screen already saved or loaded;
                    // a load reapplies the PC options over the loaded record.
                    if(arcade_action==ArcadeAction::LoadGame)apply_options_file();
                    platform.set_effect_volume(GameOptions(result.state).effect_volume());platform.set_music_volume(GameOptions(result.state).music_volume());
                    continue;
                }
                platform.clear_audio();
                try{
                    bool saving=arcade_action==ArcadeAction::SaveGame;
                    if(saving)write_game_save(save_file,result.state);
                    else if(!load_game_save(save_file,result.state))throw std::runtime_error("No saved game was found.");
                    if(!saving)apply_options_file();
                    platform.set_effect_volume(GameOptions(result.state).effect_volume());platform.set_music_volume(GameOptions(result.state).music_volume());
                    SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION,saving?"Save Game":"Load Game",
                        saving?"Game saved.":"Game loaded.",nullptr);
                }catch(const std::exception& e){SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR,"Game Save",e.what(),nullptr);}
                continue;
            }
            if(arcade_action==ArcadeAction::Race) {
                menu_audio.clear();platform.clear_audio();
                check(race_selection.has_value(),"Missing native race selection");
                SystemData system(data);auto request=resolve_race(system,*race_selection);
                RaceOptions race_options;race_options.music_state=result.state;
                GameOptions settings(result.state);race_options.camera_preset=settings.camera_preset();race_options.chase_view=settings.chase_view();race_options.vibration=settings.vibration_enabled();race_options.camera_focal=settings.view_focal();race_options.show_map=settings.map_visible();
                race_options.controllers=settings.controllers;
                race_options.opponent_seed=static_cast<std::uint32_t>(SDL_GetTicksNS());
                QuickScreenOptions quick_options;
                quick_options.records=std::span<const std::uint8_t>(result.state).subspan(25148,2332);
                auto load_records=[&]{ // load_arcade_records / load_time_attack_records: best lap row, then best total.
                    auto records=quick_options.records;unsigned course=static_cast<unsigned>(request.selection.course),base=~0u;
                    if(request.selection.mode==0 && course<8)base=course*40;
                    else if(request.selection.mode==1 && course<8)base=320+course*180;
                    else if(request.selection.mode==6 && course<3)base=1760+course*180;
                    auto time=[&](unsigned at){unsigned value=0;for(unsigned i=0;i<4;++i)value|=unsigned(records[at+i])<<(8*i);return value;};
                    if(base!=~0u){race_options.record_lap_ms=time(base+4);race_options.record_total_ms=time(base+24);}
                };
                if(request.selection.mode==0){
                    auto lineup=select_arcade_opponents(system,request.car_id,request.selection.color,request.selection.course,*race_options.opponent_seed);
                    std::array<OpponentEntry,6> grid;grid[0]={request.car_id,static_cast<unsigned>(request.selection.color),5};
                    std::copy(lineup.entries.begin(),lineup.entries.end(),grid.begin()+1);quick_options.grid=grid;
                }
                std::optional<ResultSummary> summary;
                std::optional<RaceReplay> recording;
                std::optional<RaceReplay> ghost;
                unsigned ghost_best_time=0;
                bool ghost_visible=true;
                bool arcade_ending_pending=false;
                race_options.ghost_visibility_changed=[&](bool visible){ghost_visible=visible;};
                auto load_ghost=[&]{ReplayBrowserOptions browser;browser.ghost_course=request.course_id;
                    auto loaded=run_replay_browser(platform,data,save_file.parent_path()/"replays",nullptr,browser);
                    if(loaded.replay){ghost=std::move(loaded.replay);ghost_best_time=ghost->total_ms;}
                    return loaded.action!=ReplayBrowserAction::Closed;
                };
                race_options.recorded=[&](RaceReplay replay){recording=std::move(replay);};
                race_options.arcade_completed=[&](const ArcadeRaceResult& completed){
                    auto mask=store_arcade_result(std::span<std::uint8_t>(result.state).subspan(25148,2332),completed,&arcade_ending_pending);
                    summary=ResultSummary{mask,static_cast<int>(completed.rank),completed.lap_times,completed.total_ms,completed.best_lap_ms};
                };
                race_options.time_attack_completed=[&](const TimeAttackResult& completed){
                    auto change=store_time_attack_result(std::span<std::uint8_t>(result.state).subspan(25148,2332),completed);
                    summary=ResultSummary{change.mask,change.rank,completed.lap_times,completed.total_ms,completed.best_lap_ms};
                };
                if(request.selection.mode==1){
                    QuickMenu start(1,false,request.selection.course,true,true,true);
                    QuickScreenResult command;
                    do{command=run_quick_screen(platform,data,request,start,quick_options);
                        if(command.status==QuickScreenStatus::Closed)return 0;
                        if(command.action==QuickAction::LoadGhost && !load_ghost())return 0;
                    }while(command.action==QuickAction::LoadGhost);
                    if(command.action!=QuickAction::Retry)continue;
                }
                for(;;){
                summary.reset();recording.reset();arcade_ending_pending=false;
                race_options.ghost=ghost?&*ghost:nullptr;race_options.ghost_visible=ghost_visible;load_records();
                auto race_action=run_race(platform,data,request,race_options);
                if(race_action==RaceAction::Closed)return 0;
                if(summary){
                    ResultMenuOptions result_options;
                    result_options.name_entered=[&](std::string_view name){store_record_name(std::span<std::uint8_t>(result.state).subspan(25148,2332),
                        request.selection.mode,request.selection.course,summary->record_mask,summary->rank,name);};
                    if(run_result_menu(platform,data,request,*summary,result_options)==ResultMenuAction::Closed)return 0;
                }
                if(arcade_ending_pending){
                    if(run_ending_movie(platform,data)==MovieAction::Closed)return 0;
                    break;
                }
                if(request.selection.mode==1 && summary && recording && recording->total_ms && (!ghost_best_time || summary->total<ghost_best_time)){
                    ghost=*recording;ghost_best_time=summary->total;
                }
                QuickMenu quick(request.selection.mode,recording.has_value(),request.selection.course,ghost_visible);
                QuickScreenResult quick_result;
                for(;;){
                    quick_result=run_quick_screen(platform,data,request,quick,quick_options);
                    if(quick_result.status==QuickScreenStatus::Closed)return 0;
                    ghost_visible=quick.ghost_visible();
                    if(quick_result.action==QuickAction::LoadGhost){if(!load_ghost())return 0;continue;}
                    if(quick_result.action==QuickAction::SaveReplay){
                        auto saved=run_replay_browser(platform,data,save_file.parent_path()/"replays",&*recording);
                        if(saved.action==ReplayBrowserAction::Closed)return 0;continue;
                    }
                    if(quick_result.action!=QuickAction::Replay)break;
                    RaceOptions playback;playback.music_state=result.state;playback.chase_view=GameOptions(result.state).chase_view();playback.vibration=GameOptions(result.state).vibration_enabled();playback.replay=&*recording;
                    if(run_race(platform,data,request,playback)==RaceAction::Closed)return 0;
                }
                if(quick_result.action!=QuickAction::Retry)break;
                }
                continue;
            }
            if(arcade_action!=ArcadeAction::Back) {
                static const char* destinations[]={"Back","Closed","Frame limit","Car model selection","Course selection","Race","Two-player selection","Bonus items","Load game","Save game","Arcade ending movie"};
                std::cerr<<destinations[static_cast<int>(arcade_action)]<<" reached. This native module is not integrated yet.\n";
                return 2;
            }
            action=run_title(platform,title_assets,title_options);
        }
        if (action == TitleAction::Closed) return 0;
        static const char* names[] = {"Arcade", "Replay", "Simulation", "Options", "Attract/demo", "Closed", "Frame limit"};
        std::cerr << names[static_cast<int>(action)] << " selected. This mode is not ported yet.\n";
        return 2;
    } catch (const std::exception& e) {
        report_fatal(e.what());
        return 1;
    }
}
