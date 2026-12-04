#include "FusionNativeShooterBatch.h"
#include "FusionNativeAttributeClock41.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "FusionNativeFleet5_41.h"
#include "FusionNativeLevitation53_41.h"
#include "FusionNativeStorm339_41.h"
#include "FusionNativeDisablePlant53_41.h"
#include "FusionNativePlantDisable363.h"
#include "FusionShulk268Rules.h"
#include "FusionNativeSnowRider238_41.h"
#include "FusionNativePlacement.h"
#include "FusionSourceExistingPlacement41Contracts.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionNativeRoof350.h"
#include "FusionNativeNpcCherry41.h"
#include "FusionNativePlacement.h"
#include "FusionNativeInstead41.h"
#include "FusionSourceInstead41Rules.h"
#include "FusionNativeUltimateHorse41.h"
#include "FusionNativeUltimateSword24441.h"
#include "FusionNativeUltimateSnow22841.h"
#include "FusionSourceSwordSnow41Rules.h"
#include "FusionNativeIceSword14341.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeObstacle313.h"
#include "FusionNativeBossRoom366.h"
#include "FusionNativeCursePea22941.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionPlantTags41.h"
#include "FusionAnimation.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNative.h"
#include "FusionNativeSnowMap41.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeSourceObstacleFactory313.h"
#include "FusionNativeObstacle313.h"
#include "FusionNativeDrown313Bridge.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeEquipment.h"
#include "FusionNativeBasePlants.h"
#include "FusionNativeGarlic.h"
#include "FusionNativeDefender.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeRemainingLeaves269.h"
#include "FusionNativeFrozenPlant41.h"
#include "FusionNativeNextZombie343State.h"
#include "FusionNativePlacement.h"
#include "FusionNativeVisual.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "../GridItem.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeFrozenPlant41.h"
#include "FusionNativeRemainingPlants269.h"
#include "FusionBasePlantRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionNativeEquipment268.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionSourceCaltrop41Rules.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeSourceGraph313.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include <algorithm>
#include <cmath>
#include <limits>
#include <climits>
#include "FusionNativeHostileProjectile.h"
#include "FusionNativeSpruce41.h"
#include "FusionNativePortalPea114.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeHorse41.h"
#include "FusionNativeGarg41.h"
#include "FusionNativeBoatSub41.h"
#include "FusionNativeDolphin24941.h"
#include "FusionNativeNpcCherry41.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativePoison.h"
#include "FusionNativeCold.h"
#include "FusionSourceZombieTypes313.h"
#include <bit>
#include "FusionNativeLostMachine41.h"
#include "FusionNativeSourceSignal41.h"
#include "FusionSourceHypnoPot41Rules.h"
#include "FusionNativeProducer.h"
#include "../SeedPacket.h"
#include "FusionSourceHorse41Rules.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeBossRoom366.h"
#include "FusionNativeSnowGun363.h"
#include "FusionNativeSnowZombie363.h"
#include "FusionSourceHealthScale41Rules.h"
#include <bit>
#include "FusionSourceSquash41Rules.h"
#include "FusionMiasmaCollision41.h"
#include "FusionGeneratedKernel41Rules.h"
#include <string_view>
namespace LawnFusion
{
namespace
{
uint16_t Kind(const Zombie* z){const auto* d=GetNativeSourceZombieData(z);return d?d->kind:0xffff;}
bool Host(const Zombie* z){return z&&z->mApp&&IsNativeSourceWorld313(z->mBoard)&&!z->mNetGhost&&!z->mApp->NetIsClient()&&FusionExtendedZombie347Kind(Kind(z));}
struct Owner
{
 LawnApp* app;Board* board;uint32_t uid;uint16_t kind;
 explicit Owner(Zombie* z):app(z->mApp),board(z->mBoard),uid(board->mZombies.DataArrayGetID(z)),kind(Kind(z)){}
 Zombie* Get()const{if(app->mBoard!=board)return nullptr;auto* z=board->mZombies.DataArrayTryToGet(uid);const auto* d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&d->kind==kind&&d->instanceToken==uid?z:nullptr;}
};
bool Reject(const char* why,std::string* e){if(e)*e=why;return false;}
bool ReadyEffect(Board* b,uint16_t source,std::string* e){return EnsureNativeSourceEffect269(b,source,e);}
bool Explosion(Zombie* z,int row,float sx,float sy,NativeJackbox300Explosion& out)
{
 float gx=0,gy=0;if(!z||!GetNativeSourceZombieData(z)||!NativeSourceGroundAnchor313(z,gx,gy))return false;
 NativeJackbox300Explosion e;e.ownerId=z->mNetId;e.ownerToken=GetNativeSourceZombieData(z)->instanceToken;e.sourceKind=Kind(z);e.row=row;e.fromWave=z->mFromWave;e.controlled=z->mMindControlled;e.renderOrder=z->mRenderOrder;
 if(!NativeSourcePointToBoard313(z->mBoard,row,gy,sx,sy,e.centerX,e.centerY))return false;
 e.shadowX=e.centerX;e.shadowY=e.centerY;out=e;return true;
}
bool BirthPlan(Zombie* z,int level,std::vector<FusionExtended347Birth>& out)
{
 const auto* s=GetNativeExtendedZombie313(z);float x=0,y=0;
 return s&&NativeSourcePoint313(z,"axis",x,y)&&PlanFusionExtended347Births(Kind(z),s->sourceStatus,level,GetNativeFusionRowCount(z->mBoard),z->mBoard->GetColumnCount(),z->mMindControlled,x,out);
}
bool BirthBudget(Board* b,const std::vector<FusionExtended347Birth>& children,FusionSourceDeathBudget319& peak,std::string* e)
{std::vector<uint16_t> kinds;for(const auto& child:children)kinds.push_back(child.kind);return kinds.empty()||(GetNativeSourceZombieBirthBudget319(b,kinds,peak,e)&&CanAllocateNativeSourceBudget319(b,peak,e));}
bool StartChildPop(Zombie* child)
{
 auto* s=EditNativeJackbox309(child);if(!s||!s->initialized||s->failed||!s->boxPresent)return false;
 const auto& h=GetNativeJackbox309Hooks();std::string error;
 if(!h.preflight(child,NativeJackbox300Operation::Pop,nullptr,false,&error))return false;
 // Exact Jackbox.Pop contract: countdown0, pop trigger, status11,
 // sound90/91 and pause its genuine source loop. The normal controller then
 // enters its real Pop phase; no synthetic clock advance or instant blast.
 s->countdown=0;s->popTriggered=true;s->audioPlaying=false;
 const int sound=h.randomInt(child->mBoard,90,92);if(sound<90||sound>=92)return false;
 h.sound(child,uint16_t(sound),.5f);h.audio(child,NativeJackbox300Audio::Pause);return true;
}
bool Births(Zombie* z,int level)
{
 std::vector<FusionExtended347Birth> plan;if(!BirthPlan(z,level,plan))return false;Owner owner(z);
 for(const auto& entry:plan)
 {
  z=owner.Get();if(!z)return true;float sx=entry.sourceX,sy=0;
  if(entry.column>=0)
  {const float bx=float(z->mBoard->GetCellCenterX(entry.column,entry.row));float ground=0,unused=0;if(!NativeSourceGroundAnchor313(z,unused,ground)||!NativeBoardPointToSource313(z->mBoard,entry.row,ground,bx,ground,sx,sy))return false;}
  NativeSourceZombieSpawnRequest request;request.kind=entry.kind;request.row=entry.row;request.friendly=entry.controlled;
  request.positioned=true;request.shadowX=float(z->mBoard->GetCellCenterX(0,entry.row)+(sx+4.8f)*kFusionBasePixelsX);
  auto* born=SpawnNativeSourceZombie(z->mBoard,request);if(!born)return false;
  if(entry.popImmediately&&!StartChildPop(born))return false;
  if(entry.column>=0)
  {float x=0,y=0;if(!NativeSourcePoint313(born,"",x,y)||!GetNativeExtendedZombie313Hooks().effect(born,11,x,y))return false;}
 }
 return true;
}
}
#include "FusionNativeEndoflame259.inc"
#include "FusionNativeSnowBroad41.inc"
#include "FusionNativeJacksonA41.inc"
#include "FusionNativePickaxeUnderground41.inc"
#include "FusionNativeHypnoPickaxe75.inc"
#include "FusionNativeLostSnow41.inc"
#include "FusionNativeWaterJackbox41.inc"
#include "FusionNativeBlackJackbox253.inc"
#include "FusionNativeLoonNut41.inc"
#include "FusionNativeChickenImp68.inc"
#include "FusionNativePatrolDolphin41.inc"
#include "FusionNativeSnowShield50.inc"
#include "FusionNativeLevitation41.inc"
#include "FusionNativeSuperLevitation236.inc"
#include "FusionNativeEternal41.inc"
#include "FusionNativeEternal331.inc"
#include "FusionNativeEternal332.inc"
#include "FusionNativeBedRock132.inc"
#include "FusionNativeTrainingDummy54.inc"
#include "FusionNativePortalDoor52.inc"
#include "FusionNativePortalBalloon250.inc"
#include "FusionNativeHorse41.inc"
#include "FusionNativeHorseRiders41.inc"
#include "FusionNativeLostMachine41.inc"
#include "FusionNativeSourceSignal41.inc"
#include "FusionNativeGarg41.inc"
static constexpr const char*BoatShoot71_41="body2_inwater/Imp";
#include "FusionNativeBoatSub41.inc"
static constexpr const char*Dolphin249Shoot41="front/tailA/body/Head/GatlingPea_mouth";
#include "FusionNativeDolphin24941.inc"
static constexpr const char*TrainPositions25541[]={"GatlingBlackFootball","GatlingBlackFootball_1","GatlingBlackFootball_2","GatlingBlackFootball_3"};
#include "FusionNativeFleet5_41.inc"
static constexpr const char*ChomperShoot13541Path="Zombie_head/UltimateChomper/Chomper_inside/Shoot";
static constexpr const char*ImpKingShoot23441="Imp/Shoot";
static constexpr const char*FootballFlagPaths26041[]={"flag2_1","flag1_1","flag3_1"};
static constexpr uint16_t FootballPool26041[]={9,78,79,66,109,256,257,204,61};
#include "FusionNativeRemaining6_41.inc"
#include "FusionNativeLevitation53_41.inc"
#include "FusionNativeStorm339_41.inc"
#include "FusionNativeDisablePlant53_41.inc"
#include "FusionNativeSnowRider238_41.inc"
#include "FusionNativeInstead41.inc"
static constexpr const char*UltimateHorseMuzzle22941="Zombie/GatlingPea_head/paokou3_mid";
static constexpr const char*UltimateHorseChild22941="Zombie";
static constexpr const char*UltimateHorseMuzzle23041="Zombie_football_head/HeadPos/GatlingPea_head/paokou3_mid/Shoot";
static constexpr const char*UltimateHorseMuzzle23141="Zombie/Zombie_football_rightarm_hand/flagrod/Flag";
static constexpr const char*UltimateHorseChild23141="Zombie";
static constexpr const char*UltimateSnowShoots22841[]={"Weapons/Q_1","Weapons/Q_2","Weapons/Q_3","Weapons/Q_4"};
static constexpr const char*UltimateSwordCenter24441="SwordCenter";
#include "FusionNativeUltimateHorse41.inc"
#include "FusionNativeHorseBoss23141.inc"
#include "FusionNativeUltimateSword24441.inc"
#include "FusionNativeUltimateSnow22841.inc"
int NativeUltimateFootballDrownCount343(const Board* b)
{const auto* c=GetNativeContext(b);return c&&IsNativeSourceWorld313(b)?c->extendedBoard313.ultimateFootballDrownCount:0;}
bool CommitNativeExtended347Factory(Zombie* z)
{
 if(!Host(z)||Kind(z)!=218||z->mMindControlled)return Kind(z)!=218||z&&z->mMindControlled;
 auto* s=EditNativeExtendedZombie313(z);auto* c=GetNativeContext(z->mBoard);
 if(!s||!s->initialized||s->failed||!c||s->boardCounted347)return s&&s->boardCounted347;
 if(c->extendedBoard313.ultimateFootballDrownCount==(std::numeric_limits<int32_t>::max)())return false;
 ++c->extendedBoard313.ultimateFootballDrownCount;s->boardCounted347=true;return true;
}
bool EnsureNativeExtended347Resources(Board* b,uint16_t kind,std::string* e)
{
 if(!IsNativeSourceWorld313(b)||!FusionExtendedZombie347Kind(kind))return false;
 if(SourceRemaining6Kind41(kind)){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel())return false;
  if(kind==73&&!CanCreateNativeSourceFreeSet41(b,228,0))return false;
  if(kind==234||kind==235){const uint16_t other=kind==234?235:234;if(!EnsureNativeSourceZombieVisuals(b,other,e)||!CanQueryNativeSourceZombieRoot273(b,other))return false;
   for(uint16_t sound:{43,110,111})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;}
  if(kind==260){for(auto candidate:FootballPool26041)if(!EnsureNativeSourceZombieClosure280(b,std::span(&candidate,1),e))return false;
   const uint16_t contacts[]={220,305};if(!EnsureNativeSourceZombieClosure280(b,contacts,e))return false;
   for(uint8_t variant:{0,1,2,4,5,6})if(!EnsureNativeSourceObstacle313Resources(b,FusionSourceObstacle313Kind::FootballFlag260,variant,e))return false;}
  if(kind==261){const uint16_t children[]={207,217};if(!EnsureNativeSourceZombieClosure280(b,children,e))return false;}
  if(kind==260||kind==261)for(uint16_t sound:{8,9,43,69,74})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
  if(kind==135&&(!EnsureNativeProjectileVisuals(b,3)||!PrepareNativeSourceSuperCherry41(b)))return false;
  if(kind==135)for(uint16_t sound:{3,4,5,6,49})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 }
 if(kind==228||kind==244){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel())return false;
  for(uint16_t sound:{0,1,2,23,64,68,74,133,138})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
  if(kind==228&&(!CanCreateNativeIceSword14341(b,0,1000,true)||!CanCreateNativeSourceSnowBall41(b,0,50,8,true)||!EnsureNativeSourceObstacle313Resources(b,FusionSourceObstacle313Kind::BigSnowBall228,0,e)))return false;
 }
 if(kind==231){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel()||!EnsureNativeSourceObstacle313Resources(b,FusionSourceObstacle313Kind::SwordQi,0,e)||!EnsureNativeSourceObstacle313Resources(b,FusionSourceObstacle313Kind::SwordQi,1,e))return false;
  for(uint16_t sound:{40,42,74,141})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 }
 if(kind==229||kind==230){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel()||!EnsureNativeProjectileVisuals(b,229))return false;
  for(uint16_t sound:{0,1,2,3,4,5,6,40,141,142})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 }
 if(SourceFleet5Kind41(kind)){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel())return false;
  for(uint16_t sound:{5,6,42,43})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 }
 if(kind==249){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel()||!EnsureNativeProjectileVisuals(b,1)||!EnsureNativeProjectileVisuals(b,3)||!PrepareNativeSourceSuperCherry41(b))return false;
  for(uint16_t sound:{0,1,2,74})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 }
 if(FusionBoatSub41Kind(kind)){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel())return false;
  for(uint16_t sound:{8,9,43,75,77,110,111})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 }
 if(FusionSourceGargFamily41Kind(kind)){
  if(!NativeSourceDamage41WorldSupported(b)||b->mApp->IsIZombieLevel())return false;
  for(uint16_t sound:{8,9,41,74,75,112})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
  if((kind==76||kind==240)&&!EnsureNativeDrownWeapon313Visuals(b,e,1,true))return false;
  if(kind==241&&!EnsureNativeNpc41Effect(b,11,e))return false;
 }
 if(FusionLostMachine41Kind(kind))for(uint16_t sound:{0,1,2,3,4,5,6,7,64})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(kind==99&&(!EnsureNativeSnowBall363Resources(b,e)||!EnsureNativeProjectileVisuals(b,256)||!EnsureNativeSourceEffect269(b,116,e)))return false;
 if(HorseRider41Kind(kind)&&(!NativeSourceDamage41WorldSupported(b)||!EnsureNativeProjectileVisuals(b,11)||!EnsureNativeNpc41Effect(b,11,e)))return false;
 if(HorseRider41Kind(kind))for(uint16_t sound:{3,4,40,72,73,77,142})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if((kind==69||kind==232)&&!NativeSourceDamage41WorldSupported(b))return false;
 if(kind==69||kind==232)for(uint16_t sound:{5,6,7,8,9,72,73,77,141,142})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(kind==250&&(!NativeSourceDamage41WorldSupported(b)||!EnsureNativeNpc41Effect(b,11,e)||!LawnNet::NetSourceSound284Ready(b->mApp,77)||!LawnNet::NetSourceSound284Ready(b->mApp,86)))return false;
 if(kind==52&&(!NativeSourceDamage41WorldSupported(b)||!EnsureNativeProjectileVisuals(b,114)||!EnsureNativeSourceEffect269(b,11,e)||!CanCreateNativeEquipmentVisual(b,FusionEquipmentType::PortalHeart)))return false;
 if(kind==54&&(b->mApp->IsIZombieLevel()||!NativeSourceDamage41WorldSupported(b)))return false; // Actual IZE Event0/HP1e9/Die-noop is a separate world contract.
 if(kind==50&&(!EnsureNativeSnowBall363Resources(b,e)||!LawnNet::NetSourceSound284Ready(b->mApp,131)||!LawnNet::NetSourceSound284Ready(b->mApp,5)||!LawnNet::NetSourceSound284Ready(b->mApp,6)))return false;
 if(kind==132)for(uint16_t card:{245,256})if(!EnsureNativePortraitVisuals(b,card)||GetNativeSeedForPlant(card)==SEED_NONE)return false;
 if(kind==332&&(!EnsureNativeNpc41Effect(b,11,e)||!LawnNet::NetSourceSound284Ready(b->mApp,42)||!LawnNet::NetSourceSound284Ready(b->mApp,129)||!LawnNet::NetSourceSound284Ready(b->mApp,130)))return false;
 if(kind==331&&!LawnNet::NetSourceSound284Ready(b->mApp,42))return false;
 if(FusionEternal41Kind(kind)&&(!EnsureNativeSourceEffect269(b,36,e)||!LawnNet::NetSourceSound284Ready(b->mApp,40)))return false;
 if(kind==236)for(uint16_t sound:{127,128})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(FusionLevitationActive41Kind(kind)&&!EnsureNativeSourceEffect269(b,34,e))return false;
 if(kind==68&&!EnsureNativeNpc41Effect(b,11,e))return false;
 if(FusionPatrolDolphin41Kind(kind))for(uint16_t sound:{5,6})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(FusionDirectBodySmall41Kind(kind))for(uint16_t sound:{5,6,7})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(kind==259)return EnsureNativeSourceZombieVisuals(b,kind,e)&&CanQueryNativeSourceZombieRoot273(b,kind)&&CanCreateNativeRemaining269Fertilize(b,1,e);
 if(!EnsureNativeSourceZombieVisuals(b,kind,e)||!CanQueryNativeSourceZombieRoot273(b,kind))return false;
 for(auto child:FusionExtended347Dependencies(kind))
 {if(FusionExtendedZombie347Kind(child)){if(!EnsureNativeExtended347Resources(b,child,e))return false;}else if(!EnsureNativeSourceZombieClosure280(b,std::span(&child,1),e))return false;}
 if(kind==54)for(uint16_t sound:{5,6})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(kind==132)for(uint16_t sound:{5,6,8,9})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 if(kind==262)for(uint16_t sound:{129,130})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return Reject("Snow262 bite sound unavailable",e);
 for(uint16_t sound:{3,4,43,53,74,76,90,91})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return Reject("347 genuine source sound unavailable",e);
 if((kind==205||kind==206||kind==221)&&!ReadyEffect(b,34,e))return false;
 if((kind==210||kind==219)&&(!ReadyEffect(b,54,e)||!CanCreateNativeEquipmentVisual(b,FusionEquipmentType::SuperMachine)))return false;
 if((kind==218||kind==220||kind==221||kind==224)&&(!ReadyEffect(b,11,e)||!ReadyEffect(b,42,e)))return false;
 if(FusionFootballDrown41Kind(kind)||kind==218)return EnsureNativeSourceObstacle313Resources(b,FusionSourceObstacle313Kind::DrownWeapon,kind==218?3:0,e);
 if(kind==206)return EnsureNativeSourceObstacle313Resources(b,FusionSourceObstacle313Kind::KirovBomb,1,e);
 if(kind==221)return EnsureNativeSourceObstacle313Resources(b,static_cast<FusionSourceObstacle313Kind>(5),0,e);
 return true;
}
bool PreflightNativeExtended347(Zombie* z,NativeExtended347Operation op,std::string* e)
{
 if(!Host(z)||!EnsureNativeExtended347Resources(z->mBoard,Kind(z),e))return false;
 const auto kind=Kind(z);FusionSourceDeathBudget319 peak;std::vector<FusionExtended347Birth> births;
 if(kind==255&&op==NativeExtended347Operation::Death&&!TrainBudget25541(z,e))return false;
 if(op==NativeExtended347Operation::Attribute&&(kind==218||kind==221))
 {if(!BirthPlan(z,0,births)||!BirthBudget(z->mBoard,births,peak,e))return false;}
 if(op==NativeExtended347Operation::Pop&&kind==224)
 {
  // Both possible real child groups are ready BEFORE selecting a random branch.
  // They are alternatives, so reserve their component-wise maximum, not sum.
  FusionSourceDeathBudget319 alternatives[2];
  for(int branch=0;branch<2;++branch)if(!BirthPlan(z,branch,births)||!BirthBudget(z->mBoard,births,alternatives[branch],e))return false;
  peak.zombies=(std::max)(alternatives[0].zombies,alternatives[1].zombies);peak.reanimations=(std::max)(alternatives[0].reanimations,alternatives[1].reanimations);peak.attachments=(std::max)(alternatives[0].attachments,alternatives[1].attachments);
 }
 if(op==NativeExtended347Operation::Throw&&(kind==205||kind==220))
 {const uint16_t child=kind==205?206:204;if(!GetNativeSourceZombieBirthBudget319(z->mBoard,std::span(&child,1),peak,e))return false;}
 if(op==NativeExtended347Operation::Throw&&(FusionFootballDrown41Kind(kind)||kind==218||kind==206||kind==221))++peak.projectiles;
 if(op==NativeExtended347Operation::Death&&kind==132){float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;if(int((x+5.6f)/1.35f)<=z->mBoard->GetColumnCount()){if(!CanCreateNativeDroppedCard269(z->mBoard,245,0)||!CanCreateNativeDroppedCard269(z->mBoard,256,0))return false;++peak.coins;}}
 if(op==NativeExtended347Operation::Death&&kind==68){const uint16_t child[]={37};if(!GetNativeSourceZombieBirthBudget319(z->mBoard,child,peak,e))return false;}
 if(op==NativeExtended347Operation::Death&&(kind==210||kind==219))
 {if(!CanCreateNativeEquipment(z->mBoard,FusionEquipmentType::SuperMachine))return false;++peak.coins;}
 if(!CanAllocateNativeSourceBudget319(z->mBoard,peak,e))return false;
 if((kind==224&&(op==NativeExtended347Operation::Pop||op==NativeExtended347Operation::Death))||kind==221&&op==NativeExtended347Operation::Throw)
 {
  float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
  const int first=op==NativeExtended347Operation::Death?z->mRow:0,last=op==NativeExtended347Operation::Death?z->mRow+1:GetNativeFusionRowCount(z->mBoard);
  for(int row=first;row<last;++row){NativeJackbox300Explosion explosion;float land=0;if(!NativeSourceRowLandY313(z->mBoard,x,row,land)||!Explosion(z,row,x,land+.5f,explosion)||!CanEmitNativeSourceZombieExplosion343(z->mBoard,explosion,e,kind==221?2:0))return false;}
 }
 return true;
}
bool InitializeNativeExtended347Fields(Zombie* z,NativeExtendedZombie313State& s,const NativeExtendedZombie313Hooks& h)
{
 const auto kind=Kind(z);if(!Host(z))return false;
 if(kind==339)return true;
 if(kind==53){s.sourceStatus=10;s.uniqueSpeed=2;return true;}
 if(kind==238){s.sourceStatus=43;return true;}
 if(FusionRandomZombie360Kind(kind))return true;
 if(SourceRemaining6Kind41(kind)){auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;if(kind==261)s.attributeCountdown=10.f;return true;}
 if(kind==228||kind==244){auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;s.attributeCountdown=kind==228?3.f:7.f;if(kind==244)s.sourceStatus=45;return true;}
 if(kind==231){auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;s.sourceStatus=38;s.attributeCountdown=5;return true;}
 if(kind==229||kind==230){auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;
  s.attributeCountdown=.1f;if(kind==229)s.sourceStatus=36;return true;}
 if(SourceFleet5Kind41(kind)){
  auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;
  if(SourceLegionKind41(kind))s.sourceStatus=28; // Actual Awake isSplited=true; prefab attributeCountDown=0.
  if(kind==255)s.attributeCountdown=.1f;
  return true;
 }
 if(kind==249){
  auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;
  s.attributeCountdown=.5f;s.attackDamage=300;return true;
 }
 if(FusionBoatSub41Kind(kind)){
  auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;
  if(kind==71)z->mInPool=true;return true;
 }
 if(FusionSourceGargFamily41Kind(kind)){
  auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;
  s.sourceStatus=0;auto*d=GetNativeSourceZombieData(z);
  if(kind==233){const int eye=h.randomInt(z->mBoard,0,4);if(eye<0||eye>=4)return false;d->sourceArmedEye23341=uint8_t(eye);}
  if(kind==76||kind==240){z->mInPool=true;d->sourceDrownGargWeapons41=7;if(kind==240)s.attributeCountdown=1.f;}
  if(kind==241)s.attackDamage=4800;return true;
 }
 if(FusionLostMachine41Kind(kind)){auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;
  if(kind==94)s.attackDamage=400;if(kind==99)s.attributeCountdown=1.f;return true;}
 if(HorseRider41Kind(kind)){s.attributeCountdown=1.5f;if(kind==251)s.sourceStatus=43;auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;return true;}
 if(kind==69||kind==232){auto&next=GetNativeContext(z->mBoard)->nextZombies343[z->mBoard->mZombies.DataArrayGetID(z)];next={};next.initialized=true;return true;}
 if(kind==250){auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;return true;}
 if(kind==52){s.attributeCountdown=h.randomFloat(z->mBoard,.5f,1.5f);auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;return true;}
 if(kind==54){auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;return true;}
 if(kind==132){s.attributeCountdown=h.randomFloat(z->mBoard,13.22f,22.68f);s.attackDamage=50;return true;}
 if(kind==332){s.attributeCountdown=h.randomFloat(z->mBoard,4.4f,7.54f);auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;return true;}
 if(kind==331){s.attributeCountdown=h.randomFloat(z->mBoard,4.4f,7.54f);auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;return true;}
 if(kind==330)return true;
 if(kind==236){s.sourceStatus=10;s.attributeCountdown=2.f;return true;}
 if(kind==245){s.sourceStatus=10;s.attributeCountdown=1.f;return true;}
 if(kind==50){s.sourceStatus=26;return true;}
 if(kind==67){auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v={};v.initialized=true;return true;}
 if(kind==75){s.sourceStatus=12;s.uniqueType=3;auto&next=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];next={};next.initialized=true;next.pickaxeRiseColumn41=h.randomInt(z->mBoard,2,9);return true;}
 if(FusionLoonNut41Kind(kind)){h.sound(z,53,.5f);return true;}
 if(kind==253){const bool early=h.randomInt(z->mBoard,0,100)<5;s.attributeCountdown=h.randomFloat(z->mBoard,early?4.4f:13.22f,early?7.54f:22.68f);return true;}
 if(kind==239){z->mInPool=true;return true;}
 if(FusionLostSnow41Kind(kind)){s.sourceStatus=kind==95?43:0;auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v={};v.initialized=true;return true;}
 if(FusionPickaxeUnderground41Kind(kind)){s.sourceStatus=12;s.attributeCountdown=kind==320?.03f:0;auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v={};v.initialized=true;v.pickaxeRiseColumn41=h.randomInt(z->mBoard,2,9);return true;}
 if(FusionJacksonA41Kind(kind)){s.sourceStatus=32;s.attributeCountdown=3;auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v={};v.initialized=true;return true;}
 if(kind==86&&NativeSourceSnowMap41Present(z->mBoard)){
  s.sourceStatus=43;if(!PlayNativeSourceGraph313(z,*h.graph.stateFor(z),0,"skating",0,h.graph))return false;
  return StartNativeSourceBigSnow41(z->mBoard,true); // Actual SuperPenguin.Start QuickSnow.
 }
 if(FusionSnowBroad41Kind(kind)){if(kind==57){s.sourceStatus=31;s.visible=false;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Jump);}return true;}
 if(kind==259){s.attributeCountdown=2.5f;auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v={};v.initialized=true;return true;}
 if(kind==205||kind==206){s.sourceStatus=10;s.bombPresent=true;GetNativeSourceZombieData(z)->sourceStatusLevel=kind==205?-10:7;}
 if(FusionFootballDrown41Kind(kind)||kind==218)
 {const int lo=FusionFootballDrown41Kind(kind)?5:3,hi=FusionFootballDrown41Kind(kind)?10:6;const int a=h.randomInt(z->mBoard,lo,hi);if(a<lo||a>=hi)return false;s.throwTime=float(a);if(FusionFootballDrown41Kind(kind))s.sourceStatus=30;if(kind==218){const int b=h.randomInt(z->mBoard,2,4);if(b<2||b>=4)return false;s.throwTime=float(b);s.bombPresent=true;}}
 s.attributeCountdown=kind==218?1.5f:kind==220||kind==221||kind==224?3.f:0;
 if(kind==220)s.attackDamage=200;
 if(kind==210||kind==219)h.sound(z,53,.5f);if(kind==205)h.sound(z,76,1);
 return true;
}
bool ResolveNativeExtended347Damage(Zombie* z,int raw,bool fix,int& resolved,int sourceReportType)
{
 auto* s=EditNativeExtendedZombie313(z);if(!Host(z)||!s)return false;FusionExtended347DamagePlan p;
 if(FusionRandomZombie360Kind(Kind(z)))return ResolveNativeSourceBaseDamage315(z,raw,fix,resolved,sourceReportType);
 if(SourceFleet5Kind41(Kind(z)))return ResolveNativeSourceBaseDamage315(z,raw,SourceLegionKind41(Kind(z))?false:fix,resolved,sourceReportType);
 if(FusionSourceGargFamily41Kind(Kind(z))){int transformed=0;bool immune=false;if(!NativeGarg41RawDamage(z,raw,fix,transformed,immune))return false;
  if(immune){resolved=0;return true;}return ResolveNativeSourceBaseDamage315(z,transformed,fix,resolved,sourceReportType);}
 if(!TryPlanFusionExtended347Damage(Kind(z),s->sourceStatus,z->mMindControlled,raw,s->attributeCountdown,p))return false;
 if(p.ignored){resolved=0;return true;}
 if(!ResolveNativeSourceBaseDamage315(z,p.raw,fix,resolved))return false;
 resolved=(std::min)(resolved,p.maximumResolved);s->attributeCountdown=p.attributeCountdown;return true;
}
bool ApplyNativeExtended347Charred(Zombie* z,int raw,bool fix)
{
 const auto kind=Kind(z);if(kind!=218&&kind!=219&&kind!=220&&kind!=221&&kind!=224)return false;
 return !Host(z)||ApplyNativeSourceTypedDamage313(z,10,raw,fix);
}
int NativeExtended347AttackDamage(const Zombie* z,int fallback)
{const auto* s=GetNativeExtendedZombie313(z);if((Kind(z)==249||Kind(z)==241||Kind(z)==94||Kind(z)==132)&&s)return s->attackDamage;return Kind(z)==220&&s&&s->attackDamage>=200?s->attackDamage:fallback;}
bool UpdateNativeExtended347Fields(Zombie* z,NativeExtendedZombie313State& s,const NativeExtendedZombie313Hooks& h)
{
 if(!Host(z)||z->mDead)return false;const auto kind=Kind(z);Owner owner(z);
 if(kind==238)return UpdateRider238_41(z,s);
 if(kind==339)return UpdateNativeStorm339_41(z);
 if(kind==53||FusionRandomZombie360Kind(kind))return true;
 if(kind==219&&!StartNativeSourceInsteadMachineNut21941(z))return false;
 if(SourceRemaining6Kind41(kind))return UpdateRemaining6_41(z,s);
 if(kind==229||kind==230)return UpdateUltimateHorsePair41(z,s);
 if(kind==228)return UpdateSnow22841(z,s);
 if(kind==244)return UpdateSword24441(z,s);
 if(kind==231)return UpdateHorseBoss23141(z,s);
 if(SourceFleet5Kind41(kind))return UpdateFleet5_41(z,s);
 if(kind==249)return UpdateDolphin24941(z,s);
 if(FusionBoatSub41Kind(kind))return UpdateBoatSub41(z,s);
 if(FusionSourceGargFamily41Kind(kind))return UpdateGarg41(z,s);
 if(FusionLostMachine41Kind(kind))return UpdateLostMachine41(z,s);
 if(HorseRider41Kind(kind))return UpdateHorseRider41(z,s);
 if(kind==69||kind==232)return UpdateHorseReceiver41(z,s);
 if(kind==250)return UpdatePortalBalloon250_41(z,s);
 if(kind==52)return UpdatePortalDoor52_41(z,s,h);
 if(kind==54)return UpdateTrainingDummy54(z);
 if(kind==132)return UpdateBedRock13241(z,s);
 if(kind==332)return UpdateEternal33241(z,s,h);
 if(kind==331)return UpdateEternal33141(z,s,h);
 if(kind==330)return true; // Base Zombie update, contact, graph and body are the source contract.
 if(kind==236)return UpdateLevitation236(z,s,h);
 if(kind==245)return UpdateLevitation245(z,s);
 if(kind==50)return UpdateSnowShield50(z,s,h);
 if(FusionPatrolDolphin41Kind(kind))return UpdatePatrolDolphin41(z,s,h);
 if(kind==67)return UpdateMiniSand67Contacts41(z,s,h);
 if(kind==75)return UpdateHypnoPickaxe75(z,s,h);
 if(FusionLoonNut41Kind(kind))return UpdateLoonNut41(z,s,h);
 if(kind==253)return UpdateBlackJackbox253(z,s,h);
 if(kind==239)return UpdateWaterJackbox41(z,s,h);
 if(FusionLostSnow41Kind(kind))return UpdateLostSnow41(z,s,h);
 if(FusionPickaxeUnderground41Kind(kind))return UpdatePickaxeUnderground41(z,s,h);
 if(FusionJacksonA41Kind(kind))return UpdateJacksonA41(z,s,h);
 if(FusionSnowBroad41Kind(kind))return UpdateSnowBroad41(z,s,h);
 if(kind==259)return UpdateEndoflame259(z,s,h);
 if(s.attributeCountdown>0)
 {
  if(s.attributeCountdown<=.01f&&!PreflightNativeExtended347(z,NativeExtended347Operation::Attribute))return false;
  s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0)
  {
   FusionExtended347AttributePlan p;const auto* d=GetNativeSourceZombieData(z);
   if(!TryPlanFusionExtended347Attribute(kind,s.sourceStatus,d->originSpeed,kind==220?s.attackDamage:0,z->mHelmHealth,z->mHelmMaxHealth,p))return false;
   if((kind==218||kind==221)&&!Births(z,0))return false;z=owner.Get();if(!z)return true;
   auto* current=EditNativeExtendedZombie313(z);if(!current)return false;current->attributeCountdown=p.seconds;
   if(kind==220){GetNativeSourceZombieData(z)->originSpeed=p.originSpeed;current->attackDamage=p.attackDamage;if(z->mHelmHealth>0){z->mHelmHealth=p.firstArmorHealth;current->firstArmorStage=FusionExtended347ArmorStage(kind,z->mHelmHealth,z->mHelmMaxHealth,current->firstArmorStage);}}
   if(p.pop){const int branch=h.randomInt(z->mBoard,0,3);if(branch<0||branch>=3)return false;GetNativeSourceZombieData(z)->sourceStatusLevel=branch;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Pop);}
   if(p.shoot)h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);
  }
 }
 z=owner.Get();if(!z)return true;auto* current=EditNativeExtendedZombie313(z);if(!current)return false;
 if((FusionFootballDrown41Kind(kind)||kind==218)&&current->throwTime>0&&!current->isThrow&&!z->mMindControlled&&current->sourceStatus!=1)
 {current->throwTime-=.01f;if(current->throwTime<=0){if(!PreflightNativeExtended347(z,NativeExtended347Operation::Throw))return false;current->isThrow=true;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Throw);}}
 if((FusionFootballDrown41Kind(kind)||kind==218)&&!current->isThrow&&!z->mMindControlled)
 {
  std::vector<NativeExtendedZombie313Ref> hits;if(!h.bodyContacts(z,hits))return false;
  for(auto hit:hits)if(!hit.zombie){auto* p=z->mBoard->mPlants.DataArrayTryToGet(hit.localUID);if(!p||p->mDead||p->mRow!=z->mRow)continue;bool nut=false,big=false,cal=false,umbrella=false,bitten=false;int level=0;if(!h.plantTraits(p,nut,big,level,cal,umbrella,bitten))return false;if(!cal&&!z->mBoard->GetLadderAt(p->mPlantCol,p->mRow)){if(!PreflightNativeExtended347(z,NativeExtended347Operation::Throw))return false;current->isThrow=true;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Throw);break;}}
 }
 if(kind==206)
 {NativeExtendedZombie313Input input;if(!h.input(z,input)||!h.setVelocity(z,(NativeSourceFacingRight41(z)?.5f:-.5f)*input.sourceSpeed,0))return false;}
 if(kind==221&&current->sourceStatus==0&&z->mBoard->mMainCounter%2==0)
 {
  std::vector<NativeExtendedZombie313Ref> contacts;if(!h.bodyContacts(z,contacts))return false;
  for(const auto& contact:contacts){bool reacted=false;if(!PreflightNativeExtended347(z,NativeExtended347Operation::Convert)||!h.eatContact(z,contact,reacted))return false;z=owner.Get();if(!z)return true;}
 }
 return true;
}
bool NativeSnowFootballDrownBite41(Zombie* z,Plant* primary,Zombie* target)
{
 if(!Host(z)||Kind(z)!=262||GetNativeSourceZombieData(z)->beforeDying||GetNativeFusionZombieStatus(z)==1||GetNativeSourceZombieData(z)->health<=0)return false;
 if(!primary&&!target)return true;Owner owner(z);auto*b=z->mBoard;auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto current=[&](){return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;};
 const uint32_t primaryUID=primary?b->mPlants.DataArrayGetID(primary):0;const int raw=GetNativeSourceZombieBiteDamage(z,200);const bool controlled=z->mMindControlled;
 const auto&h=GetNativeExtendedZombie313Hooks();h.sound(z,uint16_t(h.randomInt(b,129,131)),.5f);
 if(primary){ApplyNativeSourcePlantDamage(primary,raw,4);if(!current())return true;
  if(auto*p=b->mPlants.DataArrayTryToGet(primaryUID);p&&!p->mDead){p->mRecentlyEatenCountdown=50;DisableNativePlant363(p,100);AddNativeSourcePlantCryo41(p,10);}}
 else if(!ApplyNativeSourceTypedDamage41(target,4,raw,-1,false))return false;
 if(!current()||controlled)return true;z=owner.Get();if(!z)return true;
 float x=0,y=0;if(!NativeSourcePoint313(z,"Zombie_polevaulter_pole2/Shoot",x,y))return false;
 // Actual GetBoxCollidersFromOrigin(shoot,Vector2.right,2,3,plantLayer):
 // the world direction is explicit right, not this actor's facing direction.
 std::vector<NativeExtendedZombie313Ref> hits;if(!h.contacts(z,{x+1,y,2,3},hits))return false;
 for(const auto&hit:hits)
 {if(hit.zombie||hit.localUID==primaryUID)continue;if(!current())return true;z=owner.Get();if(!z)return true;
  auto*p=b->mPlants.DataArrayTryToGet(hit.localUID);if(!p||p->mDead||!p->mIsOnBoard||p->mRow!=z->mRow||!NativeSourcePlantColliderEnabled(p))continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;bool flying=false,pumpkin=false,pot=false,lily=false;
  if(!GetNativeRemaining269PlantTags(p,flying,pumpkin,pot,lily))return false;
  // IsLandPlant excludes flying, pot, pumpkin, and isLily. Its invulnerability
  // is handled by virtual TakeDamage, not by this collider query.
  if((tags&((1u<<0)|(1u<<14)|(1u<<4)))||lily)continue;
  if(auto*cover=b->GetPumpkinAt(p->mPlantCol,p->mRow);cover&&!cover->mDead)p=cover;
  const auto uid=b->mPlants.DataArrayGetID(p);ApplyNativeSourcePlantDamage(p,raw,0);if(!current())return true;
  if(auto*actual=b->mPlants.DataArrayTryToGet(uid);actual&&!actual->mDead){DisableNativePlant363(actual,100);actual->mRecentlyEatenCountdown=50;}}
 return true;
}
bool NativeExtended347Bomb(Zombie* z)
{
 if(!Host(z)||!PreflightNativeExtended347(z,NativeExtended347Operation::Throw))return false;
 const auto kind=Kind(z);if(kind==205)
 {float sx=0,sy=0;if(!NativeSourcePoint313(z,"Shadow",sx,sy))return false;NativeSourceZombieSpawnRequest r;r.kind=206;r.row=z->mRow;r.friendly=z->mMindControlled;r.positioned=true;r.shadowX=float(z->mBoard->GetCellCenterX(0,z->mRow)+(sx+4.8f)*kFusionBasePixelsX);return SpawnNativeSourceZombie(z->mBoard,r)!=nullptr;}
 if(kind!=206)return false;
 FusionSourceObstacle313Spawn request;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Superbomb_1",x,y))return false;
 request.kind=FusionSourceObstacle313Kind::KirovBomb;request.variant=1;request.ownerId=z->mNetId;request.ownerToken=GetNativeSourceZombieData(z)->instanceToken;request.row=z->mRow;request.centerX=x;request.centerY=y;request.fromHypno=z->mMindControlled;float unused=0;if(!NativeSourceGroundAnchor313(z,unused,request.groundY))return false;request.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,z->mRow,1);
 return SpawnNativeSourceObstacle313(z->mBoard,request)!=nullptr;
}
bool NativeExtended347MachineDeath(Zombie* z)
{
 if(!Host(z)||!PreflightNativeExtended347(z,NativeExtended347Operation::Death))return false;
 const auto& h=GetNativeExtendedZombie313Hooks();float sx=0,sy=0,bx=0,by=0;
 if(!NativeSourcePoint313(z,"axis",sx,sy)||!GetNativeSourceZombie269NodePoint(z,"Shadow",bx,by))return false;
 h.sound(z,43,.5f);if(!h.effect(z,54,sx,sy+.6f))return false;
 return CreateNativeEquipment(z->mBoard,FusionEquipmentType::SuperMachine,bx,by-float(GetNativeFusionPixelsY(z->mBoard)),true)!=nullptr;
}
namespace
{
bool BiteWorld354(const NativeExtended347BiteCapture& c)
{
 if(!c.app||!c.board||c.app->mBoard!=c.board)return false;
 const auto* context=GetNativeContext(c.board);return context&&context->epoch==c.epoch&&IsNativeSourceWorld313(c.board);
}
Zombie* BiteOwner354(const NativeExtended347BiteCapture& c)
{
 if(!BiteWorld354(c))return nullptr;auto* z=c.board->mZombies.DataArrayTryToGet(c.ownerUID);const auto* d=GetNativeSourceZombieData(z);
 return z&&!z->mDead&&Host(z)&&d&&d->kind==220&&d->instanceToken==c.ownerToken?z:nullptr;
}
Plant* BiteTarget354(const NativeExtended347BiteCapture& c,bool requireSource)
{
 if(!BiteWorld354(c))return nullptr;auto* p=c.board->mPlants.DataArrayTryToGet(c.targetUID);if(!p||p->mDead)return nullptr;
 const auto* d=GetNativePlantData(p);
 if((requireSource&&!d)||(d&&d->instanceToken!=c.targetToken))return nullptr;
 return p;
}
bool BiteFailure354(const NativeExtended347BiteCapture& c,const char* why)
{if(BiteWorld354(c))GetNativeExtendedZombie313Hooks().graph.failed(c.board,why);return false;}
bool FinishBite354(const NativeExtended347BiteCapture& c)
{
 if(!BiteOwner354(c))return true;
 NativeSourceZombieSpawnRequest request;request.kind=204;request.row=c.row;request.positioned=true;request.shadowX=c.shadowX;
 if(!SpawnNativeSourceZombie(c.board,request))return BiteFailure354(c,"Prepared source220 child birth failed after common bite; no replay.");
 if(!BiteWorld354(c))return true;
 SpawnNativeSourceEffect269(c.board,11,c.shadowX,c.shadowY-float(.5*GetNativeFusionPixelsY(c.board)),c.renderOrder,true);
 // Lethal common damage may already have removed metadata/retired this actor.
 // Birth and FX still happened. Only the SAME surviving allocated generation
 // receives the source trailing Die(0); never kill a replacement in its slot.
 if(auto* p=BiteTarget354(c,false))p->Die(0);
 return true;
}
}
NativeExtended347BitePreparation PrepareNativeExtended347Bite(Zombie* z,Plant* p,NativeExtended347BiteCapture& out)
{
 if(Kind(z)!=220)return NativeExtended347BitePreparation::NotHandled;
 if(!Host(z)||!p||p->mBoard!=z->mBoard||p->mDead)return NativeExtended347BitePreparation::Refused;
 const auto* zd=GetNativeSourceZombieData(z);const auto* pd=GetNativePlantData(p);const auto* context=GetNativeContext(z->mBoard);
 if(!zd||!pd||!context)return NativeExtended347BitePreparation::Refused;
 NativeExtended347BiteCapture c;c.app=z->mApp;c.board=z->mBoard;c.epoch=context->epoch;c.ownerUID=c.board->mZombies.DataArrayGetID(z);c.ownerToken=zd->instanceToken;c.targetUID=c.board->mPlants.DataArrayGetID(p);c.targetToken=pd->instanceToken;c.row=p->mRow;c.renderOrder=z->mRenderOrder+1;
 bool pumpkin=false,flying=false,pot=false;
 if(!c.ownerUID||!c.targetUID||!GetNativeDrownWeapon313Hooks().plantTraits(p,c.invincible,pumpkin,flying,pot))return NativeExtended347BitePreparation::Refused;
 if(!c.invincible&&(!GetNativeBasePlantGroundAnchor(p,c.shadowX,c.shadowY)||!PreflightNativeExtended347(z,NativeExtended347Operation::Throw)))return NativeExtended347BitePreparation::Refused;
 out=c;return NativeExtended347BitePreparation::Ready;
}
bool ApplyNativeExtended347CapturedBite(const NativeExtended347BiteCapture& c,int damage)
{
 if(c.invincible||!BiteOwner354(c))return true;
 // The same existing common bite operations, with no alternate damage law.
 // Keep their order and re-resolve full generations after each callback.
 if(auto* p=BiteTarget354(c,true))
 {
  auto* z=BiteOwner354(c);if(!z)return true;
  if(IsNativeGarlicPlant(p))
  {
   auto* garlic=GetOrCreateNativeZombieGarlicData(z);
   if(!garlic||BeginNativeGarlicBite(z,p,*garlic,damage)!=NativeGarlicBiteResult::Started)return true;
   z=BiteOwner354(c);if(!z)return true;z->UpdateAnimSpeed();
  }
 }
 if(auto* p=BiteTarget354(c,true))
 {
  auto* z=BiteOwner354(c);if(!z)return true;NativeDefenderBeforeBite(z,p,damage);
 }
 if(auto* p=BiteTarget354(c,true))
 {
  if(!BiteOwner354(c))return true;
  const bool handled=AdjustNativeSourcePlantDamage(p,damage,0);
  if(!handled)if(auto* current=BiteTarget354(c,true))current->mPlantHealth-=damage;
 }
 if(auto* p=BiteTarget354(c,false))p->mRecentlyEatenCountdown=50;
 return FinishBite354(c);
}
bool BeforeRetireNativeExtended347(Zombie* z,int,const NativeExtendedZombie313Hooks& h)
{
 if(!Host(z)||!PreflightNativeExtended347(z,NativeExtended347Operation::Death))return false;const auto kind=Kind(z);auto* s=EditNativeExtendedZombie313(z);if(!s)return false;
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
 if(kind==244)return NativeSword244DieEvent41(z);
 if(kind==229){h.sound(z,142,.5f);return true;}
 if(kind==255)return TrainDeath25541(z);
 if(FusionBoatSub41Kind(kind))return NativeBoatSub41Death(z);
 if(FusionLoonNut41Kind(kind)){h.sound(z,43,.5f);return true;} // Actual DieEvent has no Machine items/Imps; source54 is cosmetic.
 if(FusionLostMachine41Kind(kind)){if(auto*next=LostMachineState41(z))next->machineListening41=false;return true;} // Actual DieEvent removes20 only.
 if(kind==69){h.sound(z,142,.5f);return true;}
 if(kind==250)return PortalBalloon250Death41(z);
 if(kind==132)return BedRock132Death41(z,h);
 if(FusionEternal41Kind(kind)){h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shake);return true;}
 if(kind==68)return ChickenImp68Death41(z);
 if(kind==239)return WaterJackboxDeath41(z);
 if(FusionLostSnow41Kind(kind)){h.sound(z,7,.5f);return true;}
 if(kind==320)return ReleasePickaxeUnderground41(z);
 if(kind==259)return Endoflame259Death(z);
 if(kind==218&&!z->mMindControlled){auto* c=GetNativeContext(z->mBoard);if(!c||!s->boardCounted347||c->extendedBoard313.ultimateFootballDrownCount<=0)return false;--c->extendedBoard313.ultimateFootballDrownCount;s->boardCounted347=false;}
 if(kind==210||kind==219)return NativeExtended347MachineDeath(z);
 if(kind==221){h.sound(z,43,.5f);return h.effect(z,34,x,y+.6f);}
 if(kind==224){NativeJackbox300Explosion e;return Explosion(z,z->mRow,x,y+.5f,e)&&EmitNativeSourceZombieExplosion343(z->mBoard,e,0);}
 if(kind==205||kind==206){h.sound(z,43,.5f);return h.effect(z,34,x,y+1.5f);}
 return true;
}
bool DispatchNativeExtended347Event(Zombie* z,FusionSourceGraph313Event event,int sourceInt,const NativeExtendedZombie313Hooks& h)
{
 if(!Host(z))return false;auto* s=EditNativeExtendedZombie313(z);if(!s||!s->initialized||s->failed)return false;
 const auto kind=Kind(z);if(kind==238)return NativeSnowRider238Death41(z);Owner owner(z);
 if((kind==230||kind==226||kind==243||kind==246||kind==69||kind==52||kind==54||kind==132||kind==50||FusionDirectBodySmall41Kind(kind)||FusionPatrolDolphin41Kind(kind))&&event==FusionSourceGraph313Event::FallSound){const int sound=h.randomInt(z->mBoard,5,7);if(sound<5||sound>=7)return false;h.sound(z,uint16_t(sound),.5f);return true;}
 if(kind==228&&(event==FusionSourceGraph313Event::SnowShoot1_22841||event==FusionSourceGraph313Event::SnowShoot2_22841||event==FusionSourceGraph313Event::SnowShoot3_22841||event==FusionSourceGraph313Event::SnowGetSword22841))return SnowEvent22841(z,event);
 if(kind==244&&event==FusionSourceGraph313Event::SwordHammer24441)return SwordHammer24441(z);
 if(kind==244&&event==FusionSourceGraph313Event::SwordDefault24441)return SwordDefault24441(z);
 if(SourceRemaining6Kind41(kind))return Remaining6Event41(z,event);
 if(kind==231)return HorseBossEvent23141(z,event);
 if((kind==229&&(event==FusionSourceGraph313Event::Shoot||event==FusionSourceGraph313Event::HorseDefault41||event==FusionSourceGraph313Event::HorseRevive41||event==FusionSourceGraph313Event::HorseMountGone41||event==FusionSourceGraph313Event::HorseEndAction41))||(kind==230&&event==FusionSourceGraph313Event::Shoot))return UltimateHorseEventPair41(z,event);
 if(SourceLegionKind41(kind)&&event==FusionSourceGraph313Event::LegionDefaultExit41)return NativeFleetGraphExit41(z);
 if((SourceLegionKind41(kind)&&(event==FusionSourceGraph313Event::StartQuickMove||event==FusionSourceGraph313Event::QuickMoveOver||event==FusionSourceGraph313Event::LegionExplode41))||(kind==246&&event==FusionSourceGraph313Event::Shoot))return FleetEvent41(z,event);
 if(kind==249&&(event==FusionSourceGraph313Event::Shoot||event==FusionSourceGraph313Event::DolphinLanding24941))return Dolphin249Event41(z,event);
 if(kind==339)return DispatchNativeStorm339Event41(z,int(event));
 if(kind==53&&event==FusionSourceGraph313Event::Destroy)return DestroyNativeLevitation53_41(z);
 if(FusionRandomZombie360Kind(kind)&&event==FusionSourceGraph313Event::FallSound){const int sound=h.randomInt(z->mBoard,5,7);if(sound<5||sound>=7)return false;h.sound(z,uint16_t(sound),.5f);return true;}
 if(kind==249&&event==FusionSourceGraph313Event::Bite&&NativeDolphin24941Jumping(z))return true;
 if(FusionBoatSub41Kind(kind))return BoatSubEvent41(z,event);
 if(FusionSourceGargFamily41Kind(kind))return GargEvent41(z,event);
 if(FusionLostMachine41Kind(kind)&&event==FusionSourceGraph313Event::Destroy)return LostMachineDestroy41(z);
 if(kind==99&&event==FusionSourceGraph313Event::Shoot)return LostMachineShoot99_41(z);
 if(HorseRider41Kind(kind))return HorseRiderEvent41(z,event);
 if(kind==232&&event==FusionSourceGraph313Event::Destroy)return BeginNativeSourceHorseFade41(z);
 if(kind==69&&event==FusionSourceGraph313Event::FallComplete){s->sourceStatus=0;return true;}
 if(kind==332&&event==FusionSourceGraph313Event::EternalEnterMoving41)return Eternal332Enter41(z);
 if(kind==331&&(event==FusionSourceGraph313Event::StartQuickMove||event==FusionSourceGraph313Event::QuickMoveOver))return Eternal331Event41(z,event);
 if(FusionEternal41Kind(kind)&&event==FusionSourceGraph313Event::Destroy)return DestroyEternal41(z);
 if(kind==250&&event==FusionSourceGraph313Event::FallComplete){s->sourceStatus=sourceInt;return sourceInt==0;}
 if(kind==52&&event==FusionSourceGraph313Event::Shoot)return ShootNativePortalDoor52_41(z);
 if(kind==236&&event==FusionSourceGraph313Event::Shoot)return ShootNativeSuperLevitation236(z);
 if(kind==50&&event==FusionSourceGraph313Event::AnimRebound)return ReboundNativeSnowShield50(z);
 if(kind==75)return HypnoPickaxe75Event(z,event,h);
 if(kind==253)return BlackJackbox253Event(z,event,h);
 if(FusionLostSnow41Kind(kind))return LostSnow41Event(z,event,h);
 if(FusionPickaxeUnderground41Kind(kind))return PickaxeUnderground41Event(z,event,h);
 if(FusionJacksonA41Kind(kind))return JacksonA41Event(z,event,sourceInt,h);
 if(FusionSnowBroad41Kind(kind))return SnowBroad41Event(z,event,h);
 if(kind==259)return Endoflame259Event(z,event,h);
 switch(event)
 {
 case FusionSourceGraph313Event::Bomb:return NativeExtended347Bomb(z);
 case FusionSourceGraph313Event::ReplaceBomb:s->bombPresent=true;return true;
 case FusionSourceGraph313Event::Throw:
  if(!FusionFootballDrown41Kind(kind)&&kind!=218)return false;
  if(z->mMindControlled||GetNativeSourceZombieData(z)->beforeDying)return true;
  if(!PreflightNativeExtended347(z,NativeExtended347Operation::Throw))return false;
  s->sourceStatus=0;
  if(kind==218)s->bombPresent=false; // Source SetWeapon destroys heldW before fresh weapon birth.
  return ThrowNativeDrownWeapon313(z,GetNativeDrownWeapon313Hooks());
 case FusionSourceGraph313Event::Crash:
 {
  if(kind!=205&&kind!=206)return false;NativeExtendedZombie313Input input;
  if(!h.input(z,input)||!PreflightNativeExtended347(z,NativeExtended347Operation::Death)||!h.kirovCrash(z,input.sourceShadowX,input.sourceShadowY,2,1000))return false;
  z=owner.Get();if(z)h.retire(z,2);return true;
 }
 case FusionSourceGraph313Event::Shoot:
 {
  if(kind!=221||!PreflightNativeExtended347(z,NativeExtended347Operation::Throw))return false;
  FusionSourceObstacle313Spawn request;request.kind=static_cast<FusionSourceObstacle313Kind>(5);request.ownerId=z->mNetId;request.ownerToken=GetNativeSourceZombieData(z)->instanceToken;request.row=z->mRow;request.fromHypno=z->mMindControlled;
  float unused=0;if(!GetNativeSourceZombie269NodePoint(z,"back/shoot",request.centerX,request.centerY)||!NativeSourceGroundAnchor313(z,unused,request.groundY))return false;
  request.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,z->mRow,0);
  return SpawnNativeSourceObstacle313(z->mBoard,request)!=nullptr;
 }
 case FusionSourceGraph313Event::Pop:
 {
  if(kind!=224||!PreflightNativeExtended347(z,NativeExtended347Operation::Pop))return false;
  int level=0;if(!ReadNativeSourceStatusLevel313(z,level))return false;
  if(level==0||level==1)return Births(z,level);
  if(level!=2)return false;float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
  for(int row=0;row<GetNativeFusionRowCount(owner.board);++row)
  {z=owner.Get();if(!z)return true;float land=0;NativeJackbox300Explosion e;if(!NativeSourceRowLandY313(owner.board,x,row,land)||!Explosion(z,row,x,land+.5f,e)||!EmitNativeSourceZombieExplosion343(owner.board,e,0))return false;}
  return true;
 }
 case FusionSourceGraph313Event::FootballThrowExit:
  if(!FusionFootballDrown41Kind(kind))return false;
  if(s->sourceStatus==1){h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Die);return true;}
  if(NativeUltimateFootballDrownCount343(z->mBoard)>0&&!GetNativeSourceZombieData(z)->beforeDying&&!z->mMindControlled)
   return PlayNativeSourceGraph313(z,*h.graph.stateFor(z),0,"throw",0,h.graph);
  return true;
 case FusionSourceGraph313Event::SpiderRaised:
 {
  if(kind!=221)return false;float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
  s->sourceStatus=10;h.sound(z,43,.5f);return h.effect(z,34,x,y);
 }
 case FusionSourceGraph313Event::Bite:return h.baseBite(z);
 case FusionSourceGraph313Event::FallSound:h.sound(z,74,.5f);h.shake(z->mBoard,.05f);return true;
 case FusionSourceGraph313Event::Destroy:
  // Only the actual animation callback invokes subclass DestoryZombie.
  // Source BaseDie reason1/2 directly Object.Destroy and skip this virtual.
  if(FusionLevitationActive41Kind(kind)){if(!DestroyNativeLevitation41(z))return false;if(!(z=owner.Get()))return true;}
  h.retire(z,2);return true;
 default:return false;
 }
}
// Source SpiderWeapon is a dynamic Rigidbody, independent of the actor. Root's
// factory initializes raw vX to (+/-4)*px*.01 and vY=0; acceleration is genuine
// project gravity9.81. Raw Projectile pos/velocity remain the sole physics data.
bool UpdateNativeSpiderWeapon347(Projectile* p)
{
 auto* d=EditNativeSourceObstacle313(p);if(!d||unsigned(d->kind)!=5)return false;
 if(!p||!p->mApp||!IsNativeSourceWorld313(p->mBoard)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||d->failed||d->tick==p->mBoard->mMainCounter)return true;
 d->tick=p->mBoard->mMainCounter;if(d->exploded)return true;
 float sx=0,sy=0,land=0;if(!NativeBoardPointToSource313(p->mBoard,p->mRow,p->mShadowY,p->mPosX+20,p->mPosY+20,sx,sy)||!NativeSourceRowLandY313(p->mBoard,sx,p->mRow,land)){d->failed=true;return true;}
 if(d->spiderSubmarine311?(sy<=land+.7f&&p->mVelY>=0):FusionSpider347HitsGround(sy,land))
 {
  NativeJackbox300Explosion e;e.ownerId=d->ownerId;e.ownerToken=d->ownerToken;e.sourceKind=d->spiderSubmarine311?311:221;e.row=p->mRow;e.controlled=d->fromHypno;e.renderOrder=p->mRenderOrder;e.centerX=e.shadowX=p->mPosX+20;e.centerY=e.shadowY=p->mPosY+20;
  // Source operand2 is preserved by the shared343 API extension. Admission is
  // closed until that exact variant is implemented; never alias explosion0.
  if(!CanEmitNativeSourceZombieExplosion343(p->mBoard,e,nullptr,d->spiderSubmarine311?16:2)){d->failed=true;return true;}
  d->exploded=true;auto* board=p->mBoard;const auto uid=board->mProjectiles.DataArrayGetID(p);
  if(!EmitNativeSourceZombieExplosion343(board,e,d->spiderSubmarine311?16:2)){d->failed=true;return true;}
  p=board->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead)p->Die();return true;
 }
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;
 p->mVelY+=float((d->spiderSubmarine311?10.:9.81)*GetNativeFusionPixelsY(p->mBoard)*.0001);p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
}
