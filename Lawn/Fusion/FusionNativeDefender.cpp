#include "FusionNativeShooter267.h"
#include "FusionNativeUltimatePortalNut945_41.h"
#include "FusionNativeWorldActors269.h"
#include "FusionNativeSourceProjectileMotion41.h"
#include "FusionNativeMagnetNut1279_41.h"
#include "FusionNativeUltimateCattail958_41.h"
#include "FusionNativeApple223_41.h"
#include "FusionSourceSetPlant41Data.h"
#include "FusionNativeEquipment.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSuperMachineNut1151_41.h"
#include "FusionNativeSquashPumpkin1202_41.h"
#include "FusionSourceSquashPumpkin1202_41Rules.h"
#include "FusionNativeLittleSquash41.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeMagnetSquashNut5008_41.h"
#include <bit>
#include "FusionNativeElementWallNut41.h"
#include "FusionNativeTemporalWallNut41.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionAnimation.h"
#include "FusionNativeProducer.h"
#include "FusionNativeWallNut41.h"
#include "FusionNativeWallNutWeapons41.h"
#include "FusionNativeGeneratedLobber41.h"
#include "FusionNativeLobber.h"
#include "FusionNativeKinematics41.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativePoison.h"
#include "FusionNativeLoonNut41.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativePotMove41.h"
#include "FusionNativeAnimatorRoot41.h"
#include "FusionNativeEquipment268.h"
#include "FusionSourceBamboo41Rules.h"
#include "FusionPlantTags41.h"
#include "FusionSourcePumpkin41Rules.h"
#include "FusionNativeVisual.h"
#include "FusionNativePlacement.h"
#include "FusionRecipe.h"
#include "FusionPlantKind41Rules.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionMiasmaCollision41.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionDefenderRules.h"
#include "FusionSourcePotExtra41Rules.h"
#include "FusionSourceCherryPot41Rules.h"
#include "FusionSourcePotBuff41Rules.h"
#include "FusionNativeDroppedCards269.h"
#include "FusionNativeTravelBuff369.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeDefender.h"
#include "FusionNativeEffects269.h"
#include "../Net/NetPresentation.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNative.h"
#include "FusionNativeTravelUltimate370.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeCold.h"
#include "FusionNativeUltimateChomper41.h"
#include "FusionNativeFire.h"
#include "FusionNativePoison.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeReactive41.h"
#include "FusionNativeProjectileMetadata.h"
#include "../Projectile.h"
#include "FusionNativeButter.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLaunch41.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeAction266.h"
#include "FusionNativePlantDisable363.h"
#include "FusionEquipmentRules.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include <algorithm>

