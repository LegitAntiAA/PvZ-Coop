#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceFrozenBulletVisual41.h"
#include "FusionSourceIronStrike41Rules.h"
#include "FusionShooterParent41Rules.h"
namespace LawnFusion {
struct SourceMagnetNutReference5008_41 {uint16_t id=0;uint32_t token=0;};
struct SourceMagnetNutState5008_41 {
 bool ready=false,jumping=false,launched=false,jumpQueued=false,collidersEnabled=true;
 uint32_t flight=0;
 std::vector<SourceMagnetNutReference5008_41> stored;
};
struct SourceMagnetNutVisual5008_41 {
 bool ready=false,launched=false,aimed=false,hit=false;
 uint32_t flight=0,targetToken=0;uint16_t targetId=0;
 int32_t damage=0;
 float angle=0,retargetTime=0,retargetEnd=0,alpha=1;
 SourceIronVector41 start,offset,contact,airOffset,shape{1,1,1};
 SourceFrozenBulletVisual41 frozen;
};
inline bool SourceMagnetNutState5008Fresh41(const SourceMagnetNutState5008_41&s)
{return !s.ready&&!s.jumping&&!s.launched&&!s.jumpQueued&&s.collidersEnabled&&!s.flight&&s.stored.empty();}
inline bool SourceMagnetNutState5008Valid41(const SourceMagnetNutState5008_41&s)
{
 if(!s.ready||s.stored.size()>10||s.launched&&!s.jumping)return false;
 for(size_t i=0;i<s.stored.size();++i){if(!s.stored[i].id||!s.stored[i].token)return false;for(size_t j=0;j<i;++j)if(s.stored[j].id==s.stored[i].id||s.stored[j].token==s.stored[i].token)return false;}
 return true;
}
inline bool SourceMagnetNutVisual5008Fresh41(const SourceMagnetNutVisual5008_41&s)
{return !s.ready&&!s.launched&&!s.aimed&&!s.hit&&!s.flight&&!s.targetToken&&!s.targetId&&!s.damage&&!s.angle&&!s.retargetTime&&!s.retargetEnd&&s.alpha==1&&
 !s.start.x&&!s.start.y&&!s.start.z&&!s.offset.x&&!s.offset.y&&!s.offset.z&&!s.contact.x&&!s.contact.y&&!s.contact.z&&!s.airOffset.x&&!s.airOffset.y&&!s.airOffset.z&&s.shape.x==1&&s.shape.y==1&&s.shape.z==1&&SourceFrozenBulletVisual41Fresh(s.frozen);}
inline bool SourceMagnetNutVisual5008Valid41(const SourceMagnetNutVisual5008_41&s)
{
 if(!s.ready||bool(s.targetId)!=bool(s.targetToken)||s.launched!=bool(s.flight)||!std::isfinite(s.angle)||!std::isfinite(s.retargetTime)||!std::isfinite(s.retargetEnd)||s.retargetTime<0||s.retargetEnd<0||!std::isfinite(s.alpha)||s.alpha<0||s.alpha>1||!SourceFrozenBulletVisual41Valid(s.frozen))return false;
 return SourceIronVector41Finite(s.start)&&SourceIronVector41Finite(s.offset)&&SourceIronVector41Finite(s.contact)&&SourceIronVector41Finite(s.airOffset)&&SourceIronVector41Finite(s.shape);
}
bool ReadNativeSourceMagnetNut5008Input41(const Plant*,FusionSourceGraph313Parameters&);
bool ConsumeNativeSourceMagnetNut5008Input41(Plant*,FusionSourceGraph313TriggerMask);
inline const SourcePlantGraph41Profile& SourceMagnetNut5008Profile41()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static constexpr FusionSourceGraph313Condition condition[]={{P::PlantJump41,1,0}};
 static constexpr FusionSourceGraph313Edge idle[]={{1,.25f,0,.75f,false,true,true,condition,1}},jump[]={{0,0,0,1,true,true,true,nullptr,0}};
 static constexpr FusionSourceGraph313Marker markers[]={{.5f,E::PlantStartJump41,0},{.8333333f,E::MagnetNutJumpPeak5008_41,0},{1.f,E::MagnetNutJumpFall5008_41,0},{1.1666666f,E::PlantAnimCrash41,0}};
 static constexpr FusionSourceGraph313State states[]={
  {"idle","idle",1,1,true,1,false,idle,1,nullptr,0,-1},
  {"jump","jump",1.6666666f,1,false,1,false,jump,1,markers,4,int16_t(E::PlantDefaultStatus41)}};
 static constexpr uint8_t indices[]={0,1};static constexpr FusionSourceGraph313Layer layer={0,indices,2,nullptr,0,false};
 static constexpr FusionSourceGraph313 graph={5008,states,2,&layer,1};static constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41(17),SourceAttackPhase41(18)};
 static const SourcePlantGraph41Profile profile=[] {SourcePlantGraph41Profile p{&graph,phases,false,"idle",1.f,false,P::PlantJump41,ReadNativeSourceMagnetNut5008Input41,ConsumeNativeSourceMagnetNut5008Input41};p.primaryParameter=P::PlantJump41;return p;}();return profile;
}
inline bool SourceMagnetNut5008Attack41Valid(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::DamageOnly&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceMagnetNut5008Profile41(),s.timeline,events,true):events==0);}
}
