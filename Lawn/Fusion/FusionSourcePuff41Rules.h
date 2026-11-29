#pragma once
#include "FusionGeneratedKernel41Rules.h"
#include "FusionSourceProjectileCore41Rules.h"
namespace LawnFusion {
inline bool SourcePuff41PhaseValid(unsigned way,bool straight,bool puff,bool phaseClear)
{return phaseClear&&((way==0&&straight)||(way==1&&puff));}
inline bool TrySourcePuff41Rect(double x,double y,double px,double py,GeneratedKernel41Rect& out)
{
    if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(px)||!std::isfinite(py)||px<=0||py<=0)return false;
    const GeneratedKernel41Rect next{x-.16*px,y+(.08048099-.43096197*.5)*py,x+.16*px,y+(.08048099+.43096197*.5)*py};
    if(!std::isfinite(next.left)||!std::isfinite(next.top)||!std::isfinite(next.right)||!std::isfinite(next.bottom))return false;
    out=next;return true;
}
}
