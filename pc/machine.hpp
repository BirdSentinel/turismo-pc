#pragma once
#include "machine_assets.hpp"
#include "arcade_assets.hpp"
#include <optional>
namespace turismo {
class MachineRuntime {
public:
    MachineRuntime(PrimitiveRenderer&,MenuRenderer&,ArcadeMenuAssets&,const std::filesystem::path&);
    ~MachineRuntime();
    void select(unsigned maker,unsigned model);
    void restore_labels(ArcadeMenuAssets&);
    PrimitiveRenderer& renderer;
    MenuRenderer& drawing;
    MachineAssets assets;
    ArcadeCars cars;
    std::optional<CarAsset> selected;
    unsigned maker=~0u,model=~0u;
};
}