namespace LawnFusion
{
namespace
{
bool Current(const Plant* plant)
{
    return plant && plant->mApp && plant->mBoard && plant->mApp->mBoard == plant->mBoard &&
        IsNativeFusionBoard(plant->mBoard) &&
        !plant->mDead && plant->mIsOnBoard && plant->mPlantHealth > 0;
}
bool Host(const Plant* plant)
{ return Current(plant) && !plant->mNetGhost && !plant->mApp->NetIsClient(); }
const FusionDefenderProfile* Profile(const Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    const auto* profile = data ? FindFusionDefenderProfile(data->kind) : nullptr;
    return profile && GetNativeSeedForPlant(profile->kind) != SEED_NONE &&
        GetNativeSeedForPlant(profile->kind) == plant->mSeedType ? profile : nullptr;
}
bool SameCell(const Plant* a, const Plant* b)
{ return a && b && a->mBoard == b->mBoard && a->mPlantCol == b->mPlantCol && a->mRow == b->mRow; }
bool Recover(Plant* plant, int amount)
{
    if(const auto*d=GetNativePlantData(plant);d&&FusionUsesSource41Plant(d->kind))return RecoverNativeSourcePlant41(plant,amount);

    if (!Host(plant) || !Profile(plant) || amount <= 0 || plant->mPlantMaxHealth <= 0 ||
        plant->mPlantHealth > plant->mPlantMaxHealth) return false;
    if(!NativeSourcePlantRecoveryAllowed41(plant))return true;
    plant->mPlantHealth = static_cast<int>((std::min)(static_cast<int64_t>(plant->mPlantMaxHealth),
        static_cast<int64_t>(plant->mPlantHealth)+amount));
    NativeDefenderHealthChanged(plant);
    return true;
}
bool Biter(Zombie* zombie, Plant* victim)
{
    const auto* profile=Profile(victim);
    const auto* data=GetNativePlantData(victim);
    const bool sourceButter=(data&&FusionUsesSource41Plant(data->kind))||(profile&&profile->bite==FusionDefenderBite::Butter);
    return Host(victim) && zombie && zombie->mBoard == victim->mBoard && !zombie->mNetGhost &&
        !zombie->mDead && !zombie->IsDeadOrDying() && zombie->mBodyHealth > 0 &&
        (sourceButter?GetNativeSourceZombieData(zombie)!=nullptr:IsNativeFusionGroundZombie(zombie)) &&
        (!GetNativeSourceZombieData(zombie) || sourceButter || (zombie->mZombiePhase == PHASE_ZOMBIE_NORMAL && !zombie->mInPool && !zombie->mOnHighGround)) &&
        !zombie->mMindControlled && !zombie->IsFlying() &&
        zombie->mRow == victim->mRow;
}
}

bool IsNativeDefender(const Plant* plant) { return Profile(plant) != nullptr; }
bool RecoverNativeDefender41(Plant* plant,int amount){return IsNativeSource41Defender(plant)&&Recover(plant,amount);}
namespace {
bool RecoverSourcePlantCore41(Plant*p,float supplied)
{
 const float value=NativeSourceUltimateChomper41Recovery(p,supplied);auto*d=GetNativePlantData(p);if(d->sourceDamage41.timers[0]>0||value<=0)return true;
 const int amount=PlantDamageSourceInt32(value);
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const int sum=std::bit_cast<int32_t>(uint32_t(p->mPlantHealth)+uint32_t(amount));
 if(sum>=0){p->mPlantHealth=sum;NativeSourcePlantHealthEvent41(p,amount,true,false);}
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return true;
 p=key.board->mPlants.DataArrayTryToGet(key.fullUid);d=GetNativePlantData(p);
 const bool threeNut=d->kind==1295;const uint8_t priorStage=d->damageStage;
 const int maximum=IsNativeSourceSuperMachineNut1151_41(p)?NativeSourceSuperMachineNut1151HealthLimit41(p):(d->kind==310||(FusionUsesSource41Plant(d->kind)&&SourceWallNut41JalaKind(d->kind)))?1000000000:IsNativeSourceUltimateChomper41(p)?(std::min)(1000000000,std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)*4u)):(d->kind==1129||d->kind==1013)?int(int64_t(p->mPlantMaxHealth)*4):p->mPlantMaxHealth;
 if(p->mPlantHealth>maximum)p->mPlantHealth=maximum;
 if(threeNut){
  if(priorStage==1)p->mPlantHealth=(std::min)(p->mPlantHealth,int(int64_t(p->mPlantMaxHealth)*2/3));
  else if(priorStage==2)p->mPlantHealth=(std::min)(p->mPlantHealth,p->mPlantMaxHealth/3);
  NativeSourceShooter33HealthChanged41(p);
 }
 NativePlantHealthChanged(p); // Presentation/legacy observers; Event15 was emitted once before LimHealth.
 if(TryReadNativePlant41(key,facts)){p=key.board->mPlants.DataArrayTryToGet(key.fullUid);NativeSourceWallNutRecoverSprite41(p);}return true;
}
}
bool RecoverNativeSourcePlant41(Plant*p,int amount){return RecoverNativeSourcePlant41(p,float(amount));}
bool RecoverNativeSourcePlant41(Plant*p,float amount)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!Host(p)||p->mDead||!d->sourceDamage41.ready||amount<0)return false;
 if(!std::isfinite(amount))return false;
 if(!NativeSourcePlantRecoveryAllowed41(p))return true;
 return RecoverSourcePlantCore41(p,amount);
}
bool RecoverNativeSourcePlantAllocated41(const NativePlant41Key&key,int amount)
{
 NativePlant41Facts facts;if(amount<0||!TryReadNativePlant41(key,facts)||key.app->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(key.board))return false;
 auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);
 if(!d||p->mNetGhost||!d->sourceDamage41.ready||!NativePlantSourceDamage41Valid(*d))return false;
 // A retained managed callback may write HP after Die. Keep the existing
 // native dead flag/removal state; this operation never revives an actor.
 return RecoverSourcePlantCore41(p,amount);
}
bool AddNativeSourcePlantShield41(Plant*p,float value)
{
 auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!Host(p)||p->mDead||!d->sourceDamage41.ready||!std::isfinite(value))return false;
 if(d->kind==228||d->kind==1234||d->kind==5004)return true; // Actual ZombieEndoFlame/SuperFurnace.GetShield is RET.
 const int amount=PlantDamageSourceInt32(value);const int64_t shield=int64_t(d->sourceDamage41.shield)+amount;
 if(shield<0||shield>(std::numeric_limits<int>::max)())return false;
 d->sourceDamage41.shield=int(shield);
 // Actual GetShield invokes virtual LimHealth after the shield addition.
 const int limit=IsNativeSourceSuperMachineNut1151_41(p)?NativeSourceSuperMachineNut1151HealthLimit41(p):(d->kind==310||(FusionUsesSource41Plant(d->kind)&&SourceWallNut41JalaKind(d->kind)))?1000000000:IsNativeSourceUltimateChomper41(p)?(std::min)(1000000000,std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)*4u)):(d->kind==1129||d->kind==1013)?int(int64_t(p->mPlantMaxHealth)*4):p->mPlantMaxHealth;
 p->mPlantHealth=(std::min)(p->mPlantHealth,limit);NativeDefenderHealthChanged(p);return true;
}
void ReceiveNativeSourceMachineRecovery41(Plant*p,int value,bool donorNut)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=310||!FusionUsesSource41Plant(310)||!Host(p)||p->mDead)return;
 const int amount=PlantDamageSourceInt32(float(value)*(donorNut?1.f:10.f));
 if(amount>=0)(void)RecoverNativeSourcePlant41(p,amount);
}
bool TryNativeSourceGoldNutSkill41(Plant* p)
{
    auto*d=GetNativePlantData(p);if(!d||d->kind!=1285||!FusionUsesSource41Plant(1285)||!Host(p)||p->mBoard->mPaused||!NativeSourcePlantFlashSkillReady41(p))return false;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
    if(p->mPlantMaxHealth<1000000000){p->mPlantMaxHealth+=1000;d->sourceAttributeCount41+=1000;}
    float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y))SpawnNativeSourceEffect269(key.board,69,x,float(y-.3*GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);
    if(!(p=ResolveNativeAttributePlant41(key)))return true;
    (void)Recover(p,p->mPlantMaxHealth);if(!(p=ResolveNativeAttributePlant41(key)))return true;
    LawnNet::NetPlaySourceSound284(key.app,42,.5f,1.f);(void)SetNativeSourcePlantFlashCountDown41(p,5.f);return true;
}
bool TryGetNativeSourceLimitDamage41(const Plant* p,int& limit)
{
 const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind))return false;
 switch(d->kind){
 case 234:case 913:case 925:limit=200;return true;
 case 217:case 5002:case 931:case 310:case 945:case 997:limit=1000;return true;
 case 1129:case 1151:limit=p->mPlantMaxHealth;return true;
 case 309:case 1266:case 1013:case 903:case 921:limit=p->mPlantMaxHealth/3;return true;
 case 1423:limit=p->mPlantMaxHealth/4;return true;
 default:return false; // Actual base Plant.get_LimDamage is INT_MAX.
 }
}

