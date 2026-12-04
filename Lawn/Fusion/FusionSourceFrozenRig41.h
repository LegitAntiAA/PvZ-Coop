#pragma once
#include "FusionSourceRigMesh41.h"
namespace LawnFusion {
struct SourceFrozenRigTrack41 {
 uint8_t animation=255,previous=255;
 float time=0,previousTime=0,mix=1;
};
// Render-only capture: no Plant/Projectile identity, gameplay task, cooldown,
// target, lifetime or mutable animation clock is smuggled into this pose.
struct SourceFrozenRigPose41 {
 uint16_t kind=0;
 std::array<SourceFrozenRigTrack41,3>tracks;
 float brightness=1;
 bool effectsOverride=false;
 SourceRigHistory41 history;
};
inline bool SourceFrozenRigPoseValid41(const SourceFrozenRigPose41&s)
{
 if((s.kind!=993&&s.kind!=994)||!std::isfinite(s.brightness)||!s.history.ready||!SourceHypnoCattailRigHistoryValid41(s.kind,true,s.history))return false;
 if(!s.effectsOverride&&(s.history.effectsLocalX||s.history.effectsLocalY))return false;
 for(const auto&t:s.tracks){if((t.animation!=255&&t.animation>8)||(t.previous!=255&&t.previous>8)||!std::isfinite(t.time)||t.time<0||!std::isfinite(t.previousTime)||t.previousTime<0||!std::isfinite(t.mix)||t.mix<0||t.mix>1||(t.previous==255&&t.mix!=1))return false;}
 return true;
}
}
