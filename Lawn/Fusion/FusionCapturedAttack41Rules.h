#pragma once
#include "FusionSourceCactus4_41State.h"
#include "FusionSourceCabbageCaltrop1417_41Rules.h"
#include "FusionSourceSetBulletChild41Rules.h"
#include "FusionSourceUltimateMelon914_41Rules.h"
#include "FusionSourceShooterGroup41Rules.h"
#include "FusionCatalog.h"
#include "FusionSourceSpruce41Rules.h"
#include "FusionShooterTiming.h"
#include "FusionLobberRules.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionGeneratedLobber41Rules.h"
#include "FusionSourceStar41Rules.h"
#include "FusionSourceUltimateTorch41Rules.h"
#include "FusionSourceDoomShooter41Rules.h"
#include "FusionSourceCannon41Rules.h"
#include "FusionSplitShooterRules.h"
#include "FusionSourceWindLobber41Rules.h"
#include "FusionSourceThrowerEmission41Rules.h"
#include "FusionSourceShooter33Rules.h"
#include "FusionSourceLanternPea41Rules.h"
#include "FusionSourceShooterGrowth3_41Rules.h"
#include "FusionSourceShooterGraphLeaf41Rules.h"
#include "FusionSourceHamburger243_41Rules.h"
namespace LawnFusion {
inline bool SourceCapturedAttack41Payload(uint16_t k)
{
    // Actual current-attack callers only. Chomper4=literal80, Shulk94=literal16
    // and Spruce127=literal20 deliberately do not enter this damage domain.
    if(SourceSquashDoomClass41(k)||SourceUltimateTorchStar41(k)||SourceUltimateStarClass41(k)||SourceUltimateTorchFlat41(k))return true;
    if(SourceSetBulletChild41Payload(k))return true;
    if(k==91||k==85||k==152||k==146||k==38||k==47||k==106||k==100||k==102)return true;
    if(SourceHamburger243Payload41(k))return true;
    if(SourceSpruce41Projectile(k))return true;
    if(k==261||k==262||k==240||k==164||k==50||k==182||k==130||k==131||k==20||k==180||k==114||k==129||k==171||k==207||k==208||k==210)return true;
    switch(k){case 92:case 7:case 257:case 204:case 253:case 181:case 193:case 37:case 51:case 4:case 5:case 6:case 168:case 178:case 179:case 93:case 87:case 263:case 3:case 29:case 115:case 14:case 110:case 232:case 90:case 95:case 0:case 1:case 2:case 8:case 9:case 10:case 11:case 13:case 15:case 18:case 21:case 22:case 24:case 97:case 105:case 108:case 109:case 175:case 104:case 153:case 154:case 177:case 206:case 227:return true;default:break;}
    return SourceCannon41Projectile(k)||SourceStar41CoreProjectile(k)||SourceDoomProjectile41Kind(k)||FindGeneratedKernel41(k)||FindGeneratedLobber41(k)||FusionSource41LobberProjectile(k);
}
inline bool SourceCapturedAttack41Origin(int from,uint16_t k)
{
    if(from==311&&k==249)return FusionUsesSource41Plant(311);
    if(from==909&&(k==49||k==199))return FusionUsesSource41Plant(909);
    if(from==5003&&k==115)return FusionUsesSource41Plant(5003);
    if(from==1047&&k==28)return FusionUsesSource41Plant(1047);
    if(SourceUltimateMelon914Origin41(from,k)&&FusionUsesSource41Plant(uint16_t(from)))return true;
    if(from==1417&&FusionUsesSource41Plant(1417)&&((k>=61&&k<=64)||SourceUltimateMelon914Payload41(k)))return true;
    if(from<0||!FusionUsesSource41Plant(uint16_t(from))||!SourceCapturedAttack41Payload(k))return false;
    if(SourceCactus4ProjectileOrigin41(from,k))return true;
    if(from==915&&k==85)return true;
    if(((from==1346||from==1363)&&k==55)||(from==991&&k==221))return true;
    if((from==1342&&k==52)||(from==966&&k==188))return true;
    if((from==934&&k==75)||(from==955&&k==169)||(from==302&&k==170))return true;
    if(from==943&&(k==140||k==141))return true;
    if(from==940&&k==111)return true;
    if(from==1303&&k==152)return true;
    if(from==1198&&k==146)return true;
    if(from==903&&k==3)return true;
    if(from==1170&&k==92)return true;
    if((from==1261&&k==59)||(from==1262&&k==52))return true;
    if(from==243)return SourceHamburger243Payload41(k);
    if((from==365&&k==164)||(from==368&&k==7)||(from==353&&k==39)||(from==362&&k==9)||(from==350&&k==8)||(from==352&&k==3)||(from==358&&(k==10||k==50)))return true;
    if(SourceSpruce41OwnsPayload(uint16_t(from),k))return true;
    if(SourceLanternPea41Kind(uint16_t(from))&&k==0)return true;
    if(SourceShooter33ProjectileOrigin41(from,k)||from==1407&&k==0)return true;
    if(SourceShooterGraphLeafProjectileOrigin41(from,k)||SourceShooterGrowth3ProjectileOrigin41(from,k))return true;
    if((from==1347||from==979)&&k==0)return true;
    if(from==312&&(k==261||k==262))return true;
    if(from==309&&k==240)return true;
    if(from==1307&&k==39)return true;
    if(from==235&&(k==130||k==131))return true;
    if(from==1208&&k==114)return true;
    if(k==59&&FindSourceThrowerEmission41(uint16_t(from)))return true;
    if(from==1439&&k==52)return true;
    if(SourceWindLobber41Payload(from,k))return true;
    if((from==965||from==959)&&k==181)return true;
    if((from==1356&&(k==193||k==39))||(from==1488&&k==37)||(from==1365&&k==39))return true;
    if(from==960&&k==182)return true;
    if(from==1478&&k==253)return true;
    if((from==1425||from==1407)&&k==0)return true;
    if(from==1445&&k==0)return true;
    if(from==1484&&k==257)return true;
    if((from==1271||from==1471)&&k==0)return true;
    if((from==1432||from==1007||from==1240)&&k==7)return true;
    if(from==985&&k==204)return true;
    if((from==1168&&k==0)||(from==1165&&(k==15||k==97)))return true;
    if(from==1161&&k==0)return true;
    if((from==1292&&k==153)||(from==1331&&(k==178||k==179)))return true;
    if((from==919||from==962||from==999||from==5000)&&k==87)return true;
    if(from==927&&k==93)return true;
    if(from==249&&k==51)return true;
    if(from==1081&&(k==39||k==40))return true;
    if(from==1013&&k>=4&&k<=6)return true;
    if(SourceShooterGroup41Origin(from,k))return true;
    if(from==1492&&k==263)return true;
    if(from==1348&&k==8)return true;
    if(from==924&&k==14)return true;
    if(from==1042&&k==22)return true;
    if(from==1377&&(k==29||k==115))return true;
    if(SourceCannon41Kind(uint16_t(from))&&SourceCannon41Payload(uint16_t(from))==k)return true;
    if((from==1105||from==1107)&&k==97)return true;
    if(const auto*p=FindFusionSource41ShooterTimingProfile(uint16_t(from));p&&p->projectileKind==k)return true;
    if(const auto*p=FindSourceStar41(uint16_t(from));p&&p->projectile==k)return true;
    for(bool alternate:{false,true})if(const auto*p=FindFusionSource41LobberProfile(uint16_t(from),alternate);p&&p->projectileKind==k)return true;
    if(SourceDoomShooter41Kind(uint16_t(from))&&SourceDoomProjectile41Kind(k))return true;
    return false;
}
inline bool SourceCapturedAttack41FireKind(uint16_t k)
{switch(k){case 110:case 104:case 153:case 154:case 177:case 206:case 0:case 1:case 8:case 10:case 11:case 15:case 97:case 105:case 108:case 109:return true;default:return false;}}
inline bool SourceCapturedAttack41FireOrigin(int from)
{for(uint16_t k:{0,1,8,10,11,15,97,105,108,109,153,177,39,43,44,45,46,243,246,249})if(SourceCapturedAttack41Origin(from,k))return true;return false;}
inline bool SourceCapturedAttack41AnonymousOrigin(uint16_t actualEmitter,uint16_t k)
{
    if(actualEmitter==915&&k==85)return FusionUsesSource41Plant(915);
    if(actualEmitter==1303&&k==152)return FusionUsesSource41Plant(1303);
    if(!FusionUsesSource41Plant(actualEmitter))return false;
    if((actualEmitter==365&&k==164)||(actualEmitter==368&&k==7)||(actualEmitter==353&&k==39)||(actualEmitter==362&&k==9)||(actualEmitter==350&&k==8)||(actualEmitter==352&&k==3)||(actualEmitter==358&&(k==10||k==50)))return true;
    if(actualEmitter==1432&&k==7)return true;
    for(const auto&e:GetFusionSource41SplitEmissionSpecs(actualEmitter))if(e.projectileKind==k&&!e.sourceReportsPlant)return true;
    return false;
}
inline bool SourceCapturedAttack41Report(int from,uint16_t k,uint16_t torch,uint32_t token)
{
    if(SourceSquashDoomClass41(k)&&FusionUsesSource41Plant(902)){const auto input=SourceSquashDoomInput41(k);if(from==-1||SourceCapturedAttack41Origin(from,input))return true;}
    if(from==1047&&k==28&&!torch&&!token)return FusionUsesSource41Plant(1047);
    if(!SourceCapturedAttack41Payload(k))return false;
    if(from==-1&&(k==49||k==189||k==250||k==251))return true; // Real null-owner SetBullet initialization.
    if(FusionUsesSource41Plant(948)){ // The genuine Split_left turn clears torchWood88; report/class remain unchanged.
        if(SourceUltimateTorchStar41(k)){for(uint16_t input:{uint16_t(39),uint16_t(40),uint16_t(41),uint16_t(42),uint16_t(43),uint16_t(44),uint16_t(45),uint16_t(46),uint16_t(48),uint16_t(49),uint16_t(104),uint16_t(189),uint16_t(199),uint16_t(243),uint16_t(246),uint16_t(249),uint16_t(250),uint16_t(251)})if(SourceUltimateStarTorch948Star41(input)==k&&(from==-1||SourceCapturedAttack41Origin(from,input)))return true;}
        for(const auto&t:sourceUltimateStarTorch948Tuples41)if(t.output==k&&(from==-1||SourceCapturedAttack41Origin(from,t.input)||SourceCapturedAttack41FireOrigin(from)))return true;
    }
    if((from==1417||from==-1)&&FusionUsesSource41Plant(1417)&&!torch&&!token&&SourceCabbageCaltrop1417Class41(k)&&SourceSetBulletChild41Payload(k))return true;
    if((from==-1||from==1369)&&FusionUsesSource41Plant(1369)&&!torch&&!token&&SourceSetBulletChild41Payload(k))return true;
    if(k==3&&torch&&token&&FusionUsesSource41Plant(1428)&&(from==-1||SourceCapturedAttack41Origin(from,1)||SourceCapturedAttack41Origin(from,105)||SourceCapturedAttack41FireOrigin(from)))return true;
    if(SourceCapturedAttack41Origin(from,k))return true;
    if(k==232&&torch&&token&&(from==-1||SourceCapturedAttack41Origin(from,2)))return true;
    if(from==1412&&k==39&&FusionUsesSource41Plant(1412))return true; // Actual227 burst copies captured damage/report.
    if(from==-1)return SourceCapturedAttack41AnonymousOrigin(915,k)||SourceCapturedAttack41AnonymousOrigin(1303,k)||SourceCapturedAttack41AnonymousOrigin(365,k)||SourceCapturedAttack41AnonymousOrigin(368,k)||SourceCapturedAttack41AnonymousOrigin(353,k)||SourceCapturedAttack41AnonymousOrigin(362,k)||SourceCapturedAttack41AnonymousOrigin(350,k)||SourceCapturedAttack41AnonymousOrigin(352,k)||SourceCapturedAttack41AnonymousOrigin(358,k)||SourceCapturedAttack41AnonymousOrigin(1432,k)||(torch&&token&&(k==110||k==0||k==15||k==97||k==177||k==206||k==104))||SourceCapturedAttack41AnonymousOrigin(1090,k)||SourceCapturedAttack41AnonymousOrigin(1321,k)||SourceCapturedAttack41AnonymousOrigin(1153,k)||SourceCapturedAttack41AnonymousOrigin(1269,k);
    return SourceCapturedAttack41FireKind(k)&&torch&&token&&SourceCapturedAttack41FireOrigin(from);
}
// Nominal damage is a SHAPE-validation witness only. Never feed it to damage,
// captured emission arithmetic, heat additions, actor ledgers or collision.
inline bool SourceCapturedAttack41FireShape(uint16_t k,uint8_t fire,bool smallShot,int& nominal)
{
    if(k==257&&!fire&&!smallShot){nominal=20;return true;}
    if(k==204&&!fire&&!smallShot){nominal=80;return true;}
    if(k==51&&!fire&&!smallShot){nominal=200;return true;}
    if(k>=4&&k<=6&&!fire&&!smallShot){nominal=80;return true;}
    if(k==3&&!fire){nominal=300;return true;}
    if(k==14&&!fire&&!smallShot){nominal=80;return true;}
    if(k==110&&!fire&&!smallShot){nominal=50;return true;}
    if(k==232&&!fire&&!smallShot){nominal=40;return true;}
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
