#include "FusionQuickJackson367Rules.h"
#include "FusionRandomZombie360Rules.h"
#include "FusionZombieRules.h"
#include "FusionSourceNpc41Birth.h"
#include "SpecialZombie269Rules.h"
#include "FusionDayZombie273Rules.h"
#include "FusionExtendedZombie313Rules.h"
#include "FusionExtendedZombie347Rules.h"
#include "FusionNextZombie343Rules.h"
#include "FusionHeavyZombie313BRules.h"
#include "FusionWaterZombie313Rules.h"
#include "../../ConstEnums.h"
#include <cmath>
#include <limits>

namespace LawnFusion
{
bool FusionUsesSource41Zombie(int id); // Root catalog contract, false until complete admission.
namespace
{
constexpr FusionZombieProfile profiles[] = {
    {64,720,0,0,50,false},{65,500,0,0,50,true,false,true},
    {98,3000,0,0,200,false},{258,1500,0,0,200,false},
    {58,720,1400,0,50,false},{318,3000,3000,0,50,false},
    {254,18000,0,0,1800,false},
    {88,6000,0,0,1800,false},{336,18000,0,0,1800,false},{337,36000,0,0,3600,false},{338,72000,0,0,7200,false},
    {74,720,0,0,50,false},{120,1500,0,0,50,false},
    {227,270,1100,0,300,false},{248,720,4400,0,1000,false},
    {303,6000,6000,0,50,false},{304,12000,12000,0,100,false},{305,24000,24000,0,200,false},
    {79,270,1400,0,50,false,false,true},{87,270,1470,0,50},{97,200,0,0,50,false,false,true},
    {0,270,0,0,50},{2,270,370,0,50},{4,270,1100,0,50},
    {55,270,370,0,50},{84,270,0,0,50},{85,270,1100,0,50},
    {44,60000,0,0,50,false,false,true},{46,60000,0,0,50,false,false,true},
    {8,270,0,1100,50,true},{11,270,0,0,50,true,true},{12,270,370,0,50,true,true},
    {13,270,1100,0,50,true,true},{41,200,0,0,50,true,false,true},{42,300,0,0,50,true,false,true},
    {9,270,1400,0,50,false},{10,720,0,0,50,false},{207,3000,0,0,50,false},
    {24,720,0,0,50,false},{30,720,370,0,50,false},
    {111,270,2200,0,50,false},{109,270,4400,0,50,false}};
bool ProjectSourceHealth(float health, int& output)
{
    if (!std::isfinite(health) || static_cast<double>(health)<(std::numeric_limits<int>::min)() ||
        static_cast<double>(health)>(std::numeric_limits<int>::max)()) return false;
    output=static_cast<int>(health);
    return true;
}
bool ClipPositionValid(FusionZombieClipPosition position,float duration)
{ return std::isfinite(position.seconds) && position.seconds>=0 && position.seconds<=duration; }
}
bool FusionSourceBasic41Kind(uint16_t kind)
{return FusionUsesSource41Zombie(kind)&&(kind==65||kind==98||kind==258||kind==79||kind==87||kind==97||FusionSourceTimedBlast41Kind(kind)||FusionSourceElephant41Kind(kind)||FusionSourcePickaxe41Kind(kind)||FusionSourceIceZombie41Kind(kind)||FusionSourceBlackFootball41Kind(kind)||IsFusionSnowZombie41Kind(kind));}
bool FusionSourceFootballClock41(uint16_t kind)
{return (kind==78&&FusionUsesSource41Zombie(78))||FusionDayZombie273RollingFlag41(kind)||kind==9||kind==109||(kind==79&&FusionUsesSource41Zombie(kind))||FusionSourceBlackFootball41Kind(kind);}
bool FusionSourcePickaxe41Kind(uint16_t kind)
{return (kind==58||kind==318)&&FusionUsesSource41Zombie(kind);}
bool FusionSourceElephant41Kind(uint16_t kind)
{return (kind==88||kind==254||kind==336||kind==337||kind==338)&&FusionUsesSource41Zombie(kind);}
bool FusionSourceTimedBlast41Kind(uint16_t kind)
{return (kind==74||kind==120)&&FusionUsesSource41Zombie(kind);}
bool FusionSourceIceZombie41Kind(uint16_t kind)
{return (kind==227||kind==248)&&FusionUsesSource41Zombie(kind);}
bool FusionSourceRapidFootball41Kind(uint16_t kind)
{return (kind==225||kind==306)&&FusionUsesSource41Zombie(kind);}
bool FusionSourceBlackFootball41Kind(uint16_t kind)
{return (kind==225||kind==303||kind==304||kind==305||kind==306)&&FusionUsesSource41Zombie(kind);}
bool IsFusionSnowZombie41Kind(uint16_t kind)
{ return kind==55||kind==84||kind==85; }
bool FusionSnowZombie41AppearanceValid(uint16_t kind,uint8_t appearance)
{ return kind==55?appearance<=2:kind==84?appearance==0:kind==85&&appearance<=5; }
bool TryEncodeFusionSnowZombie41Appearance(uint16_t kind,uint8_t stage,bool outerHidden,uint8_t& appearance)
{
    if(stage>2||!IsFusionSnowZombie41Kind(kind)||(kind!=85&&outerHidden)||(kind==84&&stage))return false;
    appearance=uint8_t(stage+(outerHidden?3:0));return true;
}
bool TryDecodeFusionSnowZombie41Appearance(uint16_t kind,uint8_t appearance,uint8_t& stage,bool& outerHidden)
{
    if(!FusionSnowZombie41AppearanceValid(kind,appearance))return false;
    stage=uint8_t(appearance%3);outerHidden=appearance>=3;return true;
}
bool TryStepFusionSnowZombie41Armor(uint16_t kind,int health,int maximum,int damage,
    uint8_t appearance,FusionSnowArmorStep41& output)
{
    uint8_t stage=0;bool outer=false;
    if((kind!=55&&kind!=85)||health<=0||maximum<=0||damage<0||
        !TryDecodeFusionSnowZombie41Appearance(kind,appearance,stage,outer))return false;
    FusionSnowArmorStep41 next;next.appearance=appearance;
    if(damage>=health)
    {
        // Zombie.FirstArmorTakeDamage destroys/ref-clears and invokes Fall;
        // the nonlethal Broken callback is not synthesized on this branch.
        next.excess=damage-health;next.fall=true;
    }
    else
    {
        next.health=health-damage;next.broken=true;
        const float h=float(next.health),m=float(maximum);
        stage=h>(m+m)/3.f?0:h>m/3.f?1:2;
        if(kind==85&&next.health<=maximum/3)outer=true;
        if(!TryEncodeFusionSnowZombie41Appearance(kind,stage,outer,next.appearance))return false;
    }
    output=next;return true;
}
static const FusionZombieProfile* FindFusionReferenceZombieProfile231(uint16_t kind)
{
    for (const auto& profile:profiles) if (profile.kind==kind) return &profile;
    if(const auto* profile=FindFusionRandomZombie360Profile(kind))return profile;
    if(const auto* profile=FindFusionExtendedZombie313Profile(kind))return profile;
    if(const auto* profile=FindFusionHeavyZombie313BProfile(kind))return profile;
    if(const auto* profile=FindFusionWaterZombie313Profile(kind))return profile;
    if(const auto* profile=FindSpecialZombie269Profile(kind))return profile;
    return FindFusionDayZombie273Profile(kind); // Source facts; live creation has a separate complete-family gate.
}
const FusionZombieProfile* FindFusionZombieProfile(uint16_t kind)
{
    if(FusionUsesSource41Zombie(kind))
    {
        static const auto source=[]
        {
            std::array<FusionZombieProfile,std::size(kSourceNpc41BirthFacts)> result{};
            for(size_t i=0;i<result.size();++i)
                result[i]=ApplySourceNpc41BirthFacts(kSourceNpc41BirthFacts[i],FindFusionReferenceZombieProfile231(kSourceNpc41BirthFacts[i].kind));
            return result;
        }();
        for(const auto& profile:source)if(profile.kind==kind)return &profile;
    }
    return FindFusionReferenceZombieProfile231(kind);
}
int GetNativeSourceZombieCarrier(uint16_t kind)
{
    if(kind==228||kind==244||kind==229||kind==230||kind==231)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==226||kind==243||kind==246||kind==247||kind==255)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==339)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==53)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==238)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==249)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionBoatSub41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionSourceGargFamily41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionLostMachine41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==70||kind==251||kind==252||kind==69||kind==232)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==250)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==52)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==54)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==132)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionEternal41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionLevitationActive41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==50)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionPatrolDolphin41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionDirectBodySmall41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==63)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==75)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==89||kind==90||kind==121)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==253)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==239)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionLostSnow41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionJackboxJump41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionPickaxeUnderground41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionSourceNutExtra41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionJacksonA41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionSnowBroad41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==259)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==51||kind==262)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionSourceKirovA41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionSourceDriverA41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_ZAMBONI:-1;
    if(FusionDrownCatapultA41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(FusionDrownA41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==60)return FusionUsesSource41Zombie(60)?ZOMBIE_NORMAL:-1;
    if(SourceGatlingPaper41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NEWSPAPER:-1;
    if(FusionSubmarineA41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_ZAMBONI:-1;
    if(kind==66||kind==256||kind==257)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==242)return FusionUsesSource41Zombie(242)?ZOMBIE_NEWSPAPER:-1;
    if(kind==59)return FusionUsesSource41Zombie(59)?ZOMBIE_NEWSPAPER:-1;
    if(kind==78)return FusionUsesSource41Zombie(78)?ZOMBIE_NORMAL:-1;
    if(kind==64||kind==65)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==72)return FusionUsesSource41Zombie(72)?ZOMBIE_NORMAL:-1;
    if(kind==125)return FusionUsesSource41Zombie(125)?ZOMBIE_NORMAL:-1;
    if(kind==98||kind==258)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==58||kind==318)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==88||kind==254||kind==336||kind==337||kind==338)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==74||kind==120)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==227||kind==248)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==225||kind==303||kind==304||kind==305||kind==306)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==122||kind==123||kind==124)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==133)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==81||kind==82)return FusionUsesSource41Zombie(kind)?ZOMBIE_NEWSPAPER:-1;
    if(kind==131||kind==130||kind==79||kind==87||kind==97)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(kind==91||kind==77||kind==80)return FusionUsesSource41Zombie(kind)?ZOMBIE_POLEVAULTER:-1;
    if(kind==1)return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    if(IsFusionSnowZombie41Kind(kind))return FusionUsesSource41Zombie(kind)?ZOMBIE_NORMAL:-1;
    switch(kind){case 44:case 46:return ZOMBIE_BOSS;case 0:case 10:case 105:case 110:case 215:case 207:case 208:case 11:case 41:case 42:return ZOMBIE_NORMAL;case 2:case 12:return ZOMBIE_TRAFFIC_CONE;
    case 4:case 13:case 111:return ZOMBIE_PAIL;case 9:case 109:return ZOMBIE_FOOTBALL;case 8:return ZOMBIE_DOOR;
    case 5:case 15:case 104:return ZOMBIE_NEWSPAPER;case 14:case 18:case 200:case 211:return ZOMBIE_ZAMBONI;
    case 3:case 6:case 7:case 217:return ZOMBIE_POLEVAULTER;case 21:case 22:case 23:return ZOMBIE_TRAFFIC_CONE;
    case 100:case 101:case 102:case 103:case 106:case 107:case 108:return ZOMBIE_NORMAL;
    case 16:return ZOMBIE_ZAMBONI;
    case 17:case 19:case 20:case 24:case 25:case 26:case 27:case 28:case 29:case 30:
    case 31:case 32:case 33:case 34:case 35:case 36:case 37:case 38:case 39:case 40:
    case 43:case 45:case 203:case 212:case 213:case 223:
    case 115:case 116:case 117:case 201:case 209:case 222:case 224:case 49:case 47:case 48:case 114:case 118:case 119:case 112:case 216:case 113:case 214:case 202:case 204:case 205:case 206:case 210:case 218:case 219:case 220:case 221:return ZOMBIE_NORMAL;
    default:return -1;}
}

