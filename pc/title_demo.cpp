#include "title_demo.hpp"
#include "original_race_replay.hpp"
#include <stdexcept>
namespace turismo {
RaceAction run_title_demo(Platform& platform,const std::filesystem::path& data,unsigned& cycle,
                          const GameOptions& settings,const TitleDemoOptions& options){
    if(cycle>255)throw std::invalid_argument("Invalid original demo cycle");
    OriginalReplayArchive archive(read_file(data/"REPLAY.DAT"));
    auto name="Demo "+std::to_string(++cycle);const auto* recording=archive.find(name);
    if(!recording){cycle=0;return RaceAction::Back;}
    SystemData system(data);CarDatabase database(data);
    if(options.selected)options.selected(name);
    if(recording->second_input){
        auto replay=resolve_original_battle_replay(system,database,*recording,settings.battle_handicap(),settings.battle_tire_damage());
        BattleOptions playback;playback.replay=&replay;playback.laps=replay.laps;
        playback.music_state=options.music_state;playback.observe_music=options.observe_music;
        playback.fast=options.fast;playback.max_frames=options.max_frames;playback.before_frame=options.before_frame;
        playback.camera_preset=settings.camera_preset();playback.camera_focal=settings.view_focal();playback.chase_view=settings.chase_view();
        return run_battle_race(platform,data,replay.players,playback);
    }
    auto setup=resolve_original_race_replay(system,database,*recording);
    RaceOptions playback;playback.replay=&setup.replay;playback.replay_opponents=setup.opponents;
    playback.music_state=options.music_state;playback.observe_music=options.observe_music;
    playback.fast=options.fast;playback.max_frames=options.max_frames;playback.before_frame=options.before_frame;
    playback.camera_preset=settings.camera_preset();playback.camera_focal=settings.view_focal();playback.chase_view=settings.chase_view();playback.show_map=settings.map_visible();
    return run_race(platform,data,setup.replay.request,playback);
}
}
