#include "FusionCatalog.h"
#include "FusionAttributeClock41Rules.h"
#include "FusionShooterTiming.h"
#include "FusionSourceSpruce41Rules.h"
#include "FusionBatchActionRules.h"
#include "FusionRecipientShooterRules.h"
#include "FusionBasePlantRules.h"
#include "FusionShooterBatchRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionLobberRules.h"
#include "FusionCannon268Rules.h"
#include "FusionWater268Rules.h"
#include "FusionShulk268Rules.h"
#include "FusionAction266Rules.h"
#include "FusionAction267Rules.h"
#include "FusionUmbrellaBatchRules.h"
#include "FusionLastPlants269Rules.h"
#include "FusionWorldRemainder269Rules.h"
#include "FusionWorldActors269Rules.h"
#include "FusionStar269Rules.h"
#include "FusionSourceSniper41Rules.h"
#include "FusionSourceDoomShooter41Rules.h"
#include "FusionSourceStar41Rules.h"
#include "FusionSourceWindLobber41Rules.h"
#include "FusionSourcePierceShooter41Rules.h"
#include "FusionDoom269Rules.h"
#include "FusionSummonPlants269Rules.h"
#include "FusionCompanions269Rules.h"
#include "FusionRemainingPlants269Rules.h"
#include "FusionRemainingLeaves269Rules.h"
#include "FusionMorePlants269Rules.h"
#include "FusionSummon269Rules.h"
#include "FusionSolar269Rules.h"
#include <cmath>
#include <algorithm>
#include <cstring>
#include <limits>
#include <initializer_list>

