#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include <cstdint>
#include <vector>
namespace LawnFusion {
// Actual Corner Mono fields. Destroy makes UnityObject-null, retaining plain
// managed fields while BoardGrid/Vector/Zombie/next references remain reachable.
struct SourceCorner219Ref41 {uint16_t id=0;uint32_t token=0;};
inline bool SourceCorner219RefShape41(SourceCorner219Ref41 r){return bool(r.id)==bool(r.token);}
inline bool SourceCorner219Same41(SourceCorner219Ref41 a,SourceCorner219Ref41 b){return a.id==b.id&&a.token==b.token;}
struct SourceCorner219State41 {bool ready=false,disposed=false;int32_t column=0;SourceCorner219Ref41 next;bool jump=false,turn=false;int32_t road=0;};
inline bool SourceCorner219Fresh41(const SourceCorner219State41&s){return !s.ready&&!s.disposed&&!s.column&&!s.next.id&&!s.next.token&&!s.jump&&!s.turn&&!s.road;}
inline bool SourceCorner219Shape41(const SourceCorner219State41&s){return s.ready&&s.column>=0&&s.column<10&&(s.road==5||s.road==6)&&SourceCorner219RefShape41(s.next);}
struct SourceCorner219GridCell41 {uint8_t cell=0;SourceCorner219Ref41 corner;};
inline bool SourceCorner219GridShape41(const std::vector<SourceCorner219GridCell41>&v){if(v.size()>60)return false;int last=-1;for(auto&r:v){if(r.cell>=60||r.cell<=last||!r.corner.id||!SourceCorner219RefShape41(r.corner))return false;last=r.cell;}return true;}
struct SourceVector219State41 {SourceCorner219Ref41 corner;uint8_t facing=0,startPhase=0;bool green=false;};
inline bool SourceVector219Fresh41(const SourceVector219State41&s){return !s.corner.id&&!s.corner.token&&!s.facing&&!s.startPhase&&!s.green;}
inline bool SourceVector219Shape41(const SourceVector219State41&s){return SourceCorner219RefShape41(s.corner)&&s.facing<=3&&s.startPhase<=2&&(s.startPhase?bool(s.corner.id):SourceVector219Fresh41(s));}
inline bool SourceVector219Fields41(uint16_t kind,bool source,const SourceVector219State41&s){return kind==219&&source?SourceVector219Shape41(s):SourceVector219Fresh41(s);}
namespace SourceVector219Graph41 {
// Actual controllerd3466069 / idle6f2befc2: nonloop1s, Speed, no curves/events.
inline constexpr FusionSourceGraph313State state={"idle","idle",1.0f,1,false,1,false,nullptr,0,nullptr,0,-1};
inline constexpr uint8_t indices[]={0};inline constexpr FusionSourceGraph313Layer layer={0,indices,1,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={219,&state,1,&layer,1};inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourceVector219Attack41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.baseDamage&&SourceShooterParent41Fresh(s.parent)&&!s.timeline.shootQueued&&!s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceVector219Graph41::profile,s.timeline,events,false):!events);}
// Host UniTask.Yield continuation. It owns no timer: startingTick identifies
// the existing PlayerLoop boundary. Retired managed owner fields are captured
// at actual Removing, so the one-shot post-Yield field writes still occur.
struct SourceVector219Yield41 {uint32_t fullUid=0,token=0;SourceCorner219Ref41 corner;int32_t target=0;int startingTick=0;bool retired=false;};
inline uint8_t SourceCorner219Direction41(int ac,int ar,int bc,int br){return ac==bc?uint8_t(2+(ar<br)):ar==br?uint8_t(ac<bc):0;}
}
