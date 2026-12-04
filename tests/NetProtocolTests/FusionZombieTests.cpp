#include "FusionZombieTests.h"
#include "../../Lawn/Fusion/FusionZombieRules.h"
#include <bit>
#include <cmath>
#include <cstdio>
#include <initializer_list>
#include <limits>
#include <utility>

namespace
{
FusionZombieTestResult result;
void Check(bool value,int line)
{ ++result.mChecks; if(!value){++result.mFailures;std::printf("    SourceZombie check failed line=%d\n",line);} }
#define CHECK(value) Check(!!(value),__LINE__)
}

FusionZombieTestResult RunFusionZombieTests()
{
    using namespace LawnFusion;
    result={};
    std::printf("[ RUN      ] Fusion.SourceZombieOrdinaryRuleFoundation\n");
    const float nan=(std::numeric_limits<float>::quiet_NaN)(),inf=(std::numeric_limits<float>::infinity)();
    const FusionZombieSpawn sentinel{65000,77,88,99,111,1.25f,true};
    for(uint16_t kind:{uint16_t(0),uint16_t(2)})
    {
        const auto* profile=FindFusionZombieProfile(kind);
        CHECK(profile && profile->maxHealth==270 && profile->firstArmor==(kind==2?370:0) && profile->secondArmor==0 && profile->biteDamage==50);
        FusionZombieSpawn spawn=sentinel;
        for(float speed:{.9f,1.f,1.35f,std::nextafter(1.35f,2.f),1.8f})
        {CHECK(TryPrepareFusionZombieSpawn(kind,2,speed,spawn) && spawn.kind==kind && spawn.maxHealth==270 && spawn.firstArmor==(kind==2?370:0) && spawn.biteDamage==50 && spawn.originSpeed==speed && spawn.walk2==(speed>1.35f));}
        for(float speed:{std::nextafter(.9f,0.f),std::nextafter(1.8f,2.f),-1.f,nan,inf})
        {spawn=sentinel;CHECK(!TryPrepareFusionZombieSpawn(kind,2,speed,spawn) && spawn==sentinel);}
        for(int preset:{0,1,3,4,5,10})
        {spawn=sentinel;CHECK(!TryPrepareFusionZombieSpawn(kind,preset,1.f,spawn) && spawn==sentinel);}
        for(int mask=0;mask<16;++mask)
        {
            float factor=77;const bool cold=mask&1,freeze=mask&2,butter=mask&4,garlic=mask&8;
            CHECK(TryGetFusionZombieStatusSpeedFactor(kind,cold,freeze,butter,garlic,factor) && factor==(freeze||butter||garlic?0.f:cold?.5f:1.f));
        }
        uint32_t events=77;const float first=.33333334f,second=1.1f,end=1.35f;
        CHECK(TryCountFusionZombieAttackEvents(kind,{0,0},{0,std::nextafter(first,0.f)},events) && events==0);
        CHECK(TryCountFusionZombieAttackEvents(kind,{0,std::nextafter(first,0.f)},{0,first},events) && events==1);
        CHECK(TryCountFusionZombieAttackEvents(kind,{0,first},{0,first},events) && events==0);
        CHECK(TryCountFusionZombieAttackEvents(kind,{0,first},{0,second},events) && events==1);
        CHECK(TryCountFusionZombieAttackEvents(kind,{0,second},{0,end},events) && events==0);
        CHECK(TryCountFusionZombieAttackEvents(kind,{0,0},{0,end},events) && events==2);
        CHECK(TryCountFusionZombieAttackEvents(kind,{3,second},{4,first},events) && events==1);
        CHECK(TryCountFusionZombieAttackEvents(kind,{3,end},{4,0},events) && events==0);
        CHECK(TryCountFusionZombieAttackEvents(kind,{3,0},{6,end},events) && events==8);
        CHECK(TryCountFusionZombieAttackEvents(kind,{9,.2f},{9,.2f},events) && events==0);
        for(auto position:{FusionZombieClipPosition{0,-.1f},FusionZombieClipPosition{0,nan},FusionZombieClipPosition{0,inf},FusionZombieClipPosition{0,std::nextafter(end,2.f)}})
        {events=77;CHECK(!TryCountFusionZombieAttackEvents(kind,{0,0},position,events) && events==77);events=77;CHECK(!TryCountFusionZombieAttackEvents(kind,position,{1,0},events) && events==77);}
        events=77;CHECK(!TryCountFusionZombieAttackEvents(kind,{2,.5f},{2,.4f},events) && events==77);
        CHECK(!TryCountFusionZombieAttackEvents(kind,{2,0},{1,end},events) && events==77);
        CHECK(!TryCountFusionZombieAttackEvents(kind,{0,0},{(std::numeric_limits<uint32_t>::max)(),end},events) && events==77);
        CHECK(TryCountFusionZombieAttackEvents(kind,{(std::numeric_limits<uint32_t>::max)(),0},{(std::numeric_limits<uint32_t>::max)(),end},events) && events==2);

        FusionZombieHealthStep step{77,88,true};
        CHECK(TryStepFusionZombieHealth(kind,270,270,true,0,1,step) && step.health==270 && !step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,step.health,270,true,1,2,step) && step.health==269 && step.integerHealthProjection==269 && !step.deathDue);
        float remaining=77;int mirror=88;
        CHECK(TryApplyFusionZombieBodyDamage(kind,step.health,50,remaining,mirror) && remaining==219 && mirror==219);
        CHECK(TryStepFusionZombieHealth(kind,remaining,270,true,2,4,step) && step.health==218 && !step.deathDue);
        // Source270 threshold is integer division, including nonmultiple500.
        struct DrainGolden {int maximum,after;};
        for(const auto golden:{DrainGolden{1,0},DrainGolden{269,268},DrainGolden{270,269},
            DrainGolden{500,499},DrainGolden{539,538},DrainGolden{540,538},DrainGolden{300000,298889}})
            CHECK(TryStepFusionZombieHealth(kind,float(golden.maximum),golden.maximum,true,0,2,step) &&
                step.health==golden.after && step.integerHealthProjection==golden.after && step.deathDue==(golden.after<1));
        // Global board phase is retained across actor birth and zero-tick pauses.
        CHECK(TryStepFusionZombieHealth(kind,500,500,true,37,37,step) && step.health==500 && !step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,500,500,true,37,38,step) && step.health==499 && !step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,step.health,500,true,38,39,step) && step.health==499 && !step.deathDue);
        for(const auto golden:{DrainGolden{500,450},DrainGolden{300000,244450}})
        {
            const int maximum=golden.maximum;
            FusionZombieHealthStep whole;
            CHECK(TryStepFusionZombieHealth(kind,float(maximum),maximum,true,0,100,whole) &&
                whole.health==golden.after && !whole.deathDue);
            float partitioned=float(maximum);
            for(int tick=1;tick<=100;++tick)
            {
                CHECK(TryStepFusionZombieHealth(kind,partitioned,maximum,true,tick-1,tick,step) && !step.deathDue);
                partitioned=step.health;
            }
            CHECK(step==whole);
            CHECK(TryStepFusionZombieHealth(kind,float(maximum),maximum,false,0,100,step) &&
                step.health==maximum && step.integerHealthProjection==maximum && !step.deathDue);
        }
        // Death follows this callback's decay, with no extra100Hz update delay.
        CHECK(TryStepFusionZombieHealth(kind,1,270,true,0,1,step) && step.health==1 && !step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,step.health,270,true,1,2,step) && step.health==0 && step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,1,300000,true,0,2,step) && step.health==-1110 && step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,1.1f,270,true,0,2,step) && step.health>0 && step.health<1 && step.integerHealthProjection==0 && step.deathDue);
        FusionZombieHealthStep terminal;
        CHECK(TryStepFusionZombieHealth(kind,2,270,true,0,20,terminal) && terminal.health==0 && terminal.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,2,270,true,0,2,step) && step.health==1 && !step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,step.health,270,true,2,4,step) && step==terminal);
        CHECK(TryStepFusionZombieHealth(kind,0,270,true,0,2,step) && step.health==-1 && step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,1,270,false,0,2,step) && step.health==1 && !step.deathDue);
        // Ordinary Update0x180713FA0 checks HP<1 even without a FixedUpdate.
        CHECK(TryStepFusionZombieHealth(kind,0,270,false,0,1,step) && step.health==0 && step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,std::nextafter(1.f,0.f),270,false,0,0,step) && step.integerHealthProjection==0 && step.deathDue);
        CHECK(TryStepFusionZombieHealth(kind,-.1f,270,false,0,0,step) && step.health==-.1f && step.deathDue);
        const FusionZombieHealthStep preserved{77,88,true};
        for(float health:{nan,inf,-inf,2147483648.f})
        {step=preserved;CHECK(!TryStepFusionZombieHealth(kind,health,270,true,0,2,step) && step==preserved);remaining=77;mirror=88;CHECK(!TryApplyFusionZombieBodyDamage(kind,health,1,remaining,mirror) && remaining==77 && mirror==88);}
        for(const auto span:{std::pair<int64_t,int64_t>{-1,0},std::pair<int64_t,int64_t>{0,-1},std::pair<int64_t,int64_t>{2,1}})
        {step=preserved;CHECK(!TryStepFusionZombieHealth(kind,270,270,true,span.first,span.second,step) && step==preserved);}
        step=preserved;CHECK(!TryStepFusionZombieHealth(kind,270,0,true,0,2,step) && step==preserved);
        CHECK(!TryStepFusionZombieHealth(kind,270,-270,true,0,2,step) && step==preserved);
        CHECK(!TryStepFusionZombieHealth(kind,-2147483648.f,270,true,0,2,step) && step==preserved);
        remaining=77;mirror=88;CHECK(!TryApplyFusionZombieBodyDamage(kind,270,-1,remaining,mirror) && remaining==77 && mirror==88);
        CHECK(!TryApplyFusionZombieBodyDamage(kind,-2147483648.f,256,remaining,mirror) && remaining==77 && mirror==88);
        CHECK(TryApplyFusionZombieBodyDamage(kind,-2147483648.f,1,remaining,mirror) && remaining==-2147483648.f && mirror==(std::numeric_limits<int>::min)());

        float arm=77,head=88;
        CHECK(TryGetFusionZombieLimbThresholds(kind,270,arm,head) &&
            std::bit_cast<uint32_t>(arm)==0x43340000U && std::bit_cast<uint32_t>(head)==0x42b40000U);
        CHECK(179.9f<arm && !(std::ceil(179.9f)<arm) && 89.9f<head && !(std::ceil(89.9f)<head));
        CHECK(std::nextafter(arm,0.f)<arm && !(arm<arm) && !(std::nextafter(arm,inf)<arm));
        CHECK(std::nextafter(head,0.f)<head && !(head<head) && !(std::nextafter(head,inf)<head));
        CHECK(TryGetFusionZombieLimbThresholds(kind,271,arm,head) &&
            std::bit_cast<uint32_t>(arm)==0x4334aaabU && std::bit_cast<uint32_t>(head)==0x42b4aaabU);
        // Integer floor thresholds and a ceil liveness mirror both miss these.
        CHECK(180.5f<arm && !(180.5f<static_cast<float>(2*271/3)) && !(std::ceil(180.5f)<arm));
        CHECK(90.2f<head && !(90.2f<static_cast<float>(271/3)) && !(std::ceil(90.2f)<head));
        CHECK(std::nextafter(arm,0.f)<arm && !(arm<arm) && !(std::nextafter(arm,inf)<arm));
        CHECK(std::nextafter(head,0.f)<head && !(head<head) && !(std::nextafter(head,inf)<head));
        struct LimbGolden { int maximum; uint32_t armBits,headBits; };
        for (const auto& golden:{LimbGolden{1,0x3f2aaaabU,0x3eaaaaabU},
            LimbGolden{3,0x40000000U,0x3f800000U},
            LimbGolden{1073741823,0x4e2aaaabU,0x4daaaaabU},
            LimbGolden{1073741824,0xce2aaaabU,0x4daaaaabU},
            LimbGolden{(std::numeric_limits<int>::max)(),0xbf2aaaabU,0x4e2aaaabU}})
            CHECK(TryGetFusionZombieLimbThresholds(kind,golden.maximum,arm,head) &&
                std::bit_cast<uint32_t>(arm)==golden.armBits && std::bit_cast<uint32_t>(head)==golden.headBits);
        for(int maximum:{0,-1,(std::numeric_limits<int>::min)()})
        { arm=77;head=88;CHECK(!TryGetFusionZombieLimbThresholds(kind,maximum,arm,head) && arm==77 && head==88); }

        FusionZombieShrinkHealth shrink{77,88,99};
        CHECK(TryShrinkFusionZombieHealth(kind,270,270,shrink) && shrink.health==135 && shrink.maximumHealth==135 && shrink.livenessHealth==135);
        CHECK(TryShrinkFusionZombieHealth(kind,271,271,shrink) && shrink.health==135.5f && shrink.maximumHealth==135 && shrink.livenessHealth==136);
        CHECK(FusionZombieHealthFitsMaximum(shrink.health,shrink.maximumHealth));
        CHECK(TryShrinkFusionZombieHealth(kind,277,277,shrink) && shrink.health==138.5f && shrink.maximumHealth==138 && shrink.livenessHealth==139);
        CHECK(TryShrinkFusionZombieHealth(kind,269.75f,270,shrink) && shrink.health==134.875f && shrink.maximumHealth==135 && shrink.livenessHealth==135);
        CHECK(TryShrinkFusionZombieHealth(kind,135.5f,135,shrink) && shrink.health==67.75f && shrink.maximumHealth==67 && shrink.livenessHealth==68);
        CHECK(TryShrinkFusionZombieHealth(kind,1,1,shrink) && shrink.health==.5f && shrink.maximumHealth==0 && shrink.livenessHealth==1);
        CHECK(TryStepFusionZombieHealth(kind,shrink.health,shrink.maximumHealth,false,0,0,step) && step.deathDue);
        CHECK(TryShrinkFusionZombieHealth(kind,-.1f,270,shrink) && shrink.health==-.1f && shrink.maximumHealth==270 && shrink.livenessHealth==1);
        CHECK(FusionZombieHealthFitsMaximum(std::nextafter(136.f,0.f),135));
        CHECK(!FusionZombieHealthFitsMaximum(136,135) && !FusionZombieHealthFitsMaximum(0,-1));
        CHECK(FusionZombieHealthFitsMaximum(.5f,0) && !FusionZombieHealthFitsMaximum(1,0));
        const FusionZombieShrinkHealth savedShrink{77,88,99};
        for(float health:{nan,inf,-inf,271.f})
        {shrink=savedShrink;CHECK(!TryShrinkFusionZombieHealth(kind,health,270,shrink) && shrink==savedShrink);}
        shrink=savedShrink;CHECK(!TryShrinkFusionZombieHealth(kind,1,-1,shrink) && shrink==savedShrink);
    }
    CHECK(FindFusionZombieProfile(4)&&FindFusionZombieProfile(4)->firstArmor==1100);
    CHECK(FindFusionZombieProfile(8)&&FindFusionZombieProfile(8)->secondArmor==1100);
    CHECK(FindFusionZombieProfile(11)&&FindFusionZombieProfile(11)->waterOnly);
    CHECK(FindFusionZombieProfile(41)&&FindFusionZombieProfile(41)->noAttack);
    CHECK(FindFusionZombieProfile(1)&&FindFusionZombieProfile(1)->maxHealth==270);
    FusionZombieSpawn flagSpawn=sentinel;
    CHECK(TryPrepareFusionZombieSpawn(1,2,1.f,flagSpawn)&&flagSpawn.kind==1&&flagSpawn.biteDamage==50);
    // Source4.1 GatlingPeaZombie130 is admitted: the loader binds PeaShooterZ
    // and its own ZombieData specifies500 HP, no armor and50 bite damage.
    const auto* gatling=FindFusionZombieProfile(130);
    CHECK(gatling&&gatling->maxHealth==500&&gatling->firstArmor==0&&gatling->secondArmor==0&&gatling->biteDamage==50);
    FusionZombieSpawn gatlingSpawn=sentinel;
    CHECK(TryPrepareFusionZombieSpawn(130,2,1.f,gatlingSpawn)&&gatlingSpawn.kind==130&&gatlingSpawn.maxHealth==500&&gatlingSpawn.biteDamage==50);
    for(uint16_t kind:{uint16_t(65000),uint16_t(65535)})
    {
        CHECK(!FindFusionZombieProfile(kind));FusionZombieSpawn spawn=sentinel;CHECK(!TryPrepareFusionZombieSpawn(kind,2,1.f,spawn) && spawn==sentinel);
        float factor=77;CHECK(!TryGetFusionZombieStatusSpeedFactor(kind,true,false,false,false,factor) && factor==77);
        uint32_t events=77;CHECK(!TryCountFusionZombieAttackEvents(kind,{0,0},{0,1.35f},events) && events==77);
        FusionZombieHealthStep step{77,88,true};const auto saved=step;CHECK(!TryStepFusionZombieHealth(kind,270,270,true,0,2,step) && step==saved);
        float remaining=77;int mirror=88;CHECK(!TryApplyFusionZombieBodyDamage(kind,270,50,remaining,mirror) && remaining==77 && mirror==88);
        float arm=77,head=88;CHECK(!TryGetFusionZombieLimbThresholds(kind,270,arm,head) && arm==77 && head==88);
        FusionZombieShrinkHealth shrink{77,88,99};const auto savedShrink=shrink;
        CHECK(!TryShrinkFusionZombieHealth(kind,270,270,shrink) && shrink==savedShrink);
    }
    std::printf("[ %s ] Fusion.SourceZombieOrdinaryRuleFoundation checks=%d failures=%d\n",result.mFailures?"FAILED":"OK",result.mChecks,result.mFailures);
    return result;
}
