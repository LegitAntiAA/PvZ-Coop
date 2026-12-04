#pragma once
#include "FusionShooterParent41Rules.h"
#include "FusionSourcePlantGraph41.h"
#include "FusionSourceSetBulletChild41Rules.h"
namespace LawnFusion {
// Exact root-script inheritance from all72 source projectile prefabs, not a kind-name heuristic.
inline bool SourceCabbageCaltrop1417Class41(int32_t kind)
{switch(kind){case 52:case 54:case 55:case 58:case 59:case 60:case 61:case 62:case 64:case 66:case 67:case 71:case 72:case 74:case 75:case 76:case 77:case 78:case 79:case 81:case 82:case 86:case 101:case 103:case 111:case 112:case 113:case 117:case 118:case 119:case 120:case 121:case 122:case 132:case 133:case 135:case 137:case 140:case 141:case 158:case 159:case 160:case 169:case 170:case 172:case 173:case 174:case 176:case 188:case 201:case 202:case 211:case 215:case 216:case 219:case 220:case 221:case 222:case 223:case 224:case 225:case 226:case 242:case 252:case 258:case 259:case 260:case 264:case 265:case 266:case 267:case 268:return true;default:return false;}}
struct SourceCabbageCaltrop1417Payload41 {int32_t kind=0,damage=0;bool operator==(const SourceCabbageCaltrop1417Payload41&)const=default;};
inline bool SourceCabbageCaltrop1417PayloadValid41(uint16_t kind,bool source,const SourceCabbageCaltrop1417Payload41&s)
{return source&&kind==1417?(!s.kind&&!s.damage)||(SourceCabbageCaltrop1417Class41(s.kind)&&s.damage>=0):s==SourceCabbageCaltrop1417Payload41{};}
namespace CabbageCaltrop1417Graph41 {
using P=FusionSourceGraph313Param;using E=FusionSourceGraph313Event;
static const FusionSourceGraph313Condition attack[]={{P::PlantAttack41,1,0}},supply[]={{P::PlantSupply41,1,0}};
static const FusionSourceGraph313Edge enter[]={{1,.25f,0,.875f,false,true,true,attack,1},{2,.25f,0,.875f,false,true,true,supply,1}},leave[]={{0,.25f,0,.75f,true,true,true,nullptr,0}};
static const FusionSourceGraph313Marker attacks[]={{.33333334f,E::PlantAnimAttack41,0}},supplies[]={{.25f,E::PlantAnimSupply41,0}};
static const FusionSourceGraph313State states[]={{"idle","idle",2,1,true,1,false,enter,2,nullptr,0,-1},{"attack","attack",.6666667f,1,false,1,false,leave,1,attacks,1,-1},{"supply","supply",.5f,1,false,1,false,leave,1,supplies,1,int16_t(E::PlantDefaultStatus41)}};
static const uint8_t indices[]={0,1,2};static const FusionSourceGraph313Layer layer={0,indices,3,nullptr,0,false};static const FusionSourceGraph313 graph={1417,states,3,&layer,1};
static const SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
static const SourcePlantGraph41Profile profile=[](){SourcePlantGraph41Profile p{&graph,phases};p.primaryParameter=P::PlantAttack41;p.secondaryParameter=P::PlantSupply41;return p;}();
}
inline bool SourceCabbageCaltrop1417AttackValid41(const SourcePlantAttack41State&s,uint32_t events,const SourceCabbageCaltrop1417Payload41&payload)
{
 if(s.policy!=SourcePlantAttack41Policy::PlainPlant||s.interval!=1.f||!std::isfinite(s.countdown)||s.countdown>1.1000001f||!SourceShooterParent41Fresh(s.parent)||s.shootSpeedWritten||s.shootSpeed||s.selfSpeedPresent||s.selfSpeed)return false;
 if(!s.timeline.ready)return !events&&!payload.kind&&!payload.damage;
 const auto&t=s.timeline;if((t.shoot2Queued||t.phase==SourceAttackPhase41::GatlingShooting||(t.blending&&t.outgoing==SourceAttackPhase41::GatlingShooting))&&!SourceCabbageCaltrop1417Class41(payload.kind))return false;
 return SourcePlantGraph41TimelineValid(CabbageCaltrop1417Graph41::profile,t,events,true);
}
}
