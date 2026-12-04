#pragma once
#include <cmath>
#include <cstdint>
#include <vector>
#include <array>
#include <algorithm>
#include "FusionNativeBase41Bridge.h"
#include "FusionNativePoison.h"
namespace LawnFusion {
// Host Board owns actual async continuations. Full generations or captured
// scalars replace managed references; no raw actor pointer survives a callback.
enum class SourceDelayedAction41Kind:uint8_t {StarHypnoVolley=1,SniperCattailStream=2,SPThreeIntro=3,SPThreeDeathVolley=4,GloomKeepOne=5,CherryGatling901Burst=6,ThreeGatling1271Extra=7,TowerProduceSun41=8,TowerMineRiseOver41=9,TowerMineDelayDie41=10,SniperGatling309Burst=11,Shield43Intro=12,AllPeater1347Extra=13,PotatoMineRiseOver41=14,BambooDragon979Summon=15,UmbrellaFumeScan41=16,UmbrellaFumeHit41=17,UmbrellaDoomFlight41=18,MelonNutTempShield41=19,HugeNutMultiplier997_41=20,IceMineAsync41=21,SunPuff209Efficiency41=22,UltimateChomper903Wave41=23,FumeChomper1458Attack41=24,KelpMineInvoke1232_41=25,CornFume991Spring41=26,GoldThreeTorch932Row41=27,ThreeSquash1047Extra41=28,HolyStar311Award41=29,UltimateGloomSpores910_41=30,UltimateGatling927_41=31,PaintingTrack210_41=32,BlackHoleTorch313Move41=33};
struct SourceDelayedAction41 {
    SourceDelayedAction41Kind kind=SourceDelayedAction41Kind::StarHypnoVolley;
    float remaining=0;
    int initialNativeTick=0;
    uint32_t epoch=0,targetFullUid=0,targetToken=0;
    uint16_t targetNetId=0,targetKind=0;
    int capturedDamage=0;
    uint8_t index=0;
    uint32_t ownerFullUid=0,ownerToken=0;
    uint16_t ownerNetId=0;
    int32_t ordinal=0;
    uint64_t lifetimeSerial=0;
    float capturedX=0;
    int32_t capturedReport=-1;
    float capturedY=0;
    float gloomRadius910=0;std::array<std::array<float,2>,8> gloomCenters910{}; // Actual captured GetCirclePoints array/range.
    std::vector<NativePlant41Key> cornSprings991; // Actual captured Get3x3.Where940 list; HOST only.
    std::vector<NativePoisonRecipient41> cornTargets991; // Same original GetZombies list across the await.
};
inline bool SourceDelayedAction41Valid(const SourceDelayedAction41& action)
{
    if(action.kind==SourceDelayedAction41Kind::BlackHoleTorch313Move41)return action.remaining==0&&action.epoch&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&action.capturedReport==313&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY&&action.cornSprings991.empty()&&action.cornTargets991.empty()&&!action.gloomRadius910&&std::all_of(action.gloomCenters910.begin(),action.gloomCenters910.end(),[](const auto&p){return p[0]==0&&p[1]==0;});
    if(action.kind==SourceDelayedAction41Kind::PaintingTrack210_41)return std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=25&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&action.capturedReport==210&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY&&action.cornSprings991.empty()&&action.cornTargets991.empty()&&!action.gloomRadius910;
    if(action.kind==SourceDelayedAction41Kind::UltimateGatling927_41)return std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.075f&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&action.capturedReport==927&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY&&action.cornSprings991.empty()&&action.cornTargets991.empty()&&!action.gloomRadius910;
    if(action.kind==SourceDelayedAction41Kind::UltimateGloomSpores910_41)return std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.5f&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&action.capturedReport==910&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY&&action.cornSprings991.empty()&&action.cornTargets991.empty()&&std::isfinite(action.gloomRadius910)&&action.gloomRadius910>0&&std::all_of(action.gloomCenters910.begin(),action.gloomCenters910.end(),[](const auto&p){return std::isfinite(p[0])&&std::isfinite(p[1]);});
    if(action.gloomRadius910||std::any_of(action.gloomCenters910.begin(),action.gloomCenters910.end(),[](const auto&p){return p[0]!=0||p[1]!=0;}))return false;
    if(action.kind==SourceDelayedAction41Kind::HolyStar311Award41)return
        action.remaining==0&&action.lifetimeSerial&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.capturedReport==311&&
        std::isfinite(action.capturedX)&&std::isfinite(action.capturedY)&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&
        !action.capturedDamage&&!action.index&&!action.ordinal&&action.cornSprings991.empty()&&action.cornTargets991.empty();
    if(action.kind==SourceDelayedAction41Kind::ThreeSquash1047Extra41)return std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.2f&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&(action.capturedReport==1047||action.capturedReport==962||action.capturedReport==5003)&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY&&action.cornSprings991.empty()&&action.cornTargets991.empty();
    if(action.kind==SourceDelayedAction41Kind::GoldThreeTorch932Row41)return std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.5f&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&action.capturedReport==932&&
        action.targetFullUid&&action.targetNetId&&(action.targetKind==98||action.targetKind==99)&&!action.targetToken&&!action.capturedDamage&&action.index<=1&&(!action.index?!action.ordinal:action.ordinal>=0&&action.ordinal<=5)&&!action.capturedX&&!action.capturedY&&action.cornSprings991.empty()&&action.cornTargets991.empty();
    if(action.kind==SourceDelayedAction41Kind::CornFume991Spring41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=1.5f&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.lifetimeSerial&&action.capturedReport==991&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY&&
        action.cornSprings991.size()<=65535&&action.cornTargets991.size()<=65535&&
        std::all_of(action.cornSprings991.begin(),action.cornSprings991.end(),[&](const auto&r){return r.fullUid&&r.instanceToken&&r.kind==940&&r.epoch==action.epoch&&r.lifetimeSerial==action.lifetimeSerial;})&&
        std::all_of(action.cornTargets991.begin(),action.cornTargets991.end(),[&](const auto&r){return r.localUID&&r.instanceToken&&r.netId&&r.epoch==action.epoch&&r.lifetimeSerial==action.lifetimeSerial;});
    if(!action.cornSprings991.empty()||!action.cornTargets991.empty())return false;

    if(action.kind==SourceDelayedAction41Kind::KelpMineInvoke1232_41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=1&&action.index<=1&&action.lifetimeSerial&&action.capturedReport==1232&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal&&!action.capturedX&&!action.capturedY;
    if(action.kind==SourceDelayedAction41Kind::FumeChomper1458Attack41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.1f&&action.lifetimeSerial&&action.capturedReport==1458&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&!action.ordinal&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.capturedX&&!action.capturedY;
    if(action.kind==SourceDelayedAction41Kind::UltimateChomper903Wave41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.02f&&action.lifetimeSerial&&action.capturedReport==903&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.index>=1&&action.index<=4&&(action.ordinal==0||action.ordinal==1)&&
        std::isfinite(action.capturedX)&&std::isfinite(action.capturedY)&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage;
    if(action.kind==SourceDelayedAction41Kind::SunPuff209Efficiency41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=3&&action.lifetimeSerial&&action.capturedReport==988&&
        !action.ownerFullUid&&!action.ownerToken&&!action.ownerNetId&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.index&&!action.ordinal&&!action.capturedX&&!action.capturedY;
    if(action.kind==SourceDelayedAction41Kind::HugeNutMultiplier997_41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=3&&action.lifetimeSerial&&action.capturedX==.1f&&action.capturedY==0&&
        action.capturedReport==997&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::IceMineAsync41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=(action.index?.15f:.5f)&&action.index<=1&&action.lifetimeSerial&&
        action.capturedReport==1401&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&(!action.index?action.ordinal==0:action.ordinal>0)&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.capturedX&&!action.capturedY;
    if(action.kind==SourceDelayedAction41Kind::MelonNutTempShield41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=(action.index?.5f:.01f)&&action.index<=1&&action.lifetimeSerial&&
        (action.capturedReport==1261||action.capturedReport==1262)&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.capturedDamage>1000&&
        action.ordinal>0&&action.ordinal<=action.capturedDamage&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedX&&!action.capturedY;
    if(action.kind==SourceDelayedAction41Kind::PotatoMineRiseOver41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=1.f&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&(action.capturedReport==983||action.capturedReport==1007||action.capturedReport==1364||action.capturedReport==1353)&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&
        !action.index&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::BambooDragon979Summon)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.2f&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&action.capturedReport==979&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&
        !action.index&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&action.ordinal>=1;
    if(action.kind==SourceDelayedAction41Kind::UmbrellaFumeScan41||action.kind==SourceDelayedAction41Kind::UmbrellaFumeHit41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.lifetimeSerial&&action.capturedReport==1453&&action.ordinal>=1&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.capturedX&&!action.capturedY;
    if(action.kind==SourceDelayedAction41Kind::UmbrellaDoomFlight41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.01f&&action.lifetimeSerial&&action.capturedReport==1455&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.targetFullUid&&action.targetNetId&&action.targetKind==152&&!action.targetToken&&!action.index&&!action.capturedDamage&&!action.capturedX&&!action.capturedY&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::Shield43Intro||action.kind==SourceDelayedAction41Kind::AllPeater1347Extra)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=(action.kind==SourceDelayedAction41Kind::Shield43Intro?1.5f:.2f)&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&(action.kind==SourceDelayedAction41Kind::Shield43Intro?(action.capturedReport==43||action.capturedReport==1470):action.capturedReport==1347)&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&!action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::SniperGatling309Burst)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.1f&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&action.capturedReport==309&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.index>=1&&action.index<=9&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::TowerMineRiseOver41||action.kind==SourceDelayedAction41Kind::TowerMineDelayDie41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=(action.kind==SourceDelayedAction41Kind::TowerMineRiseOver41?1.f:.1f)&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&action.capturedReport==354&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::TowerProduceSun41)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.5f&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&(action.capturedReport==351||action.capturedReport==359)&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::ThreeGatling1271Extra)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.2f&&action.lifetimeSerial&&
        action.capturedX==0&&action.capturedY==0&&action.capturedReport==1271&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.index&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::CherryGatling901Burst)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.02f&&action.lifetimeSerial&&
        std::isfinite(action.capturedX)&&std::isfinite(action.capturedY)&&action.capturedReport==901&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.index>=1&&action.index<=4&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.kind==SourceDelayedAction41Kind::GloomKeepOne)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.1f&&action.lifetimeSerial&&
        std::isfinite(action.capturedX)&&std::isfinite(action.capturedY)&&action.capturedReport==1484&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.index>=1&&action.index<=9&&
        !action.targetFullUid&&!action.targetToken&&!action.targetNetId&&!action.targetKind&&!action.capturedDamage&&!action.ordinal;
    if(action.capturedY!=0)return false;
    if(action.kind==SourceDelayedAction41Kind::SPThreeIntro||action.kind==SourceDelayedAction41Kind::SPThreeDeathVolley){
        if(!std::isfinite(action.remaining)||action.remaining<0||action.remaining>.167f||!action.lifetimeSerial||
           !std::isfinite(action.capturedX)||action.capturedDamage<0||action.index<1||action.index>5||
           (action.capturedReport!=999&&action.capturedReport!=5000)||action.targetFullUid||action.targetToken||
           action.targetNetId||action.targetKind||action.ordinal)return false;
        return action.kind==SourceDelayedAction41Kind::SPThreeIntro?
            action.capturedReport==999&&action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&action.capturedX==0:
            !action.ownerFullUid&&!action.ownerToken&&!action.ownerNetId;
    }
    if(action.lifetimeSerial||action.capturedX!=0||action.capturedReport!=-1)return false;
    if(action.kind==SourceDelayedAction41Kind::SniperCattailStream)return
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=.05f&&
        action.targetFullUid&&action.targetToken&&action.targetNetId&&
        action.ownerFullUid&&action.ownerToken&&action.ownerNetId&&!action.capturedDamage&&!action.index;
    return action.kind==SourceDelayedAction41Kind::StarHypnoVolley&&
        !action.ownerFullUid&&!action.ownerToken&&!action.ownerNetId&&!action.ordinal&&
        std::isfinite(action.remaining)&&action.remaining>=0&&action.remaining<=5.9f&&
        action.targetFullUid&&action.targetToken&&action.targetNetId&&
        action.capturedDamage>=0&&action.index<60;
}
}
