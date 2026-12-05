#pragma once
#include "race_car_setup.hpp"
#include "arcade_progress.hpp"
#include "time_attack_progress.hpp"
#include "controller_profiles.hpp"
#include "championship.hpp"
#include "license_catalog.hpp"
#include "speed_test_types.hpp"
#include <functional>
#include <optional>
namespace turismo {
enum class RaceAction {Closed,Back,FrameLimit,SkipQualifying,Pit,StartStage,ExitEvent};
struct LicenseRace {unsigned group,test;std::optional<LicenseTargets> targets;};
struct LicenseRaceResult {unsigned group,test,time_ms,medal;int outcome;};
RaceRequest resolve_speed_test(const SystemData&,const CarDatabase&,const CarSettings&,unsigned kind);
RaceRequest resolve_license_race(const SystemData&,const CarDatabase&,unsigned group,unsigned test,unsigned transmission=0);
struct ChampionshipRace {
    unsigned series,round;
    ChampionshipPhase phase=ChampionshipPhase::Final;
    unsigned player_grid=5;
    // Current car slot -> seeded entrant. Player remains entrant/slot zero.
    std::array<unsigned,6> entrant_slots{0,1,2,3,4,5};
};
RaceRequest resolve_championship_race(const SystemData&,const CarDatabase&,const CarSettings&,ChampionshipRace);
struct ChampionshipRaceResult {
    unsigned series,round,rank,total_ms,best_lap_ms;
    std::vector<unsigned> lap_times;
    std::array<signed char,6> finish_order;
    std::optional<ChampionshipQualifying> qualifying;
    bool replay=false; // REPLAY chosen on the final standings footer (phase 13).
};
struct RaceReplay {
    RaceRequest request;
    std::uint32_t opponent_seed{};
    Bytes input;
    std::uint32_t total_ms{}; // Nonzero only for a complete, fully recorded run.
    std::optional<CarSettings> garage_settings;
    std::optional<LicenseRace> license;
    std::optional<ChampionshipRace> championship;
    std::optional<unsigned> speed_test;
    unsigned speed_test_best_time=0;
    std::optional<unsigned> practice_countdown;
};
struct PracticeTiming {unsigned countdown_frames=270;}; // Original US 30 Hz start timer.
struct RaceOptions {
    std::span<std::uint8_t> music_state;
    std::optional<CarSettings> garage_settings;
    unsigned chase_view=1; // legacy standalone default; game uses saved option
    bool vibration=true;
    bool fast=false;
    unsigned max_frames=0;
    unsigned camera_preset=0;
    unsigned camera_focal=214;
    bool show_map=true;
    std::optional<ControllerProfiles> controllers;
    std::optional<std::uint32_t> opponent_seed;
    const RaceReplay* replay=nullptr;
    // Original archives store the actual field, not a random-generation seed.
    // Entries are in runtime opponent-slot order and apply only to playback.
    std::optional<std::array<OpponentEntry,5>> replay_opponents;
    const RaceReplay* ghost=nullptr;
    bool ghost_visible=true;
    std::function<void(bool)> ghost_visibility_changed;
    std::function<void(RaceReplay)> recorded;
    std::function<void(unsigned)> garage_dirt_updated;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const CarSlot&,const Image&)> observe;
    std::function<void(unsigned,std::span<const CarSlot>)> observe_cars;
    std::function<void(unsigned,const CarSlot&,bool)> observe_ghost;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_audio;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
    std::function<void(unsigned,const CourseView&,unsigned,bool)> observe_camera;
    std::function<void(unsigned,unsigned)> observe_replay_target;
    std::function<void(const ArcadeRaceResult&)> arcade_completed;
    std::function<void(const TimeAttackResult&)> time_attack_completed;
    std::function<void(const TimeAttackResult&)> simulation_completed;
    std::optional<ChampionshipRace> championship;
    std::function<void(const ChampionshipRaceResult&)> championship_completed;
    // Multi-round final: points before this race. The finish then continues
    // with the original standings pages (phases 11..13) over the live race and
    // reports championship_completed once NEXT or REPLAY is chosen.
    std::optional<std::array<std::uint16_t,6>> championship_points;
    PracticeTiming* practice_timing=nullptr;
    bool practice_before_final=false;
    std::optional<LicenseRace> license;
    bool license_briefing=true;
    std::function<void(const LicenseRaceResult&)> license_completed;
    std::optional<unsigned> speed_test;
    unsigned speed_test_best_time=0;
    std::function<void(const SpeedTestResult&)> speed_test_completed;
    // Original g_gtmain_best_total_record_ms / best_lap_record_ms, loaded by the
    // session owner (load_arcade_records, load_time_attack_records, ...).
    unsigned record_total_ms=0,record_lap_ms=0;
};
RaceAction run_race(Platform&,const std::filesystem::path&,const RaceRequest&,const RaceOptions& = {});
}
