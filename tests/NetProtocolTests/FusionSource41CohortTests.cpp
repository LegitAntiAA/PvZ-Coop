#include "FusionSource41CohortTests.h"
#include "../../Lawn/Fusion/FusionCatalog.h"
#include "../../Lawn/Fusion/FusionShooterTiming.h"
#include "../../Lawn/Fusion/FusionProducerRules.h"
#include "../../Lawn/Fusion/FusionFireRules.h"
#include "../../Lawn/Fusion/FusionStraightProjectileRules.h"
#include "../../Lawn/Fusion/FusionBatchActionRules.h"
#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include <cstdio>
#include <cstring>
#include <limits>
#include <initializer_list>
FusionSource41CohortTestResult RunFusionSource41CohortTests()
{
    using namespace LawnFusion;
    FusionSource41CohortTestResult result;
    auto check=[&](bool value,int line){++result.mChecks;if(!value){++result.mFailures;std::printf("Source41 cohort failure line=%d\n",line);}};
#define CHECK41(value) check(!!(value),__LINE__)
    constexpr uint16_t ids[]={0,6,7,9,14,19,1000,1017,1018,1019,1020,1023,1024,1025,1026,1032,1034,1035,1037,1038,1042,1046,1058};
    for(auto kind:ids)
    {
        CHECK41(FusionUsesSource41Plant(kind));
        const auto* profile=FindFusionSource41ShooterTimingProfile(kind);
        CHECK41(profile&&FusionShooterTimingProfileValid(*profile)&&profile->muzzleNodePath&&*profile->muzzleNodePath);
        CHECK41(profile==FindFusionShooterTimingProfile(kind));
    }
    CHECK41(!FusionUsesSource41Plant(934)&&!FusionUsesSource41Plant(1005)&&!FusionUsesSource41Plant(1047));
    CHECK41(!FindFusionSource41ShooterTimingProfile(1005));
    const auto* adaptive=FindFusionSource41ShooterTimingProfile(1025,"shoot1");
    CHECK41(adaptive&&adaptive->projectileKind==0xffff&&adaptive->eventClipSeconds.size()==1);
    CHECK41(!FindFusionSource41ShooterTimingProfile(1025,"shoot_unknown"));
    CHECK41(FindFusionShooterTimingProfile(1019)->attackIntervalSeconds==2.25f);
    CHECK41(FindFusionShooterTimingProfile(1042)->stateSpeed==3);
    CHECK41(FindFusionShooterTimingProfile(1042)->speedParameterActive);
    CHECK41(!std::strcmp(FindFusionShooterTimingProfile(1032)->muzzleNodePath,"GatlingPea_head/Shoot"));
    CHECK41(!std::strcmp(FindFusionShooterTimingProfile(14)->muzzleNodePath,"headPos2/Shoot"));
    uint32_t count=0;
    for(int shot=1;shot<=12;++shot)
    {int sun=-1;CHECK41(TryAdvanceFusionPeaSunSource41Shot(count,count,sun));CHECK41(count==uint32_t(shot%3));CHECK41(sun==(shot%3?0:5));}
    uint32_t next=999;int sun=999;
    CHECK41(!TryAdvanceFusionPeaSunSource41Shot(3,next,sun)&&next==999&&sun==999);
    CHECK41(!TryAdvanceFusionPeaSunSource41Shot((std::numeric_limits<uint32_t>::max)(),next,sun)&&next==999&&sun==999);
    for(uint16_t kind:{uint16_t(1000),uint16_t(1055)})
    {
        for(uint32_t count=0;count<3;++count)CHECK41(FusionBatchPlantStateValid(kind,count,0,0,0,true));
        CHECK41(!FusionBatchPlantStateValid(kind,3,0,0,0,true));
        CHECK41(!FusionBatchPlantStateValid(kind,1,0,0,0,false));
        CHECK41(!FusionBatchPlantStateValid(kind,1,1,0,0,true));
    }
    float step=999;
    CHECK41(TryGetFusionSource41ThreeStep(100,0,6,step)&&step==6);
    CHECK41(TryGetFusionSource41ThreeStep(100,200,6,step)&&step==-6);
    CHECK41(TryGetFusionSource41ThreeStep(100,100,6,step)&&step==0);
    step=999;
    CHECK41(!TryGetFusionSource41ThreeStep(100,0,0,step)&&step==999);
    CHECK41(!TryGetFusionSource41ThreeStep((std::numeric_limits<float>::infinity)(),0,6,step)&&step==999);
    for(int damage:{20,40}) CHECK41(FusionStraightProjectileMetadataValid(0,PROJECTILE_PEA,damage,0));
    for(int damage:{40,60}) CHECK41(FusionStraightProjectileMetadataValid(1,PROJECTILE_PEA,damage,0));
    for(int damage:{19,21,39,41,59,61})CHECK41(!FusionStraightProjectileMetadataValid(1,PROJECTILE_PEA,damage,0));
    CHECK41(FusionBatchProjectileMetadataValid(9,30,0,0,0,MOTION_STRAIGHT));
    CHECK41(FusionBatchProjectileMetadataValid(13,40,0,0,6,MOTION_STRAIGHT));
    CHECK41(!FusionBatchProjectileMetadataValid(13,40,0,0,7,MOTION_STRAIGHT));
    struct Vector {uint16_t torch,kind;int damage,sun;uint8_t fire;uint16_t outKind;int outDamage,outSun;uint8_t outFire;};
    const Vector vectors[]={
        {18,0,20,0,0,0,40,0,1},{18,0,40,0,0,0,60,0,1},
        {1053,0,20,0,0,0,50,0,2},{1053,0,40,0,0,0,70,0,2},{1053,0,40,0,1,0,70,0,2},
        {1052,0,40,0,0,0,80,0,3},{1052,0,70,0,2,0,110,0,3},
        {1052,1,40,0,0,105,160,0,1},{1052,1,60,0,0,105,240,0,1},
        {1052,8,30,0,0,109,120,0,0},{1052,8,30,5,0,109,120,15,0},{1052,8,100,5,0,109,400,15,0},
        {1052,11,80,0,0,108,320,0,0},{1182,0,40,0,0,15,40,0,0},
        {1182,15,20,0,0,97,40,0,0},{1182,15,40,0,0,97,80,0,0},{1182,0,70,0,2,0,20,0,0},
        {1055,0,20,0,0,0,40,0,1},{1055,0,40,0,0,0,60,0,1},
        {902,0,20,0,0,0,50,0,3},{902,0,40,0,1,0,70,0,3},{902,0,70,0,2,0,110,0,3},
        {902,1,60,0,0,105,240,0,1},{902,8,100,5,0,109,400,15,0}};
    for(const auto& v:vectors)
    {
        FusionTorchConversion plan;
        CHECK41(TryResolveFusionTorchConversion(v.torch,v.kind,v.damage,v.sun,v.fire,0,true,false,MOTION_STRAIGHT,0,0,31,91,plan,false,true));
        CHECK41(plan.source41&&plan.replace&&plan.kind==v.outKind&&plan.damage==v.outDamage&&plan.sunOnHit==v.outSun&&plan.fireState==v.outFire);
        CHECK41(FusionFireProjectileMetadataValid(plan.kind,plan.damage,plan.sunOnHit,plan.fireState,31,91,plan.fireState?PROJECTILE_FIREBALL:PROJECTILE_PEA));
    }
    FusionTorchConversion legacy;
    FusionTorchConversion returning;
    CHECK41(TryResolveFusionTorchConversion(1052,1,40,0,0,1,true,false,MOTION_BACKWARDS,0,0,31,91,returning,false,true));
    CHECK41(returning.kind==105&&returning.damage==160);
    NativeProjectileData converted;converted.kind=105;converted.damage=160;converted.fireState=1;
    converted.lastTorchId=31;converted.lastTorchToken=91;converted.specialType=1;
    CHECK41(NativeProjectileMetadataValid(converted,PROJECTILE_FIREBALL,MOTION_BACKWARDS));
    CHECK41(!NativeProjectileMetadataValid(converted,PROJECTILE_FIREBALL,MOTION_STRAIGHT));
    converted.specialType=2;
    CHECK41(NativeProjectileMetadataValid(converted,PROJECTILE_FIREBALL,MOTION_STRAIGHT));
    converted.specialType=kFusionThreeUpper;
    CHECK41(NativeProjectileMetadataMotion(converted)==MOTION_THREEPEATER);
    CHECK41(NativeProjectileMetadataValid(converted,PROJECTILE_FIREBALL,MOTION_THREEPEATER));
    CHECK41(!NativeProjectileMetadataValid(converted,PROJECTILE_FIREBALL,MOTION_BACKWARDS));
    CHECK41(TryResolveFusionTorchConversion(1052,0,20,0,0,0,true,false,MOTION_STRAIGHT,0,0,31,91,legacy,false,false));
    CHECK41(!legacy.source41&&legacy.damage==80&&legacy.fireState==3);
    CHECK41(TryResolveFusionTorchConversion(1052,1,60,0,0,0,true,false,MOTION_STRAIGHT,0,0,31,91,legacy,false,false));
    CHECK41(!legacy.source41&&legacy.kind==1&&legacy.damage==120);
    CHECK41(TryResolveFusionTorchConversion(1052,8,100,5,0,0,true,false,MOTION_STRAIGHT,0,0,31,91,legacy,false,false));
    CHECK41(!legacy.source41&&legacy.kind==8&&legacy.damage==400&&legacy.sunOnHit==25);
    FusionTorchConversion unchanged;unchanged.damage=123456;
    const auto sentinel=unchanged;
    CHECK41(!TryResolveFusionTorchConversion(1052,1,41,0,0,0,true,false,MOTION_STRAIGHT,0,0,31,91,unchanged,false,true)&&unchanged==sentinel);
    CHECK41(!TryResolveFusionTorchConversion(1052,0,40,0,0,255,true,false,MOTION_STRAIGHT,0,0,31,91,unchanged,false,true)&&unchanged==sentinel);
    CHECK41(!TryResolveFusionTorchConversion(1052,0,40,0,0,0,false,false,MOTION_STRAIGHT,0,0,31,91,unchanged,false,true)&&unchanged==sentinel);
    CHECK41(!TryResolveFusionTorchConversion(1052,0,40,0,0,0,true,true,MOTION_STRAIGHT,0,0,31,91,unchanged,false,true)&&unchanged==sentinel);
    CHECK41(!TryResolveFusionTorchConversion(1052,0,40,0,0,0,true,false,MOTION_STRAIGHT,31,91,31,91,unchanged,false,true)&&unchanged==sentinel);
#undef CHECK41
    return result;
}
