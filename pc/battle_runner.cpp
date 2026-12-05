#include "race_vibration.hpp"
#include "battle_runner.hpp"
#include "frame_interpolation.hpp"
#include "render_settings.hpp"
#include "player_engine_audio.hpp"
#include "race_music.hpp"
#include "music_shuffle.hpp"
#include "options_screen.hpp"
#include <algorithm>
#include <cstring>
namespace turismo {
RaceAction run_battle_race(Platform& platform,const std::filesystem::path& data,const std::array<ArcadeRaceSelection,2>& selections,const BattleOptions& options){
    BattleInputScope input_scope(platform);
    const auto* replay=options.replay;
    if(replay){for(unsigned i=0;i<2;++i){const auto& a=selections[i];const auto& b=replay->players[i];
        if(a.mode!=b.mode || a.difficulty!=b.difficulty || a.maker!=b.maker || a.model!=b.model || a.color!=b.color || a.handling!=b.handling || a.gear!=b.gear || a.course!=b.course)
            throw std::invalid_argument("Battle replay does not match player selections");}
        if(options.laps!=replay->laps)throw std::invalid_argument("Battle replay does not match lap count");}
    std::array<ReplayInput,2> recording;std::array<std::optional<ReplayInput>,2> playback;
    if(replay){for(unsigned i=0;i<2;++i)playback[i].emplace(replay->inputs[i]);
        if(playback[0]->frames()!=playback[1]->frames())throw std::invalid_argument("Battle replay streams have different durations");}
    std::array<PlayerPad,2> recorded{};bool full=false;
    auto leave=[&](RaceAction action){
        if(!replay && options.recorded){
            if(!full)for(unsigned i=0;i<2;++i)recording[i].record(recorded[i]);
            for(auto& stream:recording)stream.finish();
            if(recording[0].frames()>1 && recording[1].frames()>1)options.recorded({selections,options.laps,{recording[0].bytes(),recording[1].bytes()},options.handicap,options.tire_damage});
        }return action;
    };
    BattleRace race(data,selections,options.laps,replay!=nullptr,options.camera_preset,options.camera_focal,options.chase_view,
        replay?replay->handicap:options.handicap,replay?replay->tire_damage:options.tire_damage,replay && replay->original_course);
    AudioMixer mixer;mixer.configure_reverb(4,0x1999,0x1999);
    Archive sound_bank(read_file(data/"SOUND.DAT"));
    std::array<PlayerEngineAudio,2> engines{{{mixer,sound_bank,race.specification(0)},{mixer,sound_bank,race.specification(1)}}};
    RacePause pause;pause.set_options_menu(!replay);pause.update_two({platform.pad(0),platform.pad(1)},false);
    platform.clear_audio();struct Cleanup{Platform& platform;~Cleanup(){platform.clear_audio();platform.stop_rumble();}} cleanup{platform};
    RaceMusic music(data);unsigned music_revision=0;
    const int race_song=options.music_state.empty()?-1:static_cast<int>(next_race_song(options.music_state,replay!=nullptr,static_cast<std::uint32_t>(SDL_GetTicksNS())));
    music.request(10,false);
    std::array<LongVector,2> previous_camera{};
    auto deadline=SDL_GetTicksNS();
    std::array<std::uint16_t,2> previous{platform.pad(0).buttons,platform.pad(1).buttons};
    std::array<SDL_JoystickID,2> controller_ids{platform.gamepad_id(0),platform.gamepad_id(1)};
    // Unlocked frame rate: the race keeps its 30 Hz tick (logic, audio and
    // input), frames in between are drawn interpolated (see race.cpp).
    // PS1 path: the 320x240 VRAM frame; otherwise the split-screen output
    // target (native resolution, widescreen, vertical split).
    auto present=[&](PrimitiveRenderer& shown){
        if(race.layout().target)platform.present_target(shown,race.layout().display_aspect);
        else platform.present_display(shown,0,0,320,240);
    };
    FixedTickClock clock(30);bool was_unlocked=false;unsigned frame=0;
    for(;;){
      const bool unlocked=frame_rate_mode()==FrameRateMode::Unlocked && !options.fast;
      if(unlocked!=was_unlocked){clock.reset();deadline=SDL_GetTicksNS();was_unlocked=unlocked;}
      const unsigned ticks=unlocked?clock.due():1;
      if(!ticks){
          if(!platform.poll())return leave(RaceAction::Closed);
          race.set_output_size(platform.output_size().first,platform.output_size().second);
          present(race.render_frame(&pause,frame,clock.alpha()));
          clock.wait_frame(frame_rate_limit());continue;
      }
      for(unsigned tick=0;tick<ticks;++tick){
        ++frame;race.begin_tick();
        if(options.before_frame)options.before_frame(frame);
        if(!platform.poll())return leave(RaceAction::Closed);
        std::array<PadState,2> pads{platform.pad(0),platform.pad(1)};
        std::uint16_t pressed=0;for(unsigned i=0;i<2;++i){pressed|=pads[i].buttons&~previous[i];previous[i]=pads[i].buttons;}
        if(replay && (pressed&(Start|Select)))return leave(RaceAction::Back);
        bool was_paused=pause.active();auto sounds=pause.update_two(pads,!race.finish().active());
        for(unsigned i=0;i<2;++i){auto current=platform.gamepad_id(i);
            if(!replay && !race.finish().active() && controller_ids[i] && current!=controller_ids[i] && pause.pause_for_disconnect())sounds.push_back(2);
            controller_ids[i]=current;}
        if(was_paused!=pause.active()){platform.clear_effects();platform.clear_music();music.set_paused(pause.active());
            if(pause.active())for(auto& engine:engines)engine.stop_cars();}
        for(auto id:sounds)engines[0].play_menu(id);
        if(pause.opening_options()){
            // Pause > Options (PC extension, as in single-player races): the
            // Configuration 3 graphics page, driven by player 1's controls.
            // Resolution, aspect, split direction and the rest apply to the
            // next frame (render_frame rebuilds the split layout each frame);
            // the race stays paused underneath.
            OptionsScreenOptions graphics;graphics.fast=options.fast;
            if(run_graphics_options_screen(platform,data,graphics)==OptionsAction::Closed)return leave(RaceAction::Closed);
            for(unsigned i=0;i<2;++i)previous[i]=platform.pad(i).buttons;
            deadline=SDL_GetTicksNS();clock.reset();
        }
        if(pause.exiting())return leave(RaceAction::Back);
        if(!was_paused && !pause.active()){
            if(replay){for(unsigned i=0;i<2;++i)if(!playback[i]->play(recorded[i]))return leave(RaceAction::Back);}
            else for(unsigned i=0;i<2;++i)recorded[i]=options.controllers?options.controllers->map(i,pads[i]):replay_pad(pads[i]);
            if(options.controllers)for(unsigned i=0;i<2;++i)pads[i]=ControllerProfiles::camera_pad(pads[i],options.controllers->map(i,pads[i]));
            const int previous_countdown=race.timing().countdown_seconds();
            race.step_recorded(recorded,pads);
            // tick_start_countdown: SFX 8 on 3/2/1 and SFX 10 with the race song.
            if(previous_countdown!=race.timing().countdown_seconds() && race.timing().countdown_seconds()<4)engines[0].play_race_sfx(race.timing().countdown_seconds()?8:10);
            if(previous_countdown!=0 && race.timing().countdown_seconds()==0){platform.clear_music();music.request(race_song,true);}
            if(race.finish().complete()){if(!replay && options.completed)options.completed(race.cars());return leave(RaceAction::Back);}
            if(!replay && options.recorded && !full){for(unsigned i=0;i<2;++i)recording[i].record(recorded[i]);
                full=recording[0].full() || recording[1].full();}
        }
        update_race_vibration(platform,race.cars(),options.vibration,replay!=nullptr,race.finish().active(),pause.active());
        // The original final split viewport uses P1's camera for the shared
        // near-to-far car list. Equal distances retain slot order.
        AudioCamera sorting_camera{race.view(0).position,{},race.view(0).rotation};
        std::array<unsigned,2> order{0,1};
        auto distance=[&](unsigned p){return rival_audio_spatial({race.poses()[p].position,{},0},sorting_camera,30).distance;};
        if(distance(1)<distance(0))std::swap(order[0],order[1]);
        if(!pause.active())for(unsigned rank=0;rank<2;++rank){unsigned player=order[rank];
            const auto& car=race.cars()[player].phys;const auto& pose=race.poses()[player];const auto& view=race.view(player);
            AudioCamera listener{view.position,{},view.rotation};
            if(frame>1)for(unsigned j=0;j<3;++j)listener.delta[j]=listener.position[j]-previous_camera[player][j];
            previous_camera[player]=listener.position;
            std::uint16_t turbo;std::memcpy(&turbo,reinterpret_cast<const unsigned char*>(&car)+0x30,sizeof(turbo));
            CarAudioEffects effects{turbo,pose.skid_level,static_cast<unsigned>(std::max<int>(0,car.impact)),car.timer_22==30};
            engines[player].update_race(std::max<int>(0,car.rpm),30,{},listener,pose.position,std::span(&effects,1),race.in_car(player)?2:1,8+rank*5);
        }
        auto pcm=mixer.render(1470);
        if(platform.queued_audio_frames()>4410)platform.clear_effects();platform.queue_audio(pcm);
        if(race.finish().music_revision()!=music_revision){
            music_revision=race.finish().music_revision();platform.clear_music();music.request(race.finish().requested_music(),race.finish().music_loop());
        }
        if(platform.queued_music_frames()>4410)platform.clear_music();
        auto music_pcm=music.render(1470);platform.queue_music(music_pcm);
        if(options.observe_music)options.observe_music(frame,music_pcm);
        if(options.observe_audio)options.observe_audio(frame,pcm);
      }
      race.set_output_size(platform.output_size().first,platform.output_size().second);
      auto& shown=race.render_frame(&pause,frame,unlocked?clock.alpha():1.0);present(shown);
      if(options.observe)options.observe(frame,race,race.layout().target?shown.read_target():shown.read_display(0,0,320,240),pause.active());
      if(options.max_frames && frame>=options.max_frames)return leave(RaceAction::FrameLimit);
      if(unlocked)clock.wait_frame(frame_rate_limit());
      else if(!options.fast){deadline+=1000000000ull/30;auto now=SDL_GetTicksNS();if(deadline>now)SDL_DelayNS(deadline-now);else deadline=now;}
    }
}
}