bool IsNativeSource41Defender(const Plant* plant)
{const auto* d=GetNativePlantData(plant);return d&&FusionUsesSource41Plant(d->kind)&&Profile(plant);}
namespace {
bool EligibleSourcePotBody(const Plant* plant)
{
 if(!Current(plant))return false;const auto* d=GetNativePlantData(plant);if(!d||d->kind==12)return false;
 if(FusionUsesSource41Plant(d->kind)){uint32_t flags=0;return TryGetNativeSourcePlantTags41(plant,flags)&&!(flags&((1u<<0)|(1u<<14)));}
 // Existing231 neighbours retain their native layer semantics; never pretend
 // a source fresh mask is their current mutable runtime tag state.
 PlantsOnLawn nativeLayers{};plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&nativeLayers);
 return nativeLayers.mNormalPlant==plant||nativeLayers.mPumpkinPlant==plant;
}
bool SourcePotCarry(const Plant* pot)
{
 if(!Current(pot))return false;PlantsOnLawn cell{};auto* board=pot->mBoard;
 board->GetPlantsOnLawn(pot->mPlantCol,pot->mRow,&cell);
 for(const auto* p:{cell.mNormalPlant,cell.mPumpkinPlant,cell.mFlyingPlant})if(p!=pot&&EligibleSourcePotBody(p))return true;
 if(pot->mPlantCol<=0)return false;board->GetPlantsOnLawn(pot->mPlantCol-1,pot->mRow,&cell);
 for(const auto* p:{cell.mNormalPlant,cell.mPumpkinPlant,cell.mFlyingPlant})if(Current(p))
 {const auto* d=GetNativePlantData(p);if(d&&FusionUsesSource41Plant(d->kind)){uint32_t flags=0;if(TryGetNativeSourcePlantTags41(p,flags)&&(flags&(1u<<9)))return true;}
  else if(p->mSeedType==SEED_TALLNUT)return true;}
 return false;
}
bool SourceNutBeingEaten(Plant* p)
{
 Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))
 {if(z->mDead||z->mMindControlled||z->mRow!=p->mRow||!z->mIsEating||GetNativeFusionZombieStatus(z)==1)continue;
  if(z->FindPlantTarget(ATTACKTYPE_CHEW)==p)return true;}
 return false;
}
}
bool CanApplyNativeSource41Defender(Board* board,uint16_t kind,std::string* error)
{
 if(!FusionUsesSource41Plant(kind)||!FindFusionDefenderProfile(kind))return true;
 if(!NativeSourcePlantDamage41WorldSupported(board)){if(error)*error="source41 passive damage/world profile unavailable";return false;}
 return true;
}
bool NativeSource41PotRaisesPlant(const Plant* p)
{
 if(!EligibleSourcePotBody(p))return false;PlantsOnLawn cell{};p->mBoard->GetPlantsOnLawn(p->mPlantCol,p->mRow,&cell);
 const auto* data=GetNativePlantData(cell.mUnderPlant);const auto* profile=Profile(cell.mUnderPlant);
 return data&&FusionUsesSource41Plant(data->kind)&&profile&&profile->family==FusionDefenderFamily::Pot;
}
bool NativeSource41PotBlocksCrush(const Plant* p)
{const auto*d=GetNativePlantData(p);if(d&&d->kind==1372&&FusionUsesSource41Plant(1372))return d->sourceAttribute41.remaining>0;const auto* profile=Profile(p);return IsNativeSource41Defender(p)&&profile&&profile->family==FusionDefenderFamily::Pot&&p->mStateCountdown>0;}
void NativeSource41DefenderTryDisabled(Plant* p)
{const auto* profile=Profile(p);if(Host(p)&&IsNativeSource41Defender(p)&&profile&&profile->family==FusionDefenderFamily::Pot)
 {p->mStateCountdown=0;auto*d=GetNativePlantData(p);d->sourceAbilityCooldown41=0;if(d->kind==1372)d->sourceAttribute41.remaining=0;}}
