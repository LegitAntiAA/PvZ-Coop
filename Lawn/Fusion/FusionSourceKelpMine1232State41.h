#pragma once
#include "FusionSourcePeaMine1007Graph41.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
bool ConsumeNativeSourceKelpMine1232Inputs41(Plant*,FusionSourceGraph313TriggerMask);
namespace SourceKelpMine1232Graph41 {
// Own authored controller has the exact inherited PotatoMine main state/edge/marker table.
// Only this proved common layer is shared; no PeaMine shoot layer or virtual is reused.
inline constexpr FusionSourceGraph313 graph={1232,SourcePeaMine1007Graph41::mainStates,4,SourcePeaMine1007Graph41::mainLayers,1};
inline constexpr SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,SourcePeaMine1007Graph41::mainPhases,false,"idle",1.f,false,FusionSourceGraph313Param::Shoot2,nullptr,ConsumeNativeSourceKelpMine1232Inputs41};p.primaryParameter=FusionSourceGraph313Param::PlantRise41;return p;}();
}
struct SourceKelpMine1232State41 {
 bool ready=false,isAready=false,invincible=false,flashPlayed=false,grabbing=false;
 float grabSeconds=0,grabX=0,grabY=0;
 uint8_t grabRow=0;
};
inline bool SourceKelpMine1232FieldsValid41(uint16_t kind,bool source,const SourceKelpMine1232State41&s)
{
 if(!source||kind!=1232||!s.ready)return !s.ready&&!s.isAready&&!s.invincible&&!s.flashPlayed&&!s.grabbing&&!s.grabSeconds&&!s.grabX&&!s.grabY&&!s.grabRow;
 return std::isfinite(s.grabSeconds)&&std::isfinite(s.grabX)&&std::isfinite(s.grabY)&&s.grabSeconds>=0&&s.grabRow<6&&
  (s.grabbing?s.grabSeconds<=1.0166667f:!s.grabSeconds&&!s.grabX&&!s.grabY&&!s.grabRow);
}
inline bool SourceKelpMine1232AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&
 !s.timeline.shoot2Queued&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceKelpMine1232Graph41::profile,s.timeline,events,false):events==0);}
}
