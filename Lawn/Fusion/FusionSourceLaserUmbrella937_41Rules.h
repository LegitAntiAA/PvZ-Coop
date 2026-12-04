#pragma once
#include "FusionSourcePlantGraph41.h"
#include <array>
#include <vector>
#include <unordered_set>
namespace LawnFusion {
// Real Board-owned LightBall GameObjects. Slot IDs may be reused only
// after managed GC; the monotonically assigned token is the generation.
struct SourceLaserBall937Key41 {uint32_t id=0,token=0;};
inline bool operator==(SourceLaserBall937Key41 a,SourceLaserBall937Key41 b){return a.id==b.id&&a.token==b.token;}
inline bool SourceLaserBall937KeyValid41(SourceLaserBall937Key41 k){return (k.id==0)==(k.token==0);}
struct SourceLaserBall937GO41 {
 SourceLaserBall937Key41 key;bool alive=false;uint8_t row=0;
 std::array<float,2> position{};
 std::array<std::array<float,2>,2> legEnd{}; // LineRenderer.SetPosition1 captured once on Connected, world space.
};
struct SourceLaserBall937Registry41 {uint32_t nextToken=1;std::vector<SourceLaserBall937GO41> objects;};
inline bool SourceLaserBall937RegistryValid41(const SourceLaserBall937Registry41&s,unsigned rows)
{
 if(!s.nextToken||!rows||rows>6)return false;std::unordered_set<uint32_t>ids,tokens;uint32_t previous=0;
 for(const auto&v:s.objects){if(!v.key.id||!v.key.token||v.key.token>=s.nextToken||v.key.token<=previous||!ids.insert(v.key.id).second||!tokens.insert(v.key.token).second)return false;previous=v.key.token;
  if(!std::isfinite(v.position[0])||!std::isfinite(v.position[1]))return false;for(const auto&e:v.legEnd)if(!std::isfinite(e[0])||!std::isfinite(e[1]))return false;
  if(v.alive){if(v.row>=rows)return false;}else if(v.row||v.position[0]||v.position[1]||v.legEnd[0][0]||v.legEnd[0][1]||v.legEnd[1][0]||v.legEnd[1][1])return false;
 }return true;
}
struct SourceLaserUmbrella937State41 {
 SourceLaserBall937Key41 ball;
 std::array<float,2> channelStart{};std::array<uint8_t,8> channelRows{};
 bool ready=false,started=false,registered=false,shooting=false;
 float recoverRemaining=0,healRemaining=0,explodeRemaining=0;
 SourceAttackTimeline41 secondary;uint32_t secondaryEvents=0;
 uint8_t activeChannels=0;
 std::array<std::array<float,2>,8> end{}; // Actual persistent world-space LineRenderer endpoints, source units.
};
bool ReadNativeSourceLaser937Side41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceLaser937Side41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceLaser937Parameters41(const Plant*,FusionSourceGraph313Parameters&);
namespace SourceLaserUmbrella937Graph41 {
inline constexpr FusionSourceGraph313Condition block[]={{FusionSourceGraph313Param::PlantBlock41,1,0}};
inline constexpr FusionSourceGraph313Edge base0[]={{1,.04249978f,0,.97911483f,false,true,true,block,1}};
inline constexpr FusionSourceGraph313Edge base1[]={{0,.050937593f,0,.9490624f,true,true,true,nullptr,0}};
inline constexpr FusionSourceGraph313Marker markers[]={{0,FusionSourceGraph313Event::PlantBlockStart41,0},{.75f,FusionSourceGraph313Event::PlantBlockOver41,0},{.75f,FusionSourceGraph313Event::PlantAllBlockOver41,0}};
inline constexpr FusionSourceGraph313State baseStates[]={
 {"idle","idle",2,1,true,1,false,base0,1,nullptr,0,-1},
 {"block","block",1,1.2f,false,1,false,base1,1,markers,3,-1}};
inline constexpr uint8_t baseIndices[]={0,1};
inline constexpr FusionSourceGraph313Layer baseLayers[]={{0,baseIndices,2,nullptr,0,false}};
inline constexpr FusionSourceGraph313 baseGraph={937,baseStates,2,baseLayers,1};
inline constexpr SourceAttackPhase41 basePhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot};
inline constexpr SourcePlantGraph41Profile baseProfile={&baseGraph,basePhases,false,"idle",1,false,FusionSourceGraph313Param::Shoot2,nullptr,nullptr,nullptr,nullptr,nullptr,nullptr,FusionSourceGraph313Param::PlantBlock41};
inline constexpr FusionSourceGraph313Condition shooting[]={{FusionSourceGraph313Param::Shooting,1,0}};
inline constexpr FusionSourceGraph313Condition notShooting[]={{FusionSourceGraph313Param::Shooting,2,0}};
inline constexpr FusionSourceGraph313Condition connected[]={{FusionSourceGraph313Param::PlantConnected93741,1,0}};
inline constexpr FusionSourceGraph313Condition notConnected[]={{FusionSourceGraph313Param::PlantConnected93741,2,0}};
inline constexpr FusionSourceGraph313Edge side0[]={{1,0,.055263117f,.8359649f,false,true,true,shooting,1},{2,.05201745f,0,.94798255f,false,true,true,connected,1}};
inline constexpr FusionSourceGraph313Edge side1[]={{0,.015614048f,0,.81592107f,false,true,true,notShooting,1},{2,.04666663f,0,0,false,true,true,connected,1}};
inline constexpr FusionSourceGraph313Edge side2[]={{0,0,0,.9212282f,false,true,true,notConnected,1}};
inline constexpr FusionSourceGraph313State sideStates[]={
 {"New State",nullptr,0,1,false,0,true,side0,2,nullptr,0,-1},
 {"shoot","shoot",.16666667f,1,true,1,false,side1,2,nullptr,0,-1},
 {"connect","connect",.16666667f,1,true,0,false,side2,1,nullptr,0,-1}};
inline constexpr uint8_t sideIndices[]={0,1,2};
inline constexpr FusionSourceGraph313Layer sideLayers[]={{0,sideIndices,3,nullptr,0,true}};
inline constexpr FusionSourceGraph313 sideGraph={937,sideStates,3,sideLayers,1};
inline constexpr SourceAttackPhase41 sidePhases[]={SourceAttackPhase41::ShooterEmpty,SourceAttackPhase41::ShooterShoot,SourceAttackPhase41::GatlingShooting};
inline constexpr SourcePlantGraph41Profile sideProfile={&sideGraph,sidePhases,true,"idle",1,true,FusionSourceGraph313Param::Shoot2,ReadNativeSourceLaser937Parameters41,nullptr,ReadNativeSourceLaser937Side41,WriteNativeSourceLaser937Side41};
}
inline bool SourceLaserUmbrella937Fresh41(const SourceLaserUmbrella937State41&s)
{
 const auto&t=s.secondary;if(s.ball.id||s.ball.token||s.ready||s.started||s.registered||s.shooting||s.recoverRemaining||s.healRemaining||s.explodeRemaining||s.secondaryEvents||s.activeChannels||t.ready||uint8_t(t.phase)||t.loops||t.seconds||t.shootQueued||t.shoot2Queued||t.nearZombie||t.shotConsumed||t.blending||uint8_t(t.outgoing)||t.outgoingLoops||t.outgoingSeconds||t.fadeElapsed||t.fadeDuration)return false;
 if(s.channelStart[0]||s.channelStart[1])return false;for(auto row:s.channelRows)if(row)return false;
 for(const auto&e:s.end)if(e[0]||e[1])return false;return true;
}
inline bool SourceLaserUmbrella937StateValid41(uint16_t kind,bool source,const SourceLaserUmbrella937State41&s)
{
 if(kind!=937||!source||!s.ready)return SourceLaserUmbrella937Fresh41(s);
 if(!SourceLaserBall937KeyValid41(s.ball)||!std::isfinite(s.recoverRemaining)||!std::isfinite(s.healRemaining)||!std::isfinite(s.explodeRemaining)||!SourcePlantGraph41TimelineValid(SourceLaserUmbrella937Graph41::sideProfile,s.secondary,s.secondaryEvents,false)||s.secondary.shootQueued)return false;
 if(!std::isfinite(s.channelStart[0])||!std::isfinite(s.channelStart[1]))return false;for(auto row:s.channelRows)if(row>=6)return false;
 for(const auto&e:s.end)if(!std::isfinite(e[0])||!std::isfinite(e[1]))return false;return true;
}
inline bool SourceLaserUmbrella937AttackValid41(const SourcePlantAttack41State&s,uint32_t events)
{return s.policy==SourcePlantAttack41Policy::PlainPlant&&s.baseDamage==300&&s.interval==1&&!s.selfSpeedPresent&&!s.selfSpeed&&!s.shootSpeedWritten&&!s.shootSpeed&&SourcePlantGraph41TimelineValid(SourceLaserUmbrella937Graph41::baseProfile,s.timeline,events,false);}
}