void MaintainNativeSource41Defender(Plant* p)
{
 if(!IsNativeSource41Defender(p)||!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p))return;
 // Own1413/1205 ReplaceSprite is event-owned; do not re-run it from maintenance.
 if(GetNativePlantData(p)->kind!=1413&&GetNativePlantData(p)->kind!=1205)NativeDefenderHealthChanged(p);auto* d=GetNativePlantData(p);const auto* profile=Profile(p);
 if(d->kind==1010){
    const int hp=p->mPlantHealth;
    if(hp>3000||(hp>2000&&hp<=2667)||(hp>500&&hp<1333))d->sourceNutFlashInterval41=5;
    if((hp>2667&&hp<3000)||(hp>1333&&hp<2000)||hp<500)d->sourceNutFlashInterval41=1;
    d->sourceNutFlashElapsed41+=.01f;
    if(d->sourceNutFlashElapsed41>d->sourceNutFlashInterval41){d->sourceNutFlashElapsed41=0;p->mEatenFlashCountdown=20;}
 }

 if(profile->family==FusionDefenderFamily::Pot)d->sourceAbilityCooldown41=uint16_t((std::max)(0,(std::min)(50,p->mStateCountdown)));
}
namespace {
bool SourceScaredyNutBox41(Plant* p,Zombie* z)
{
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
    std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false;
    if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active)||!active)return false;
    std::array<SourceAttackPoint41,8> points;
    for(unsigned i=0;i<n;++i)points[i]={(polygon[i].x-x)/kFusionBasePixelsX,-(polygon[i].y-y)/GetNativeFusionPixelsY(p->mBoard)};
    bool hit=false;return TrySource1425NearBox41(0,0,points.data(),n,hit)&&hit;
}
void SourceScaredyNutAction41(Plant* p)
{
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
    struct Ref{uint32_t uid;uint16_t id;};std::vector<Ref> targets;Zombie*z=nullptr;
    while(key.board->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&SourceScaredyNutBox41(p,z))targets.push_back({key.board->mZombies.DataArrayGetID(z),z->mNetId});
    for(auto ref:targets){
        if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(ref.uid);
        if(!z||z->mDead||z->mNetId!=ref.id)continue;
        ApplyNativeSourceCaltropKnockBack41(z,2.f);
        if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(ref.uid);
        if(!z||z->mDead||z->mNetId!=ref.id)continue;
        if(CanApplyNativeSourceTypedDamage41(z,6,20,1310,false))ApplyNativeSourceTypedDamage41(z,6,20,1310,false);
        if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(ref.uid);
        float x=0,y=0;if(z&&z->mNetId==ref.id&&GetNativeSourceZombie269NodePoint(z,"",x,y))SpawnNativeSourceEffect269(key.board,107,x,float(y-GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);
        if(!ResolveNativeAttributePlant41(key))return;LawnNet::NetPlaySourceSound284(key.app,64,.5f,1.f);
    }
}
}
bool UpdateNativeSourceScaredyNut41(Plant* p)
{
    auto*d=GetNativePlantData(p);if(!d||d->kind!=1310||!FusionUsesSource41Plant(1310))return false;
    if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||p->mBoard->mTimeStopCounter)return true;
    NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
    if(d->sourceScaredyNutAction41>=0){d->sourceScaredyNutAction41-=.01f;if(d->sourceScaredyNutAction41<=0){d->sourceScaredyNutAction41=-1;SourceScaredyNutAction41(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);}}
    if(NativePlantDisabled363(p)||p->mSquished)return true;d->idleSeconds+=.01f;
    if(p->mBoard->mMainCounter&1)return true;
    PlantsOnLawn layers{};p->mBoard->GetPlantsOnLawn(p->mPlantCol,p->mRow,&layers);
    if(const auto* shell=GetNativePlantData(layers.mPumpkinPlant);shell&&shell->kind==1200){d->sourceScaredyNutNear41=false;return true;}
    bool found=false;Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))
        if(!z->mDead&&Source1425NearTarget41(GetNativeFusionZombieStatus(z),z->mMindControlled)&&SourceScaredyNutBox41(p,z)){found=true;break;}
    if(found&&d->sourceScaredyNutCooldown41<=0){
        d->sourceScaredyNutNear41=true;d->sourceScaredyNutTime41+=.02f;
        if(d->sourceScaredyNutTime41>1.f){d->sourceScaredyNutTime41=0;d->sourceScaredyNutCooldown41=5.f;d->sourceScaredyNutAction41=.5f;}
    }else{
        d->sourceScaredyNutNear41=false;d->sourceScaredyNutTime41=0;
        if(d->sourceScaredyNutCooldown41>0)d->sourceScaredyNutCooldown41-=.02f;
    }
    return true;
}
#include "FusionNativePumpkinExtra41.inc"
#include "FusionSourceSquashPumpkin1202_41.inc"
#include "FusionNativeSourcePumpkin41.inc"
#include "FusionNativeHypnoPumpkin41.inc"
#include "FusionSourcePeaPumpkin41.inc"
#include "FusionSourcePumpkinAttack41.inc"
#include "FusionNativePotExtra41.inc"
#include "FusionNativeCherryPot41.inc"
#include "FusionNativePotBuff41.inc"
#include "FusionNativeXXSPot22641.inc"
#include "FusionNativePotMove41.inc"
#include "FusionNativeSeaPot1460_41.inc"

