#pragma once
#include "FusionFurnace41Rules.h"
#include "FusionNativeAttributeClock41.h"
class Board;
namespace LawnFusion {
bool IsNativeSourceFurnace41Plant(const Plant*);
// Actual Plant.FindPineFunrce4CCF30: AdvancedFurnuce3x3, or35samecell.
bool NativeSourcePlantFurnaceProtected41(const Plant*);
// Exact NativePlantData member accessors. No pointer survives a callback.
int32_t* EditNativeAttributeCount41(Plant*);
SourceFurnace41State* EditNativeFurnace41State(Plant*);
// Root's source world capability binding: ordinary mode0, authored scenes0..4,
// creator closure plus an actually empty source FrozenPlant set. Never compare
// native GridItemType8 (Squirrel) with source GridItemType8 (IceBlock).
// False consumes/refuses the source actor phase; it is not legacy fallthrough.
bool NativeFurnace41EmptyFrozenSetSupported(const Board*);
struct NativeFurnace41Frame {
    float scaledDelta=0,attributeSpeed=1;
    bool animatorRunning=false;
};
enum class NativeFurnace41Result {NotOwned,PausedOrGhost,Advanced,Replaced,Refused};
// Host source Awake, after base typed initialization, exactly once. Raw advanced
// factory starts attributeCount60 but does not mint a MixAward coroutine.
bool InitializeNativeFurnace41(Plant*);
// Actual first-removal phase, including native Die(255). Clears only this
// captured source Furnace generation's glove references, never another actor.
// No clock/reset/storage is added; actual Destroy stops the live award pass.
void NativeFurnace41Removing(Plant*);
// Existing Board host100Hz phase BEFORE script/Plant updates, exactly once.
// UniTask Update8 runner is injected first (182262110/182262E90).
// Advances real bound actors only; clients/pause have no local award clock.
bool UpdateNativeFurnaceAwards41(Board*,float scaledDelta);
// Existing host100Hz Plant phase, exactly once, AFTER the award pass.
// Only the Attribute countdown uses the source Animator-running gate.
NativeFurnace41Result UpdateNativeFurnace41(Plant*,const NativeFurnace41Frame&);
}
