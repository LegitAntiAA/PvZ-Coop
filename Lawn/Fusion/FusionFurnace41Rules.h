#pragma once
#include <cstdint>
namespace LawnFusion {
struct SourceFurnace41State {
    int32_t consumedIngredient=-1;
    bool awardActive=false;
    float awardElapsed=0;
    uint32_t awardInitialNativeTick=0;
};
struct SourceFurnace41Profile {uint16_t kind;int32_t ingredient;int32_t ingredientSunCost;bool advanced;};
enum class SourceFurnaceFuel41 { Keep, Refill, Revert };
struct SourceFurnaceFuelPlan41 {SourceFurnaceFuel41 action=SourceFurnaceFuel41::Keep;int32_t fuel=0,sunCost=0;};
const SourceFurnace41Profile* FindSourceFurnace41Profile(uint16_t);
bool SourceFurnace41StateValid(uint16_t,const SourceFurnace41State&);
bool TryInitSourceFurnace41(uint16_t,SourceFurnace41State&,int32_t& attributeCount);
// Complete PineFurnace.mixDic566F70; deliberately not an ordinary recipe.
// Raw1227->1234 is returned, but1234 has no supported runtime profile here.
bool TryGetSourceFurnace41Mix(uint16_t ingredient,uint16_t& result);
bool TryGetSourceFurnace41MixedFuel(uint16_t ingredient,int32_t& fuel);
bool TryPlanSourceFurnace41Fuel(uint16_t,const SourceFurnace41State&,int32_t attributeCount,bool superFurnaceNearby,int32_t sharedSun,SourceFurnaceFuelPlan41&);
// Source async MixAward starts with an immediate real Sun13 and sound3/4.
// Call Start only after that allocation succeeds; a raw factory does not start it.
bool TryStartSourceFurnace41Award(uint16_t,const SourceFurnace41State&,uint32_t currentTick,SourceFurnace41State&);
bool TryStepSourceFurnace41Award(uint16_t,const SourceFurnace41State&,uint32_t currentTick,float scaledDelta,SourceFurnace41State&,bool& due);
bool TrySourceFurnace41HeatDamage(float sourceMaximum,int32_t& damage);
bool SourceFurnace41HeatCell(uint16_t kind,int64_t columnDelta,int64_t rowDelta,bool result61Snow1);
}
