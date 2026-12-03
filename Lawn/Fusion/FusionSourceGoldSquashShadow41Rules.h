#pragma once
#include "FusionSourceSquashTail4Graph41.h"
namespace LawnFusion {
struct SourceGoldSquashShadow41State {
 int32_t damage=0,orderOffset=0;
 uint16_t targetId=0;uint32_t targetToken=0,targetTick=0;
 bool moving=false,airLayer=false;
 float originalTargetX=0,startX=0,startY=0,endX=0,endY=0,elapsed=0,duration=0;
 SourceAttackTimeline41 timeline;uint16_t events=0;
};
inline bool SourceGoldSquashShadow41Fresh(const SourceGoldSquashShadow41State&s)
{return !s.damage&&!s.orderOffset&&!s.targetId&&!s.targetToken&&!s.targetTick&&!s.moving&&!s.airLayer&&!s.originalTargetX&&!s.startX&&!s.startY&&!s.endX&&!s.endY&&!s.elapsed&&!s.duration&&!s.events&&!s.timeline.ready&&SourceAttackTimeline41Valid(SourcePlantAttack41Policy::Unbound,s.timeline);}
inline bool SourceGoldSquashShadow41Valid(const SourceGoldSquashShadow41State&s)
{
 const float f[]={s.originalTargetX,s.startX,s.startY,s.endX,s.endY,s.elapsed,s.duration};for(float v:f)if(!std::isfinite(v))return false;
 return s.damage>=0&&s.orderOffset>=-3&&s.orderOffset<=-1&&bool(s.targetId)==bool(s.targetToken)&&
  s.elapsed>=0&&s.elapsed<=s.duration+.011f&&s.duration>=0&&s.duration<=.25f&&(!s.moving||s.airLayer&&s.duration>0)&&
  SourcePlantGraph41TimelineValid(SquashTail1503Graph41::profile,s.timeline,s.events,true);
}
}
