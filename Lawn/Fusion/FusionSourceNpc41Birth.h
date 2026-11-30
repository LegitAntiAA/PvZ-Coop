#pragma once
#include "FusionZombieRules.h"
#include <array>
#include <cmath>
namespace LawnFusion {
struct SourceNpc41BirthFacts {uint16_t kind;int body,firstArmor,secondArmor,bite;};
inline constexpr SourceNpc41BirthFacts kSourceNpc41BirthFacts[]={
    {0,270,0,0,50},
    {253,720,4400,0,50},
    {239,6000,0,0,50},
    {95,1350,0,0,100},{96,1350,0,0,50},
    {324,3000,3000,0,50},{325,6000,6000,0,50},{326,12000,12000,0,50},
    {319,6000,6000,0,50},{320,12000,12000,0,50},
    {126,270,2200,0,100},{127,1500,4500,0,200},{128,270,1100,0,50},{129,270,1100,0,50},
    {307,3000,0,0,50},{308,6000,0,0,50},{309,12000,0,0,50},
    {56,1350,0,0,500},{57,3000,0,0,500},{62,300,0,0,50},{83,1350,0,0,100},{86,1440,0,0,500},
    {259,48000,0,0,100},
    {327,3000,0,0,500},{328,6000,0,0,5000},{329,12000,0,0,500},
    {321,6000,0,0,500},{322,12000,0,0,500},{323,24000,0,0,500},
    {333,3000,0,0,500},{334,3000,3000,0,500},{335,6000,6000,0,500},
    {315,3000,3000,0,50},{316,6000,6000,0,50},{317,12000,12000,0,50},
    {311,6000,0,0,500},
    {313,12000,0,0,500},
    {60,1000,0,0,0},
    {300,1500,0,1500,400},{301,3000,0,3000,400},{302,6000,0,6000,400},
    {310,3000,0,0,500},{312,6000,0,0,500},{314,12000,0,0,500},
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
    {78,270,1400,0,50},
    {79,270,1400,0,50},
    {83,1350,0,0,100},
    {84,270,0,0,50},
    {85,270,1100,0,50},
    {87,270,1470,0,50},
    {88,6000,0,0,1800},
    {97,200,0,0,50},
    {98,3000,0,0,200},
    {258,1500,0,0,200},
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
    {3,720,0,0,50},
    {5,270,0,200,50},
    {59,720,0,720,50},
    {242,1500,0,1500,400},
    {6,720,0,0,50},
    {7,270,0,0,50},
    {8,270,0,1100,50},
    {10,720,0,0,50},
    {11,270,0,0,50},
    {12,270,370,0,50},
    {13,270,1100,0,50},
    {14,1350,0,0,500},
    {15,720,0,1100,400},
    {16,1350,0,0,500},
    {17,270,0,0,50},
    {18,2700,0,0,500},
    {19,720,0,0,50},
    {20,720,0,0,50},
    {51,720,0,0,50},{262,3000,6000,0,200},
    {24,720,0,0,50},
    {25,270,20,0,50},
    {26,1350,0,0,500},
    {27,720,0,0,50},
    {28,720,0,0,50},
    {29,270,500,0,50},
    {30,720,370,0,50},
    {32,720,0,0,50},
    {33,720,0,720,50},
    {72,720,0,1350,50},
    {34,720,1100,0,50},
    {35,3000,0,0,1800},
    {36,6000,0,0,1800},
    {37,270,0,0,50},
    {40,1350,0,0,1000},
    {43,8000,24000,0,3600},
    {44,45000,0,0,0},
    {45,720,0,0,0},
    {46,45000,0,0,0},
    {47,1350,0,0,50},
    {49,720,0,0,50},
    {64,720,0,0,50},{65,500,0,0,50},
    {66,720,1400,0,50},{256,3000,6000,0,100},{257,3000,12000,0,200},
    {80,720,1100,0,50},
    {77,1350,0,0,50},
    {91,720,1400,0,50},
    {100,270,0,0,50},
    {101,500,0,0,50},
    {102,720,0,0,50},
    {104,1500,0,200,50},
    {108,1350,0,0,50},
    {109,270,4400,0,50},
    {111,270,2200,0,50},
    {113,720,0,0,50},
    {114,1350,1100,1100,50},
    {117,500,0,0,50},
    {118,270,1400,0,50},
    {119,1350,500,0,50},
    {200,3000,0,0,500},
    {201,12000,0,0,500},
    {202,720,7500,0,50},
    {203,1500,0,1500,400},
    {204,3000,12000,0,100},
    {205,3000,0,0,500},
    {206,500,0,0,500},
    {207,3000,0,0,50},
    {208,3000,0,0,500},
    {209,720,4400,0,50},
    {210,1350,0,0,1000},
    {211,3000,0,0,500},
    {212,32000,32000,0,7200},
    {213,1500,0,0,200},
    {214,1500,0,0,50},
    {216,1350,4400,0,50},
    {217,3000,0,0,50},
    {218,24000,24000,0,50},
    {220,24000,24000,0,200},
    {221,15000,0,0,500},
    {222,48000,0,0,500},
    {224,48000,0,0,500},
    {219,300000,0,0,50},
    {81,720,0,720,50},
    {82,270,1100,1100,50},
    {130,500,0,0,50},
    {131,500,0,0,50},
    {303,6000,6000,0,50},
    {304,12000,12000,0,100},
    {305,24000,24000,0,200},
    {306,24000,24000,0,200},
    {122,3000,0,0,1800},
    {123,3000,0,0,1800},
    {124,3000,0,0,1800},
    {58,720,1400,0,50},
    {225,3000,3000,0,100},
    {318,3000,3000,0,50},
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
{return (kind==1||kind==66||kind==256||kind==257)?base*1.3f:base;}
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
