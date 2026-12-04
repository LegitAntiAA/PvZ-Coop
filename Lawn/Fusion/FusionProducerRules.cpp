#include "FusionProducerRules.h"
#include "FusionCatalog.h"
#include "FusionRollingProjectileRules.h"
#include "../../ConstEnums.h"
#include <cmath>
#include <limits>

namespace LawnFusion
{
bool TryAdvanceFusionPeaSunSource41Shot(uint32_t previous, uint32_t& next, int& sunOnHit)
{
    if (previous>2) return false;
    const uint32_t value=(previous+1)%3;
    next=value; sunOnHit=value==0?5:0; return true;
}

namespace
{
constexpr FusionProducerProfile sourceProducer41Profiles[]={
    {950,15,2,FusionProducerGate::AnimatorSpeed},
    {936,15,1,FusionProducerGate::GameRunning,FusionProducerMode::MoneyPot},
    {1324,15,1,FusionProducerGate::AnimatorSpeed},
    {210,20,2,FusionProducerGate::AnimatorSpeed},
    {230,25,1,FusionProducerGate::AnimatorSpeed},{231,25,1,FusionProducerGate::AnimatorSpeed},{232,25,1,FusionProducerGate::AnimatorSpeed},
    {304,3,1,FusionProducerGate::AnimatorSpeed},{954,3,1,FusionProducerGate::AnimatorSpeed},
    {974,25,1,FusionProducerGate::AnimatorSpeed},
    {1245,20,1,FusionProducerGate::AnimatorSpeed},{1246,25,1,FusionProducerGate::AnimatorSpeed},
    {1248,50,1,FusionProducerGate::AnimatorSpeed},{1304,25,1,FusionProducerGate::AnimatorSpeed},
    {1325,25,1,FusionProducerGate::AnimatorSpeed},{1326,25,1,FusionProducerGate::AnimatorSpeed},
    {1446,25,1,FusionProducerGate::AnimatorSpeed},{1447,50,1,FusionProducerGate::AnimatorSpeed},
};
constexpr FusionProducerProfile profiles[] = {
    {1,25,1,FusionProducerGate::AnimatorSpeed},
    {1154,25,1,FusionProducerGate::AnimatorSpeed},
    {1187,15,1,FusionProducerGate::AnimatorSpeed},
    {1000,25,1,FusionProducerGate::OutsideIZ},
    {1006,15,1,FusionProducerGate::AnimatorSpeed},
    {1033,20,2,FusionProducerGate::AnimatorSpeed},
    {1031,25,1,FusionProducerGate::AnimatorSpeed},
    {1009,15,1,FusionProducerGate::OutsideIZ},
    {1184,25,1,FusionProducerGate::GameRunning,FusionProducerMode::MoneyPot},
    {1136,25,1,FusionProducerGate::GameRunning,FusionProducerMode::MoneyPot},
    {1137,25,1,FusionProducerGate::GameRunning,FusionProducerMode::MoneyPot},
    {31,25,1,FusionProducerGate::GameRunning,FusionProducerMode::Marigold},
    {1140,20,2,FusionProducerGate::GameRunning,FusionProducerMode::Marigold}
};
bool Deadline(float seconds, int& ticks, bool inclusive = false)
{
    const double result = inclusive ? std::ceil(static_cast<double>(seconds)*100.0) : std::floor(static_cast<double>(seconds)*100.0)+1.0;
    if (!std::isfinite(result) || seconds < 0 || result > (std::numeric_limits<int>::max)()) return false;
    ticks = static_cast<int>(result);
    return true;
}
}

const FusionProducerProfile* FindFusionProducerProfile(uint16_t kind)
{
    if(FusionUsesSource41Plant(kind))for(const auto& p:sourceProducer41Profiles)if(p.kind==kind)return &p;
    for (const auto& profile : profiles) if (profile.kind == kind) return &profile;
    return nullptr;
}
bool IsNativeProducerKind(uint16_t kind) { return FindFusionProducerProfile(kind) != nullptr; }

bool FusionProducerProfileValid(const FusionProducerProfile& profile)
{
    const auto* known = FindFusionProducerProfile(profile.kind);
    const bool gate = profile.mode != FusionProducerMode::Sun ? profile.gate == FusionProducerGate::GameRunning :
        profile.gate == FusionProducerGate::AnimatorSpeed || profile.gate == FusionProducerGate::OutsideIZ;
    return known && profile.mode == known->mode && gate && std::isfinite(profile.intervalSeconds) &&
        profile.intervalSeconds > 2 && static_cast<double>(profile.intervalSeconds)*100+201 <= (std::numeric_limits<int>::max)() &&
        (profile.periodicCoinCount == 1 || profile.periodicCoinCount == 2);
}

bool FusionProducerUsesSource41Cycle(const FusionProducerProfile& profile)
{
    return profile.mode == FusionProducerMode::Sun &&
        (profile.kind == 1 || profile.kind == 1187 || profile.kind == 1006 ||
         profile.kind == 1033 || profile.kind == 1031 || profile.kind == 1154) && FusionUsesSource41Plant(profile.kind);
}

bool TryGetFusionProducerInitialTicks(float sourceSeconds, int& ticks)
{
    return sourceSeconds >= 4 && sourceSeconds <= 7 && Deadline(sourceSeconds,ticks);
}
bool TryGetFusionProducerInitialTicks(const FusionProducerProfile& profile, float seconds, int& ticks)
{
    return FusionProducerProfileValid(profile) && seconds >= 4 && seconds <= 7 &&
        Deadline(seconds,ticks,profile.mode != FusionProducerMode::Sun);
}

bool TryGetFusionProducerCycleTicks(const FusionProducerProfile& profile, int jitterSeconds, int& ticks)
{
    return !FusionProducerUsesSource41Cycle(profile) && FusionProducerProfileValid(profile) && profile.mode == FusionProducerMode::Sun && jitterSeconds >= -2 && jitterSeconds <= 2 &&
        Deadline(profile.intervalSeconds+static_cast<float>(jitterSeconds),ticks);
}
bool TryGetFusionProducerCycleTicks(const FusionProducerProfile& profile, float jitter, int& ticks)
{
    if (FusionProducerProfileValid(profile) && FusionProducerUsesSource41Cycle(profile))
        return std::isfinite(jitter) && jitter >= .95f && jitter <= 1.05f &&
            Deadline(profile.intervalSeconds*jitter,ticks);

    if (FusionProducerProfileValid(profile) && profile.mode == FusionProducerMode::MoneyPot)
        return std::isfinite(jitter) && jitter >= .9f && jitter <= 1.1f &&
            Deadline(profile.intervalSeconds*jitter,ticks,true);
    return FusionProducerProfileValid(profile) && profile.mode == FusionProducerMode::Marigold &&
        std::isfinite(jitter) && jitter >= -2 && jitter <= 2 && Deadline(profile.intervalSeconds+jitter,ticks,true);
}
int FusionProducerMaximumTicks(uint16_t kind)
{
    const auto* profile = FindFusionProducerProfile(kind); int initial = 0, cycle = 0;
    if (!profile || !TryGetFusionProducerInitialTicks(*profile,7,initial)) return 0;
    const bool valid = FusionProducerUsesSource41Cycle(*profile) ? TryGetFusionProducerCycleTicks(*profile,1.05f,cycle) :
        profile->mode == FusionProducerMode::MoneyPot ? TryGetFusionProducerCycleTicks(*profile,1.1f,cycle) :
        profile->mode == FusionProducerMode::Marigold ? TryGetFusionProducerCycleTicks(*profile,2.0f,cycle) :
        TryGetFusionProducerCycleTicks(*profile,2,cycle);
    return valid ? (initial > cycle ? initial : cycle) : 0;
}

bool FusionProducerGateOpen(const FusionProducerProfile& profile, bool playing, bool isIZ, float animatorSpeed)
{
    if (!playing || !FusionProducerProfileValid(profile)) return false;
    if (profile.gate == FusionProducerGate::GameRunning) return true;
    return profile.gate == FusionProducerGate::OutsideIZ ? !isIZ : std::isfinite(animatorSpeed) && animatorSpeed != 0;
}

bool AdvanceFusionProducerCounter(int& ticks)
{
    if (ticks < 0) return false;
    if (ticks > 0) --ticks;
    return ticks == 0;
}

int FusionProducerMaximumPendingTicks(uint16_t kind,bool source41)
{
    return FindFusionProducerProfile(kind)?(source41&&kind==1009?100:kFusionProducerDelayTicks):0;
}
bool AdvanceFusionProducerPending(int& ticks,int maximumTicks)
{
    if ((maximumTicks!=50&&maximumTicks!=100)||ticks<=0||ticks>maximumTicks)return false;
    return --ticks == 0;
}

bool FusionProducerCanFitCallback(int occupied, int capacity, int coinCount)
{
    return occupied >= 0 && capacity >= occupied && coinCount > 0 && coinCount <= capacity-occupied;
}

bool TryGetFusionSourceSunValue(uint16_t sourceItem, int& value)
{
    switch (sourceItem)
    {
    case 0: value=25; return true;
    case 1: value=50; return true;
    case 2: value=15; return true;
    case 13: value=5; return true;
    case 53: value=35; return true; // Actual CoinSun.SetCost ordinary BlueSun.
    case 54: value=20; return true; // SmallBlueSun, not normal15sun.
    default: return false;
    }
}

bool FusionSunCoinMetadataValid(int type, int value)
{
    return (type == COIN_SMALLSUN && (value == 5 || value == 15 || value ==20)) ||
        (type == COIN_SUN && (value == 25 || value ==35)) || (type == COIN_LARGESUN && value == 50);
}

int FusionSunNutStage(int health)
{
    // Both source classes use the same strict thirds of4000, including intact
    // equality at1333/2666. Reward history remains separate from presentation.
    return FusionNutShooterDamageStage(health);
}

bool TryConsumeFusionSunNutReward(int health, bool isIZ, uint8_t& flags, int& coinCount)
{
    if (flags & ~kFusionSunNutRewardMask) return false;
    const int stage = FusionSunNutStage(health);
    const uint8_t bit = stage == 1 ? 1 : stage == 2 ? 2 : 0;
    coinCount = 0;
    if (!isIZ && bit && !(flags & bit)) { flags |= bit; coinCount = 1; }
    return true;
}
bool SourceProducerSun41FieldsValid(uint16_t item,uint8_t action,uint16_t id,uint32_t token,int follow)
{
    if(item!=65535&&item!=0&&item!=1&&item!=2&&item!=13&&item!=53&&item!=54)return false;
    if(action>2||((id==0)!=(token==0))||follow< -1)return false;
    if(!action)return !id&&!token&&follow== -1;
    // Claimed/dead local tombstones are excluded from outgoing live Coin rows.
    return id&&token&&(action==2||follow== -1);
}
bool SourceProducer41Kind(uint16_t kind)
{for(const auto& p:sourceProducer41Profiles)if(p.kind==kind)return true;return false;}
bool SourceProducer41StateValid(uint16_t kind,const SourceProducer41State& s)
{
    if(!s.ready)return s.remaining==0&&s.interval==0&&s.pending== -1&&s.changeRemaining==0&&!s.stage&&s.repairJobs.empty();
    if(!SourceProducer41Kind(kind)||!std::isfinite(s.remaining)||!std::isfinite(s.interval)||!std::isfinite(s.pending)||
       !std::isfinite(s.changeRemaining)||s.remaining<0||s.remaining>53||s.interval<=0||s.interval>50||s.pending< -1||s.pending>.5f||s.changeRemaining<0||s.changeRemaining>150)return false;
    if(kind==950&&s.remaining>16.5f)return false;
    if(kind!=974&&!s.repairJobs.empty())return false;
    if(s.repairJobs.size()>65535)return false;
    for(const auto& job:s.repairJobs)
    {
        if(job.recipients.size()>1024||job.cursor>job.recipients.size()||!std::isfinite(job.remaining)||job.remaining<0||job.remaining>.1f)return false;
        for(const auto& target:job.recipients)if(!target.id||!target.token)return false;
    }
    const float nominal=[&](){for(const auto& p:sourceProducer41Profiles)if(p.kind==kind)return p.intervalSeconds;return 0.f;}();
    if(kind==1246){if(s.interval<9.99f||s.interval>25)return false;}else if(s.interval!=nominal)return false;
    if(kind==230||kind==231||kind==232)return s.stage==0||s.stage==34;
    if(kind==1446)return s.stage<=1;
    if(kind==954)return s.stage<=1&&s.changeRemaining==0;
    return !s.stage&&s.changeRemaining==0;
}
bool SourceProducerAttribute41FieldsValid(uint16_t kind,const SourceAttributeClock41& c,int32_t count)
{
    if(!SourceProducer41Kind(kind)||!SourceAttributeClock41Valid(c))return false;
    if(kind==974)return (c.ready&&c.remaining>=0&&c.remaining<=30&&c.last>=0&&c.last<=30&&c.maximum==-1&&!c.completionPending&&!c.revision)&&count==0;
    if(kind==230||kind==231||kind==232||kind==1446||kind==210)
    {
        const float maximum=kind==210?90.f:120.f;
        if(!c.ready||c.remaining<0||c.remaining>maximum||c.last<0||c.last>maximum||c.maximum!=-1||c.completionPending||c.revision)return false;
        return kind==210||((kind==230||kind==231||kind==232)?count>=0:count==0);
    }
    if(c.ready||c.remaining||c.last||c.maximum!=-1||c.completionPending||c.revision)return false;
    if(kind==1325)return count>=0&&count<=3;
    // These are real unchecked mutable Int32 source counters (not SUN wallets).
    return kind==1245||kind==954||kind==1447||count==0;
}
bool TryInitializeSourceProducer41(uint16_t kind,float initial,SourceProducer41State& out)
{
    if(!SourceProducer41Kind(kind)||!std::isfinite(initial)||initial<4||initial>7)return false;
    SourceProducer41State next;next.ready=true;next.remaining=initial;
    for(const auto& p:sourceProducer41Profiles)if(p.kind==kind)next.interval=p.intervalSeconds;
    if(kind==230||kind==231||kind==232){next.stage=34;next.changeRemaining=150.f;}
    if(!SourceProducer41StateValid(kind,next))return false;out=next;return true;
}
bool TryStepSourceProducer41(SourceProducer41State& s,float delta,bool active,bool& callback,bool& scheduled)
{
    if(!s.ready||!std::isfinite(delta)||delta<0||delta>1)return false;
    callback=scheduled=false;
    if(s.pending>=0){s.pending-=delta;if(s.pending<=0){s.pending=-1;callback=true;}}
    if(active){s.remaining-=delta;if(s.remaining<0){s.remaining=0;scheduled=true;}}
    return true;
}
}
