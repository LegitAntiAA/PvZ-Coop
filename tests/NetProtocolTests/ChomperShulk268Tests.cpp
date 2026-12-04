#include "ChomperShulk268Tests.h"
#include "../../Lawn/Fusion/FusionChomper268Rules.h"
#include "../../Lawn/Fusion/FusionShulk268Rules.h"
#include "../../Lawn/Fusion/FusionBasePlantRules.h"
#include "../../Lawn/Fusion/FusionRollingProjectileRules.h"
#include <cstdio>
#include <array>
#include "../../Lawn/Fusion/FusionMiasmaRootShapes41.h"
#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include <cmath>
#include <limits>
#include <initializer_list>
ChomperShulk268TestResult RunChomperShulk268Tests()
{
    using namespace LawnFusion;ChomperShulk268TestResult r;
#define CHECK(...) do{++r.mChecks;if(!(__VA_ARGS__)){++r.mFailures;std::printf("ChomperShulk268:%d %s\n",__LINE__,#__VA_ARGS__);}}while(0)
    FusionStrongChomperBite b;
    CHECK(TryPlanFusionStrongChomperBite(1013,500,false,0,true,0,b)&&b.sourceDamage==500&&b.recovery==400&&b.nextShotKind==6&&!b.rechargeTicks);
    CHECK(TryPlanFusionStrongChomperBite(1013,501,false,0,true,4,b)&&b.sourceDamage==1000000&&b.recovery==1000000&&b.nextShotKind==4&&b.rechargeTicks==4000);
    CHECK(TryPlanFusionStrongChomperBite(1013,100,true,1,false,5,b)&&b.sourceDamage==200&&b.recovery==200&&b.nextShotKind==5&&!b.rechargeTicks);
    CHECK(!TryPlanFusionStrongChomperBite(1013,501,false,0,true,6,b));
    for(uint16_t k:{903,921})
    {
        CHECK(TryPlanFusionStrongChomperBite(k,1999,true,1,false,0,b)&&b.sourceDamage==1000000&&b.recovery==8000);
        CHECK(TryPlanFusionStrongChomperBite(k,2000,true,1,false,0,b)&&b.sourceDamage==1000&&b.recovery==1000);
        int hp=0,damage=0;CHECK(TryCapFusionStrongChomperDamage(k,9000,damage)&&damage==2666);
        CHECK(TryCapFusionStrongChomperHealth(k,1000000,hp)&&hp==32000);
        CHECK(TryDecayFusionStrongChomperHealth(k,8001,hp)&&hp==8000);
        CHECK(TryDecayFusionStrongChomperHealth(k,10000,hp)&&hp==9200);
    }
    int hp=0,damage=0;CHECK(TryCapFusionStrongChomperDamage(1013,2000,damage)&&damage==1333);
    CHECK(TryDecayFusionStrongChomperHealth(1013,8000,hp)&&hp==7800);
    CHECK(TryCapFusionStrongChomperHealth(1013,20000,hp)&&hp==16000);
    uint8_t stage=0;CHECK(TryAdvanceFusionStrongChomperStage(1013,1333,1,stage)&&stage==1);
    CHECK(TryAdvanceFusionStrongChomperStage(1013,2666,2,stage)&&stage==2);
    uint16_t projectile=0;uint8_t way=0;CHECK(TryGetFusionStrongChomperShot(1013,6,projectile,way,damage)&&projectile==6&&way==1&&damage==80);
    CHECK(!TryGetFusionStrongChomperShot(1013,0,projectile,way,damage));
    CHECK(TryGetFusionStrongChomperShot(921,0,projectile,way,damage)&&projectile==89&&way==0&&damage==300);
    CHECK(!TryPlanFusionStrongChomperBite(1013,std::numeric_limits<float>::quiet_NaN(),false,0,false,0,b));
    for(float speed:{.9f,1.f,1.1f})
    {int ticks=0;CHECK(TryGetFusionStrongChomperBiteTicks(speed,ticks));int bites=0,shots=0;for(int t=ticks;t>=0;--t){bites+=FusionStrongChomperEventDue(speed,t,false);shots+=FusionStrongChomperEventDue(speed,t,true);}CHECK(bites==1&&shots==1);}
    for(int s=0;s<=24;++s)
    {
        const bool chomper=s!=1&&s!=7&&s!=10&&s!=12&&s!=16&&s<20;
        const bool shulk=chomper&&s!=3&&s!=9;
        CHECK(FusionStrongChomperTarget(s,0,false,false,true)==chomper);
        CHECK(FusionShulk268Target(s,0,false,true,true)==shulk);
        CHECK(!FusionStrongChomperTarget(s,1,false,false,true));
        CHECK(!FusionShulk268Target(s,0,true,true,true));
    }
    int ticks=0;CHECK(TryGetFusionShulk268PhaseTicks(33,1,ticks)&&ticks==63);
    CHECK(TryGetFusionStrongChomperBiteTicks(1,ticks)&&ticks==175);
    CHECK(TryGetFusionShulk268PhaseTicks(1177,1,ticks)&&ticks==64);
    CHECK(TryGetFusionShulk268PhaseTicks(1177,3,ticks)&&ticks==24);
    CHECK(TryGetFusionShulk268PhaseTicks(1177,4,ticks)&&ticks==25);
    CHECK(FusionShulk268StateValid(33,0,0,0,4));CHECK(!FusionShulk268StateValid(33,1,0,1,2));
    const auto* timing=FindFusionShulk268Timing(1177);CHECK(timing&&FusionShooterTimingProfileValid(*timing)&&!timing->speedParameterActive&&timing->eventClipSeconds.size()==1);
    float vx=0,vy=0;CHECK(TryStepFusionShulk268Steering(-2,1,1,0,true,vx,vy));
    CHECK(vx<0&&vy>0&&std::abs(std::hypot(vx,vy)-8)<1e-6); // Smooth turning, not instantaneous homing/gravity.
    float straightX=0,straightY=0;CHECK(TryStepFusionShulk268Steering(1,0,1,0,false,straightX,straightY)&&straightX==8&&straightY==0);
    CHECK(FusionChomper268ProjectileMetadataValid(94,10,16));CHECK(FusionChomper268ProjectileMetadataValid(94,10,2));
    CHECK(!FusionChomper268ProjectileMetadataValid(94,10,6));CHECK(!FusionChomper268ProjectileMetadataValid(94,20,16));
    FusionRollingRect roll;CHECK(TryMakeFusionRollingRect(6,100,200,roll)&&std::abs(roll.width-.537*kFusionRollingPixelsX)<1e-9);
    for(double py:{kFusionBasePixelsY,85./1.45})
    {FusionRecipientRect rect;CHECK(TryMakeFusionChomper268ProjectileRect(89,100,200,0,py,rect));CHECK(std::abs(rect.width-2.2239718*.276256*kFusionBasePixelsX)<1e-9);CHECK(FusionChomper268ProjectileTouchesRect(89,100,200,0,py,rect));CHECK(!FusionChomper268ProjectileTouchesRect(94,100,200,0,py,{300,400,1,1}));}

    CHECK(FusionShulkCore41Kind(33)&&FusionShulkCore41Kind(1177));CHECK(FusionShulkCore41Kind(1218)&&!FusionShulkCore41Kind(65535));
    int sourceDamage=123;CHECK(TryFusionShulkMelee41(8,1,false,sourceDamage)&&sourceDamage==8);
    CHECK(TryFusionShulkMelee41(8,3,false,sourceDamage)&&sourceDamage==2);
    CHECK(TryFusionShulkMelee41(8,9,false,sourceDamage)&&sourceDamage==1);
    CHECK(!TryFusionShulkMelee41(8,0,false,sourceDamage)&&sourceDamage==1);
    CHECK(TryFusionShulkMelee41(8,3,true,sourceDamage)&&sourceDamage==8);
    int shield=0;CHECK(TryFusionShulkShield41(0,300,false,shield)&&shield==5);
    CHECK(TryFusionShulkShield41(298,300,false,shield)&&shield==300);
    CHECK(TryFusionShulkShield41(305,300,false,shield)&&shield==300);
    CHECK(TryFusionShulkShield41(599,300,true,shield)&&shield==600);
    CHECK(!TryFusionShulkShield41(-1,300,false,shield)&&shield==600);
    CHECK(!TryFusionShulkShield41(1,2147483647,true,shield)&&shield==600);
    float angle=123,angularVelocity=456;
    CHECK(TryStepFusionShulkSmooth41(179,-179,0,.02f,angle,angularVelocity)&&angle>179&&angle<181&&angularVelocity>0);
    CHECK(TryStepFusionShulkSmooth41(-179,179,0,.02f,angle,angularVelocity)&&angle< -179&&angle> -181&&angularVelocity<0);
    angle=0;angularVelocity=0;for(int i=0;i<200;++i)CHECK(TryStepFusionShulkSmooth41(angle,90,angularVelocity,.02f,angle,angularVelocity));
    CHECK(std::abs(angle-90)<.001f);
    const float savedAngle=angle,savedVelocity=angularVelocity;
    CHECK(!TryStepFusionShulkSmooth41(angle,std::numeric_limits<float>::infinity(),angularVelocity,.02f,angle,angularVelocity)&&angle==savedAngle&&angularVelocity==savedVelocity);
    CHECK(!TryStepFusionShulkSmooth41(angle,90,angularVelocity,0,angle,angularVelocity)&&angle==savedAngle&&angularVelocity==savedVelocity);
    for(int status=0;status<50;++status){const bool expected=status!=1&&status!=3&&status!=7&&status!=9&&status!=10&&status!=12&&status!=13&&status!=16&&status!=20&&status!=21&&status!=23&&status!=24&&status!=44;
        CHECK(FusionShulkLeaf41Target(status,false,false,true)==expected);CHECK(!FusionShulkLeaf41Target(status,true,false,true));CHECK(!FusionShulkLeaf41Target(status,false,true,true));}
    CHECK(!FusionShulkLeaf41CanHit(0,false,false,true,true,false));
    CHECK(FusionShulkLeaf41CanHit(0,false,false,true,true,true));
    CHECK(!FusionShulkLeaf41CanHit(0,false,true,true,true,true));
    CHECK(FusionShulkLeaf41CanHit(0,false,true,true,false,false));
    CHECK(FusionShulkLeaf41CanHit(1,false,true,false,false,false));
    std::array<MiasmaPoint41,4> polygon={MiasmaPoint41{-1,-1},{1,-1},{1,1},{-1,1}};bool touch=false;
    CHECK(FusionShulkBoxPolygon41(-2,-2,2,2,polygon,touch)&&touch);
    CHECK(FusionShulkBoxPolygon41(1,1,2,2,polygon,touch)&&touch);
    CHECK(FusionShulkBoxPolygon41(2,2,3,3,polygon,touch)&&!touch);
    for(double pixelsY:{100./1.67,85./1.45}){
        FusionRecipientRect sourceRect;CHECK(TryMakeFusionShulkLeaf41Rect(100,200,0,pixelsY,sourceRect));
        CHECK(std::abs(sourceRect.width-1.29076*.7768318*kFusionBasePixelsX)<1e-9);
        std::array<MiasmaPoint41,4> center={MiasmaPoint41{99,199},{101,199},{101,201},{99,201}};
        CHECK(FusionShulkLeaf41Touches(100,200,.7,pixelsY,center,touch)&&touch);
        CHECK(FusionShulkLeaf41Touches(400,200,.7,pixelsY,center,touch)&&!touch);
    }

    // Runs against Root's joined source112 cohort + header hunk. No newly
    // created projectile may fall back to the old94damage10 metadata tuple.
    CHECK(FusionUsesSource41Plant(33)&&FusionUsesSource41Plant(1177));
    for(uint16_t kind:{uint16_t(33),uint16_t(1177)}){
        NativePlantData data;data.kind=kind;data.sourceAttribute41.ready=true;data.sourceAttribute41.remaining=data.sourceAttribute41.last=.5f;
        CHECK(NativePlantSourceAttribute41Valid(data));
        auto bad=data;bad.sourceAttribute41.remaining=.5001f;CHECK(!NativePlantSourceAttribute41Valid(bad));
        bad=data;bad.sourceAttribute41.maximum=.5f;CHECK(!NativePlantSourceAttribute41Valid(bad));
        // SnowMap adds59 with unchecked signed I32 arithmetic to these real recipients.
        for(int count:{1,(std::numeric_limits<int>::min)(),(std::numeric_limits<int>::max)()})
        {bad=data;bad.sourceAttributeCount41=count;CHECK(NativePlantSourceAttribute41Valid(bad));}
        bad=data;bad.sourceAttribute41.last=.5001f;CHECK(!NativePlantSourceAttribute41Valid(bad));
        bad=data;bad.sourceFurnace41.awardActive=true;CHECK(!NativePlantSourceAttribute41Valid(bad));
    }
    NativeProjectileData leaf;leaf.kind=94;leaf.damage=16;leaf.specialType=16;leaf.sourceRevision41=true;leaf.sourceFromType41=1177;leaf.sourceMovingWay41=12;
    CHECK(NativeProjectileMetadataValid(leaf,PROJECTILE_PEA,MOTION_HOMING));
    auto badLeaf=leaf;badLeaf.damage=10;CHECK(!NativeProjectileMetadataValid(badLeaf,PROJECTILE_PEA,MOTION_HOMING));
    badLeaf=leaf;badLeaf.sourceFromType41=33;CHECK(!NativeProjectileMetadataValid(badLeaf,PROJECTILE_PEA,MOTION_HOMING));
    badLeaf=leaf;badLeaf.sourceMovingWay41=0;CHECK(!NativeProjectileMetadataValid(badLeaf,PROJECTILE_PEA,MOTION_HOMING));
    leaf.sourceMovingWay41=5;leaf.specialType=2;CHECK(NativeProjectileMetadataValid(leaf,PROJECTILE_PEA,MOTION_STAR));
    NativeProjectileData legacyLeaf;legacyLeaf.kind=94;legacyLeaf.damage=10;legacyLeaf.specialType=16;
    CHECK(NativeProjectileMetadataValid(legacyLeaf,PROJECTILE_PEA,MOTION_HOMING));

#undef CHECK
    return r;
}
