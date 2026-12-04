#pragma once
#include "license_catalog.hpp"
namespace turismo {
inline constexpr unsigned license_ranks_offset=11156,license_records_offset=11180,license_records_size=24*8*28;
struct LicenseStoredResult {unsigned medal;int slot;bool completed,all_gold;};
class LicenseRecords {
public:
    explicit LicenseRecords(std::span<std::uint8_t>);
    std::span<const std::uint8_t> ranks(unsigned group)const;
    std::span<const std::uint8_t> table(unsigned group,unsigned test)const;
    LicenseTargets targets(const LicenseDefinition&)const;
    LicenseStoredResult store(const LicenseDefinition&,int outcome,unsigned time);
    void name(unsigned group,unsigned test,unsigned slot,std::string_view);
    std::string last_name()const;
private:
    std::span<std::uint8_t> state_;
    static unsigned offset(unsigned group,unsigned test);
};
}