bool TryPrepareFusionZombieSpawn(uint16_t kind, int sourcePreset, float draw, FusionZombieSpawn& output)
{
    const auto* profile=FindFusionZombieProfile(kind);
    if (!profile || sourcePreset!=kFusionZombieSourcePreset || !std::isfinite(draw) ||
        draw<kFusionZombieMinimumOriginSpeed || draw>kFusionZombieMaximumOriginSpeed) return false;
    const float speed=FusionUsesSource41Zombie(kind)?SourceNpc41OriginSpeedAfterStart(kind,draw):draw;
    output={kind,profile->maxHealth,profile->firstArmor,profile->secondArmor,profile->biteDamage,speed,
        kind==1||(kind!=111&&kind!=109&&kind!=9&&!FusionJacksonFamily367Kind(kind)&&speed>kFusionZombieWalk2Threshold)};
    return true;
}

bool TryGetFusionZombieStatusSpeedFactor(uint16_t kind, bool chilled, bool frozen, bool buttered,
    bool garlicWaiting, float& output)
{
    if (!FindFusionZombieProfile(kind)) return false;
    output=(kind!=111&&frozen) || buttered || garlicWaiting ? 0.f : kind!=111&&chilled ? .5f : 1.f;
    return true;
}

bool TryCountFusionZombieAttackEvents(uint16_t kind, FusionZombieClipPosition previous,
    FusionZombieClipPosition current, uint32_t& output)
{
    if(FusionSourceIceZombie41Kind(kind))return TryCountFusionDayZombie273Bites(3,previous,current,output);
    if(FusionDayZombie273Pole(kind)||(kind==78&&FusionUsesSource41Zombie(78))||FusionDayZombie273RollingFlag41(kind)||(kind==125&&FusionUsesSource41Zombie(125)))return TryCountFusionDayZombie273Bites(kind,previous,current,output);
    const auto* profile=FindFusionZombieProfile(kind);
    const float duration=kind==98?1.f:kind==258?2.1666667f:FusionSourcePickaxe41Kind(kind)?2.f:FusionSourceFootballClock41(kind)?2.9166667f:FusionJacksonFamily367Kind(kind)?2.7333333f:kFusionZombieAttackClipSeconds;
    if (!profile || profile->noAttack || !ClipPositionValid(previous,duration) || !ClipPositionValid(current,duration) ||
        current.loop<previous.loop || (current.loop==previous.loop && current.seconds<previous.seconds)) return false;
    uint64_t count=0;
    const std::array<float,2> callbacks=FusionSourcePickaxe41Kind(kind)?std::array<float,2>{.8333333f,1.5666667f}:FusionSourceFootballClock41(kind)?std::array<float,2>{1.0166667f,2.4833333f}:
        FusionJacksonFamily367Kind(kind)?std::array<float,2>{1.0833334f,2.4f}:
        profile->waterOnly?std::array<float,2>{.33333334f,.96666664f}:kFusionZombieAttackEvents;
    if(kind==258&&FusionUsesSource41Zombie(kind))
    {for(float event:{.9166667f,1.8333334f})count+=uint64_t(current.loop)+(current.seconds>=event)-uint64_t(previous.loop)-(previous.seconds>=event);
     output=uint32_t(count);return count<=(std::numeric_limits<uint32_t>::max)();}
    if(kind==98&&FusionUsesSource41Zombie(kind))
    {count=uint64_t(current.loop)+(current.seconds>=.4f)-uint64_t(previous.loop)-(previous.seconds>=.4f);output=uint32_t(count);return count<=(std::numeric_limits<uint32_t>::max)();}
    for (float event:callbacks)
    {
        const uint64_t before=static_cast<uint64_t>(previous.loop)+(previous.seconds>=event ? 1U:0U);
        const uint64_t after=static_cast<uint64_t>(current.loop)+(current.seconds>=event ? 1U:0U);
        count+=after-before;
    }
    if (count>(std::numeric_limits<uint32_t>::max)()) return false;
    output=static_cast<uint32_t>(count);
    return true;
}

