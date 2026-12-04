#include "race_car_assets.hpp"
#include <stdexcept>
namespace turismo {
RaceCars::RaceCars(const std::filesystem::path& data,const SystemData& system):
    archive_(read_file(data/system.environment.at("car.file"))),
    count_(static_cast<unsigned>(system.car_codes.size())){
    if(!count_ || archive_.entries().size()!=count_*4)
        throw std::runtime_error("Unsupported race car model banks");
}
CarAsset RaceCars::load(unsigned id,unsigned bank) const{
    if(id>=count_ || bank>1)throw std::out_of_range("Race car identifier or bank");
    auto pair=id+bank*count_;
    return {CarTexture::decode(archive_.extract(pair*2)),CarModel::decode(archive_.extract(pair*2+1))};
}
}
