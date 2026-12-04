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
    {1,{0,0,false,false}},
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
// Exact serialized source defaults. This does not admit constructors, callbacks, assets or AI.
inline constexpr FusionSource41ArmorBirth kSource41ArmorBirths239[]={
    {0,{0,0,false,false}},
    {1,{0,0,false,false}},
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
    {50,{0,4,false,true}},
    {51,{0,0,false,false}},
    {52,{0,5,false,true}},
    {53,{0,0,false,false}},
    {54,{0,0,false,false}},
    {55,{5,0,true,false}},
    {56,{0,0,false,false}},
    {57,{0,0,false,false}},
    {58,{1,0,false,false}},
    {59,{0,2,false,true}},
    {60,{0,0,false,false}},
    {61,{1,0,true,false}},
    {62,{0,0,false,false}},
    {63,{0,0,false,false}},
    {64,{0,0,false,false}},
    {65,{0,0,false,false}},
    {66,{4,0,true,false}},
    {67,{0,0,false,false}},
    {68,{0,0,false,false}},
    {69,{0,0,false,false}},
    {70,{0,2,false,true}},
    {71,{0,0,false,false}},
    {72,{0,6,false,true}},
    {73,{0,0,false,false}},
    {74,{0,0,false,false}},
    {75,{0,0,false,false}},
    {76,{0,0,false,false}},
    {77,{0,0,false,false}},
    {78,{4,0,true,false}},
    {79,{4,0,true,false}},
    {80,{5,0,true,false}},
    {81,{0,2,false,true}},
    {82,{2,4,true,true}},
    {83,{0,0,false,false}},
    {84,{0,0,false,false}},
    {85,{5,0,true,false}},
    {86,{0,0,false,false}},
    {87,{3,0,true,false}},
    {88,{0,0,false,false}},
    {89,{0,0,false,false}},
    {90,{0,0,false,false}},
    {91,{4,0,true,false}},
    {92,{0,0,false,false}},
    {93,{0,4,false,true}},
    {94,{0,0,false,false}},
    {95,{0,0,false,false}},
    {96,{0,0,false,false}},
    {97,{0,0,false,false}},
    {98,{0,0,false,false}},
    {99,{0,0,false,false}},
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
    {120,{0,0,false,false}},
    {121,{1,0,true,false}},
    {122,{0,0,false,false}},
    {123,{0,0,false,false}},
    {124,{0,0,false,false}},
    {125,{0,0,false,false}},
    {126,{6,0,true,false}},
    {127,{6,0,true,false}},
    {128,{5,0,true,false}},
    {129,{5,0,true,false}},
    {130,{0,0,false,false}},
    {131,{0,0,false,false}},
    {132,{0,0,false,false}},
    {133,{0,0,false,false}},
    {134,{0,0,true,false}},
    {135,{0,0,false,false}},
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
    {225,{1,0,true,false}},
    {226,{0,4,false,true}},
    {227,{6,0,true,false}},
    {228,{0,0,false,false}},
    {229,{0,0,false,false}},
    {230,{1,0,true,false}},
    {231,{0,0,false,false}},
    {232,{0,0,false,false}},
    {233,{3,0,true,false}},
    {234,{0,0,false,false}},
    {235,{0,0,false,false}},
    {236,{0,0,false,false}},
    {237,{0,0,false,false}},
    {238,{0,0,false,false}},
    {239,{0,0,false,false}},
    {240,{0,0,false,false}},
    {241,{3,0,true,false}},
    {242,{0,2,false,true}},
    {243,{0,4,false,true}},
    {244,{0,0,false,false}},
    {245,{0,0,false,false}},
    {246,{3,0,true,false}},
    {247,{0,0,false,false}},
    {248,{6,0,true,false}},
    {249,{0,0,false,false}},
    {250,{10,0,true,false}},
    {251,{0,2,false,true}},
    {252,{0,2,false,true}},
    {253,{1,0,true,false}},
    {254,{0,0,false,false}},
    {255,{0,0,false,false}},
    {256,{1,0,true,false}},
    {257,{1,0,true,false}},
    {258,{0,0,false,false}},
    {259,{0,0,false,false}},
    {260,{0,0,false,false}},
    {261,{0,0,false,false}},
    {262,{6,0,true,false}},
    {300,{0,2,false,true}},
    {301,{0,2,false,true}},
    {302,{0,2,false,true}},
    {303,{1,0,true,false}},
    {304,{1,0,true,false}},
    {305,{1,0,true,false}},
    {306,{1,0,true,false}},
    {307,{0,0,false,false}},
    {308,{0,0,false,false}},
    {309,{0,0,false,false}},
    {310,{0,0,false,false}},
    {311,{0,0,false,false}},
    {312,{0,0,false,false}},
    {313,{0,0,false,false}},
    {314,{0,0,false,false}},
    {315,{1,0,true,false}},
    {316,{1,0,true,false}},
    {317,{1,0,true,false}},
    {318,{1,0,true,false}},
    {319,{1,0,true,false}},
    {320,{1,0,true,false}},
    {321,{0,0,false,false}},
    {322,{0,0,false,false}},
    {323,{0,0,false,false}},
    {324,{1,0,true,false}},
    {325,{1,0,true,false}},
    {326,{1,0,true,false}},
    {327,{0,0,false,false}},
    {328,{0,0,false,false}},
    {329,{0,0,false,false}},
    {330,{0,0,false,false}},
    {331,{0,0,false,false}},
    {332,{0,0,false,false}},
    {333,{0,0,false,false}},
    {334,{5,0,true,false}},
    {335,{5,0,true,false}},
    {336,{0,0,false,false}},
    {337,{0,0,false,false}},
    {338,{0,0,false,false}},
    {339,{0,0,false,false}},
};
inline bool SourceImpactSoundFactsAdmitted41(uint16_t kind)
{if(kind==228||kind==244||kind==231||kind==229||kind==230)return true;if(kind==226||kind==243||kind==246||kind==247||kind==255)return true;if(kind==249)return true;if(kind==71||kind==237)return true;if(kind==76||kind==233||kind==240||kind==241)return true;if(kind==92||kind==93||kind==94||kind==99)return true;if(kind==70||kind==251||kind==252||kind==69||kind==232)return true;if(kind==250)return true;if(kind==52)return true;if(kind==54)return true;if(kind==132)return true;if(kind>=330&&kind<=332)return true;if(kind==50)return true;if(kind==61||kind==134)return true;if(kind==67||kind==68)return true;if(kind==63)return true;if(kind==75)return true;if(kind==89||kind==90||kind==121)return true;if(kind==253)return true;if(kind==239)return true;if(kind==95||kind==96)return true;if(kind>=324&&kind<=326)return true;if(kind==319||kind==320)return true;if(kind>=126&&kind<=129)return true;if(kind==307||kind==308||kind==309)return true;if(kind==56||kind==57||kind==62||kind==83||kind==86)return true;if(kind==259)return true;if(kind==51||kind==262)return true;if(kind>=327&&kind<=329)return true;if(kind>=333&&kind<=335)return true;if(kind>=321&&kind<=323)return true;if(kind>=315&&kind<=317)return true;if(kind==311)return true;if(kind==313)return true;if(kind==60)return true;if(kind>=300&&kind<=302)return true;if(kind==310||kind==312||kind==314)return true;if(kind==242)return true;if(kind==59)return true;if(kind==78)return true;if(kind==64||kind==65)return true;if(kind==72)return true;if(kind==66||kind==256||kind==257)return true;if(kind==125)return true;if(kind==98||kind==258)return true;if(kind==80)return true;if(kind==74||kind==120||kind==254||kind==88||kind==336||kind==337||kind==338||kind==225||kind==58||kind==318||kind==122||kind==123||kind==124||kind==306||kind==305||kind==227||kind==248||kind==303||kind==304||kind==81||kind==82||kind==79||kind==87||kind==97)return true;for(const auto& row:kSource41ArmorBirths97)if(row.kind==kind)return true;return false;}
inline bool SourceArmorHeadLossFactsAdmitted41(uint16_t kind)
{if(kind==92||kind==93||kind==94||kind==99)return true;if(kind==70||kind==251||kind==252||kind==69||kind==232)return true;if(kind==250)return true;if(kind==52)return true;if(kind==54)return true;if(kind==132)return true;if(kind>=330&&kind<=332)return true;if(kind==50)return true;if(kind==61||kind==134)return true;if(kind==63)return true;if(kind==75)return true;if(kind==89||kind==90||kind==121)return true;if(kind==253)return true;if(kind==239)return true;if(kind==95||kind==96)return true;if(kind>=324&&kind<=326)return true;if(kind==319||kind==320)return true;if(kind>=126&&kind<=129)return true;if(kind==307||kind==308||kind==309)return true;if(kind==56||kind==57||kind==62||kind==83||kind==86)return true;if(kind==259)return true;if(kind==51||kind==262)return true;if(kind>=327&&kind<=329)return true;if(kind>=333&&kind<=335)return true;if(kind>=321&&kind<=323)return true;if(kind>=315&&kind<=317)return true;if(kind==311)return true;if(kind==313)return true;if(kind==60)return true;if(kind>=300&&kind<=302)return true;if(kind==310||kind==312||kind==314)return true;if(kind==242)return true;if(kind==59)return true;if(kind==78)return true;if(kind==64)return true;if(kind==72)return true;if(kind==66||kind==256||kind==257)return true;if(kind==125)return true;if(kind==258)return true;if(kind==80)return true;if(kind==74||kind==120||kind==225||kind==58||kind==318||kind==306||kind==305||kind==227||kind==248||kind==303||kind==304||kind==81||kind==82||kind==79||kind==87||kind==97)return true;for(const auto& row:kSource41ArmorBirths97)if(row.kind==kind)return true;return false;}
inline bool TryGetFusionSource41ArmorBirth(uint16_t kind,FusionSource41ArmorFacts& out)
{if(kind==58){out={1,0,true,false};return true;}for(const auto& row:kSource41ArmorBirths239)if(row.kind==kind){out=row.facts;return true;}return false;}
enum class FusionSource41ArmorEvent:uint8_t {FirstRemoved,SecondRemoved,DoorSecondObjectDestroyed,LadderSecondRemoved,IronBalloonReplaced,BodyHeadLossCompleted,PortalBalloonLanded250,LostMachineIceCreated41};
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
        if(!SourceArmorHeadLossFactsAdmitted41(kind))return false; // Composite callback closure remains separately admitted.
        // Exact referenced GameObjects under source ZombieHead-tagged deletion
        // roots. Do not infer current presence from HP/type/native HasHead.
        switch(kind){case 121:case 253:case 262:case 315:case 316:case 317:case 92:case 93:case 94:case 99:case 250:case 61:case 134:case 324:case 325:case 326:case 319:case 320:case 126:case 127:case 128:case 129:case 78:case 66:case 256:case 257:case 80:case 225:case 58:case 318:case 306:case 305:case 227:case 248:case 303:case 304:case 82:case 79:case 87:case 2:case 4:case 9:case 12:case 13:case 21:case 22:case 23:case 29:case 30:case 34:case 43:case 48:case 55:case 85:case 103:case 105:case 106:case 107:case 109:case 110:case 111:case 114:case 118:case 202:case 204:case 209:case 212:case 215:case 220:case 223:next.firstPresent=false;break;default:break;}
        // Source BodyTakeDamage invokes virtual SecondArmorFall after head
        // removal. Only these current97 overrides change these source facts.
        if(kind==8||kind==50||kind==52||kind==114)next.secondPresent=false;
        if(kind==33||kind==72){next.secondType=0;next.secondPresent=false;}
        break;
    case FusionSource41ArmorEvent::LostMachineIceCreated41:
        if(kind!=92&&kind!=93&&kind!=94&&kind!=99)return false;
        next.firstPresent=true;break; //6A6560 does not assign firstArmorType.
    case FusionSource41ArmorEvent::FirstRemoved:next.firstType=0;next.firstPresent=false;break;
    case FusionSource41ArmorEvent::SecondRemoved:next.secondType=0;next.secondPresent=false;break;
    case FusionSource41ArmorEvent::DoorSecondObjectDestroyed:
        if(kind!=8&&kind!=50&&kind!=52&&kind!=114)return false;next.secondPresent=false;break;
    case FusionSource41ArmorEvent::LadderSecondRemoved:
        if(kind!=33&&kind!=72)return false;next.secondType=0;next.secondPresent=false;break;
    case FusionSource41ArmorEvent::PortalBalloonLanded250:
        if(kind!=250)return false;next.firstType=3;break; // Same actual GameObject reference, including its possible prior destruction.
    case FusionSource41ArmorEvent::IronBalloonReplaced:
        if(kind!=29)return false;next.firstType=8;next.firstPresent=true;break;
    default:return false;
    }
    out=next;return true;
}
struct FusionSource41ImpactSoundPlan {std::array<uint8_t,2> first{},count{};uint8_t groups=0;};
inline bool TryPlanGarlic177ImpactSound41(uint16_t sourceZombieKind,const FusionSource41ArmorFacts& facts,FusionSource41ImpactSoundPlan& out)
{
    // Birth facts alone do not prove the source body's material sound branches.
    FusionSource41ArmorFacts birth;if(!SourceImpactSoundFactsAdmitted41(sourceZombieKind)||
        !TryGetFusionSource41ArmorBirth(sourceZombieKind,birth)||!FusionSource41ArmorFactsValid(facts))return false;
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
    // Source unlisted nonzero first armor types5/6/9 use plain impact;
    // only firstType0 reaches the body-kind material switch (180AEB4E0).
    if(facts.firstType)return one(0,3);
    switch(sourceZombieKind)
    {
    case 14:case 16:case 18:case 26:case 38:case 39:case 40:case 44:case 46:case 53:
    case 200:case 201:case 205:case 206:case 210:case 219:case 221:case 222:
    case 234:case 236:case 237:case 245:case 310:case 311:case 312:case 313:case 314:
    case 321:case 322:case 323:case 327:case 328:case 329:return one(14,2);
    default:return one(0,3);
    }
}
}
