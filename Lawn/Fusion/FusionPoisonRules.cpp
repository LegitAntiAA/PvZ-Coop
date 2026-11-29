#include "FusionPoisonRules.h"
#include <algorithm>
#include <iterator>
#include <cmath>

namespace LawnFusion
{
bool FusionPoisonStateValid(int level,int ticks,int damageTicks)
{
    return level>=0&&level<=kFusionPoisonMaximumLevel&&ticks>=0&&
        damageTicks>0&&damageTicks<=kFusionPoisonDamageIntervalTicks&&
        (ticks>0||level<=5);
}
bool FusionPoisonStateValid(const FusionPoisonState& s)
{return FusionPoisonStateValid(s.level,s.ticks,s.damageTicks);}
bool TrySetFusionPoison(const FusionPoisonState& before,int ticks,FusionPoisonState& after)
{
    if(!FusionPoisonStateValid(before)||ticks<=0||before.level==kFusionPoisonMaximumLevel||
        before.ticks>(std::numeric_limits<int>::max)()-ticks)return false;
    auto next=before;++next.level;next.ticks+=ticks;after=next;return true;
}
bool TryAddFusionPoisonLevel(const FusionPoisonState& before,FusionPoisonState& after)
{
    if(!FusionPoisonStateValid(before))return false;
    if(before.level>=6)return TrySetFusionPoison(before,kFusionPoisonDefaultDurationTicks,after);
    auto next=before;
    if(before.level<5)++next.level;
    else
    {
        if(before.ticks>(std::numeric_limits<int>::max)()-kFusionPoisonStackExtensionTicks)return false;
        next.ticks+=kFusionPoisonStackExtensionTicks;
    }
    after=next;return true;
}
bool TryStepFusionPoison(const FusionPoisonState& before,FusionPoisonState& after,int& damage,bool& pulse)
{
    if(!FusionPoisonStateValid(before))return false;
    auto next=before;int dealt=0;bool due=false;
    if(next.ticks>0)
    {
        --next.ticks;
        if(next.ticks==0)next.level=0;
        else if(--next.damageTicks==0)
        {dealt=next.level*20;due=true;next.damageTicks=kFusionPoisonDamageIntervalTicks;}
    }
    after=next;damage=dealt;pulse=due;return true;
}
bool TryWarmFusionPoison(const FusionPoisonState& before,FusionPoisonState& after)
{
    if(!FusionPoisonStateValid(before))return false;
    auto next=before;if(next.ticks>0)next.level=0;after=next;return true;
}

namespace {
bool Poison41InputsValid(const FusionPoison41Inputs& v){return v.cap==30||v.cap==120||v.cap==10000000;}
bool Poison41TimeValid(float v){return std::isfinite(v)&&v>=0&&double(v)*100<=(std::numeric_limits<int>::max)();}
}
bool FusionPoison41StateValid(const FusionPoison41State& s)
{return s.level>=0&&s.level<=kFusionPoisonMaximumLevel&&Poison41TimeValid(s.remaining)&&std::isfinite(s.pulse)&&s.pulse>=0&&s.pulse<=1&&(s.remaining>0||s.pulse==0);}
bool TryPromoteFusionPoison41(const FusionPoisonState& old,FusionPoison41State& out)
{
    if(!FusionPoisonStateValid(old))return false;
    FusionPoison41State s{old.level,float(old.ticks)/100.f,old.ticks>0?float(old.damageTicks)/100.f:0.f};
    if(!FusionPoison41StateValid(s))return false;out=s;return true;
}
bool TryGetFusionPoison41Mirrors(const FusionPoison41State& s,int& ticks,int& damageTicks)
{
    if(!FusionPoison41StateValid(s))return false;
    const int a=int(std::ceil(double(s.remaining)*100)),b=int(std::ceil(double(s.pulse)*100));
    ticks=a;damageTicks=b;return true;
}
bool TrySetFusionPoison41(const FusionPoison41State& before,float seconds,const FusionPoison41Inputs& v,FusionPoison41State& out,bool& effectSet)
{
    if(!FusionPoison41StateValid(before)||!Poison41InputsValid(v)||!std::isfinite(seconds)||seconds<=0)return false;
    auto s=before;bool applied=false;
    if(v.setAllowed&&v.effectAccepted)
    {
        s.remaining+=seconds;if(!Poison41TimeValid(s.remaining))return false;
        if(before.remaining==0)s.pulse=0; // A NEW effect; not a dormant231 remainder.
        s.level=(std::min)(s.level+(v.ultiEmbered?2:1),v.cap);applied=true;
    }
    out=s;effectSet=applied;return true;
}
bool TryAddFusionPoison41(const FusionPoison41State& before,const FusionPoison41Inputs& v,FusionPoison41State& out,bool& effectSet)
{
    if(!FusionPoison41StateValid(before)||!Poison41InputsValid(v))return false;
    auto s=before;bool applied=false;
    if(v.addAllowed)
    {
        if(before.level>=6||v.forceSetOnAdd)return TrySetFusionPoison41(before,10,v,out,effectSet);
        if(before.level<5)++s.level;
        else if(v.effectAccepted){s.remaining+=5;if(!Poison41TimeValid(s.remaining))return false;if(before.remaining==0)s.pulse=0;applied=true;}
        s.level=(std::min)(s.level,30); // Exact ordinary AddPoisonLevel branch.
    }
    out=s;effectSet=applied;return true;
}
bool TryWarmFusionPoison41(const FusionPoison41State& before,FusionPoison41State& out,bool& removed)
{
    if(!FusionPoison41StateValid(before))return false;
    auto s=before;const bool active=s.remaining>0;if(active)s={0,0,0};out=s;removed=active;return true;
}
bool TryStepFusionPoison41(const FusionPoison41State& before,float delta,const FusionPoison41Inputs& v,FusionPoison41State& out,int& damage,bool& pulse)
{
    if(!FusionPoison41StateValid(before)||!Poison41InputsValid(v)||!std::isfinite(delta)||delta<0)return false;
    auto s=before;bool due=false;int hit=0;
    if(before.remaining>0)
    {
        if(!v.embered)s.remaining-=delta;
        const bool removed=s.remaining<=0;if(removed){s.remaining=0;s.level=0;}
        s.pulse-=delta;
        if(s.pulse<=0)
        {
            s.pulse=1;due=true;const float raw=float(s.level*20)*(v.damageBoost52?1.2f:1.f);
            if(!std::isfinite(raw)||double(raw)>(std::numeric_limits<int>::max)())return false;hit=int(raw);
        }
        if(removed)s.pulse=0; // The removed effect is absent after this callback.
    }
    out=s;damage=hit;pulse=due;return true;
}


bool FusionPoison41RunsOnStart(const FusionPoison41State& before,bool acceptedEffect)
{return acceptedEffect&&FusionPoison41StateValid(before)&&before.remaining==0;}
namespace {
struct PoisonClassPolicy41 {uint16_t kind;uint8_t add,set;}; //0=noop,1=base,2=!Debuff1.
constexpr PoisonClassPolicy41 poisonClassPolicy41[]={
    {0,1,1},
    {2,1,1},
    {3,1,1},
    {4,1,1},
    {5,1,1},
    {6,1,1},
    {7,1,1},
    {8,1,1},
    {9,1,1},
    {10,1,1},
    {11,1,1},
    {12,1,1},
    {13,1,1},
    {14,1,1},
    {15,1,1},
    {16,1,1},
    {17,1,1},
    {18,1,1},
    {19,1,1},
    {20,1,1},
    {21,1,1},
    {22,1,1},
    {23,1,1},
    {24,1,1},
    {25,1,1},
    {26,1,1},
    {27,1,1},
    {28,1,1},
    {29,1,1},
    {30,1,1},
    {31,1,1},
    {32,1,1},
    {33,1,1},
    {34,1,1},
    {35,1,1},
    {36,1,1},
    {37,1,1},
    {38,0,0},
    {39,0,0},
    {40,0,0},
    {41,1,0},
    {42,1,0},
    {43,1,1},
    {44,0,0},
    {45,1,1},
    {46,0,0},
    {47,1,1},
    {48,1,1},
    {49,1,1},
    {55,1,1},
    {84,1,1},
    {85,1,1},
    {100,1,1},
    {101,1,1},
    {102,1,1},
    {103,1,1},
    {104,1,1},
    {105,1,1},
    {106,1,1},
    {107,1,1},
    {108,1,1},
    {109,1,1},
    {110,1,1},
    {111,1,1},
    {112,1,1},
    {113,1,1},
    {114,1,1},
    {115,1,1},
    {116,1,1},
    {117,1,1},
    {118,1,1},
    {119,1,1},
    {200,1,1},
    {201,1,1},
    {202,1,1},
    {203,2,2},
    {204,1,1},
    {205,1,1},
    {206,1,1},
    {207,1,1},
    {208,1,1},
    {209,1,1},
    {210,0,0},
    {211,1,1},
    {212,1,1},
    {213,1,1},
    {214,1,1},
    {215,1,1},
    {216,1,1},
    {217,1,1},
    {218,1,1},
    {219,0,0},
    {220,1,1},
    {221,1,1},
    {222,0,0},
    {223,1,1},
    {224,1,1},
};
}
bool TryResolveFusionPoison41Inputs(uint16_t kind,const FusionPoison41Environment& e,FusionPoison41Inputs& out)
{
    if(e.sourceLevelType!=0||!e.travelDebuffsKnown||e.travelDebuff5000||e.ultimate13Active)return false;
    const auto it=std::lower_bound(std::begin(poisonClassPolicy41),std::end(poisonClassPolicy41),kind,
        [](const auto& row,uint16_t value){return row.kind<value;});
    if(it==std::end(poisonClassPolicy41)||it->kind!=kind)return false;
    const auto allowed=[&](uint8_t policy){return policy==1||(policy==2&&!e.travelDebuff1);};
    FusionPoison41Inputs result;
    result.addAllowed=allowed(it->add);result.setAllowed=allowed(it->set);
    // PoisonEffect inherits readonly SoftControl/HardControl fields, both managed
    // zero defaults. Base ctor writes only first+18; Poison ctor/factory never
    // writes28/29, and InheritFields copies age/rwkr/first only. Thus actual
    // SetEffect4 is accepted EVEN with EffectType.Immune8; this is not NPC immunity.
    result.effectAccepted=true;
    result.ultiEmbered=e.ultiEmbered;result.embered=e.embered;
    result.forceSetOnAdd=false;result.cap=30; // Ulti13 inactive was established above.
    // Actual AdvantureMgr.GetResult(52,First1) returnsfalse unless LevelType10.
    result.damageBoost52=false;out=result;return true;
}

}
