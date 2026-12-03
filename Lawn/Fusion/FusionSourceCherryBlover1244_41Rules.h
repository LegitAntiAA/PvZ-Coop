#pragma once
#include "FusionPlantAttack41Rules.h"
#include "FusionShooterParent41Rules.h"
#include "FusionSourceGraph313.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceCherryBlover1244_41State {
 uint16_t targetId=0;uint32_t targetToken=0;
 float headLocalX=0,headLocalY=0;
};
inline bool SourceCherryBlover1244_41StateValid(uint16_t kind,bool source,const SourceCherryBlover1244_41State&s)
{
 if(!std::isfinite(s.headLocalX)||!std::isfinite(s.headLocalY)||(s.targetId==0)!=(s.targetToken==0))return false;
 return source&&kind==1244||(!s.targetId&&!s.targetToken&&!s.headLocalX&&!s.headLocalY);
}
inline bool SourceCherryBlover1244Attack41Valid(const SourcePlantAttack41State&s)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&s.baseDamage==300&&!s.interval&&!s.countdown&&
 !s.timeline.ready&&SourceShooterParent41Fresh(s.parent)&&!s.shootSpeedWritten&&!s.shootSpeed&&!s.selfSpeedPresent&&!s.selfSpeed;}
inline const FusionSourceGraph313& SourceCherryBlover1244Graph41()
{
 static const FusionSourceGraph313State state={"idle","idle",1,1,true,0,false,nullptr,0,nullptr,0,-1};
 static const uint8_t index[]={0};static const FusionSourceGraph313Layer layer={0,index,1,nullptr,0,false};
 static const FusionSourceGraph313 graph={1244,&state,1,&layer,1};return graph;
}
}
