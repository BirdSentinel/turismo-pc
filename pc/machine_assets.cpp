#include "machine_assets.hpp"
#include <algorithm>
#include <stdexcept>
extern "C" const unsigned char native_car_specs[400];
namespace turismo {
MachineAssets::MachineAssets(const std::filesystem::path& data,unsigned language):archive_(read_file(data/"ARCADE.DAT")) {
    if(language>=6)throw std::invalid_argument("Machine Selection language");
    std::copy_n(native_car_specs,400,specs_.begin());
    // Explicit aliases from machine_select_enter.c: these modify byte 0 of
    // maker 1's models 0 and 2, not unrelated neighboring host globals.
    if(language==0){specs_[40]=12;specs_[60]=12;}
    for(unsigned slot=0;slot<banners_.size();++slot) {
        unsigned clut=0x7ff8+slot,y=slot*48;
        banners_[slot]={30,0,(clut<<16)|(y<<8),256,48,(48<<16)|256};
    }
}
MachineSpec MachineAssets::spec(unsigned maker,unsigned model) const {
    if(maker>=10 || model>=4)throw std::out_of_range("Machine specification index");
    const auto* p=specs_.data()+maker*40+model*10;
    return {p[0],p[1],{p[2],p[3],p[4]},static_cast<std::uint16_t>(p[6]|(p[7]<<8)),static_cast<std::uint16_t>(p[8]|(p[9]<<8))};
}
const TextureSprite& MachineAssets::load_banner(PrimitiveRenderer& renderer,unsigned maker,unsigned model,unsigned slot) {
    if(slot>=banners_.size())throw std::out_of_range("Machine banner slot");
    auto bytes=archive_.extract(spec(maker,model).banner_entry);
    auto image=decode_tim(bytes);
    if(image.width!=256 || image.height!=48)throw std::runtime_error("Unexpected machine banner dimensions");
    renderer.upload_tim(bytes,(896+slot*16)|(511<<16),896|((256+slot*48)<<16));
    return banners_[slot];
}
std::array<std::uint8_t,16> MachineAssets::initial_stats(unsigned maker) const {
    std::array<std::uint8_t,16> result{};
    for(unsigned model=0;model<4;++model) {
        auto values=spec(maker,model).stats;
        std::copy(values.begin(),values.end(),result.begin()+model*4+1);
    }
    return result;
}
}
