#include "FusionFurnace41Rules.h"
#include <cmath>
#include <climits>
namespace LawnFusion {
namespace {
// Source constant costs from exact nine ingredient DataAssets; ordinary
// world profile only. Actual non-default price/stat mutation is not guessed.
constexpr SourceFurnace41Profile profiles[]={
 {35,-1,0,false},{5004,-1,0,true},{1234,1227,125,true},{1223,36,125,true},{1224,33,100,true},
 {1225,37,50,true},{1226,38,75,true},{1265,39,50,true},
 {1480,40,100,true},{1481,41,25,true},{1482,42,150,true},{1483,43,150,true}};
int32_t Fuel(int32_t cost){return static_cast<int32_t>(static_cast<float>(cost)*.34f);}
}
const SourceFurnace41Profile* FindSourceFurnace41Profile(uint16_t kind){for(const auto& p:profiles)if(p.kind==kind)return &p;return nullptr;}
bool SourceFurnace41StateValid(uint16_t kind,const SourceFurnace41State& s) {
 const auto* p=FindSourceFurnace41Profile(kind);if(!p||!std::isfinite(s.awardElapsed)||s.awardElapsed<0.f||s.awardElapsed>=1.f)return false;
 if(kind==5004)return s.consumedIngredient==-1&&!s.awardActive&&!s.awardElapsed&&!s.awardInitialNativeTick;
 if(!p->advanced)return s.consumedIngredient==-1&&!s.awardActive&&s.awardElapsed==0.f&&!s.awardInitialNativeTick;
 if(s.consumedIngredient!=-1&&s.consumedIngredient!=p->ingredient)return false;
 return s.awardActive||(s.awardElapsed==0.f&&!s.awardInitialNativeTick);
}
bool TryInitSourceFurnace41(uint16_t kind,SourceFurnace41State& out,int32_t& attributeCount) {
 const auto* p=FindSourceFurnace41Profile(kind);if(!p)return false;
 SourceFurnace41State s;attributeCount=p->advanced?60:0;out=s;return true;
}
bool TryGetSourceFurnace41Mix(uint16_t ingredient,uint16_t& result) {
 if(ingredient==1227){result=1234;return true;}
 for(const auto& p:profiles)if(p.advanced&&p.ingredient==ingredient){result=p.kind;return true;}return false;
}
bool TryGetSourceFurnace41MixedFuel(uint16_t ingredient,int32_t& fuel) {
 for(const auto& p:profiles)if(p.advanced&&p.ingredient==ingredient){fuel=Fuel(p.ingredientSunCost);return true;}return false;
}
bool TryPlanSourceFurnace41Fuel(uint16_t kind,const SourceFurnace41State& state,int32_t attributeCount,bool nearby,int32_t sun,SourceFurnaceFuelPlan41& out) {
 const auto* p=FindSourceFurnace41Profile(kind);if(!p||!p->advanced||!SourceFurnace41StateValid(kind,state)||sun<0||attributeCount<0)return false;
 SourceFurnaceFuelPlan41 next;next.fuel=attributeCount-1;
 if(next.fuel<=0) {
  if(nearby&&state.consumedIngredient!=-1&&sun>=p->ingredientSunCost){next.action=SourceFurnaceFuel41::Refill;next.sunCost=p->ingredientSunCost;next.fuel=Fuel(next.sunCost);}
  else next.action=SourceFurnaceFuel41::Revert;
 }
 out=next;return true;
}
bool TryStartSourceFurnace41Award(uint16_t kind,const SourceFurnace41State& state,uint32_t tick,SourceFurnace41State& out) {
 const auto* p=FindSourceFurnace41Profile(kind);if(!p||!p->advanced||!SourceFurnace41StateValid(kind,state)||state.awardActive)return false;
 auto next=state;next.awardActive=true;next.awardElapsed=0.f;next.awardInitialNativeTick=tick;out=next;return true;
}
bool TryStepSourceFurnace41Award(uint16_t kind,const SourceFurnace41State& state,uint32_t tick,float delta,SourceFurnace41State& out,bool& due) {
 if(!SourceFurnace41StateValid(kind,state)||!std::isfinite(delta)||delta<0.f)return false;
 auto next=state;bool emit=false;
 if(next.awardActive&&(next.awardElapsed!=0.f||next.awardInitialNativeTick!=tick)) {
  const float elapsed=next.awardElapsed+delta;if(!std::isfinite(elapsed))return false;
  if(elapsed>=1.f){emit=true;next.awardElapsed=0.f;next.awardInitialNativeTick=tick;}
  else next.awardElapsed=elapsed;
 }
 out=next;due=emit;return true;
}
bool TrySourceFurnace41HeatDamage(float maximum,int32_t& out) {
 if(!std::isfinite(maximum)||maximum<0.f)return false;
 const float damage=maximum*.25f+1.f;
 if(!std::isfinite(damage)||damage>=2147483648.f)return false;
 out=static_cast<int32_t>(damage);return true;
}
bool SourceFurnace41HeatCell(uint16_t kind,int64_t dc,int64_t dr,bool result61) {
 const auto* p=FindSourceFurnace41Profile(kind);if(!p)return false;
 const int radius=p->advanced||result61?1:0;
 return dc>=-radius&&dc<=radius&&dr>=-radius&&dr<=radius;
}
}
