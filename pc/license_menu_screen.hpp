#pragma once
#include "license_menu.hpp"
#include "platform.hpp"
#include "license_records_menu.hpp"
#include <functional>
namespace turismo {
enum class LicenseMenuScreenStatus {Command,Closed,FrameLimit};
struct LicenseMenuScreenResult {LicenseMenuScreenStatus status;LicenseMenuAction action=LicenseMenuAction::None;unsigned test=0;};
struct LicenseMenuScreenOptions {
    bool fast=false;unsigned max_frames=0;
    std::function<void(unsigned)> before_frame;
    std::function<void(unsigned,const LicenseMenu&,const Image&)> observe;
    std::span<const std::uint8_t> records;
    std::function<void(unsigned,const LicenseRecordsMenu&,const Image&)> observe_records;
    std::function<void(unsigned,std::span<const std::int16_t>)> observe_music;
};
LicenseMenuScreenResult run_license_menu_screen(Platform&,const std::filesystem::path&,LicenseMenu&,const LicenseMenuScreenOptions& = {});
}
