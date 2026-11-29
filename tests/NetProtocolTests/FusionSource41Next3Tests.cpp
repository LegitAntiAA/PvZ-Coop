#include "FusionSource41Next3Tests.h"
#include "../../Lawn/Fusion/FusionStraightProjectileRules.h"
#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include <cmath>
#include <climits>
#include <cstdio>
namespace {
FusionSource41Next3TestResult result;
void Check(bool ok,int line){++result.mChecks;if(!ok){++result.mFailures;std::printf("    Source41Next3 check failed line=%d\n",line);}}
#define CHECK(value) Check(!!(value),__LINE__)
}
FusionSource41Next3TestResult RunFusionSource41Next3Tests()
{
    using namespace LawnFusion;result={};
    // Independent source50Hz FixedUpdate float accumulator and remaining count.
    // Both birth phases, including native first-update birth=-1, must match.
    for(int birth=-1;birth<=7;++birth)
    {
        float timer=.3f;unsigned remaining=5,emitted=0;
        for(int age=1;age<=2000;++age)
        {
            const int tick=birth+age;if(tick<0)continue;
            bool source=false;unsigned expected=0;
            if(!(tick&1)&&remaining)
            {
                timer=timer+.02f;
                if(timer>=.5f){source=true;expected=5-remaining;timer=0;--remaining;++emitted;}
            }
            unsigned actual=99;const bool due=TryGetFusionSource41StarBurst(tick,age,actual);
            CHECK(due==source);CHECK(due?actual==expected:actual==99);
        }
        CHECK(emitted==5&&remaining==0);
    }
    unsigned unchanged=99;
    CHECK(!TryGetFusionSource41StarBurst(-1,1,unchanged)&&unchanged==99);
    CHECK(!TryGetFusionSource41StarBurst(0,-1,unchanged)&&unchanged==99);
    CHECK(!TryGetFusionSource41StarBurst(INT_MAX,20,unchanged)&&unchanged==99);
    CHECK(!TryGetFusionSource41StarBurst(0,INT_MAX,unchanged)&&unchanged==99);
    float angle=123;
    CHECK(!TryGetFusionSource41StarBurstAngle(5,angle)&&angle==123);
    for(unsigned ray=0;ray<5;++ray)
    {
        CHECK(TryGetFusionSource41StarBurstAngle(ray,angle));
        CHECK(angle==float(-36+72*int(ray))*.017453292f);
    }
    // Dormant actor gates must control the same metadata and profile boundary.
    for(const auto kind:{uint16_t(175),uint16_t(227)})
    {
        NativeProjectileData p;p.kind=kind;p.damage=kind==175?30:20;
        const bool active=FusionSource41SharedProjectile(kind);
        CHECK(bool(FindFusionStraightProjectileProfile(kind))==active);
        CHECK(NativeProjectileMetadataValid(p,PROJECTILE_PEA,MOTION_STRAIGHT)==active);
        p.damage++;CHECK(!NativeProjectileMetadataValid(p,PROJECTILE_PEA,MOTION_STRAIGHT));
        p.damage--;p.specialType=7;CHECK(!NativeProjectileMetadataValid(p,PROJECTILE_PEA,MOTION_STRAIGHT));
        p.specialType=0;p.isZombieBullet=true;CHECK(!NativeProjectileMetadataValid(p,PROJECTILE_PEA,MOTION_STRAIGHT));
    }
    std::printf("[ %s ] Fusion.Source41.Next3 checks=%d failures=%d\n",result.mFailures?"  FAILED  ":"       OK ",result.mChecks,result.mFailures);
    return result;
}
