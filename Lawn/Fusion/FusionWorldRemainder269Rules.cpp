#include "FusionWorldRemainder269Rules.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionCatalog.h"
#include <cmath>
#include <limits>
namespace LawnFusion
{
namespace
{
constexpr double starEvent[]={double(.41666666f)},lourEvents[]={double(.33333334f),double(.6666667f)};
const FusionShooterTimingProfile timings[]={
    {909,1.5f,starEvent,1,double(.6666667f),false,49,"shoot"},
    {926,1.5f,lourEvents,1,double(.8333333f),true,91,"shoot"}};
}
const FusionShooterTimingProfile* FindFusionWorldRemainder269Timing(uint16_t kind)
{for(const auto& p:timings)if(p.kind==kind)return &p;return nullptr;}
bool FusionWorldRemainder269CattailTarget(int s,bool controlled,bool alive)
{return alive&&!controlled&&s>=0&&s!=1&&s!=7&&s!=9&&s!=12&&(s<20||s>24);}
float FusionWorldRemainder269PassiveSeconds(int count)
{return count<4?50.f:count<7?40.f:count<10?35.f:count<13?30.f:25.f;}
bool TryGetFusionWorldRemainder269StarDamage(int base,int light,int magnets,bool ultimate,int& damage)
{
    if(base<0||light<0||magnets<0)return false;
    double d=(double(base)*(ultimate?2:1)+double(light)*20)*(1+double(magnets)*.05);
    if(!ultimate&&d>300)d=300;if(!std::isfinite(d)||d>(std::numeric_limits<int>::max)())return false;damage=int(d);return true;
}
bool FusionWorldRemainder269PlantStateValid(uint16_t kind,uint32_t shots,uint16_t rage,uint16_t bag,uint8_t mode,uint8_t stage)
{return (kind==909||kind==926||kind==918)&&!shots&&!rage&&!bag&&!mode&&!stage;}
bool FusionWorldRemainder269ClockValid(uint16_t kind,int production,int pending,float speed,float shoot)
{
    if(production||pending<0||pending>(kind==909?253:0)||!std::isfinite(speed)||speed<.9f||speed>1.1f||!std::isfinite(shoot))return false;
    if(kind==918)return shoot== -1;
    const auto* p=FindFusionWorldRemainder269Timing(kind);return p&&(shoot== -1||(shoot>=0&&shoot<=FusionShooterDuration(*p,speed)+.011f));
}
bool NativeWorldRemainder269BoardStateValid(const NativeWorldRemainder269BoardState& s)
{
    if(s.passiveDeadline<0||s.activeDeadline<0||s.ultimateDeadline<0||s.pending.size()>1024)return false;
    if(!s.initialized)return !s.passiveDeadline&&!s.activeDeadline&&!s.ultimateDeadline&&s.pending.empty();
    for(const auto& p:s.pending)if(p.deadline<0||(p.type!=0&&p.type!=1&&p.type!=2&&p.type!=5))return false;
    return true;
}
bool NativeWorldRemainder269AuxStateValid(const NativeWorldRemainder269AuxState& s)
{
    if(!s.instanceToken||s.ageTicks<0||s.nextShotAge<0||!std::isfinite(s.targetX)||!std::isfinite(s.targetY)||
       std::abs(s.targetX)>4096||std::abs(s.targetY)>4096||((s.parent.id==0)!=(s.parent.token==0)))return false;
    if(s.family!=NativeWorldRemainder269Family::Corner219_41&&!SourceCorner219Fresh41(s.corner219_41))return false;
    if(s.family==NativeWorldRemainder269Family::Corner219_41){
        if(!SourceCorner219Shape41(s.corner219_41)||s.type||s.parent.id||s.parent.token||s.parentDamage||s.targetX||s.targetY||s.ready||s.impacted)return false;
        return SourceBigSword300Fresh41(s.bigSword300_41)&&SourceSolarLunar41Fresh(s.solarLunar41)&&!s.nextShotAge&&!s.shots&&!s.sun&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceIFVWingman961Fresh41(s.ifvWingman961_41)&&SourceCattailLourFly926Fresh41(s.lourFly926_41)&&
          SourceCannonExplodeSplat41Fresh(s.cannonExplodeSplat41)&&SourceFireOcean41Fresh(s.fireOcean41)&&SourceGoldSquashShadow41Fresh(s.goldSquashShadow41)&&
          SourceUmbrellaSquash1495ProjectileFresh41(s.umbrellaSquash1495_41)&&SourceMagnetNutVisual5008Fresh41(s.magnetNutVisual5008_41)&&SourceGoldBlackHole141Fresh41(s.goldBlackHole141_41)&&
          SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&SourcePotatoSeed41Fresh(s.potatoSeed41)&&
          SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&
          !s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&!s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::BigSword300_41){
        if(!SourceBigSword300Valid41(s.bigSword300_41,s.impacted)||!SourceSolarLunar41Fresh(s.solarLunar41)||s.type||s.parentDamage<0||(!s.ready&&(s.impacted||s.targetX||s.targetY||s.bigSword300_41.existTimer||s.bigSword300_41.moveSpeed!=20)))return false;
        return !s.nextShotAge&&!s.shots&&!s.sun&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceIFVWingman961Fresh41(s.ifvWingman961_41)&&SourceCattailLourFly926Fresh41(s.lourFly926_41)&&
          SourceCannonExplodeSplat41Fresh(s.cannonExplodeSplat41)&&SourceFireOcean41Fresh(s.fireOcean41)&&SourceGoldSquashShadow41Fresh(s.goldSquashShadow41)&&
          SourceUmbrellaSquash1495ProjectileFresh41(s.umbrellaSquash1495_41)&&SourceMagnetNutVisual5008Fresh41(s.magnetNutVisual5008_41)&&SourceGoldBlackHole141Fresh41(s.goldBlackHole141_41)&&
          SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&SourcePotatoSeed41Fresh(s.potatoSeed41)&&
          SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&
          !s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&!s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(!SourceBigSword300Fresh41(s.bigSword300_41))return false;
    if(s.family!=NativeWorldRemainder269Family::IFVWingman961_41&&!SourceIFVWingman961Fresh41(s.ifvWingman961_41))return false;
    if(s.family!=NativeWorldRemainder269Family::CattailLourFly41&&!SourceCattailLourFly926Fresh41(s.lourFly926_41))return false;
    if(s.family!=NativeWorldRemainder269Family::SolarLunar41&&!SourceSolarLunar41Fresh(s.solarLunar41))return false;

    if(s.family!=NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41&&!SourceUmbrellaSquash1495ProjectileFresh41(s.umbrellaSquash1495_41))return false;
    if(s.family!=NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41&&!SourceMagnetNutVisual5008Fresh41(s.magnetNutVisual5008_41))return false;
    if((s.family!=NativeWorldRemainder269Family::PortalCornBlackHole41||s.type!=1)&&!SourceGoldBlackHole141Fresh41(s.goldBlackHole141_41))return false;
    if(s.family!=NativeWorldRemainder269Family::GoldSquashShadow41&&!SourceGoldSquashShadow41Fresh(s.goldSquashShadow41))return false;
    if(s.family!=NativeWorldRemainder269Family::CannonExplodeSplat41&&!SourceCannonExplodeSplat41Fresh(s.cannonExplodeSplat41))return false;
    if(s.family!=NativeWorldRemainder269Family::FireOcean41&&!SourceFireOcean41Fresh(s.fireOcean41))return false;
    if(s.family==NativeWorldRemainder269Family::IFVWingman961_41){
        return SourceIFVWingman961Valid41(s.ifvWingman961_41)&&SourceCattailLourFly926Fresh41(s.lourFly926_41)&&SourceCannonExplodeSplat41Fresh(s.cannonExplodeSplat41)&&SourceFireOcean41Fresh(s.fireOcean41)&&!s.type&&s.parent.id&&s.parent.token&&!s.parentDamage&&!s.targetX&&!s.targetY&&
          !s.nextShotAge&&!s.shots&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::SolarLunar41){
        return SourceSolarLunar41Valid(s.solarLunar41,s.type)&&SourceCannonExplodeSplat41Fresh(s.cannonExplodeSplat41)&&SourceFireOcean41Fresh(s.fireOcean41)&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&!s.targetX&&!s.targetY&&
          !s.nextShotAge&&!s.shots&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::CattailLourFly41){
        return SourceCattailLourFly926Valid41(s.lourFly926_41)&&SourceCannonExplodeSplat41Fresh(s.cannonExplodeSplat41)&&SourceFireOcean41Fresh(s.fireOcean41)&&!s.type&&s.parent.id&&s.parent.token&&!s.parentDamage&&!s.targetX&&!s.targetY&&
          !s.nextShotAge&&!s.shots&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::CannonExplodeSplat41){
        return SourceCannonExplodeSplat41Valid(s.cannonExplodeSplat41)&&SourceFireOcean41Fresh(s.fireOcean41)&&!s.type&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&!s.targetX&&!s.targetY&&
          !s.nextShotAge&&!s.shots&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::FireOcean41){
        return SourceFireOcean41Valid(s.fireOcean41)&&!s.type&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&!s.targetX&&!s.targetY&&
          !s.nextShotAge&&!s.shots&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceSubMelon41Fresh(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::UmbrellaSquashProjectile1495_41){
        return FusionUsesSource41Plant(1495)&&SourceUmbrellaSquash1495ProjectileValid41(s.umbrellaSquash1495_41)&&SourceGoldSquashShadow41Fresh(s.goldSquashShadow41)&&SourceFireOcean41Fresh(s.fireOcean41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceSubMelon41Fresh(s.subMelon41)&&!s.type&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&!s.targetX&&!s.targetY&&
          !s.nextShotAge&&!s.shots&&!s.sun&&!s.impacted&&!s.ready&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41){
        return FusionUsesSource41Plant(5008)&&SourceMagnetNutVisual5008Valid41(s.magnetNutVisual5008_41)&&SourceGoldSquashShadow41Fresh(s.goldSquashShadow41)&&SourceFireOcean41Fresh(s.fireOcean41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceSubMelon41Fresh(s.subMelon41)&&!s.type&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&
          !s.nextShotAge&&!s.shots&&!s.sun&&!s.impacted&&!s.ready&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::GoldSquashShadow41){
        return FusionUsesSource41Plant(1503)&&SourceGoldSquashShadow41Valid(s.goldSquashShadow41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&SourceSubMelon41Fresh(s.subMelon41)&&!s.type&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&
          !s.nextShotAge&&!s.shots&&!s.sun&&!s.impacted&&(s.ready||s.ageTicks<=1)&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(s.family==NativeWorldRemainder269Family::SubMelon41){
        return FusionUsesSource41Plant(964)&&SourceSubMelon41Valid(s.subMelon41)&&SourceLittleSquash41Fresh(s.littleSquash41)&&!s.type&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&
          !s.nextShotAge&&!s.shots&&!s.sun&&!s.impacted&&(s.ready||s.ageTicks<=1)&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(!SourceSubMelon41Fresh(s.subMelon41))return false;
    if(s.family==NativeWorldRemainder269Family::LittleSquash41){
        return SourceLittleSquash41TypeValid(s.type,s.littleSquash41)&&(s.type?FusionUsesSource41Plant(1202):FusionUsesSource41Plant(978))&&FusionUsesSource41Plant(s.littleSquash41.report)&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&
          !s.nextShotAge&&!s.shots&&!s.sun&&!s.impacted&&(s.ready||s.ageTicks<=1)&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
          !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceLoonNut41Fresh(s.loonNut41)&&
          SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&
          SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(!SourceLittleSquash41Fresh(s.littleSquash41))return false;
    if(s.family==NativeWorldRemainder269Family::LoonNut41){
        if(s.type>=sourceLoonNut41Profiles.size()||!SourceLoonNut41PayloadReady(sourceLoonNut41Profiles[s.type].kind)||
           !SourceLoonNut41Valid(s.loonNut41)||s.parent.id||s.parent.token||s.targetX||s.targetY||s.parentDamage||
           s.nextShotAge||s.shots||s.sun||s.impacted||(!s.ready&&s.ageTicks>1)||
           !s.jumpTargets41.empty()||s.jumpCursor41||s.jumpLive41||s.jumpSpeed41||s.sourceSniperMeteorite41||s.sourceMeteoriteFromType41!=-1)return false;
        return SourcePotatoSeed41Fresh(s.potatoSeed41)&&SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&
          SourceTentacle960_41Fresh(s.tentacle960_41)&&SourceRadiation41Fresh(s.radiation41)&&
          SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
          !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    }
    if(!SourceLoonNut41Fresh(s.loonNut41))return false;
    if(s.family==NativeWorldRemainder269Family::PotatoSeed41)return
        SourcePotatoSeed41Valid(s.potatoSeed41)&&!s.parent.id&&!s.parent.token&&!s.parentDamage&&!s.shots&&!s.type&&!s.sun&&!s.impacted&&
        (s.ready?(s.nextShotAge>=150&&s.ageTicks<=s.nextShotAge&&s.nextShotAge-s.ageTicks<=150):(!s.nextShotAge&&!s.targetX&&!s.targetY&&s.ageTicks<=1))&&
        s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&!s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&
        SourceFlyingDragon979Fresh41(s.flyingDragon979_41)&&SourceTentacle960_41Fresh(s.tentacle960_41)&&SourceRadiation41Fresh(s.radiation41)&&
        SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
        !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    if(!SourcePotatoSeed41Fresh(s.potatoSeed41))return false;
    if(s.family==NativeWorldRemainder269Family::FlyingDragon979_41)return
        SourceFlyingDragon979Valid41(s.flyingDragon979_41,s.ageTicks)&&s.parent.id&&s.parent.token&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&
        !s.shots&&!s.type&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&
        !s.sourceSniperMeteorite41&&s.sourceMeteoriteFromType41==-1&&SourceTentacle960_41Fresh(s.tentacle960_41)&&SourceRadiation41Fresh(s.radiation41)&&
        SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&
        !s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41)&&SourcePortalCornHole41Fresh(s.portalCornHole41);
    if(!SourceFlyingDragon979Fresh41(s.flyingDragon979_41))return false;
    if(s.family==NativeWorldRemainder269Family::Tentacle960_41){
        if(!SourceTentacle960_41Valid(s.tentacle960_41)||s.tentacle960_41.eat||s.tentacle960_41.eventMask||s.tentacle960_41.grabAnchorAge>s.ageTicks||
           s.parentDamage<0||s.nextShotAge||s.shots||s.type>3||s.ready||s.sun||s.impacted||s.jumpCursor41||s.jumpLive41||s.jumpSpeed41||s.jumpTargets41.size()>1024||
           s.sourceSniperMeteorite41||s.sourceMeteoriteFromType41!=-1||!SourceRadiation41Fresh(s.radiation41)||!SourceWinterCloud41Fresh(s.winterCloud41)||
           s.connectPortal41.ready||!SourceConnectPortal41StateValid(s.connectPortal41)||(s.squashResidue41.ready||!SourceSquashResidue41Valid(s.squashResidue41))||
           !SourceLittleCabbage41Fresh(s.littleCabbage41)||!SourcePortalCornHole41Fresh(s.portalCornHole41))return false;
        for(size_t i=0;i<s.jumpTargets41.size();++i){const auto r=s.jumpTargets41[i];if(!r.id||!r.token)return false;
            for(size_t j=0;j<i;++j)if(s.jumpTargets41[j].id==r.id&&s.jumpTargets41[j].token==r.token)return false;}
        return true;
    }
    if(!SourceTentacle960_41Fresh(s.tentacle960_41))return false;
    if(s.sourceSniperMeteorite41){if(s.family!=NativeWorldRemainder269Family::Meteorite||s.type!=0||s.sourceMeteoriteFromType41!=1429||s.parentDamage<0||s.parentDamage>(std::numeric_limits<int>::max)()/18)return false;}
    else if(s.sourceMeteoriteFromType41!=-1&&!(s.sourceMeteoriteFromType41==909&&FusionUsesSource41Plant(909)&&s.family==NativeWorldRemainder269Family::Meteorite&&s.type==2&&!s.parentDamage))return false;
    if(!SourcePortalCornHole41Valid(s.portalCornHole41))return false;
    if(s.family==NativeWorldRemainder269Family::PortalCornBlackHole41)
        return s.portalCornHole41.ready&&(s.type==1?SourceGoldBlackHole141Valid41(s.goldBlackHole141_41)&&s.ageTicks<=802:s.type==0&&s.ageTicks<=kSourcePortalCornHole41DamageAge)&&(s.portalCornHole41.report==945?(FusionUsesSource41Plant(945)&&s.type==1&&s.parent.id&&s.parent.token&&s.goldBlackHole141_41.sourceNutOwnerMax945_41>0):(!s.parent.id&&!s.parent.token&&!s.goldBlackHole141_41.sourceNutOwnerMax945_41))&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&!s.shots&&s.type<=1&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&!s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41)&&SourceLittleCabbage41Fresh(s.littleCabbage41);
    if(!SourcePortalCornHole41Fresh(s.portalCornHole41))return false;
    if(!SourceLittleCabbage41Valid(s.littleCabbage41))return false;
    if(s.family==NativeWorldRemainder269Family::LittleCabbageSquash41)
        return s.ageTicks<=kSourceLittleCabbage41MaxAge&&s.littleCabbage41.ready&&!s.parent.id&&!s.parent.token&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&!s.shots&&!s.type&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41)&&!s.squashResidue41.ready&&SourceSquashResidue41Valid(s.squashResidue41);
    if(!SourceLittleCabbage41Fresh(s.littleCabbage41))return false;
    if(!SourceSquashResidue41Valid(s.squashResidue41))return false;
    if(s.family==NativeWorldRemainder269Family::SquashResidue41)
        return s.ageTicks<100&&s.squashResidue41.ready&&!s.parent.id&&!s.parent.token&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&!s.shots&&!s.type&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&SourceRadiation41Fresh(s.radiation41)&&SourceWinterCloud41Fresh(s.winterCloud41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41);
    if(s.squashResidue41.ready)return false;
    if(!SourceWinterCloud41Valid(s.winterCloud41))return false;
    if(s.family==NativeWorldRemainder269Family::WinterCloud41)
        return s.winterCloud41.ready&&!s.parent.id&&!s.parent.token&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&!s.shots&&!s.type&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&SourceRadiation41Fresh(s.radiation41)&&!s.connectPortal41.ready&&SourceConnectPortal41StateValid(s.connectPortal41);
    if(!SourceWinterCloud41Fresh(s.winterCloud41))return false;
    if(!SourceConnectPortal41StateValid(s.connectPortal41))return false;
    if(s.family==NativeWorldRemainder269Family::ConnectPortal41)
        return s.connectPortal41.ready&&!s.parent.id&&!s.parent.token&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&!s.shots&&!s.type&&!s.ready&&!s.sun&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41&&SourceRadiation41Fresh(s.radiation41);
    if(s.connectPortal41.ready)return false;
    if(s.family==NativeWorldRemainder269Family::Radiation41)
        return SourceRadiation41Valid(s.radiation41)&&!s.parent.id&&!s.parent.token&&!s.targetX&&!s.targetY&&!s.parentDamage&&!s.nextShotAge&&!s.shots&&!s.type&&!s.ready&&!s.sun&&!s.impacted&&s.jumpTargets41.empty()&&!s.jumpCursor41&&!s.jumpLive41&&!s.jumpSpeed41;
    if(!SourceRadiation41Fresh(s.radiation41))return false;
    if(s.family==NativeWorldRemainder269Family::JumpSun41)
    {
        if(s.parent.id||s.parent.token||s.parentDamage<0||s.nextShotAge||s.targetX||s.targetY||s.shots||s.type||s.ready||s.sun||
           s.jumpTargets41.size()>65535||s.jumpCursor41>s.jumpTargets41.size()||s.jumpLive41>10||s.jumpSpeed41!=6.f)return false;
        for(const auto& t:s.jumpTargets41)if(!t.id||!t.token)return false;
        return true;
    }
    if(!s.jumpTargets41.empty()||s.jumpCursor41||s.jumpLive41||s.jumpSpeed41!=0)return false;
    if(s.family==NativeWorldRemainder269Family::LourFly)
    {
        if(s.ready&&int64_t(s.nextShotAge)>int64_t(s.ageTicks)+10)return false;
        return s.parent.id&&s.parentDamage>=0&&s.parentDamage<=(std::numeric_limits<int>::max)()/3&&s.type==0&&!s.sun&&!s.impacted&&s.shots<=60&&s.shots%3==0&&
            (s.ready||(!s.shots&&s.nextShotAge<=s.ageTicks));
    }
    if(s.family==NativeWorldRemainder269Family::Meteorite)
        return !s.parent.id&&(!s.parentDamage||s.sourceSniperMeteorite41)&&!s.nextShotAge&&!s.shots&&!s.ready&&s.targetX==0&&
            (s.type==0||s.type==1||s.type==2||s.type==5||(s.type==6&&!s.sourceSniperMeteorite41));
    return false;
}
bool NativeWorldRemainder269ShotStateValid(const NativeWorldRemainder269ShotState& s)
{return s.ageTicks>=0&&((s.parent.id==0)==(s.parent.token==0));}
}