bool TryStepFusionZombieHealth(uint16_t kind, float health, int maximumHealth, bool headless,
    int64_t previousNativeTick, int64_t currentNativeTick, FusionZombieHealthStep& output)
{
    int before=0;
    if (!FindFusionZombieProfile(kind) || maximumHealth<0 || previousNativeTick<0 ||
        currentNativeTick<previousNativeTick || !ProjectSourceHealth(health,before) ||
        (maximumHealth==0 && before>=1)) return false;
    float after=health;
    const uint64_t callbacks=uint64_t(currentNativeTick/2-previousNativeTick/2);
    if (headless && callbacks)
    {
        // Zombie.FixedUpdate0x18070AC30: integer drain precedes HP<1/Die.
        // A batched span ends at that callback, never draining a retired actor.
        const int loss=maximumHealth<270?1:maximumHealth/270;
        const uint64_t untilDeath=health<1?1:uint64_t((double(health)-1)/loss)+1;
        const uint64_t applied=callbacks<untilDeath?callbacks:untilDeath;
        const double remaining=double(health)-double(applied)*loss;
        if (remaining<(std::numeric_limits<int>::min)() ||
            remaining>(std::numeric_limits<int>::max)()) return false;
        after=static_cast<float>(remaining);
    }
    int mirror=0;
    if (!ProjectSourceHealth(after,mirror)) return false;
    output={after,mirror,after<1};
    return true;
}

