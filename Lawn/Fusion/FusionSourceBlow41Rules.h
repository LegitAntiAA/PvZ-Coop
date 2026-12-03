#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion
{
// Source Blow component: one entry per actual AddComponent, owned by the
// receiving NPC generation. Parent removal does not remove the component.
// Actual Blow.Start/Update modes; source raw0 campaign keeps force=1.
struct SourceBlow41State {float elapsed=0,vision=0,force=1;uint8_t mode=2;};
inline bool TryGetSourceBlow41Mode(uint16_t kind,int status,bool alreadyBlown,uint8_t& mode)
{
    // Actual250 parent/fake dispatch is owned by the native receiver; the surviving fake uses this real initial mode.
    mode=alreadyBlown||status==10||status==16||status==17?0:2;
    switch(kind){
    case 26:case 205:case 221:case 327:case 328:case 329:if(status==10)mode=1;break;
    case 29:case 119:mode=3;break;
    case 206:mode=4;break;
    case 53:case 236:case 245:if(status==10)mode=5;break;
    }
    return true;
}
inline bool SourceBlow41KindSupportsMode(uint16_t kind,uint8_t mode)
{
    if(kind==250)return mode==0||mode==2;
    if(kind==29||kind==119)return mode==3;
    if(kind==206)return mode==4;
    if(mode==0||mode==2)return true;
    if(mode==1)return kind==26||kind==205||kind==221||kind==327||kind==328||kind==329;
    return mode==5&&(kind==53||kind==236||kind==245);
}
inline bool SourceBlow41GroundKind(uint16_t kind)
{switch(kind){case 0:case 1:case 2:case 4:case 9:case 21:case 22:case 23:case 38:case 39:case 41:case 42:case 48:case 55:case 84:case 85:case 103:case 106:case 107:return true;default:return false;}}
inline bool SourceBlow41StateValid(const SourceBlow41State& s)
{return std::isfinite(s.elapsed)&&s.elapsed>=0&&std::isfinite(s.vision)&&(s.force==1||s.force==1.2f)&&s.mode<=5;}
inline bool TryStepSourceBlow41(SourceBlow41State& s,float sourceX,float delta,float& moved,bool& remove)
{
    if(!SourceBlow41StateValid(s)||!std::isfinite(sourceX)||!std::isfinite(delta)||delta<0)return false;
    const float elapsed=s.elapsed+delta;
    const bool done=s.mode==2?sourceX>=s.vision:s.mode!=0&&elapsed>2.f;
    const float speed=s.mode==0?20.f:s.mode==1?(sourceX<s.vision?.3f:0.f):
        s.mode==2?(sourceX<s.vision?.8f:0.f):s.mode==5?(sourceX<s.vision?.6f:0.f):0.f;
    const float next=sourceX+delta*s.force*speed;
    if(!std::isfinite(elapsed)||!std::isfinite(next))return false;
    s.elapsed=elapsed;moved=next;remove=done;return true;
}
inline bool TryStepSourceBlow41Ground(SourceBlow41State& s,float x,float delta,float& moved,bool& remove)
{return s.mode==2&&TryStepSourceBlow41(s,x,delta,moved,remove);}
inline bool SourceBlover41PulseKind(uint16_t k){return k==363||k==1275||k==1276;}
struct SourceBloverPulse41State {float countdown=0;uint8_t pulses=0;bool begun=false;};
inline bool SourceBloverPulse41StateValid(uint16_t k,bool source,const SourceBloverPulse41State&s)
{
    if(!source||!SourceBlover41PulseKind(k))return s.countdown==0&&!s.pulses&&!s.begun;
    return std::isfinite(s.countdown)&&s.countdown>=0&&s.countdown<=1&&s.pulses<=10&&(s.begun||(s.countdown==1&&!s.pulses));
}
inline bool SourceBlover41Kind(uint16_t kind){return kind==22||kind==1080||kind==1086||kind==1181||kind==1348||kind==1176||SourceBlover41PulseKind(kind);}
}
