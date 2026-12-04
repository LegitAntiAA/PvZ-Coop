#include "FusionCatalog.h"
#include "FusionWorldActors269Rules.h"
#include "FusionNativeWorldActors269.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace LawnFusion
{
namespace
{
constexpr double prismEvent[]={.5};
constexpr FusionShooterTimingProfile prismTiming={34,1.5f,prismEvent,1,1,false,0xffff,"shoot"};
}
const FusionShooterTimingProfile* FindFusionWorldActors269Timing(uint16_t kind)
{return kind==34?&prismTiming:nullptr;}
bool FusionWorld269ReferenceValid(FusionWorld269Reference r)
{ return (r.id==0)==(r.token==0); }
bool TryGetFusionPrism269Damage(int base,int count,int& damage)
{
    if(base<0||count<0||count>1024)return false;
    const int64_t value=int64_t(base)*(2+int64_t(count)*3)/2;
    if(value>(std::numeric_limits<int>::max)())return false;
    damage=int(value);return true;
}
bool TryGetFusionLaser269Damage(int base,bool connected,bool advanced47,int status,int& damage)
{
    if(base<0)return false;
    const int64_t value=int64_t(base)*(connected?2:1)*(advanced47?3:1)*(status==10?3:1);
    if(value>(std::numeric_limits<int>::max)())return false;
    damage=int(value);return true;
}
bool FusionLaser269CanAcquire(int status,bool mc,bool alive,int rowDelta,int light,bool connected,bool air)
{
    if(mc||!alive||light<0||(!connected&&std::abs(int64_t(rowDelta))>light))return false;
    return air?status==10:status!=21&&status!=12;
}
int FusionLaser269Healing(int maximum)
{ return maximum>0?(std::min)(int(float(maximum)*.2f),2000):0; }
bool TryAdjustFusionLaser269Energy(int before,int maximum,int cost,int& after,bool& depleted)
{
    if(maximum<=0||before<0||before>maximum)return false;
    const int64_t value=int64_t(before)-cost;
    depleted=value<=0;after=int(std::clamp<int64_t>(value,0,maximum));return true;
}
float FusionPrism269Alpha(int age)
{ return age<0?0.f:age<=20?1.f:(std::max)(0.f,1.f-float(age-20)*.05f); }
bool FusionPrism269Expired(int age) { return age>=50; }
bool NativeWorld269PlantStateValid(uint16_t kind,const NativeWorld269PlantState& s)
{
    if(kind!=34&&kind!=937&&kind!=973)return false;
    if(kind!=973&&!s.pinkChains973_41.empty())return false;
    if(s.pinkChains973_41.size()>65535)return false;
    for(const auto&chain:s.pinkChains973_41)if(!SourcePink973ChainValid41(chain))return false;
    if(!FusionWorld269ReferenceValid(s.receiver)||!FusionWorld269ReferenceValid(s.connectedPlant)||s.explosionDeadline<0)return false;
    for(auto r:s.zombies)if(!FusionWorld269ReferenceValid(r))return false;
    for(auto r:s.plants)if(!FusionWorld269ReferenceValid(r))return false;
    for(std::size_t i=0;i<s.zombies.size();++i)for(std::size_t j=0;j<i;++j)if(s.zombies[i].id&&s.zombies[i].id==s.zombies[j].id)return false;
    for(std::size_t i=0;i<s.plants.size();++i)for(std::size_t j=0;j<i;++j)if(s.plants[i].id&&s.plants[i].id==s.plants[j].id)return false;
    if(kind==973)return s.energy==0&&s.maximumEnergy==0&&!s.connected&&!s.connectedPlant.id&&s.contributors>=0&&s.contributors<=1024&&s.explosionDeadline==0&&std::all_of(s.plants.begin(),s.plants.end(),[](auto r){return !r.id;})&&std::all_of(s.zombies.begin()+1,s.zombies.end(),[](auto r){return !r.id;});
    if(kind==34)return s.energy==0&&s.maximumEnergy==0&&!s.connected&&!s.main&&!s.connectedPlant.id&&s.contributors>=0&&s.contributors<=1024&&s.explosionDeadline==0&&std::all_of(s.plants.begin(),s.plants.end(),[](auto r){return !r.id;})&&std::all_of(s.zombies.begin()+1,s.zombies.end(),[](auto r){return !r.id;});
    if(kind==937&&FusionUsesSource41Plant(937))return !s.receiver.id&&s.contributors==0&&s.maximumEnergy==2000&&s.energy==0&&!s.explosionDeadline&&s.connected==bool(s.connectedPlant.id); // Actual main and weak targets survive DisConnected.
    return !s.receiver.id&&s.contributors==0&&(s.maximumEnergy==2000||s.maximumEnergy==20000)&&s.energy>=0&&s.energy<=s.maximumEnergy&&s.connected==bool(s.connectedPlant.id)&&(!s.main||s.connected)&&(s.connected||(!s.zombies[4].id&&!s.zombies[5].id));
}
bool NativeWorld269BeamStateValid(const NativeWorld269BeamState& s)
{
    if(s.sourceLaserStyle41>5||!std::isfinite(s.sourceLaserFraction41)||s.sourceLaserFraction41<0||s.sourceLaserFraction41>1||
       ((s.sourceLaserStyle41<=1||s.sourceLaserStyle41==4||s.sourceLaserStyle41==5)&&s.sourceLaserFraction41!=1)||
       (s.sourceLaserStyle41>=1&&s.sourceLaserStyle41<=3&&(s.width!=.3f||s.ageTicks>30)))return false;
    return s.instanceToken&&s.ownerId&&s.ownerToken&&s.sortingRow>=0&&s.sortingRow<6&&s.ageTicks>=0&&s.ageTicks<=50&&std::isfinite(s.startX)&&std::isfinite(s.startY)&&std::isfinite(s.endX)&&std::isfinite(s.endY)&&std::abs(s.startX)<=4096&&std::abs(s.startY)<=4096&&std::abs(s.endX)<=4096&&std::abs(s.endY)<=4096&&std::isfinite(s.width)&&s.width>=.2f&&s.width<=.450001f;
}


bool NativeWorld269Miasma41StateValid(const NativeWorld269Miasma41State& s)
{
    const float length=s.directionX*s.directionX+s.directionY*s.directionY;
    return s.instanceToken&&s.ageTicks>=0&&s.mode<=2&&std::isfinite(s.pulseRemaining)&&s.pulseRemaining>=0&&s.pulseRemaining<=(s.mode==2?.5f:1.f)&&
        std::isfinite(s.lifeSeconds)&&s.lifeSeconds>=0&&s.lifeSeconds<=(s.mode?15.f:6.f)&&
        std::isfinite(s.range)&&s.range>=(s.mode==2?2.f:1.f)&&std::isfinite(s.damageMultiplier)&&s.damageMultiplier>=1&&
        std::isfinite(s.directionX)&&std::isfinite(s.directionY)&&(s.mode?(length==0||std::abs(length-1.f)<=.00001f):(s.directionX==0&&s.directionY==0));
}
int FusionMiasma41PlantWeight(uint16_t k)
{switch(k){case 1385:return 1;case 1386:return 2;case 1387:case 1328:return 3;case 1388:return 4;default:return 0;}}
bool FusionMiasma41StatusAllowed(int status)
{
    if(uint32_t(status)-3u<11u){switch(status){case 4:case 5:case 6:case 8:case 11:return true;default:return false;}}
    if(uint32_t(status)-16u<9u){switch(status){case 17:case 18:case 19:case 22:return true;default:return false;}}
    return status!=44;
}
bool TryBeginFusionMiasma41Step(const NativeWorld269Miasma41State& before,float delta,bool playing,NativeWorld269Miasma41State& out,bool& pulse)
{
    if(!NativeWorld269Miasma41StateValid(before)||!std::isfinite(delta)||delta<0)return false;
    auto s=before;bool due=false;if(playing){s.pulseRemaining-=delta;if(s.pulseRemaining<=0){s.pulseRemaining=s.mode==2?.5f:1.f;due=true;}}
    out=s;pulse=due;return true;
}
bool TryFinishFusionMiasma41Step(const NativeWorld269Miasma41State& before,float delta,bool playing,bool blocked,NativeWorld269Miasma41State& out,bool& retire)
{
    if(!NativeWorld269Miasma41StateValid(before)||!std::isfinite(delta)||delta<0)return false;
    auto s=before;bool die=false;if(playing&&!blocked){s.lifeSeconds+=delta;if(!std::isfinite(s.lifeSeconds))return false;die=s.lifeSeconds>(s.mode?15.f:6.f);}
    out=s;retire=die;return true;
}

}
