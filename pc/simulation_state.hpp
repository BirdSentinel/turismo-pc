#pragma once
#include "car_database.hpp"
#include "simulation_entry.hpp"
#include "system_data.hpp"
#include "championship_records.hpp"
#include "license_records.hpp"
#include "speed_test_records.hpp"
namespace turismo {
enum class CarWash {Washed,NoCar,Clean,InsufficientCredits};
enum class CarTrade {Purchased=5,InsufficientCredits=6,GarageFull=7};
enum class CarPurchase {Purchased=0,SelectedFirstCar=1,InsufficientCredits=2,GarageFull=3};
enum class PartPurchase {Stored=0,Installed=1,InsufficientCredits=2,NeedWeightStage1=4,NeedWeightStage2=5,NeedWeightStage3=6,RacingModified=7,Unavailable=8};
struct RaceCreditAward {unsigned amount,credited,total;};
struct LicensePrizeAward {LicenseStoredResult result;std::string car;bool car_added;};
struct ChampionshipAward {unsigned credited,total,best_place;bool winner,ending;};
struct ChampionshipPrizeAward {
    ChampionshipAward result;
    std::string car;
    bool car_added;
    unsigned flags()const{return (result.winner?1u:0u)|(car_added?2u:0u);}
    bool show_menu()const{return result.credited!=0;}
};
// Shared save data stays in its on-card representation, including one-based
// car codes. Entering/exiting the native menu cannot repeatedly shift IDs.
class SimulationState {
public:
    explicit SimulationState(std::span<std::uint8_t>);
    void enter();
    SimulationEntryProgress entry_progress()const;
    std::uint32_t credits()const;
    std::uint32_t day()const;
    unsigned car_count()const;
    int current_car()const;
    CarSettings car(unsigned)const;
    // Commit a session copy only to the unchanged garage record it came from.
    bool commit_car_settings(const CarDatabase&,unsigned index,const CarSettings& expected,const CarSettings& updated);
    std::uint32_t car_price(unsigned)const;
    void select_car(unsigned,const CarDatabase* database=nullptr);
    void advance_day(unsigned days=1);
    ChampionshipRecords championship_records(){return ChampionshipRecords(state_);}
    LicenseRecords license_records(){return LicenseRecords(state_);}
    SpeedTestRecords speed_records(){return SpeedTestRecords(state_);}
    std::span<const std::uint8_t> save_data()const{return state_;}
    LicensePrizeAward award_license_result(const SystemData&,const CarDatabase&,unsigned group,unsigned test,int outcome,unsigned time,std::uint32_t paint_seed);
    RaceCreditAward award_race_credits(const std::array<unsigned,9>& purse,bool is_final,unsigned rank);
    ChampionshipAward award_championship_result(const std::array<unsigned,9>& purse,unsigned series,unsigned rank);
    bool grant_prize_car(const SystemData&,const CarDatabase&,std::string_view code,std::uint32_t seed);
    ChampionshipPrizeAward award_championship(const SystemData&,const CarDatabase&,unsigned series,unsigned rank,std::uint32_t prize_seed,std::uint32_t paint_seed);
    CarPurchase buy_car(const CarDatabase&,unsigned template_id,unsigned color,unsigned offer_price_cents=0);
    std::uint64_t trade_price_cents(const CarDatabase&,const CarSettings&,std::uint32_t original_price)const;
    CarTrade trade_car(const CarDatabase&,const CarSettings&,std::uint32_t original_price);
    CarWash wash_current_car();
    unsigned sale_price_cents(const CarDatabase&,unsigned dealer)const;
    bool sell_current_car(const CarDatabase&,unsigned dealer);
    bool owns_part(const CarDatabase&,unsigned type,unsigned id)const;
    PartPurchase buy_part(const CarDatabase&,unsigned type,unsigned id,unsigned racing_color=0);
    bool fit_part(const CarDatabase&,unsigned type,unsigned id);
private:
    std::span<std::uint8_t> state_;
    unsigned read(unsigned offset,unsigned bytes)const;
    void write(unsigned offset,unsigned value,unsigned bytes);
};
}
