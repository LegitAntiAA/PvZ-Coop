#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionPlantTags41.h"
namespace LawnFusion {
inline bool SourceGiftUtility41Kind(uint16_t k){return k==233||k==244||k==245;}
// CoreEnums.InitPlants850250: Enum.GetValues<AdvantureCardLayout>() index%9<7,
// TryConvertTo<PlantType>, HashSet insertion order, then Remove256/250.
inline constexpr uint16_t sourceGiftBasicPlants41[]={0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,35,36,33,37,38,39,40,41,42,43,44,211};
inline bool SourcePresentLim41(uint16_t k){
 if(k>349&&k<500)return true;
 switch(k){case 219:case 227:case 228:case 233:case 244:case 245:case 246:case 247:case 250:case 256:case 912:case 938:case 1082:case 1085:case 1169:case 1308:case 5007:return true;default:return false;}
}
inline bool SourceSnowGiftAllowed41(uint16_t k,bool water){
 using namespace Source41Generated;uint32_t tags=0;if(!TryGetPlantTags41(k,tags)||SourcePresentLim41(k))return false;
 const uint32_t excluded=Tag41_waterPlant|Tag41_flyingPlant|Tag41_pumpkinPlant|Tag41_firePlant|Tag41_icePlant|Tag41_snowPlant|Tag41_doubleBoxPlant|Tag41_potPlant;
 return !(tags&excluded)&&(!water||!(tags&(Tag41_caltropPlant|Tag41_spickRockPlant|Tag41_potatoPlant)));
}
struct SourceTitanGiftRecipe41{uint16_t center,left,right,result;};
inline constexpr SourceTitanGiftRecipe41 sourceTitanGiftRecipes41[]={
 {14,1030,1030,1161},{25,1098,1164,1169},{5,5,5,1174},{19,15,15,1175},{28,32,32,1132},
 {1027,3,3,1266},{1070,6,6,1300},{26,26,26,1342},{990,990,990,977},{17,1060,1060,1487}};
namespace SourceGiftUtilityGraph41 {
using E=FusionSourceGraph313Event;using P=FusionSourceGraph313Param;
inline constexpr FusionSourceGraph313Marker snowMarker[]={{1.25f,E::PlantGiftOpen41,0}},imitaterMarker[]={{1.5f,E::PlantImitaterExplode41,0}};
inline constexpr FusionSourceGraph313Condition explode[]={{P::PlantExplode41,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,0,0,.875f,false,true,true,explode,1}};
inline constexpr FusionSourceGraph313State snowStates[]={
 {"idleAlmanac","idleAlmanac",2,1,true,0,false,nullptr,0,nullptr,0,-1},
 {"idle","idle",1.2666667f,1,true,1,false,nullptr,0,snowMarker,1,-1}};
inline constexpr FusionSourceGraph313State imitaterStates[]={
 {"idle","idle",2,1,true,0,false,enter,1,nullptr,0,-1},
 {"explode","explode",1.5166667f,1,false,0,false,nullptr,0,imitaterMarker,1,-1}};
inline constexpr FusionSourceGraph313State mixStates[]={{"idle","idle",3,1,true,1,false,nullptr,0,nullptr,0,-1}};
inline constexpr uint8_t two[]={0,1},one[]={0};
inline constexpr FusionSourceGraph313Layer twoLayer={0,two,2,nullptr,0,false},oneLayer={0,one,1,nullptr,0,false};
inline constexpr FusionSourceGraph313 snowGraph={233,snowStates,2,&twoLayer,1},imitaterGraph={245,imitaterStates,2,&twoLayer,1},mixGraph={244,mixStates,1,&oneLayer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile snowProfile={&snowGraph,phases},mixProfile={&mixGraph,phases};
inline const SourcePlantGraph41Profile imitaterProfile=[](){SourcePlantGraph41Profile p{&imitaterGraph,phases};p.primaryParameter=P::PlantExplode41;return p;}();
inline const SourcePlantGraph41Profile& Profile(uint16_t k){return k==233?snowProfile:k==245?imitaterProfile:mixProfile;}
}
inline bool SourceGiftUtilityAttackValid41(uint16_t k,const SourcePlantAttack41State&s,uint32_t events){
 return SourceGiftUtility41Kind(k)&&s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shoot2Queued&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceGiftUtilityGraph41::Profile(k),s.timeline,events,false):!events);
}
inline bool SourceGiftUtilityClockValid41(uint16_t k,const SourceAttributeClock41&c){
 if(!SourceAttributeClock41Valid(c)||c.maximum!=-1||c.completionPending||c.revision)return false;
 if(k==233)return !c.ready&&!c.remaining&&!c.last;
 const float limit=k==244?2.f:1.5f;return c.ready&&c.remaining>=0&&c.remaining<=limit&&c.last>=0&&c.last<=limit;
}
}