bool TryApplyFusionZombieBodyDamage(uint16_t kind, float health, int damage, float& remainingHealth, int& integerHealthProjection)
{
    int before=0;
    if (!FindFusionZombieProfile(kind) || damage<0 || !ProjectSourceHealth(health,before)) return false;
    const float after=health-static_cast<float>(damage);
    int mirror=0;
    if (!ProjectSourceHealth(after,mirror)) return false;
    remainingHealth=after;
    integerHealthProjection=mirror;
    return true;
}

bool TryGetFusionZombieLimbThresholds(uint16_t kind, int maximumHealth, float& arm, float& head)
{
    if (!FindFusionZombieProfile(kind) || maximumHealth<0 || (maximumHealth==0&&!(kind==132&&FusionUsesSource41Zombie(kind)))) return false;
    const uint32_t doubled=static_cast<uint32_t>(maximumHealth)*uint32_t{2};
    const int64_t wrapped=(doubled & 0x80000000U) ? static_cast<int64_t>(doubled)-0x100000000LL : doubled;
    // Avoid signed-overflow UB and implementation-defined U32->I32 conversion.
    // Volatile operands retain the source F32 conversion/division operation.
    const volatile float armNumerator=static_cast<float>(wrapped);
    const volatile float headNumerator=static_cast<float>(maximumHealth), divisor=3.0f;
    const float armValue=armNumerator/divisor, headValue=headNumerator/divisor;
    arm=armValue; head=headValue;
    return true;
}

bool FusionZombieHealthFitsMaximum(float health, int maximumHealth, bool sourceOverheal)
{
    return maximumHealth>=0 && std::isfinite(health) &&
        static_cast<double>(health)>=(std::numeric_limits<int>::min)() &&
        static_cast<double>(health)<(sourceOverheal?2147483648.0:static_cast<double>(maximumHealth)+1.0);
}

bool TryShrinkFusionZombieHealth(uint16_t kind, float health, int maximumHealth, FusionZombieShrinkHealth& output)
{
    const bool sourceOverheal=kind==241&&FusionUsesSource41Zombie(kind);
    if (!FindFusionZombieProfile(kind) || !FusionZombieHealthFitsMaximum(health,maximumHealth,sourceOverheal)) return false;
    const float remaining=health>0 ? health*.5f : health;
    const int maximum=health>0 ? maximumHealth/2 : maximumHealth;
    if (!FusionZombieHealthFitsMaximum(remaining,maximum,sourceOverheal)) return false;
    output={remaining,maximum,remaining<=1.f ? 1 : static_cast<int>(std::ceil(static_cast<double>(remaining)))};
    return true;
}
}
