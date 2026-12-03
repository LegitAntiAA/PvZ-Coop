#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <vector>
namespace LawnFusion {
struct SourceFurnaceEssenceWait5004_41 {float remaining=15;uint32_t registeredTick=0;};
struct SourceUltimateFurnace5004_41State {int32_t essence=0;std::vector<SourceFurnaceEssenceWait5004_41> waits;};
inline bool SourceUltimateFurnace5004FieldsValid41(uint16_t kind,bool source,const SourceUltimateFurnace5004_41State&s){
 if(!source||kind!=5004)return !s.essence&&s.waits.empty();
 if(s.essence<0||s.essence>3||s.waits.size()>65535)return false;
 for(const auto&w:s.waits)if(!std::isfinite(w.remaining)||w.remaining<=0||w.remaining>15)return false;return true;
}
namespace SourceUltimateFurnace5004Graph41 {
inline constexpr FusionSourceGraph313State state={"idle","idle",2,1,true,1,false,nullptr,0,nullptr,0,-1};
inline constexpr uint8_t index[]={0};inline constexpr FusionSourceGraph313Layer layer={0,index,1,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={5004,&state,1,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourceUltimateFurnace5004AttackValid41(const SourcePlantAttack41State&s,uint32_t events){
 return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.baseDamage&&!s.damage&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shootQueued&&
  (s.timeline.ready?SourcePlantGraph41TimelineValid(SourceUltimateFurnace5004Graph41::profile,s.timeline,events,false):!events);
}
}
