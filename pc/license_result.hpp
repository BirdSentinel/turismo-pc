#pragma once
#include "champion_model.hpp"
namespace turismo {
enum class LicenseResultDestination {None,NameEntry,LicenseAward,CarAward,Session};
struct LicenseResultState {
    const char* title=nullptr;
    signed char medal=0,slot=-1;unsigned char group=0,test=0;
    signed char choice=0;unsigned char show_image=0,flags=0,next_test=0;
    char padding[26]{};unsigned short timer=0;
    unsigned short award_timer=0;char padding2[2]{};unsigned char title_parity=0,padding3=0;short title_countdown=0;
    char padding4[12]{};ChampionPose pose{};
};
struct LicenseResultStep {LicenseResultDestination destination=LicenseResultDestination::None;std::vector<unsigned> sounds;};
class LicenseResultMenu {
public:
    LicenseResultMenu(const std::filesystem::path&,int medal,int slot,unsigned group,unsigned test,unsigned flags);
    LicenseResultMenu(const LicenseResultMenu&)=delete;
    LicenseResultMenu& operator=(const LicenseResultMenu&)=delete;
    LicenseResultStep update(unsigned pressed=0,bool active=true);
    const LicenseResultState& state()const{return state_;}
    unsigned music_track()const{return music_;}
    void begin_license_award();
    bool acquired()const{return acquired_;}
private:
    LicenseResultState state_{};Bytes messages_;unsigned music_=0;
    LicenseResultDestination destination_=LicenseResultDestination::None;
    bool acquired_=false;
};
}
