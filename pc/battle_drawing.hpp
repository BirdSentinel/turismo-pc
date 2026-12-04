#pragma once
#include "battle_selection.hpp"
#include "arcade_assets.hpp"
#include "machine_assets.hpp"
#include <optional>
namespace turismo {
class BattleDrawing {
public:
    BattleDrawing(MenuRenderer&,ArcadeMenuAssets&,const std::filesystem::path&,unsigned language=0);
    void bind(BattleSelection&);
    void apply(BattleSelection&,const BattleSelectionStep&);
    void draw(BattleSelection&,unsigned frame);
    void preview(int ot,int x,int y,unsigned player,unsigned color,int angle,int focal,int flags);
private:
    MenuRenderer& drawing_;
    ArcadeMenuAssets& menu_;
    MachineAssets assets_;
    ArcadeCars cars_;
    unsigned language_;
    std::array<std::optional<CarAsset>,2> previews_;
    std::array<unsigned,2> makers_{~0u,~0u},models_{~0u,~0u};
};
}
