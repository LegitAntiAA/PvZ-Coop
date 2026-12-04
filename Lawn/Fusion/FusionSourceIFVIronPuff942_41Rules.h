#pragma once
#include "FusionSourcePlantGraph41.h"
#include <array>
namespace LawnFusion {
struct SourceIFVIronPuff942Ref41 {uint16_t id=0;uint32_t token=0;};
struct SourceIFVIronPuff942State41 {
 bool ready=false,heartActive=false;
 float sniperCountdown=0,pultCountdown=0,pultRadians=0,heartX=0,heartY=0; // Actual heart parent-local XY after world-position assignment.
 SourceIFVIronPuff942Ref41 sniper,pult;
 uint8_t heartRow=0;int32_t heartOrder=0;
 std::array<SourceAttackTimeline41,2> side;
 std::array<uint32_t,2> events{};
};
bool ReadNativeSourceIFV942SideInput2_41(const Plant*,FusionSourceGraph313Parameters&);
bool ReadNativeSourceIFV942SideInput3_41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceIFV942Side2_41(Plant*,FusionSourceGraph313TriggerMask);
bool ConsumeNativeSourceIFV942Side3_41(Plant*,FusionSourceGraph313TriggerMask);
bool ReadNativeSourceIFV942Side2_41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceIFV942Side2_41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceIFV942Side3_41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceIFV942Side3_41(Plant*,const SourceAttackTimeline41&,uint32_t);
namespace SourceIFVIronPuff942Graph41 {
inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr uint8_t indices[]={0,1};
inline constexpr FusionSourceGraph313Condition c1[]={{FusionSourceGraph313Param::Shoot,1,0}};
inline constexpr FusionSourceGraph313Condition c2[]={{FusionSourceGraph313Param::Shoot2,1,0}};
inline constexpr FusionSourceGraph313Condition c3[]={{FusionSourceGraph313Param::PlantShoot3_41,1,0}};
inline constexpr FusionSourceGraph313Edge e1[]={{1,.25f,0,.75f,false,true,true,c1,1}};
inline constexpr FusionSourceGraph313Edge e2[]={{1,.25f,0,.75f,false,true,true,c2,1}};
inline constexpr FusionSourceGraph313Edge e3[]={{1,.25f,0,.75f,false,true,true,c3,1}};
inline constexpr FusionSourceGraph313Marker m1[]={{.25f,FusionSourceGraph313Event::PlantAnimShoot41,0},{.41666666f,FusionSourceGraph313Event::PlantAnimShoot41,0},{.5833333f,FusionSourceGraph313Event::PlantAnimShoot41,0},{.75f,FusionSourceGraph313Event::PlantAnimShoot41,0}};
inline constexpr FusionSourceGraph313Marker m2[]={{.33333334f,FusionSourceGraph313Event::PlantAnimShoot2_41,0}};
inline constexpr FusionSourceGraph313Marker m3[]={{.25f,FusionSourceGraph313Event::PlantAnimShoot3_41,0}};
inline constexpr FusionSourceGraph313State states1[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot1","shoot1",1.f,1.2f,false,1,false,nullptr,0,m1,4,-1}};
inline constexpr FusionSourceGraph313State states2[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot2","shoot2",.5f,1.f,false,1,false,nullptr,0,m2,1,-1}};
inline constexpr FusionSourceGraph313State states3[]={
 {"New State",nullptr,0,1,false,0,true,nullptr,0,nullptr,0,-1},
 {"shoot3","shoot3",.5f,1.f,false,1,false,nullptr,0,m3,1,-1}};
inline constexpr FusionSourceGraph313Layer layers1[]={{0,indices,2,e1,1,true}};
inline constexpr FusionSourceGraph313Layer layers2[]={{0,indices,2,e2,1,true}};
inline constexpr FusionSourceGraph313Layer layers3[]={{0,indices,2,e3,1,true}};
inline constexpr FusionSourceGraph313 graphs[]={
 {942,states1,2,layers1,1},{942,states2,2,layers2,1},{942,states3,2,layers3,1}};
inline constexpr SourcePlantGraph41Profile profiles[]={
 {&graphs[0],phases,true,"idle",1,false},
 {&graphs[1],phases,true,"idle",1,false,FusionSourceGraph313Param::Shoot2,ReadNativeSourceIFV942SideInput2_41,ConsumeNativeSourceIFV942Side2_41,ReadNativeSourceIFV942Side2_41,WriteNativeSourceIFV942Side2_41},
 {&graphs[2],phases,true,"idle",1,false,FusionSourceGraph313Param::PlantShoot3_41,ReadNativeSourceIFV942SideInput3_41,ConsumeNativeSourceIFV942Side3_41,ReadNativeSourceIFV942Side3_41,WriteNativeSourceIFV942Side3_41}};
}
inline bool SourceIFV942RefValid41(SourceIFVIronPuff942Ref41 r){return bool(r.id)==bool(r.token);}
inline bool SourceIFVIronPuff942Fresh41(const SourceIFVIronPuff942State41&s)
{
 if(s.ready||s.heartActive||s.sniperCountdown||s.pultCountdown||s.pultRadians||s.heartX||s.heartY||s.sniper.id||s.sniper.token||s.pult.id||s.pult.token||s.heartRow||s.heartOrder)return false;
 for(unsigned i=0;i<2;++i){const auto&t=s.side[i];if(t.ready||uint8_t(t.phase)||t.loops||t.seconds||t.shootQueued||t.shoot2Queued||t.nearZombie||t.shotConsumed||t.blending||uint8_t(t.outgoing)||t.outgoingLoops||t.outgoingSeconds||t.fadeElapsed||t.fadeDuration||s.events[i])return false;}return true;
}
inline bool SourceIFVIronPuff942Valid41(uint16_t kind,bool source,const SourceIFVIronPuff942State41&s)
{
 if(kind!=942||!source||!s.ready)return SourceIFVIronPuff942Fresh41(s);
 if(!std::isfinite(s.sniperCountdown)||!std::isfinite(s.pultCountdown)||!std::isfinite(s.pultRadians)||s.pultRadians<0||s.pultRadians>=6.283186f||!std::isfinite(s.heartX)||!std::isfinite(s.heartY)||s.heartRow>=6||!SourceIFV942RefValid41(s.sniper)||!SourceIFV942RefValid41(s.pult))return false;
 for(unsigned i=0;i<2;++i)if(!SourcePlantGraph41TimelineValid(SourceIFVIronPuff942Graph41::profiles[i+1],s.side[i],s.events[i],false))return false;
 return true;
}
inline bool SourceIFVIronPuff942AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==80&&s.interval==1.f&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&SourcePlantGraph41TimelineValid(SourceIFVIronPuff942Graph41::profiles[0],s.timeline,events,false);}
}
