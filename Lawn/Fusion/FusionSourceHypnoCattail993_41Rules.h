#pragma once
#include "FusionPlantAttack41Timeline.h"
#include "FusionPlantAttack41Rules.h"
#include "FusionShooterParent41Rules.h"
#include <array>
#include <vector>
#include <cstdint>
#include <cmath>
namespace LawnFusion {
inline bool SourceHypnoCattail993Kind41(uint16_t kind){return kind==993||kind==994;}
// Actual Spine track names and authored JSON durations, not an Animator alias.
enum class SourceHypnoCattailAnimation41:uint8_t {Idle,Henshin,Attack,Garden1,Garden2,Skill,One,Two,Three,None=255};
inline const char* SourceHypnoCattailAnimationName41(SourceHypnoCattailAnimation41 v)
{constexpr const char*names[]={"idle","henshin","attack","garden1","garden2","skillB_all","1","2","3"};return uint8_t(v)<9?names[uint8_t(v)]:nullptr;}
inline float SourceHypnoCattailAnimationLength41(SourceHypnoCattailAnimation41 v)
{constexpr float lengths[]={1.3333f,4.6667f,1.3333f,4.f,7.1f,3.7667f,.1667f,.0667f,1.3333f};return uint8_t(v)<9?lengths[uint8_t(v)]:0;}
struct SourceHypnoCattailTrack41 {
 SourceHypnoCattailAnimation41 animation=SourceHypnoCattailAnimation41::None,previous=SourceHypnoCattailAnimation41::None;
 float time=0,previousTime=0,mixTime=0;
 bool queuedIdle=false;
};
struct SourceHypnoCattailShotTask41 {float remaining=0;uint8_t stage=0;};
struct SourceHypnoCattail993State41 {
 bool ready=false,canExplode=false,skillPending=false,skillBoneOverride=false;
 uint8_t status=0,targetRow=0;
 float idleTimer=0,spineSpeed=1,brightness=1,skillRemaining=0,targetX=0,targetY=0;
 std::array<SourceHypnoCattailTrack41,3>tracks;
 std::vector<SourceHypnoCattailShotTask41>shots;
};
inline bool SourceHypnoCattail993Fresh41(const SourceHypnoCattail993State41&s)
{
 if(s.ready||s.canExplode||s.skillPending||s.skillBoneOverride||s.status||s.targetRow||s.idleTimer||s.spineSpeed!=1||s.brightness!=1||s.skillRemaining||s.targetX||s.targetY||!s.shots.empty())return false;
 for(const auto&t:s.tracks)if(t.animation!=SourceHypnoCattailAnimation41::None||t.previous!=SourceHypnoCattailAnimation41::None||t.time||t.previousTime||t.mixTime||t.queuedIdle)return false;return true;
}
inline bool SourceHypnoCattail993Valid41(uint16_t kind,bool source,const SourceHypnoCattail993State41&s)
{
 if(!source||!SourceHypnoCattail993Kind41(kind))return SourceHypnoCattail993Fresh41(s);
 if(!s.ready)return SourceHypnoCattail993Fresh41(s);
 if(!s.ready||(s.status!=0&&s.status!=43)||s.targetRow>=6||!std::isfinite(s.idleTimer)||s.idleTimer< -7||s.idleTimer>10||!std::isfinite(s.spineSpeed)||s.spineSpeed<0||!std::isfinite(s.brightness)||!std::isfinite(s.skillRemaining)||s.skillRemaining<0||!std::isfinite(s.targetX)||!std::isfinite(s.targetY)||(!s.skillPending&&s.skillRemaining))return false;
 for(const auto&t:s.tracks){if(t.animation!=SourceHypnoCattailAnimation41::None&&uint8_t(t.animation)>8||t.previous!=SourceHypnoCattailAnimation41::None&&uint8_t(t.previous)>8||!std::isfinite(t.time)||t.time<0||!std::isfinite(t.previousTime)||t.previousTime<0||!std::isfinite(t.mixTime)||t.mixTime<0||t.mixTime>.05f)return false;}
 for(const auto&t:s.shots)if(t.stage>1||!std::isfinite(t.remaining)||t.remaining<0)return false;return true;
}
inline bool SourceHypnoCattail993AttackValid41(const SourcePlantAttack41State&s)
{return s.policy==SourcePlantAttack41Policy::Shooter&&s.baseDamage==300&&s.interval==1.5f&&SourceShooterParent41StateValid(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed&&SourceAttackTimeline41Valid(SourcePlantAttack41Policy::Unbound,s.timeline);}
}
