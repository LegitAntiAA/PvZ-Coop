#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {namespace SourcePudding218Graph41 {
inline constexpr FusionSourceGraph313Condition rise[]={{FusionSourceGraph313Param::PlantRise41,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.25f,0,.875f,false,true,true,rise,1}},leave[]={{0,0,0,1,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},{"raise","raise",.5f,1,false,0,false,leave,1,nullptr,0,int16_t(FusionSourceGraph313Event::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1};inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={218,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
}
inline bool SourcePudding218AttackValid41(const SourcePlantAttack41State&s,uint32_t events,uint8_t status)
{
 if(s.policy!=SourcePlantAttack41Policy::DamageOnly||s.baseDamage||s.interval||s.countdown||!SourceShooterParent41Fresh(s.parent)||s.shootSpeedWritten||s.shootSpeed||s.selfSpeedPresent||s.selfSpeed||(status!=0&&status!=25))return false;
 if(!s.timeline.ready)return !events&&!status;
 return (status==25)==(s.timeline.phase==SourceAttackPhase41::ShooterShoot||s.timeline.shootQueued)&&SourcePlantGraph41TimelineValid(SourcePudding218Graph41::profile,s.timeline,events,false);
}
inline bool SourcePudding218ClockValid41(const SourceAttributeClock41&c,int32_t count,bool ready)
{
 if(!SourceAttributeClock41Valid(c)||c.maximum!=-1||c.completionPending||c.remaining<0||c.remaining>1.5f||c.last<0||c.last>1.5f||count<0)return false;
 return ready?c.ready:!c.ready&&!c.remaining&&!c.last&&!c.revision&&!count;
}
}
