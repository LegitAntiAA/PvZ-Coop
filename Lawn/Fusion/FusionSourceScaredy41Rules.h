#pragma once
#include "FusionShooterParent41Rules.h"
#include <cmath>
namespace LawnFusion {
inline bool SourceScaredy41MainKind(uint16_t k){return k==1171||k==1201||k==1274||k==1452||k==1294;}
struct SourceScaredy41State {
    bool ready=false,queued=false,shot=false,empowered=false;
    uint8_t phase=0; // idle,shoot,scared,scaredidle,scaredgrow.
    float countdown=0,seconds=0,fade=0,scaredSeconds=-1;
    SourceShooterParent41State parent;
};
inline bool SourceScaredy41StateValid(uint16_t kind,const SourceScaredy41State&s){
    if(!std::isfinite(s.countdown)||!std::isfinite(s.seconds)||!std::isfinite(s.fade)||!std::isfinite(s.scaredSeconds)||!SourceShooterParent41StateValid(s.parent))return false;
    if(!s.ready)return !s.empowered&&!s.queued&&!s.shot&&!s.phase&&s.countdown==0&&s.seconds==0&&s.fade==0&&s.scaredSeconds==-1&&SourceShooterParent41Fresh(s.parent);
    const float marker=kind==1201?.25f:.3f,duration=kind==1201?.41666666f:.5f;
    return (!s.empowered||kind==1452||kind==1294)&&SourceScaredy41MainKind(kind)&&s.phase<=(kind==1294?5:4)&&s.countdown>=0&&s.countdown<=60&&s.seconds>=0&&s.seconds<=2&&s.fade>=0&&s.fade<=.25f&&s.scaredSeconds>=-1&&s.scaredSeconds<=1&&
        (s.phase==1?(s.seconds<=duration+.02f&&s.shot==(s.seconds>=marker)):s.phase==5?s.shot==(s.seconds>=.75f):!s.shot);
}
}
