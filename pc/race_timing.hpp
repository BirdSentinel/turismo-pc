#pragma once
#include "wheel_contact.hpp"
#include <functional>
namespace turismo {
class DrivingLines;
struct LapResult {unsigned car{},lap{};int race_ms{},lap_ms{};};
struct GapTiming {
    int lap_priority{},count{},read{};
    std::array<int,6> times{},cars{};
};
struct RaceLicenseTiming {
    unsigned mode=0;
    std::function<void(unsigned)> split,lap;
    std::function<void(unsigned,unsigned)> target;
    std::function<int(const CarPhys&)> oval_distance;
};
class RaceTiming {
public:
    RaceTiming(int rate,unsigned lap_limit,bool countdown=true,const DrivingLines* lines=nullptr,RaceLicenseTiming license={},unsigned distance_goal=0);
    // Called before physics, as tick_start_countdown in race_update.
    bool begin_frame();
    void restore_countdown(unsigned frames);
    // Called after body pose and before the race clock increment.
    void update(const RaceCourseAssets&,std::span<CarSlot>);
    // Exposed for deterministic crossing tests and replay distance updates.
    void update_distances(const RaceCourseAssets&,std::span<CarSlot>,std::span<const int> distances);
    int countdown_seconds() const{return seconds_;}
    int countdown_frames() const{return frames_;}
    int elapsed_ms() const{return ticks_/3;}
    unsigned clock_ticks() const{return ticks_;}
    int current_lap_ms(const CarPhys& car) const{return elapsed_ms()-car.lap_start_time;}
    const std::vector<LapResult>& laps() const{return laps_;}
    const std::array<GapTiming,8>& gaps() const{return gaps_;}
    const std::array<unsigned,5>& distance_times()const{return distance_times_;}
private:
    int rate_,ticks_=0,frames_=0,seconds_=0;
    unsigned lap_limit_;
    const DrivingLines* lines_;
    RaceLicenseTiming license_;
    unsigned distance_goal_;
    std::array<unsigned,5> distance_times_{};
    std::vector<LapResult> laps_;
    std::array<GapTiming,8> gaps_{};
};
}
