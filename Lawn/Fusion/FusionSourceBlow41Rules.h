#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion
{
// Source Blow component: one entry per actual AddComponent, owned by the
// receiving NPC generation. Parent removal does not remove the component.
// This increment implements BlowZombieOnWater(2), reached by the ordinary
// Source19 ground roster. Special Flying/Kirov/IronBalloon types stay refused.
struct SourceBlow41State {float elapsed=0,vision=0,force=1;};
inline bool SourceBlow41GroundKind(uint16_t kind)
{switch(kind){case 0:case 1:case 2:case 4:case 9:case 21:case 22:case 23:case 38:case 39:case 41:case 42:case 48:case 55:case 84:case 85:case 103:case 106:case 107:return true;default:return false;}}
inline bool SourceBlow41StateValid(const SourceBlow41State& s)
{return std::isfinite(s.elapsed)&&s.elapsed>=0&&std::isfinite(s.vision)&&s.force==1;}
inline bool TryStepSourceBlow41Ground(SourceBlow41State& s,float sourceX,float delta,float& moved,bool& remove)
{
    if(!SourceBlow41StateValid(s)||!std::isfinite(sourceX)||!std::isfinite(delta)||delta<0)return false;
    const float elapsed=s.elapsed+delta;const bool done=sourceX>=s.vision;
    const float next=done?sourceX:sourceX+delta*(s.force*.8f);
    if(!std::isfinite(elapsed)||!std::isfinite(next))return false;
    s.elapsed=elapsed;moved=next;remove=done;return true;
}
inline bool SourceBlover41PulseKind(uint16_t k){return k==363||k==1275||k==1276;}
struct SourceBloverPulse41State {float countdown=0;uint8_t pulses=0;bool begun=false;};
inline bool SourceBloverPulse41StateValid(uint16_t k,bool source,const SourceBloverPulse41State&s)
{
    if(!source||!SourceBlover41PulseKind(k))return s.countdown==0&&!s.pulses&&!s.begun;
    return std::isfinite(s.countdown)&&s.countdown>=0&&s.countdown<=1&&s.pulses<=10&&(s.begun||(s.countdown==1&&!s.pulses));
}
inline bool SourceBlover41Kind(uint16_t kind){return kind==22||kind==1080||kind==1086||SourceBlover41PulseKind(kind);}
}