bool UpdateNativeSource41Defender(Plant* p)
{
 if(!IsNativeSource41Defender(p))return false;
 if(UpdateSourceIfvPumpkinPrefix41(p))return true;
 if(GetNativePlantData(p)->kind==1460&&Host(p)&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING)UpdateNativeSourceSeaPot1460_41(p);
 if(GetNativePlantData(p)->kind==1464&&Host(p)&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING)GetNativePlantData(p)->crushFlags366=0; // Own OnUpdate runs while inactive too.
 // The independent fire layer has no Speed parameter and survives inactive Update.
 if(GetNativePlantData(p)->kind==1413&&Host(p)&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&!NativePlantDisabled363(p))GetNativePlantData(p)->shootSeconds+=.01f;
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p))return true;
 auto* d=GetNativePlantData(p);const auto* profile=Profile(p);
 if(SourcePumpkin41ClockKind(d->kind)){
  NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
  AdvanceNativeAttributeClock41(p,.01f,d->kind==1202?NativeSourceSquashPumpkin1202Attribute41:SourcePumpkinAttribute41);
  p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 }
 if(d->kind==1287){UpdateNativeIcePot41(p);return true;}
 if(d->kind==1380){UpdateNativeHypnoPot41(p);return true;}
 if(d->kind==1091||d->kind==1371){AdvanceNativeAttributeClock41(p,.01f,PumpkinExtraAttribute41);d=GetNativePlantData(p);if(!d||p->mDead)return true;}
 if(d->kind==1299)UpdateNutPumpkin41(p);
 if(d->kind==1255&&!(p->mBoard->mMainCounter&1)&&d->sourceDamage41.lastTakeDamageTime>1.f&&p->mPlantHealth<p->mPlantMaxHealth){
  ++p->mPlantHealth;NativeDefenderHealthChanged(p); // Actual direct health++, independent of RecoverLess.
 }
 if(d->kind==1266){
  AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key& key){
   auto* self=ResolveNativeAttributePlant41(key);if(!self)return true;int count=0;Plant* other=nullptr;
   while(key.board->IteratePlants(other))if(!other->mDead){uint32_t tags=0;if(TryGetNativeSourcePlantTags41(other,tags)&&(tags&Source41Generated::Tag41_nutPlant))++count;}
   auto* data=GetNativePlantData(self);data->sourceAttributeCount41=count;auto*c=EditNativeAttributeClock41(self);SourceAttributeClock41 next;if(c&&TryAssignSourceAttributeCountdown41(*c,1.f,next))*c=next;return true;
  });
 }
 const bool held=profile->family==FusionDefenderFamily::Pot?SourcePotCarry(p):SourceNutBeingEaten(p);
 if(!held)d->idleSeconds+=.01f;
 return true;
}

