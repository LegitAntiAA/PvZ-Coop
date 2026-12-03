#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionWorldActors269Rules.h"
#include <vector>
#include <unordered_set>
#include "FusionAttributeClock41Rules.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
namespace SourcePinkOnion973Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
inline constexpr FusionSourceGraph313Condition shoot[]={{P::Shoot,1,0}};
inline constexpr FusionSourceGraph313Edge enter[]={{1,.17111373f,0,.9003673f,false,true,true,shoot,1}};
inline constexpr FusionSourceGraph313Edge leave[]={{0,.014887869f,0,.98159295f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker marker[]={{.5f,E::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,enter,1,nullptr,0,-1},
 {"shoot","shoot",1,1,false,0,false,leave,1,marker,1,int16_t(E::PlantDefaultStatus41)}};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={973,states,2,&layer,1};
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases};
}
inline bool SourcePinkOnion973AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{
 return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.interval==1.5f&&SourceShooterParent41Fresh(s.parent)&&
  !s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourcePinkOnion973Graph41::profile,s.timeline,events,false):!events);
}
inline bool SourcePinkOnion973ClockValid41(const SourceAttributeClock41&c,int32_t count)
{
 return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=1.5f&&c.last>=0&&c.last<=1.5f&&
  c.maximum==-1&&!c.completionPending&&!c.revision&&!count;
}
inline bool SourcePink973InLand41(int32_t s){const uint32_t u=uint32_t(s);if(u-3u<11u)return s==4||s==5||s==6||s==8||s==11;if(u-16u<9u)return s==17||s==18||s==19||s==22;return s!=44;}
// Actual overlapping PinkOnion.Attacking IEnumerator instances. No host timer map.
struct SourcePink973HitCount41 {FusionWorld269Reference zombie{};int32_t count=0;};
struct SourcePink973Chain41 {uint8_t phase=1;float remaining=.02f;int32_t left=0,raw=0;float x=0,y=0;FusionWorld269Reference target{};int32_t targetRow=0;std::vector<SourcePink973HitCount41> counts;};
inline bool SourcePink973ChainValid41(const SourcePink973Chain41&s){
 if((s.phase!=1&&s.phase!=2)||!std::isfinite(s.remaining)||s.remaining<0||s.remaining>.020001f||!std::isfinite(s.x)||!std::isfinite(s.y)||std::abs(s.x)>4096||std::abs(s.y)>4096||!s.target.id||!s.target.token||s.targetRow<0||s.targetRow>=6||s.left<0||s.left>3077||s.counts.size()>3078)return false;
 if(s.phase==1)return !s.left&&s.counts.empty();int64_t sum=s.left;std::unordered_set<uint64_t>seen;
 for(const auto&c:s.counts){if(!c.zombie.id||!c.zombie.token||c.count<1||c.count>3078||!seen.insert((uint64_t(c.zombie.id)<<32)|c.zombie.token).second)return false;sum+=c.count;}
 return !s.counts.empty()&&sum>=6&&sum<=3078;
}

}
