#include "../../Lawn/Fusion/FusionLobberRules.h"
#include "../../Lawn/Fusion/FusionShooterTiming.h"
#include "../../Lawn/Fusion/FusionGeneratedLobber41Rules.h"
#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include <cstdio>
#include <cmath>
#include <limits>
#include <initializer_list>

namespace {int checks=0,failures=0;void CheckAt(bool b,int line){++checks;if(!b){++failures;std::printf("Ordinary9Policy failed line=%d\n",line);}}}
#define Check(b) CheckAt((b),__LINE__)
int RunSource41LobberPolicyTests(int& total)
{
    using namespace LawnFusion;
    for(uint16_t kind:{117,118,121,122,156,157,172,173,258,259})
    {
        const auto* profile=FindFusionSource41LobberProjectileProfile(kind);
        NativeProjectileData data;data.kind=kind;data.damage=profile->damage;
        const bool admitted=FusionUsesSource41Plant(profile->kind)&&FusionFindBullet(kind);
        Check(NativeProjectileMetadataValid(data,profile->nativeType,MOTION_LOBBED)==admitted);
    }
    for(auto kind:{1209,1211,1280,1281,1314,1315,1489,1490})
    {
        Check(FusionSource41LobberPlant(kind));
        const auto* p=FindFusionSource41LobberProfile(kind);
        const auto* t=FindFusionSource41LobberTiming(kind);
        Check(p&&t&&p->projectileKind==t->projectileKind);
        Check(!FindFusionLobberProfile(kind)); // Legacy lookup does not admit new kinds.
        Check(t&&t->clipDurationSeconds==1&&t->stateSpeed==1&&t->attackIntervalSeconds==3);
        Check(p&&FusionSource41LobberMetadataValid(p->projectileKind,p->damage,0,p->nativeType));
        Check(p&&!FusionSource41LobberMetadataValid(p->projectileKind,p->damage+1,0,p->nativeType));
        Check(p&&!FusionSource41LobberMetadataValid(p->projectileKind,p->damage,5,p->nativeType));
        Check(!FindFusionSource41LobberTiming(kind,"idle"));
    }
    // Current source PortalMelon/HypnoMelon override GetBulletType, and both
    // have real loader/root bindings; they are no longer held ordinary kinds.
    Check(FusionSource41LobberPlant(1316)&&FindGeneratedLobber41(174));
    const auto* portal=FindFusionSource41LobberProfile(1316);
    const auto* hypno=FindFusionSource41LobberProfile(1286);
    Check(portal&&portal->projectileKind==174&&portal->damage==80);
    Check(hypno&&hypno->projectileKind==158&&hypno->damage==120);
    Check(!FusionSource41LobberPlant(65534)&&!FusionSource41LobberProjectile(65534)&&!FindFusionSource41LobberProfile(65534));
    for(auto k:{1209,1211})
    {
        const auto* a=FindFusionSource41LobberProfile(k,true);const auto* p=FindFusionSource41LobberProfile(k);
        Check(a&&p&&a->damage==p->damage+20);
        Check(FindFusionSource41LobberTiming(k,"shoot2")->projectileKind==a->projectileKind);
    }
    for(int base=0;base<=1000;base+=7)
    for(int armor=0;armor<=1000;armor+=13)
    {
        int out=-99;
        Check(TryGetFusionSource41LobberDamage(156,base,true,false,armor,out)&&out==base*2);
        Check(TryGetFusionSource41LobberDamage(156,base,false,false,armor,out)&&out==base);
        for(auto k:{172,173})
        {
            Check(TryGetFusionSource41LobberDamage(k,base,false,true,armor,out)&&out==base*2);
            Check(TryGetFusionSource41LobberDamage(k,base,false,false,armor,out)&&out==base);
        }
        Check(TryGetFusionSource41LobberDamage(122,base,false,false,armor,out)&&out==base+armor);
    }
    int unchanged=987;
    Check(!TryGetFusionSource41LobberDamage(156,(std::numeric_limits<int>::max)(),true,false,0,unchanged)&&unchanged==987);
    // Portal callbacks use the generated policy; the ordinary damage helper
    // must continue to reject that projectile without modifying its output.
    Check(!TryGetFusionSource41LobberDamage(174,80,false,false,0,unchanged)&&unchanged==987);
    unchanged=987;Check(!TryGetFusionSource41LobberDamage(65534,80,false,false,0,unchanged)&&unchanged==987);
    Check(!TryGetFusionSource41LobberSplashDamage(120,0,false,unchanged)&&unchanged==987);
    Check(TryGetFusionSource41LobberSplashDamage(120,1,false,unchanged)&&unchanged==39); // .33, not1/3.
    Check(TryGetFusionSource41LobberSplashDamage(200,1,true,unchanged)&&unchanged==134); // .67, not2/3.
    Check(TryGetFusionSource41LobberSplashDamage(120,1000,false,unchanged)&&unchanged==1);
    Check(!FusionSource41LobberGroundHit(-50.f,1.f,100));
    Check(FusionSource41LobberGroundHit(-49.f,1.f,100));
    Check(!FusionSource41LobberGroundHit(-49.f,-1.f,100));
    Check(!FusionSource41LobberGroundHit(-49.f,1.f,0));
    Check(!FusionLobberGroundHit(-49.f,1.f,100)); // Legacy .2 threshold remains distinct.
    for(auto k:{1281,1489,1490})
    {
        Check(FusionSource41LobberInterval(k,1112,3)==2);
        Check(FusionSource41LobberInterval(k,0,3)==3);
        Check(FusionSource41LobberInterval(k,1112,3,true)==3);
    }
    Check(FusionSource41LobberInterval(1280,1112,3)==3);
    Check(FusionSource41LobberCornDenominator(1209,1114)==2&&FusionSource41LobberCornDenominator(1209,0)==4);
    Check(FusionSource41LobberCornDenominator(1211,1114)==2&&FusionSource41LobberCornDenominator(1281,1114)==0);
    Check(FusionSource41LobberMelonEnhanced(1314,1125)&&FusionSource41LobberMelonEnhanced(1315,1125));
    Check(!FusionSource41LobberMelonEnhanced(1280,1125)&&!FusionSource41LobberMelonEnhanced(1314,0));
    for(auto kind:{157,259})for(int prior=0;prior<4;++prior)for(int armor=0;armor<16;++armor)
    {
        float vx=10,vy=20;
        Check(TryApplyFusionSource41LobberBounce(kind,prior,armor,vx,vy));
        const bool bounce=kind==157||armor==2||armor==3||armor==8||armor==10;
        Check(vx==(bounce?(kind==157?4.f:5.f):10.f));
        Check(vy==(bounce?(kind==157&&prior>=3?-20.f:-10.f):20.f));
    }
    float vx=10,vy=-20;Check(TryApplyFusionSource41LobberBounce(157,0,0,vx,vy)&&vx==10&&vy==-20);
    vx=std::numeric_limits<float>::quiet_NaN();vy=20;
    Check(!TryApplyFusionSource41LobberBounce(157,0,0,vx,vy)&&std::isnan(vx)&&vy==20);
    const auto* legacy=FindFusionLobberProfile(26);Check(legacy&&legacy->projectileKind==52&&legacy->damage==40);
    Check(FusionLobberProjectileMetadataValid(52,40,0,PROJECTILE_CABBAGE));
    std::printf("Ordinary9Policy checks=%d failures=%d\n",checks,failures);
    total+=checks;return failures;
}