void InitializeNativeDefender(Plant* plant)
{
    const auto* profile = Profile(plant);
    if (!profile || !Host(plant)) return;
    plant->mPlantMaxHealth = plant->mPlantHealth = profile->maxHealth;
    auto* data = GetNativePlantData(plant);
    data->damageStage = 0;
    if(FusionUsesSource41Plant(profile->kind))
    {
        // Equipment's existing initializer already sampled this same source
        // Awake origin speed. Never sample twice for1027/1028/1029.
        if(!FindFusionEquipmentProfile(profile->kind)||profile->kind==935)data->animationSpeed=RandRangeFloat(.9f,1.1f);
        if(profile->family==FusionDefenderFamily::Pot)
        {plant->mState=STATE_READY;plant->mStateCountdown=50;data->sourceAbilityCooldown41=50;}
        if(SourceHypnoPumpkin41Kind(profile->kind)&&!InitializeHypnoPumpkin41(plant)){plant->Die(255);return;}
        if(profile->kind==1318&&!InitializeSourcePeaPumpkin41(plant)){plant->Die(255);return;}
        if(SourcePumpkinAttack41Kind(profile->kind)&&!InitializePumpkinAttack41(plant)){plant->Die(255);return;}
        if(profile->kind==1202){data->sourceLittleSquash1202_41={};data->sourceAttributeCount41=0;data->sourceAttribute41={true,3.f,-1.f,0.f,false,0};
            if(!InitializeNativeSourceAttack41(plant,SourcePlantAttack41Policy::DamageOnly,0.f)){plant->Die(255);return;}}
        if(profile->kind==1349){data->sourceAttribute41={true,3.f,-1.f,0.f,false,0};plant->mPlantHealth=plant->mPlantMaxHealth/4;} // Own Awake setter then Start quarter-HP prefix.
        if(profile->kind==1413){data->sourceAttributeCount41=0;data->batchMode=0;data->shootSeconds=0;
            if(!InitializeNativeSourceAttack41(plant,SourcePlantAttack41Policy::DamageOnly,0.f)){plant->Die(255);return;}}
        if(profile->kind==1435){data->sourceAttributeCount41=0;data->sourceAttribute41={true,0,-1.f,0,false,0};}
        if(profile->kind==1436){data->sourceAttributeCount41=0;data->sourceAttribute41={true,5.f,-1.f,0,false,0};}
        if(profile->kind==1464){data->crushFlags366=0;data->crushShadowX366=data->crushShadowY366=0;}
        if(profile->kind==1091)data->sourceAttribute41={true,30.f,-1.f,0,false,0};
        if(profile->kind==1371){data->sourceAttribute41={true,RandRangeFloat(.1f,.5f),-1.f,0,false,0};data->sourceAttributeCount41=RandRangeInt(80,95);}
        if(profile->kind==1299){data->sourceAttributeCount41=3;data->sourceNutGrowth41=.01f;}
        if(profile->kind==1285)plant->mPlantMaxHealth+=data->sourceAttributeCount41;
        if(profile->kind==1266){data->sourceAttributeCount41=0;data->sourceAttribute41={true,1.f,-1.f,0.f,false,0};}
    }

    LawnNet::NetTrace("Fusion native Defender init id=%u token=%u kind=%u hp=%d layer=%d pending=%u",
        plant->mNetId,data->instanceToken,data->kind,plant->mPlantHealth,static_cast<int>(profile->layer),profile->pendingDependencies);
}
void NativeDefenderHealthChanged(Plant* plant)
{
    if(IsNativeSourceMagnetNut5008_41(plant)){ReplaceNativeSourceMagnetNut5008_41(plant);return;}
    if(IsNativeSourceElementWallNut41(plant))return; // Own ReplaceSprite is RET for both actual classes.
    const auto* profile = Profile(plant);
    if (!profile || !plant->mApp || !plant->mBoard || plant->mApp->mBoard != plant->mBoard ||
        !IsNativeFusionBoard(plant->mBoard) || !NativeFusionBackgroundValid(static_cast<uint8_t>(plant->mBoard->mBackground)) ||
        plant->mApp->NetIsClient() || plant->mNetGhost || !profile->damageNodes[0] || plant->mDead) return;
    auto* data = GetNativePlantData(plant);
    // Own1413 ReplaceSprite stores GetCrackStatus separately from WallNut
    // front-stage history; exact boundaries must not overwrite damageStage.
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1413)data->batchMode=SourcePumpkinCrack41(plant->mPlantHealth,plant->mPlantMaxHealth);
    if(FusionUsesSource41Plant(data->kind)&&data->kind==1205){
        data->damageStage=SourceHypnoPumpkin41Crack(plant->mPlantHealth,plant->mPlantMaxHealth,data->damageStage);return;
    }
    uint8_t stage = data->damageStage;
    if(FusionUsesSource41Plant(data->kind)&&data->kind==234){
        const int lower=plant->mPlantMaxHealth/3,upper=int(int64_t(plant->mPlantMaxHealth)*2/3);
        const int reached=plant->mPlantHealth<lower?2:plant->mPlantHealth>lower&&plant->mPlantHealth<upper?1:0;
        if(reached>data->sourceAttributeCount41){
            data->sourceAttributeCount41=reached;
            if(auto*c=GetNativeContext(plant->mBoard)){const float next=c->sourcePoints+500.f;if(std::isfinite(next))c->sourcePoints=next;}
            float x=0,y=0;if(GetNativeSourcePlantNodePoint(plant,"",x,y))SpawnNativeSourceEffect269(plant->mBoard,106,x,y,plant->mRenderOrder,true);
            LawnNet::NetPlaySourceSound284(plant->mApp,125,.5f,1.f);
        }
    }

    if (TryGetFusionDefenderDamageStage(plant->mPlantHealth,plant->mPlantMaxHealth,data->damageStage,stage))
        data->damageStage = stage;
}
uint16_t GetNativeDefenderPotKind(Plant* plant)
{
    if (!Current(plant) || !GetNativePlantData(plant) || plant->mPlantCol < 0 || plant->mRow < 0 ||
        plant->mPlantCol >= plant->mBoard->GetColumnCount() || plant->mRow >= GetNativeFusionRowCount(plant->mBoard)) return 0xffff;
    PlantsOnLawn layers{};
    plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&layers);
    const auto* pot = layers.mUnderPlant;
    const auto* profile = Profile(pot);
    return profile && profile->layer == FusionDefenderLayer::Under && Current(pot) && SameCell(plant,pot) ? profile->kind : 0xffff;
}
float GetNativeDefenderLobberInterval(Plant* plant, float original)
{
    const auto* data = GetNativePlantData(plant);
    return data ? FusionDefenderLobberInterval(data->kind,GetNativeDefenderPotKind(plant),original) : original;
}
int GetNativeDefenderCornDenominator(Plant* plant, int original)
{
    const auto* data = GetNativePlantData(plant);
    return data&&FusionUsesSource41Plant(data->kind)?GetNativeSourceCornDenominator41(plant,original):
        data?FusionDefenderCornDenominator(data->kind,GetNativeDefenderPotKind(plant),original):original;
}
bool GetNativeDefenderMelonEnhanced(Plant* plant)
{
    const auto* data = GetNativePlantData(plant);
    return data&&(FusionUsesSource41Plant(data->kind)?GetNativeSourceMelonSputter41(plant):
        FusionDefenderMelonEnhanced(data->kind,GetNativeDefenderPotKind(plant))||NativeTravelUltimate370MelonEnhanced(plant));
}
void NativeDefenderBeforeBite(Zombie* biter, Plant* victim, int biteDamage)
{
    if(SourcePumpkinBeforeBite41(victim,biter))return;
    const auto* profile = Profile(victim);
    FusionDefenderBiteEffect effect;
    const auto* victimKindData=GetNativePlantData(victim);if(!victimKindData||!Biter(biter,victim))return;
    const auto kind=victimKindData->kind;
    if(!TryGetFusionSource41CounterBite50(kind,effect)&&
       (!profile||!TryGetFusionDefenderBiteEffect(kind,biteDamage,effect)))return;
    const bool source41=FusionUsesSource41Plant(kind);
    if(source41&&effect.warm&&!CanApplyNativeSource41Jala(biter))return;
    auto* app=biter->mApp;auto* board=biter->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
    const auto uid=board->mZombies.DataArrayGetID(biter);const auto victimUid=board->mPlants.DataArrayGetID(victim);
    const auto* victimData=GetNativePlantData(victim);const auto victimKind=victimData->kind;const auto victimToken=victimData->instanceToken;
    const auto* sourceBiter=GetNativeSourceZombieData(biter);const int biterKind=sourceBiter?sourceBiter->kind:-1;
    if (effect.shieldlessDamage)
    {
        if(source41)ApplyNativeSourceTypedDamage313(biter,4,effect.shieldlessDamage,false,kind);
        else biter->TakeDamage(effect.shieldlessDamage,1U);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||
           board->mZombies.DataArrayTryToGet(uid)!=biter||board->mPlants.DataArrayTryToGet(victimUid)!=victim)return;
        const auto* currentVictim=GetNativePlantData(victim);const auto* currentBiter=GetNativeSourceZombieData(biter);
        if(!currentVictim||currentVictim->kind!=victimKind||currentVictim->instanceToken!=victimToken||
           (currentBiter?currentBiter->kind:-1)!=biterKind)return;
    }

    if (effect.warm){if(source41)ApplyNativeAction266Jalaed(biter,true);else NativeWarmAfterDamage(biter);}
    if(effect.butteredTicks)
    {
        int ticks=0;
        if(TryGetFusionDefenderButterTicks(kind,biter->mButteredCounter,ticks))
            ApplyNativeFusionButter(biter,ticks,true);
    }
    if (effect.chilledTicks)
    {
        auto* cold = GetOrCreateNativeZombieColdData(biter);
        if (cold)
        {
            // EatEffect first overwrites SetCold10, then adds10 levels. The
            // existing cold primitive alone owns threshold/freeze behavior.
            if(GetNativeColdPolicy(biter).simulation==FusionColdSimulation::Source41)ApplyNativeColdSlow(biter);
            else if(!NativeZombie313ApplyCold(biter,false,effect.chilledTicks))biter->SetColdCounters(effect.chilledTicks,biter->mIceTrapCounter);
            cold->chilledTicks = biter->mChilledCounter;
            cold->frozenTicks = biter->mIceTrapCounter;
            AddNativeColdLevel(biter,effect.coldLevels);
        }
    }
    if (effect.shieldlessDamage || effect.chilledTicks || effect.warm || effect.butteredTicks)
        LawnNet::NetTrace("Fusion native Defender bite plant=%u kind=%u target=%u bite=%d reflect=%d slow=%d levels=%d warm=%d tick=%d",
            victim->mNetId,kind,biter->mNetId,biteDamage,effect.shieldlessDamage,effect.chilledTicks,
            effect.coldLevels,effect.warm?1:0,victim->mBoard->mMainCounter);
    // EatEffect returns false for these effects. Caller still performs the
    // original bite; no source actor, plant timer or native phase is replaced.
}
bool NativeDefenderBlocksDamage(Plant* plant, int sourceDamageType)
{
    const auto* profile = Profile(plant);
    if (!profile || !Host(plant) || profile->layer != FusionDefenderLayer::Under) return false;
    if(FusionUsesSource41Plant(profile->kind))
        return plant->mStateCountdown>0||FusionDefenderBlocksPotDamage(profile->kind,SourcePotCarry(plant),sourceDamageType);
    PlantsOnLawn layers{};
    plant->mBoard->GetPlantsOnLawn(plant->mPlantCol,plant->mRow,&layers);
    const bool carrying = (Current(layers.mNormalPlant) && SameCell(plant,layers.mNormalPlant)) ||
        (Current(layers.mPumpkinPlant) && SameCell(plant,layers.mPumpkinPlant));
    return FusionDefenderBlocksPotDamage(profile->kind,carrying,sourceDamageType);
}
void NativeDefenderElementPulse(Board* board, FusionDefenderElement element, int row)
{
    if (!board || !board->mApp || board->mApp->mBoard != board || board->mApp->NetIsClient() ||
        !IsNativeFusionBoard(board) || !NativeFusionBackgroundValid(static_cast<uint8_t>(board->mBackground)) ||
        (element == FusionDefenderElement::Fire && (row < 0 || row >= GetNativeFusionRowCount(board)))) return;
    Plant* plant = nullptr;
    while (board->IteratePlants(plant))
    {
        if(IsNativeSourceElementWallNut41(plant)&&GetNativePlantData(plant)->kind==997&&(element!=FusionDefenderElement::Fire||plant->mRow==row)){(void)InfluenceNativeSourceHugeNut997_41(plant);continue;}
        const auto* profile = Profile(plant);
        if (!profile || (element == FusionDefenderElement::Fire && plant->mRow != row)) continue;
        const bool sourceTall=FusionUsesSource41Plant(profile->kind)&&(profile->kind==913||profile->kind==925);
        const int amount = sourceTall&&element==FusionDefenderElement::Freeze?
            static_cast<int>(float(plant->mPlantMaxHealth-plant->mPlantHealth)*.1f):
            NativeTravelUltimate370ElementRecovery(plant,element==FusionDefenderElement::Fire,FusionDefenderElementRecovery(profile->kind,element));
        const int before = plant->mPlantHealth;
        if (amount && Recover(plant,amount))
            LawnNet::NetTrace("Fusion native Defender pulse plant=%u kind=%u element=%d before=%d after=%d amount=%d row=%d tick=%d",
                plant->mNetId,profile->kind,static_cast<int>(element),before,plant->mPlantHealth,amount,plant->mRow,board->mMainCounter);
    }
}
bool CanUseNativeDefenderBucket(const Plant* plant, int bucket, FusionDefenderBucketEffect& effect)
{
    const auto* profile = Profile(plant);
    return profile && Current(plant) && TryGetFusionDefenderBucketEffect(profile->kind,bucket,effect);
}
bool ApplyNativeDefenderBucket(Plant* plant, int bucket, Plant* replacement)
{
    FusionDefenderBucketEffect effect;
    if (!Host(plant) || !CanUseNativeDefenderBucket(plant,bucket,effect)) return false;
    const auto* old = GetNativePlantData(plant);
    if (effect.replacementKind != 0xffff)
    {
        const auto* fresh = GetNativePlantData(replacement);
        const auto* expected = FindFusionDefenderProfile(effect.replacementKind);
        if (!Host(replacement) || replacement == plant || !SameCell(plant,replacement) || !Profile(replacement) ||
            !fresh || fresh->kind != effect.replacementKind || !expected || !fresh->instanceToken ||
            fresh->instanceToken == old->instanceToken || fresh->owner != old->owner || fresh->packetId != old->packetId ||
            fresh->randomOrigin != old->randomOrigin || replacement->mPlantMaxHealth != expected->maxHealth ||
            replacement->mPlantHealth != expected->maxHealth) return false;
        const uint16_t beforeId = plant->mNetId, afterId = replacement->mNetId;
        plant->Die(0); // Original UseItem retires the old actor with source Default.
        LawnNet::NetTrace("Fusion native Defender bucket replace old=%u new=%u kind=%u bucket=%d tick=%d",
            beforeId,afterId,effect.replacementKind,bucket,replacement->mBoard->mMainCounter);
        return true;
    }
    if (replacement) return false;
    const int before = plant->mPlantHealth;
    if (!Recover(plant,effect.recoverHealth)) return false;
    LawnNet::NetTrace("Fusion native Defender bucket recover plant=%u kind=%u bucket=%d before=%d after=%d tick=%d",
        plant->mNetId,old->kind,bucket,before,plant->mPlantHealth,plant->mBoard->mMainCounter);
    return true;
}
bool ApplyNativeSource41DefenderFeed(Plant* p,uint16_t incoming)
{
 const auto* d=GetNativePlantData(p);
 if(!Host(p)||!d||!FusionUsesSource41Plant(d->kind)||d->kind!=1334||incoming!=19||
    !NativeSourcePlantDamage41WorldSupported(p->mBoard)||p->mBoard->mPaused)return false;
 int recovered=0;
 if(!TryGetFusionSource41DefenderFeed(d->kind,incoming,p->mPlantHealth,p->mPlantMaxHealth,recovered))return false;
 if(recovered>p->mPlantHealth&&!Recover(p,recovered-p->mPlantHealth))return false;
 p->mEatenFlashCountdown=25;NativePlantHealthChanged(p);return true;
}

#include "FusionSourceApple223_41.inc"
#include "FusionSourceSuperMachineNut1151_41.inc"
#include "FusionSourceWallNut41.inc"
#include "FusionSourceMagnetNut1279_41.inc"
#include "FusionSourceUltimatePortalNut945_41.inc"
#include "FusionSourceWallNutWeapons41.inc"
#include "FusionSourceTemporalWallNut41.inc"
#include "FusionSourceElementWallNut41.inc"
}
