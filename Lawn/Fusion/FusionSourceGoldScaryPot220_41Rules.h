#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourcePresentGift41Rules.h"
#include "FusionCatalog.h"
#include <vector>
namespace LawnFusion {
struct SourceGoldScaryPot220_41State {bool ulti=false;std::vector<uint16_t> storedPlants;};
inline bool SourceGoldScaryPot220Fields41(uint16_t kind,bool source,const SourceGoldScaryPot220_41State&s)
{if(!source||kind!=220)return !s.ulti&&s.storedPlants.empty();for(auto k:s.storedPlants)if(!FusionFindPlant(k))return false;return true;}
namespace SourceGoldScaryPotGraph220_41 {
using P=FusionSourceGraph313Param;
inline constexpr FusionSourceGraph313Condition get[]={{P::PlantGet22041,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,0,0,.75f,false,true,true,get,1}},exit[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",1,1,false,1,false,enter,1,nullptr,0,-1},
 {"get","get",.8333333f,1,false,1,false,exit,1,nullptr,0,-1}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={220,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantGet22041;return p;}();
}
inline bool SourceGoldScaryPot220Attack41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceGoldScaryPotGraph220_41::profile,s.timeline,events,false):!events);}
// Genuine GridItemType.ScaryPot_gold11, independent of the dead source Plant.
struct SourceScaryPotGoldGrid220_41State {bool ready=false;int32_t plantKind=-1;float remaining=0;bool hit=false,invokePending=false;};
inline bool SourceScaryPotGoldGrid220_41Valid(const SourceScaryPotGoldGrid220_41State&s)
{return std::isfinite(s.remaining)&&s.remaining>=0&&s.remaining<=.25f&&(!s.hit||!s.remaining&&!s.invokePending)&&(s.invokePending||!s.remaining)&&(s.ready?(s.plantKind==-1||(s.plantKind>=0&&s.plantKind<65535&&FusionFindPlant(s.plantKind))):s.plantKind==-1&&!s.remaining&&!s.hit&&!s.invokePending);}
template<class B>void WriteSourceScaryPotGoldGrid220_41(B&b,const SourceScaryPotGoldGrid220_41State&s)
{b.WriteU8(s.ready);if(s.ready){b.WriteI32(s.plantKind);b.WriteF32(s.remaining);b.WriteU8(s.hit);b.WriteU8(s.invokePending);}}
template<class B>bool ReadSourceScaryPotGoldGrid220_41(B&b,SourceScaryPotGoldGrid220_41State&s)
{if(b.Remaining()<1)return false;const auto ready=b.ReadU8Or();if(ready>1)return false;s={};s.ready=ready!=0;if(!s.ready)return true;if(b.Remaining()<10)return false;s.plantKind=b.ReadI32Or();s.remaining=b.ReadF32Or();const auto hit=b.ReadU8Or(),pending=b.ReadU8Or();if(hit>1||pending>1)return false;s.hit=hit!=0;s.invokePending=pending!=0;return SourceScaryPotGoldGrid220_41Valid(s);}
}
