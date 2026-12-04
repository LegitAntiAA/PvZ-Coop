#pragma once
#include "FusionPlantAttack41Timeline.h"
#include "FusionSourcePlantGraph41.h"
namespace LawnFusion {
inline const SourcePlantGraph41Profile& SourceLittleSquash41Profile()
{
 using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
 static const FusionSourceGraph313Condition jump[]={{P::PlantJump41,1,0}},pop[]={{P::Pop,1,0}};
 static const FusionSourceGraph313Edge a[]={{2,.0041666627f,0,.99583334f,false,true,true,jump,1}},b[]={{0,.0496732f,0,.8778151f,true,true,true,nullptr,0}},c[]={{1,.046324223f,0,.625f,false,true,true,pop,1}};
 static const FusionSourceGraph313Marker jumped[]={{.33333334f,E::LittleSquashAnimJump41,0}},crashed[]={{.16666667f,E::LittleSquashAnimCrash41,0}};
 static const FusionSourceGraph313State states[]={
 {"idle","idle",2,1,true,1,false,a,1,nullptr,0,-1},
 {"jumppop","jumppop",.5833333f,1.8f,false,1,false,b,1,crashed,1,-1},
 {"jump","jump",.6666667f,1,false,1,false,c,1,jumped,1,-1}};
 static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};
 static const FusionSourceGraph313 graph={978,states,3,&layer,1};
 static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::GatlingShoot2,SourceAttackPhase41::ShooterShoot};
 static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantJump41;p.secondaryParameter=P::Pop;return p;}();return profile;
}
struct SourceLittleSquashRef41 {uint16_t id=0;uint32_t token=0;};
inline bool SourceLittleSquashRef41Valid(SourceLittleSquashRef41 r){return bool(r.id)==bool(r.token);}
inline bool SourceLittleSquashReport28_41(uint16_t k)
{switch(k){case 13:case 248:case 902:case 965:case 1054:case 1057:case 1059:case 1228:case 1229:case 1250:case 1253:case 1343:case 1344:case 1345:case 1351:case 1354:case 1363:case 1366:case 1378:case 1390:case 1441:case 1463:case 1494:case 1495:case 1501:case 1502:case 1503:case 5008:return true;default:return false;}}
inline uint8_t SourceLittleSquashCallback41(uint16_t report)
{return report==978?1:report==1363?2:report==1343?3:report==902?4:0;}
struct SourceLittleSquash41State {int32_t damage=0;uint8_t status=0,crashes=0;float timer=0;SourceAttackTimeline41 timeline;uint16_t events=0;uint16_t report=0;uint8_t callback=0;SourceLittleSquashRef41 owner,callbackLastChild;};
inline bool SourceLittleSquash41Fresh(const SourceLittleSquash41State&s)
{return !s.report&&!s.callback&&!s.owner.id&&!s.owner.token&&!s.callbackLastChild.id&&!s.callbackLastChild.token&&!s.damage&&!s.status&&!s.crashes&&!s.timer&&!s.events&&!s.timeline.ready&&SourceAttackTimeline41Valid(SourcePlantAttack41Policy::Unbound,s.timeline);}
inline bool SourceLittleSquash41Valid(const SourceLittleSquash41State&s)
{return s.damage>=0&&s.callback==SourceLittleSquashCallback41(s.report)&&
 SourceLittleSquashRef41Valid(s.owner)&&SourceLittleSquashRef41Valid(s.callbackLastChild)&&
 (s.report==978?(!s.owner.id&&!s.callbackLastChild.id):(SourceLittleSquashReport28_41(s.report)&&s.owner.id&&s.callbackLastChild.id))&&s.status<=3&&s.crashes<=6&&std::isfinite(s.timer)&&s.timer>=-.01f&&s.timer<=.3f&&
 SourcePlantGraph41TimelineValid(SourceLittleSquash41Profile(),s.timeline,s.events,true);}
inline bool SourceLittleSquash41TypeValid(uint8_t type,const SourceLittleSquash41State&s)
{if(!SourceLittleSquash41Valid(s))return false;
 if(!type)return s.report==978;
 if(type==2)return s.report==902;if(type==3)return s.report==248;if(type==4)return s.report==1343;if(type==5)return s.report==965;if(type==6)return s.report==1363;
 return type==1&&SourceLittleSquashReport28_41(s.report)&&s.report!=902&&s.report!=248&&s.report!=1343&&s.report!=965&&s.report!=1363;
}
inline bool SourceLittleSquash41Dodge(int s)
{switch(s){case 3:case 7:case 9:case 10:case 12:case 13:case 16:case 20:case 21:case 23:case 24:case 44:return true;default:return false;}}
}
