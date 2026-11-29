#pragma once
#include "FusionZombieRules.h"
#include <array>
#include <cmath>
namespace LawnFusion {
struct SourceNpc41BirthFacts {uint16_t kind;int body,firstArmor,secondArmor,bite;};
inline constexpr SourceNpc41BirthFacts kSourceNpc41BirthFacts[]={
    {0,270,0,0,50},
    {1,270,0,0,50},
    {2,270,370,0,50},
    {4,270,1100,0,50},
    {9,270,1400,0,50},
    {21,2000,3000,0,50},
    {22,2000,1350,0,50},
    {23,2000,720,0,50},
    {31,850,0,0,500},
    {38,3000,0,0,500},
    {39,6000,0,0,500},
    {41,200,0,0,0},
    {42,300,0,0,0},
    {48,8888,8888,0,50},
    {55,270,370,0,50},
    {61,720,1400,0,50},
    {62,300,0,0,50},
    {67,300,0,0,50},
    {68,500,0,0,50},
    {69,720,0,0,50},
    {79,270,1400,0,50},
    {83,1350,0,0,100},
    {84,270,0,0,50},
    {85,270,1100,0,50},
    {87,270,1470,0,50},
    {88,6000,0,0,1800},
    {97,200,0,0,50},
    {98,3000,0,0,200},
    {103,270,1100,0,50},
    {106,270,2200,0,50},
    {107,270,1100,0,50},
    {112,1350,0,0,50},
    {115,500,0,0,50},
    {116,1500,0,0,50},
    {125,9527,0,0,50},
    {133,1500,0,0,50},
    {134,3000,12000,0,100},
    {227,270,1100,0,300},
    {232,15000,0,0,500},
    {246,3000,3000,0,500},
    {248,720,4400,0,1000},
    {336,18000,0,0,1800},
    {337,36000,0,0,3600},
    {338,72000,0,0,7200},
};
inline FusionZombieProfile ApplySourceNpc41BirthFacts(const SourceNpc41BirthFacts& fact,const FusionZombieProfile* native)
{
    FusionZombieProfile result=native?*native:FusionZombieProfile{fact.kind,0,0,0,0};
    result.kind=fact.kind;result.maxHealth=fact.body;result.firstArmor=fact.firstArmor;
    result.secondArmor=fact.secondArmor;result.biteDamage=fact.bite;return result;
}
// Exact FlagZombie.Start68BAF0 runs after base Start. The retained source
// originSpeed therefore includes this factor; it is not sprite/root scale.
inline float SourceNpc41OriginSpeedAfterStart(uint16_t kind,float base)
{return kind==1?base*1.3f:base;}
}

namespace LawnFusion {
// Core.Cone/Bucket/Football FirstArmorBroken uses signed32 max*2 then /3.
// This is sticky source state: healing cannot rewind a previous crack stage.
inline bool TrySourceNpc41ArmorStage(int health,int maximum,uint8_t before,uint8_t& out)
{
 if(health<0||maximum<=0||health>maximum||before>2)return false;
 const uint32_t twice=uint32_t(maximum)*2U;
 const int64_t signedTwice=(twice&0x80000000U)?int64_t(twice)-0x100000000LL:int64_t(twice);
 uint8_t next=before;if(health<signedTwice/3&&next<1)next=1;if(health<maximum/3&&next<2)next=2;
 out=next;return true;
}
inline bool SourceNpc41FlagDropAfterBody(float health,int maximum,bool headPresent,bool beforeDying,uint8_t before,uint8_t& out)
{
 if(maximum<=0||!std::isfinite(health)||before>1)return false;
 uint8_t next=before;
 // Flag.BodyTakeDamage runs AFTER base; actual head loss destroyed FlagHand.
 if(headPresent&&!beforeDying&&double(health)<double((int64_t(maximum)*2)/3))next=1;
 out=next;return true;
}
inline bool SourceNpc41FlagAnimationRate(bool eating,float speed,float factor,float& out)
{
 if(!std::isfinite(speed)||speed<kFusionZombieMinimumOriginSpeed||speed>kFusionZombieMaximumOriginSpeed*1.3f||
    !std::isfinite(factor)||(factor!=0&&factor!=.5f&&factor!=1))return false;
 out=speed*factor;return true; // Flag walk and attack controller states both speed1.
}
}
