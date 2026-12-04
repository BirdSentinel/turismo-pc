#pragma once
#include "license_session.hpp"
#include "record_name_screen.hpp"
#include "license_result_screen.hpp"
#include "car_award_screen.hpp"
#include "license_menu_screen.hpp"
#include "replay_browser.hpp"
namespace turismo {
struct LicenseSessionOptions {LicenseAttemptOptions attempt;RecordNameScreenOptions name;LicenseResultScreenOptions result,acquired;CarAwardScreenOptions car_award;LicenseMenuScreenOptions menu;std::filesystem::path replay_directory;ReplayBrowserOptions browser;RaceOptions playback;};
RaceAction finish_license_attempt(Platform&,const std::filesystem::path&,SimulationState&,const LicenseAttemptResult&,const RecordNameScreenOptions& = {},const LicenseResultScreenOptions& = {},const LicenseResultScreenOptions& = {},const CarAwardScreenOptions& = {});
RaceAction run_license_session(Platform&,const std::filesystem::path&,SimulationState&,unsigned group,unsigned test,const LicenseSessionOptions& = {});
}
