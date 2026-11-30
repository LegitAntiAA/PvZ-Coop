#pragma once
#include "FusionCatalog.h"
#include "FusionShooterTiming.h"
#include "FusionLobberRules.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionGeneratedLobber41Rules.h"
#include "FusionSourceStar41Rules.h"
#include "FusionSourceDoomShooter41Rules.h"
#include "FusionSplitShooterRules.h"
namespace LawnFusion {
inline bool SourceCapturedAttack41Payload(uint16_t k)
{
    // Actual current-attack callers only. Chomper4=literal80, Shulk94=literal16
    // and Spruce127=literal20 deliberately do not enter this damage domain.
    switch(k){case 90:case 95:case 0:case 1:case 2:case 8:case 9:case 10:case 11:case 13:case 15:case 18:case 21:case 22:case 24:case 97:case 105:case 108:case 109:case 175:case 104:case 153:case 154:case 177:case 206:case 227:return true;default:break;}
    return SourceStar41CoreProjectile(k)||SourceDoomProjectile41Kind(k)||FindGeneratedKernel41(k)||FindGeneratedLobber41(k)||FusionSource41LobberProjectile(k);
}
inline bool SourceCapturedAttack41Origin(int from,uint16_t k)
{
    if(from<0||from==1425||!FusionUsesSource41Plant(uint16_t(from))||!SourceCapturedAttack41Payload(k))return false;
    if((from==1105||from==1107)&&k==97)return true;
    if(const auto*p=FindFusionSource41ShooterTimingProfile(uint16_t(from));p&&p->projectileKind==k)return true;
    if(const auto*p=FindSourceStar41(uint16_t(from));p&&p->projectile==k)return true;
    for(bool alternate:{false,true})if(const auto*p=FindFusionSource41LobberProfile(uint16_t(from),alternate);p&&p->projectileKind==k)return true;
    if(SourceDoomShooter41Kind(uint16_t(from))&&SourceDoomProjectile41Kind(k))return true;
    return false;
}
inline bool SourceCapturedAttack41FireKind(uint16_t k)
{switch(k){case 104:case 153:case 154:case 177:case 206:case 0:case 1:case 8:case 10:case 11:case 15:case 97:case 105:case 108:case 109:return true;default:return false;}}
inline bool SourceCapturedAttack41FireOrigin(int from)
{for(uint16_t k:{0,1,8,10,11,15,97,105,108,109,153,177,39,43,44,45,46,246})if(SourceCapturedAttack41Origin(from,k))return true;return false;}
inline bool SourceCapturedAttack41AnonymousOrigin(uint16_t actualEmitter,uint16_t k)
{
    if(!FusionUsesSource41Plant(actualEmitter))return false;
    for(const auto&e:GetFusionSource41SplitEmissionSpecs(actualEmitter))if(e.projectileKind==k&&!e.sourceReportsPlant)return true;
    return false;
}
inline bool SourceCapturedAttack41Report(int from,uint16_t k,uint16_t torch,uint32_t token)
{
    if(!SourceCapturedAttack41Payload(k)||from==1425)return false;
    if(SourceCapturedAttack41Origin(from,k))return true;
    if(from==1412&&k==39&&FusionUsesSource41Plant(1412))return true; // Actual227 burst copies captured damage/report.
    if(from==-1)return (torch&&token&&(k==0||k==15||k==97||k==177||k==206||k==104))||SourceCapturedAttack41AnonymousOrigin(1090,k)||SourceCapturedAttack41AnonymousOrigin(1321,k)||SourceCapturedAttack41AnonymousOrigin(1153,k)||SourceCapturedAttack41AnonymousOrigin(1269,k);
    return SourceCapturedAttack41FireKind(k)&&torch&&token&&SourceCapturedAttack41FireOrigin(from);
}
// Nominal damage is a SHAPE-validation witness only. Never feed it to damage,
// captured emission arithmetic, heat additions, actor ledgers or collision.
inline bool SourceCapturedAttack41FireShape(uint16_t k,uint8_t fire,bool smallShot,int& nominal)
{
    if(k==104&&fire==1&&!smallShot){nominal=40;return true;}
    if(k==154&&fire==1&&!smallShot){nominal=60;return true;}
    if(k==153&&!fire&&!smallShot){nominal=30;return true;}
    if(k==206&&fire==1&&!smallShot){nominal=60;return true;}
    if(k==177&&!fire&&!smallShot){nominal=30;return true;}
    if(smallShot){if(k!=0||!fire||fire>3)return false;nominal=fire==1?30:fire==2?55:70;return true;}
    if(fire){if(fire>3)return false;if(k==0){nominal=fire==1?40:fire==2?60:80;return true;}if(k==1&&fire==1){nominal=120;return true;}if(k==10&&fire==1){nominal=40;return true;}if(k==105&&fire==1){nominal=160;return true;}return false;}
    switch(k){case 0:case 10:case 15:case 97:nominal=20;return true;case 1:nominal=60;return true;case 8:nominal=FusionUsesSource41Plant(1000)?30:100;return true;case 11:nominal=80;return true;case 108:nominal=320;return true;case 109:nominal=120;return true;default:return false;}
}
}
