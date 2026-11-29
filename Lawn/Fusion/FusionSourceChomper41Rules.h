#pragma once
#include "FusionChomperRules.h"
#include "FusionAttributeClock41Rules.h"
#include <algorithm>
#include <array>
#include <cmath>
namespace LawnFusion {
// Actual4.1 Chomper.CheckZombie524600 / BiteEvent5244D0 / ctor523420.
// Shared by later derived Chomper handlers; membership is capability, not admission.
inline bool SourceChomper41Kind(uint16_t k)
{switch(k){case 5:case 1011:case 1012:case 1014:case 1015:case 1016:case 1174:case 1192:return true;default:return false;}}
inline bool SourceChomper41SimpleKind(uint16_t k){return k==5||k==1011||k==1012||k==1014||k==1016;}
// Source MoveWay_peaNut446C20 filters0(row),3(IceStatus),5(Balloon).
inline bool SourceChomperBlock41Target(int status,bool sameRow,bool controlled,float health)
{
 if(status<0||!sameRow||controlled||!std::isfinite(health)||health<=0)return false;
 switch(status){case 3:case 9:case 10:case 12:case 13:case 16:case 20:case 21:case 23:case 24:case 44:return false;default:return true;}
}
inline bool SourceChomper41CanAcquire(int status,bool controlled,bool beforeDying,bool curse=false)
{
 if(status<0||controlled||beforeDying||curse)return false;
 switch(status){case 1:case 7:case 10:case 12:case 16:case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
inline bool SourceChomper41BiteCanChomp(int status,bool controlled,bool beforeDying)
{return status>=0&&(status<1||status>3)&&!controlled&&!beforeDying;}
inline bool SourceChomper41Gargantuar(uint16_t k)
{
 // Source TypeConfig.GetZombies(BossZombies0) OR GetZombies(IsGargantuar15), all source IDs.
 constexpr uint16_t kinds[]={35,36,38,39,43,44,46,76,88,121,122,123,124,212,218,219,220,221,222,223,224,228,229,230,231,233,234,235,240,241,243,244,249,254,259,260,261,336,337,338,339};return std::find(std::begin(kinds),std::end(kinds),k)!=std::end(kinds);
}
inline const FusionChomperProfile* FindSourceChomper41Profile(uint16_t kind)
{
 // Serialized actual runtime5 overrides ctor40s with30s; derived1012/1014 retain40s.
 static const auto profiles=[] {std::array<FusionChomperProfile,8> a{};constexpr uint16_t ids[]={5,1011,1012,1014,1015,1016,1174,1192};for(size_t i=0;i<a.size();++i){a[i]=*FindFusionChomperProfile(ids[i]);if(ids[i]==1011)a[i].digestTicks=3000;}return a;}();
 for(const auto& p:profiles)if(p.kind==kind)return &p;return nullptr;
}
inline bool TryGetSourceChomper41Timing(uint16_t kind,float speed,FusionChomperTiming& out)
{
 const auto* p=FindSourceChomper41Profile(kind);if(!p||!std::isfinite(speed)||speed<.9f||speed>1.1f)return false;
 const auto ticks=[&](double seconds,double scale=1.){return int(std::ceil(double(float(seconds))/(double(speed)*scale)*100.));};
 out={ticks(p->biteSeconds),ticks(p->chewSeconds),ticks(p->biteDuration),ticks(p->swallowDuration,double(float(p->swallowStateSpeed)))};return true;
}
inline bool TryGetSourceChomper41ChewTicks(uint16_t kind,float speed,int& out)
{const auto* p=FindSourceChomper41Profile(kind);if(!p||!std::isfinite(speed)||speed<.9f||speed>1.1f)return false;out=int(std::ceil(double(float(p->chewDuration))/speed*100.));return true;}
inline bool SourceChomper41ClockValid(const SourceAttributeClock41& c)
{return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=40&&c.last>=0&&c.last<=40&&c.maximum==-1&&!c.revision&&!c.completionPending;}
}
