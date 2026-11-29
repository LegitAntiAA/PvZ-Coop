#pragma once
#include <cstdint>
#include <array>
namespace LawnFusion {
// Mutable source enum/object facts, not health, native HelmType or sprite activity.
struct FusionSource41ArmorFacts {uint8_t firstType=0,secondType=0;bool firstPresent=false,secondPresent=false;};
inline bool FusionSource41ArmorFactsValid(const FusionSource41ArmorFacts& v)
{return v.firstType<=10&&v.secondType<=6;}
struct FusionSource41ArmorBirth {uint16_t kind;FusionSource41ArmorFacts facts;};
inline constexpr FusionSource41ArmorBirth kSource41ArmorBirths97[]={
    {0,{0,0,false,false}},
    {2,{1,0,true,false}},
    {3,{0,0,false,false}},
    {4,{2,0,true,false}},
    {5,{0,2,false,true}},
    {6,{0,0,false,false}},
    {7,{0,0,false,false}},
    {8,{0,1,false,true}},
    {9,{4,0,true,false}},
    {10,{0,0,false,false}},
    {11,{0,0,false,false}},
    {12,{1,0,true,false}},
    {13,{2,0,true,false}},
    {14,{0,0,false,false}},
    {15,{0,2,false,true}},
    {16,{0,0,false,false}},
    {17,{0,0,false,false}},
    {18,{0,0,false,false}},
    {19,{0,0,false,false}},
    {20,{0,0,false,false}},
    {21,{3,0,true,false}},
    {22,{3,0,true,false}},
    {23,{3,0,true,false}},
    {24,{0,0,false,false}},
    {25,{0,0,true,false}},
    {26,{0,0,false,false}},
    {27,{0,0,false,false}},
    {28,{0,0,false,false}},
    {29,{10,0,true,false}},
    {30,{1,0,true,false}},
    {31,{0,0,false,false}},
    {32,{0,0,false,false}},
    {33,{0,3,false,true}},
    {34,{1,0,true,false}},
    {35,{0,0,false,false}},
    {36,{0,0,false,false}},
    {37,{0,0,false,false}},
    {38,{0,0,false,false}},
    {39,{0,0,false,false}},
    {40,{0,0,false,false}},
    {41,{0,0,false,false}},
    {42,{0,0,false,false}},
    {43,{3,0,true,false}},
    {44,{0,0,false,false}},
    {45,{0,0,false,false}},
    {46,{0,0,false,false}},
    {47,{0,0,false,false}},
    {48,{1,0,true,false}},
    {49,{0,0,false,false}},
    {55,{5,0,true,false}},
    {84,{0,0,false,false}},
    {85,{5,0,true,false}},
    {100,{0,0,false,false}},
    {101,{0,0,false,false}},
    {102,{0,0,false,false}},
    {103,{5,0,true,false}},
    {104,{0,2,false,true}},
    {105,{1,0,true,false}},
    {106,{8,0,true,false}},
    {107,{5,0,true,false}},
    {108,{0,0,false,false}},
    {109,{7,0,true,false}},
    {110,{3,0,true,false}},
    {111,{6,0,true,false}},
    {112,{0,0,false,false}},
    {113,{0,0,false,false}},
    {114,{2,1,true,true}},
    {115,{0,0,false,false}},
    {116,{0,0,false,false}},
    {117,{0,0,false,false}},
    {118,{1,0,true,false}},
    {119,{10,0,true,false}},
    {200,{0,0,false,false}},
    {201,{0,0,false,false}},
    {202,{1,0,true,false}},
    {203,{0,2,false,true}},
    {204,{1,0,true,false}},
    {205,{0,0,false,false}},
    {206,{0,0,false,false}},
    {207,{0,0,false,false}},
    {208,{0,0,false,false}},
    {209,{1,0,true,false}},
    {210,{0,0,false,false}},
    {211,{0,0,false,false}},
    {212,{3,0,true,false}},
    {213,{0,0,false,false}},
    {214,{0,0,false,false}},
    {215,{3,0,true,false}},
    {216,{5,0,true,false}},
    {217,{0,0,false,false}},
    {218,{1,0,true,false}},
    {219,{0,0,false,false}},
    {220,{1,0,true,false}},
    {221,{0,0,false,false}},
    {222,{0,0,false,false}},
    {223,{5,2,true,true}},
    {224,{0,0,false,false}},
};
inline bool TryGetFusionSource41ArmorBirth(uint16_t kind,FusionSource41ArmorFacts& out)
{for(const auto& row:kSource41ArmorBirths97)if(row.kind==kind){out=row.facts;return true;}return false;}
enum class FusionSource41ArmorEvent:uint8_t {FirstRemoved,SecondRemoved,DoorSecondObjectDestroyed,LadderSecondRemoved,IronBalloonReplaced,BodyHeadLossCompleted};
// Call only from the corresponding ACCEPTED source mutation; never infer an
// event from HP, sprite state or an arbitrary native Helm/Shield setter.
inline bool TryApplyFusionSource41ArmorEvent(uint16_t kind,const FusionSource41ArmorFacts& before,
    FusionSource41ArmorEvent event,FusionSource41ArmorFacts& out)
{
    FusionSource41ArmorFacts birth;if(!TryGetFusionSource41ArmorBirth(kind,birth)||!FusionSource41ArmorFactsValid(before))return false;
    auto next=before;
    switch(event)
    {
    case FusionSource41ArmorEvent::BodyHeadLossCompleted:
        // Exact referenced GameObjects under source ZombieHead-tagged deletion
        // roots. Do not infer current presence from HP/type/native HasHead.
        switch(kind){case 2:case 4:case 9:case 12:case 13:case 21:case 22:case 23:case 29:case 30:case 34:case 43:case 48:case 55:case 85:case 103:case 105:case 106:case 107:case 109:case 110:case 111:case 114:case 118:case 202:case 204:case 209:case 212:case 215:case 220:case 223:next.firstPresent=false;break;default:break;}
        // Source BodyTakeDamage invokes virtual SecondArmorFall after head
        // removal. Only these current97 overrides change these source facts.
        if(kind==8||kind==114)next.secondPresent=false;
        if(kind==33){next.secondType=0;next.secondPresent=false;}
        break;
    case FusionSource41ArmorEvent::FirstRemoved:next.firstType=0;next.firstPresent=false;break;
    case FusionSource41ArmorEvent::SecondRemoved:next.secondType=0;next.secondPresent=false;break;
    case FusionSource41ArmorEvent::DoorSecondObjectDestroyed:
        if(kind!=8&&kind!=114)return false;next.secondPresent=false;break;
    case FusionSource41ArmorEvent::LadderSecondRemoved:
        if(kind!=33)return false;next.secondType=0;next.secondPresent=false;break;
    case FusionSource41ArmorEvent::IronBalloonReplaced:
        if(kind!=29)return false;next.firstType=8;next.firstPresent=true;break;
    default:return false;
    }
    out=next;return true;
}
struct FusionSource41ImpactSoundPlan {std::array<uint8_t,2> first{},count{};uint8_t groups=0;};
inline bool TryPlanGarlic177ImpactSound41(uint16_t sourceZombieKind,const FusionSource41ArmorFacts& facts,FusionSource41ImpactSoundPlan& out)
{
    FusionSource41ArmorFacts birth;if(!TryGetFusionSource41ArmorBirth(sourceZombieKind,birth)||!FusionSource41ArmorFactsValid(facts))return false;
    FusionSource41ImpactSoundPlan next;
    const auto one=[&](uint8_t first,uint8_t count){next.first[0]=first;next.count[0]=count;next.groups=1;out=next;return true;};
    // Source177 is not the shared PlaySound projectile-type8 exception.
    if(facts.secondType)
    {
        if(facts.secondType==2)return one(0,3);
        return one(14,2); //1,3,4,5,6
    }
    switch(facts.firstType)
    {
    case 1:case 4:case 7:next.first={0,12};next.count={3,2};next.groups=2;out=next;return true;
    case 2:case 3:case 8:case 10:return one(14,2);
    default:break;
    }
    switch(sourceZombieKind)
    {
    case 14:case 16:case 18:case 26:case 38:case 39:case 40:case 44:case 46:
    case 200:case 201:case 205:case 206:case 210:case 219:case 221:case 222:return one(14,2);
    default:return one(0,3);
    }
}
}