namespace LawnFusion
{
namespace
{
#include "generated/FusionShooterProfiles.inc"
#include "generated/FusionShooterProfiles41.inc"
constexpr double nutShooter41Event1004[]={double(.75f)};
constexpr FusionShooterTimingProfile nutShooter41Timing1004{1004,1.5f,nutShooter41Event1004,1,1,false,2,"shoot","Shoot",0};
constexpr double puffShooter41Events929[]={double(0.5f),double(0.7f),double(0.9f),double(1.1f)};
constexpr FusionShooterTimingProfile puffShooter41Profile929{929,1.5f,puffShooter41Events929,double(1.3f),double(1.25f),true,95,"shoot_g","Shoot",0.0f};
constexpr FusionShooterTimingProfile puffShooter41Profile908{908,1.5f,puffShooter41Events929,double(1.3f),double(1.25f),true,18,"shoot_g","Shoot",0.0f};
constexpr double puffShooter41Events1105[]={double(0.53333336f),double(1.0666667f)};
constexpr FusionShooterTimingProfile puffShooter41Profile1105{1105,1.5f,puffShooter41Events1105,double(2.0f),double(1.3333334f),true,15,"shoot","Shoot",0.0f};
constexpr double puffShooter41Events1107[]={double(0.6666667f),double(1.0f)};
constexpr FusionShooterTimingProfile puffShooter41Profile1107{1107,1.5f,puffShooter41Events1107,double(2.0f),double(1.3333334f),true,15,"shoot","Shoot",0.0f};
constexpr double puffShooter41Events1152[]={double(0.38333333f)};
constexpr FusionShooterTimingProfile puffShooter41Profile1152{1152,2.25f,puffShooter41Events1152,double(1.0f),double(0.5f),true,90,"shoot","Shoot",0.1f};
constexpr double puffShooter41Events1153[]={double(0.38333333f),double(0.38333333f),double(0.6333333f)};
constexpr FusionShooterTimingProfile puffShooter41Profile1153{1153,2.25f,puffShooter41Events1153,double(1.0f),double(0.71666664f),true,10,"shoot","Shoot",0.0f};
constexpr double puffShooter41Events1431[]={double(0.3f)};
constexpr FusionShooterTimingProfile puffShooter41Profile1431{1431,1.5f,puffShooter41Events1431,double(1.0f),double(0.5f),true,9,"shoot","SeaShroom_body/SeaShroom_mouth",0.1f};
constexpr double portalPea41Events[]={double(.6666667f)};
constexpr FusionShooterTimingProfile portalPea41Timing{1208,1.f,portalPea41Events,2,1,true,114,"shoot","Shoot",0};
bool InRange(float value, float minimum, float maximum)
{
    return std::isfinite(value) && value >= minimum && value <= maximum;
}
bool Countdown(const FusionShooterTimingProfile& profile, float multiplier, int& ticks)
{
    if (!FusionShooterTimingProfileValid(profile) || profile.attackIntervalSeconds <= 0) return false;
    // Preserve the original float RNG multiplication before double floor.
    const float seconds = multiplier * profile.attackIntervalSeconds;
    const double deadline = std::floor(static_cast<double>(seconds) * 100.0) + 1.0;
    if (!std::isfinite(deadline) || deadline > (std::numeric_limits<int>::max)()) return false;
    ticks = static_cast<int>(deadline);
    return true;
}
double PlaybackSpeed(const FusionShooterTimingProfile& profile, float speed)
{
    return profile.stateSpeed * (profile.speedParameterActive ? static_cast<double>(speed) : 1.0);
}

int EventDeadline(const FusionShooterTimingProfile& profile, float speed, double event)
{
    return static_cast<int>(std::ceil(event / PlaybackSpeed(profile, speed) * 100.0));
}
}

bool FusionStandardShooter41Kind(uint16_t kind)
{return (kind>=1267&&kind<=1270)||SourceFreePeaTap41Kind(kind)||kind==1001||kind==1030||kind==1090||kind==1106||kind==1431||kind==1153||kind==929||kind==1152||kind==908;}
bool TryGetFusionStandardShooter41Sound(uint16_t kind,unsigned draw,uint16_t& sound)
{
    if(!FusionStandardShooter41Kind(kind)||draw>1)return false;
    sound=(kind==1107||kind==1106||kind==929||kind==908)?68:kind==1431?57:static_cast<uint16_t>(3+draw);
    return true;
}
const FusionShooterTimingProfile* FindFusionSource41ShooterTimingProfile(uint16_t kind)
{
    if(FusionUsesSource41Plant(kind)){
        if(kind==1004)return &nutShooter41Timing1004;
        if(kind==34)return FindFusionWorldActors269Timing(kind);
        if(kind==1208)return &portalPea41Timing;
        if(kind==908)return &puffShooter41Profile908;
        if(kind==929)return &puffShooter41Profile929;
        if(const auto* profile=FindSourceWindLobber41Timing(kind))return profile;
        if(const auto* profile=FindSourcePierceShooter41Timing(kind))return profile;
    }
    if(const auto* profile=FindFusionSource41ShooterTimingProfile(kind,"shoot"))return profile;
    if(!FusionUsesSource41Plant(kind))return nullptr;
    const FusionShooterTimingProfile* only=nullptr;
    for(const auto& profile:profiles41)if(profile.kind==kind)
    {
        if(only)return nullptr;
        only=&profile;
    }
    return only;
}

const FusionShooterTimingProfile* FindFusionSource41ShooterTimingProfile(uint16_t kind, const char* state)
{
    if (!FusionUsesSource41Plant(kind) || !state) return nullptr;
    if(kind==1004)return std::strcmp(state,"shoot")==0?&nutShooter41Timing1004:nullptr;
    if(kind==34){const auto* p=FindFusionWorldActors269Timing(kind);return p&&std::strcmp(state,p->visualState)==0?p:nullptr;}
    if(kind==1208&&std::strcmp(state,"shoot")==0)return &portalPea41Timing;
    if(const auto* profile=FindSourceWindLobber41Timing(kind))return std::strcmp(state,profile->visualState)==0?profile:nullptr;
    if(const auto* profile=FindSourcePierceShooter41Timing(kind))return std::strcmp(state,profile->visualState)==0?profile:nullptr;
    if(SourceSpruce41Kind(kind)){const auto*p=FindSourceSpruce41Timing(kind,std::strcmp(state,"shoot2")==0);return p&&std::strcmp(p->visualState,state)==0?p:nullptr;}
    if(SourceDerivedFume41Kind(kind)){const auto*p=FindSourceDerivedFume41Timing(kind,std::strcmp(state,"shoot2")==0);return p&&std::strcmp(state,p->visualState)==0?p:nullptr;}
    if(kind==908&&std::strcmp(state,puffShooter41Profile908.visualState)==0)return &puffShooter41Profile908;
    if((kind==1292||kind==1331)&&std::strcmp(state,"shoot")==0)return FindFusionShooterBatchTimingProfile(kind);
    if(kind==929&&std::strcmp(state,puffShooter41Profile929.visualState)==0)return &puffShooter41Profile929;
    if(kind==1105&&std::strcmp(state,puffShooter41Profile1105.visualState)==0)return &puffShooter41Profile1105;
    if(kind==1107&&std::strcmp(state,puffShooter41Profile1107.visualState)==0)return &puffShooter41Profile1107;
    if(kind==1152&&std::strcmp(state,puffShooter41Profile1152.visualState)==0)return &puffShooter41Profile1152;
    if(kind==1153&&std::strcmp(state,puffShooter41Profile1153.visualState)==0)return &puffShooter41Profile1153;
    if(kind==1431&&std::strcmp(state,puffShooter41Profile1431.visualState)==0)return &puffShooter41Profile1431;
    if(const auto* profile=FindSourceStar41Timing(kind))if(std::strcmp(profile->visualState,state)==0)return profile;
    if(const auto*profile=FindSourceDoomShooter41Timing(kind))if(std::strcmp(profile->visualState,state)==0)return profile;
    if(const auto*profile=FindSourceSniper41Timing(kind))if(std::strcmp(profile->visualState,state)==0)return profile;
    if(const auto* profile=FindFusionSource41LobberTiming(kind,state))return profile;
    for (const auto& profile : profiles41)
        if (profile.kind == kind && std::strcmp(profile.visualState,state) == 0) return &profile;
    return nullptr;
}

const FusionShooterTimingProfile* FindFusionShooterTimingProfile(uint16_t kind)
{
    if (const auto* profile=FindFusionSource41ShooterTimingProfile(kind)) return profile;
    if(const auto* profile=FindFusionWorldActors269Timing(kind))return profile;
    if(const auto* profile=FindFusionLastPlants269Timing(kind))return profile;
    if(const auto* profile=FindFusionWorldRemainder269Timing(kind))return profile;
    if(const auto* profile=FindFusionMorePlants269Timing(kind))return profile;
    if(const auto* profile=FindFusionRemainingLeaves269Timing(kind))return profile;
    if(const auto* profile=FindFusionRemaining269Timing(kind))return profile;
    if(const auto* profile=FindFusionSummonPlants269Timing(kind))return profile;
    if(const auto* profile=FindFusionCompanions269Timing(kind))return profile;
    if(const auto* profile=FindFusionStar269TimingProfile(kind))return profile;
    if(const auto* profile=FindFusionDoom269Timing(kind))return profile;
    if(const auto* profile=FindFusionHypno269TimingProfile(kind))return profile;
    if(const auto* profile=FindFusionWater268Timing(kind))return profile;
    if(const auto* profile=FindFusionShulk268Timing(kind))return profile;
    if(const auto* profile=FindFusionCannon268LobberTiming(kind))return profile;
    if (const auto* profile=FindFusionAction267TimingProfile(kind)) return profile;
    if (const auto* profile=FindFusionExtendedLobberTimingProfile(kind)) return profile;
    for (const auto& profile : profiles) if (profile.kind == kind) return &profile;
    if (const auto* profile = FindFusionBaseTimingProfile(kind)) return profile;
    if (const auto* profile = FindFusionShooterBatchTimingProfile(kind)) return profile;
    if (const auto* profile = FindFusionBatchTimingProfile(kind)) return profile;
    return FindFusionRecipientTimingProfile(kind);
}

const FusionShooterTimingProfile* FindFusionShooterTimingProfile(uint16_t kind, const char* state)
{
    if (FusionUsesSource41Plant(kind)) {
        if(kind==1067||kind==1068||kind==1069)return FindFusionWater268Timing(kind,state);
        if(kind==21||kind==1427)return FindFusionRecipientTimingProfile(kind,state);
        return FindFusionSource41ShooterTimingProfile(kind,state);
    }
    if(const auto* profile=FindFusionWorldActors269Timing(kind))return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(const auto* profile=FindFusionLastPlants269Timing(kind))return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(const auto* profile=FindFusionWorldRemainder269Timing(kind))return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(const auto* profile=FindFusionSummonPlants269Timing(kind))return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(const auto* profile=FindFusionCompanions269Timing(kind))return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(const auto* profile=FindFusionStar269TimingProfile(kind))
        return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(const auto* profile=FindFusionDoom269Timing(kind))
        return state&&std::strcmp(profile->visualState,state)==0?profile:nullptr;
    if(FindFusionHypno269TimingProfile(kind))return FindFusionHypno269TimingProfile(kind,state);
    if(const auto* profile=FindFusionWater268Timing(kind,state))return profile;
    if(const auto* profile=FindFusionShulk268Timing(kind))
        if(state&&std::strcmp(profile->visualState,state)==0)return profile;
    if(const auto* profile=FindFusionCannon268LobberTiming(kind,state))return profile;
    if (const auto* profile=FindFusionExtendedLobberTimingProfile(kind,state)) return profile;
    if (!state || !*state) return nullptr;
    if (const auto* profile=FindFusionAction267TimingProfile(kind))
        if(std::strcmp(profile->visualState,state)==0)return profile;
    for (const auto& profile : profiles)
        if (profile.kind == kind && profile.visualState && std::strcmp(profile.visualState,state) == 0)
            return FusionShooterTimingProfileValid(profile) ? &profile : nullptr;
    for (bool closeRange : {false,true})
        if (const auto* profile = FindFusionBatchTimingProfile(kind,closeRange))
            if (std::strcmp(profile->visualState,state) == 0) return profile;
    if (const auto* profile = FindFusionBaseTimingProfile(kind))
        if (std::strcmp(profile->visualState,state) == 0) return profile;
    if (const auto* profile = FindFusionShooterBatchTimingProfile(kind,state)) return profile;
    return FindFusionRecipientTimingProfile(kind,state);
}

bool FusionShooterTimingProfileValid(const FusionShooterTimingProfile& profile)
{
    if (!(std::isfinite(profile.attackIntervalSeconds) && profile.attackIntervalSeconds >= 0 &&
        std::isfinite(profile.clipDurationSeconds) && profile.clipDurationSeconds > 0 &&
        std::isfinite(profile.stateSpeed) && profile.stateSpeed > 0) || profile.eventClipSeconds.empty()) return false;
    double previous = 0;
    for (double event : profile.eventClipSeconds)
    {
        if (!std::isfinite(event) || event <= 0 || event < previous || event > profile.clipDurationSeconds) return false;
        previous = event;
    }
    return true;
}

bool TryGetFusionShooterInitialTicks(const FusionShooterTimingProfile& profile, float fraction, int& ticks)
{
    return InRange(fraction, .2f, .8f) && Countdown(profile, fraction, ticks);
}

bool TryGetFusionShooterCycleTicks(const FusionShooterTimingProfile& profile, float multiplier, int& ticks)
{
    return InRange(multiplier, .95f, 1.05f) && Countdown(profile, multiplier, ticks);
}

bool TryGetFusionShooterShotCounter(const FusionShooterTimingProfile& profile, float speed, int& counter)
{
    if (!FusionShooterTimingProfileValid(profile) || !InRange(speed, .9f, 1.1f)) return false;
    const double deadline = std::ceil(profile.eventClipSeconds.back() / PlaybackSpeed(profile, speed) * 100.0) + 1.0;
    if (!std::isfinite(deadline) || deadline > (std::numeric_limits<int>::max)()) return false;
    counter = static_cast<int>(deadline);
    return true;
}

bool TryGetFusionShooterEventsAtCounter(const FusionShooterTimingProfile& profile, float speed,
    int remainingCounter, int& eventCount)
{
    int initial = 0;
    if (!TryGetFusionShooterShotCounter(profile, speed, initial) || remainingCounter < 0 || remainingCounter >= initial) return false;
    int count = 0;
    for (double event : profile.eventClipSeconds)
    {
        const int deadline = EventDeadline(profile, speed, event);
        if (remainingCounter == initial - deadline) ++count;
    }
    eventCount = count;
    return true;
}

bool TryGetFusionShooterEventAtCounter(const FusionShooterTimingProfile& profile, float speed,
    int remainingCounter, std::size_t eventIndex, bool& due)
{
    int initial = 0;
    if (eventIndex >= profile.eventClipSeconds.size() ||
        !TryGetFusionShooterShotCounter(profile, speed, initial) || remainingCounter < 0 || remainingCounter >= initial) return false;
    due = remainingCounter == initial-EventDeadline(profile, speed, profile.eventClipSeconds[eventIndex]);
    return true;
}

float FusionShooterDuration(const FusionShooterTimingProfile& profile, float speed)
{
    return FusionShooterTimingProfileValid(profile) && InRange(speed, .9f, 1.1f) ?
        static_cast<float>(profile.clipDurationSeconds / PlaybackSpeed(profile, speed)) : 0.0f;
}

float FusionShooterMaximumDuration(uint16_t kind, float speed)
{
    if (FusionUsesSource41Plant(kind))
    {
        float maximum=0;
        // Include canonical source overrides that are not in the generated table.
        if(const auto* profile=FindFusionSource41ShooterTimingProfile(kind))maximum=FusionShooterDuration(*profile,speed);
        if(kind==1067||kind==1068||kind==1069)if(const auto* p=FindFusionWater268Timing(kind))maximum=FusionShooterDuration(*p,speed);
        if(kind==21||kind==1427){for(bool high:{false,true})if(const auto* p=FindFusionRecipientTimingProfile(kind,high))maximum=(std::max)(maximum,FusionShooterDuration(*p,speed));
            if(InRange(speed,.9f,1.1f))maximum=(std::max)(maximum,(kind==21?.68333334f:.6666667f)/speed);}

        if(const auto* profile=FindSourceStar41Timing(kind))maximum=FusionShooterDuration(*profile,speed);
        if(kind==1083)maximum=(std::max)(maximum,FusionShooterDuration(sourceSeaStar41MatureTiming,speed));
        for (const auto& profile:profiles41)
            if (profile.kind==kind) maximum=(std::max)(maximum,FusionShooterDuration(profile,speed));
        for (const char* state:{"shoot","shoot2"})
            if (const auto* profile=FindFusionSource41LobberTiming(kind,state))
                maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
        return maximum;
    }
    float maximum = 0;
    if(const auto* profile=FindFusionWorldActors269Timing(kind))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionLastPlants269Timing(kind))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionWorldRemainder269Timing(kind))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    for(unsigned stage=0;stage<4;++stage)if(const auto* profile=FindFusionMorePlants269Timing(kind,stage))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionRemainingLeaves269Timing(kind))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionRemaining269Timing(kind))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(kind==1175)maximum=(std::max)(maximum,FusionShooterDuration(*FindFusionRemaining269Timing(kind,true),speed));
    maximum=(std::max)(maximum,FusionSummonPlants269MaximumDuration(kind,speed));
    if(const auto* profile=FindFusionCompanions269Timing(kind))maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionStar269TimingProfile(kind))
        maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionDoom269Timing(kind))
        maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    maximum=(std::max)(maximum,FusionHypno269MaximumDuration(kind,speed));
    if(kind==934)for(const char* state:{"shoot","super"})
        maximum=(std::max)(maximum,FusionShooterDuration(*FindFusionSolar269Timing(state),speed));
    for(const char* state:{"shoot","shoot2","shoot_grown","shoot2_grown"})
        if(const auto* profile=FindFusionWater268Timing(kind,state))
            maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    if(const auto* profile=FindFusionShulk268Timing(kind))
        maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    for(const char* state:{"shoot","shoot2","shoot3"})
        if(const auto* profile=FindFusionCannon268LobberTiming(kind,state))
            maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    for(const char* state:{"shoot","shoot2","supershoot"})
        if(const auto* profile=FindFusionExtendedLobberTimingProfile(kind,state))
            maximum=(std::max)(maximum,FusionShooterDuration(*profile,speed));
    maximum = (std::max)({maximum,FusionShooterBatchMaximumDuration(kind,speed),FusionFireActionMaximumDuration(kind,speed),
        FusionAction267MaximumDuration(kind,speed),FusionUmbrellaBatchMaximumDuration(kind,speed)});
    if (const auto* profile = FindFusionBaseTimingProfile(kind)) maximum = (std::max)(maximum,FusionShooterDuration(*profile,speed));
    for (const char* state : {"shoot","shoot_loop","shoot1","attack","superskill"})
        if (const auto* profile = FindFusionShooterBatchTimingProfile(kind,state))
            maximum = (std::max)(maximum,FusionShooterDuration(*profile,speed));
    for (const auto& profile : profiles)
        if (profile.kind == kind && FusionShooterTimingProfileValid(profile))
        {
            const float duration = FusionShooterDuration(profile,speed);
            if (duration > maximum) maximum = duration;
        }
    for (bool closeRange : {false,true})
        if (const auto* profile = FindFusionBatchTimingProfile(kind,closeRange))
        {
            const float duration = FusionShooterDuration(*profile,speed);
            if (duration > maximum) maximum = duration;
        }
    for (bool airborne : {false,true})
        if (const auto* profile = FindFusionRecipientTimingProfile(kind,airborne))
        {
            const float duration = FusionShooterDuration(*profile,speed);
            if (duration > maximum) maximum = duration;
        }
    return maximum;
}
}
