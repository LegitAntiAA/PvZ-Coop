#pragma once
#include "FusionAttributeClock41Rules.h"
#include "FusionSourceSquashDoom41Rules.h"
#include "FusionPlantAttack41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceUltimateTorch41Kind(uint16_t kind){return kind==902||kind==948;}
inline bool SourceUltimateTorchStar41(uint16_t kind){return kind==144||kind==147||kind==190||kind==254||kind==255;}
inline bool SourceUltimateTorchFlat41(uint16_t kind){return kind==0||kind==27||kind==87||kind==105||kind==107||kind==108||kind==109||kind==145||kind==154||kind==205||kind==239;}
inline bool SourceUltimateLunarStar41(uint16_t kind){return kind==251||kind==254;}
inline bool SourceUltimateStarClass41(uint16_t kind){return kind==49||kind==147||kind==189||kind==190||kind==250||kind==251||kind==254||kind==255;}
inline float SourceUltimateTorchPrefabScale41(uint16_t kind){return kind==105?.2f:kind==108||kind==205?.4f:kind==109?1.5f:kind==145||kind==87?1.7f:kind==239?.34f:1.f;}
struct SourceUltimateTorchTuple41 {uint16_t input,output;int32_t fixed,multiplier,count;};
// Own948 constructor656770. Each output keeps its genuine MonoBehaviour.
inline constexpr SourceUltimateTorchTuple41 sourceUltimateStarTorch948Tuples41[]={
 {153,154,30,0,1},{175,87,30,0,1},{0,27,30,0,1},{7,27,30,0,1},{25,27,30,0,1},{26,27,40,0,1},{231,27,0,3,1},
 {1,105,0,3,1},{15,0,0,0,1},{87,107,0,1,1},{11,108,0,3,1},{8,109,0,3,1},{204,205,0,3,1},{3,145,0,1,3},{93,239,0,1,1}};
inline const SourceUltimateTorchTuple41*FindSourceUltimateStarTorch948Tuple41(uint16_t kind){for(const auto&t:sourceUltimateStarTorch948Tuples41)if(t.input==kind)return &t;return nullptr;}
inline uint16_t SourceUltimateStarTorch948Star41(uint16_t kind){return kind==49?147:kind==189?190:kind==250?255:kind==251?254:144;}
// Source async locals448970: no duration, radiusSpeed2 and rotateSpeed360.
// phase0=actual CTS null;1=live coroutine;2=CTS retained after termination.
struct SourceLunarStarMotion41 {uint8_t phase=0;float centerX=0,centerY=0,angle=0,radius=0;bool operator==(const SourceLunarStarMotion41&)const=default;};
inline bool SourceLunarStarMotion41Valid(uint16_t kind,bool source,const SourceLunarStarMotion41&s,float damageTimer)
{
 if(!source||!SourceUltimateLunarStar41(kind))return s==SourceLunarStarMotion41{}&&damageTimer==0;
 if(s.phase>2||!std::isfinite(s.centerX)||!std::isfinite(s.centerY)||!std::isfinite(s.angle)||!std::isfinite(s.radius)||s.radius<0||!std::isfinite(damageTimer)||damageTimer<0)return false;
 return s.phase||s==SourceLunarStarMotion41{};
}
inline bool SourceUltimateTorch41AttackValid(const SourcePlantAttack41State&s)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.countdown&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.timeline.ready&&SourcePlantAttack41StateValid(s);}
inline bool SourceUltimateTorch41ClockValid(uint16_t kind,const SourceAttributeClock41&c,int32_t count)
{
 if(!SourceAttributeClock41Valid(c)||c.maximum!=-1||c.completionPending||c.remaining<0||c.remaining>3||c.last<0||c.last>3)return false;
 return c.ready?count==(kind==948?120:60):!count&&!c.remaining&&!c.last&&!c.revision;
}
}
