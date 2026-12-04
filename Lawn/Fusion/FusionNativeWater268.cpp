#include "FusionNativePoison.h"
#include "FusionNativeLobber.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeTravelConsumers369.h"
#include "FusionNativeHypnoCattail993_41.h"
#include "FusionSourceRay41Rules.h"
#include "FusionNativeSummonPlants269.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeDefender.h"
#include "FusionNativeUltimateCattail958_41.h"
#include "FusionNativeCattailLour926_41.h"
#include "FusionNativeKelpRemainder41.h"
#include "FusionSourcePlantDamageAlias41.h"
#include "FusionNativeSeaPot1460_41.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeDroppedCards269.h"
#include "FusionSourceZombieBaseStatus41.h"
#include <bit>
#include "FusionNativeSourceProjectileMotion41.h"
#include "FusionNativeThrowLandEvent17_41.h"
#include "FusionSourceSquashTail4Rules.h"
#include "FusionSourceCabbageFume1369_41.h"
#include "FusionNativeCornUmbrella41.h"
#include "FusionNativeWorldRemainder269.h"
#include "FusionNativeProjectileBuff369.h"
#include "FusionNativeWater268.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionNativePlantDamage.h"
#include "FusionSourceShooterGrowth3_41Rules.h"
#include "FusionSourceCactus4_41Rules.h"
#include "FusionSourceGlobalParticles41.h"
#include "FusionNativePortal41.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativeLobber.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombies.h"
#include "FusionShulk268Rules.h"
#include "FusionNativeEffects269.h"
#include "FusionRollingProjectileRules.h"
#include "../Net/NetPresentation.h"
#include "FusionWater268Rules.h"
#include "FusionNative.h"
#include "FusionNativeBase41Bridge.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeCold.h"
#include "FusionNativeLastPlants269.h"
#include "FusionNativePoison.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeRoof350.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionNativeFire.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativePlacement.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeVisual.h"
#include "FusionBasePlantRules.h"
#include "FusionFireActionBatchRules.h"
#include "FusionShooter267Rules.h"
#include "FusionRecipientShooterRules.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <vector>
#include <limits>
#include <unordered_set>
namespace LawnFusion
{
// Root owns this canonical source damage-type11 route.
void ApplyNativeSourceSquashDamage(Zombie* zombie,int damage);
namespace
{
bool Current(const Plant* p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&IsNativeFusionBoard(p->mBoard)&&GetNativePlantData(p)&&p->mIsOnBoard;}
bool Host(const Plant* p)
{return Current(p)&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&CanApplyNativeFusionGameplay(p->mBoard);}
// Bullet.TrackUpdate AECD40 / FreeUpdate AE99A0 and actual34/35/37 callbacks.
// Kept in Water268 so legacy homing/star callers retain their existing path.
bool Outside(const Projectile* p);
bool SourceTrack41(const Projectile* p)
{const auto* d=GetNativeProjectileData(p);if(d&&NativeSourceUltimateCattail958ProjectileTuple41(*d))return true;if(d&&SourceCactusSquashSpike41(*d))return true;if(d&&d->sourceRevision41&&SourceCactus4ProjectileOrigin41(d->sourceFromType41,d->kind)&&
  ((d->sourceMovingWay41==0||d->sourceMovingWay41==4)&&d->specialType==0||
   SourceUltimateCactus4Kind41(uint16_t(d->sourceFromType41))&&d->sourceMovingWay41==5&&d->specialType==7))return true;return d&&d->sourceRevision41&&
 (d->kind==34||d->kind==198||d->kind==35||d->kind==37||d->kind==234||d->kind==253)&&
 (NativeSourceProjectilePhysicalMode41(*d)||(d->sourceMovingWay41==3&&d->specialType==6)||(d->kind==37&&d->sourceMovingWay41==5&&d->specialType==7)||
 ((d->kind==37||d->kind==234)&&(d->sourceMovingWay41==0||d->sourceMovingWay41==4)&&d->specialType==0));}
bool SourceCattail41(const Plant* p)
{const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&(d->kind==1067||d->kind==1068||d->kind==1069);}
bool SourceTrackGround41(int s)
{return FusionShulkLeaf41CanHit(s,false,false,true,false,false);}
bool SourceTrackSearch41(Zombie* z)
{
 const auto* d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||z->mMindControlled||d->beforeDying||GetNativeFusionZombieHealth(z)<=0)return false;
 const int s=GetNativeFusionZombieStatus(z);return s!=1&&(s==10||SourceTrackGround41(s));
}
bool SourceTrackCanHit41(const Projectile* p,Zombie* z)
{
 if(const auto*physical=GetNativeProjectileData(p);physical&&NativeSourceProjectilePhysicalMode41(*physical))return NativeSourceCurrentMovementCanHit41(p,z);
 const auto* d=GetNativeProjectileData(p);const auto* zd=GetNativeSourceZombieData(z);
 if(!z||z->mDead||!d||!zd||z->mBoard!=p->mBoard||z->mMindControlled)return false;
 const int s=GetNativeFusionZombieStatus(z);
 if(SourceCactusSquashSpike41(*d))return z->mRow==p->mRow&&s==10; // Exact SameRowOnly0 +FlyingFilter4, switch43572C[4].
 if(d->sourceMovingWay41==3)return SourceTrackSearch41(z)&&p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z;
 if(d->sourceMovingWay41==0)return z->mRow==p->mRow&&SourceTrackGround41(s);
 if(d->sourceMovingWay41==4)return z->mRow==p->mRow&&s==10;
 // Free.UpdateHitFilter gives Ground; the actual1415 source adds FlyingFilter.
 return SourceTrackGround41(s)||((d->sourceFromType41==1415||SourceUltimateCactus4Kind41(uint16_t(d->sourceFromType41)))&&s==10);
}
bool SourceTrackRoot41(Zombie* z,float& x,float& y,float& cx,float& cy)
{
 if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
 std::array<MiasmaPoint41,8> polygon;uint8_t n=0;bool active=false;
 if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active))return false;
 if(!active||n<3){cx=x;cy=y-float(GetNativeFusionPixelsY(z->mBoard));return true;}
 float l=polygon[0].x,r=l,t=polygon[0].y,b=t;
 for(unsigned i=1;i<n;++i){l=(std::min)(l,polygon[i].x);r=(std::max)(r,polygon[i].x);t=(std::min)(t,polygon[i].y);b=(std::max)(b,polygon[i].y);}
 cx=(l+r)*.5f;cy=(t+b)*.5f;return true;
}
Zombie* SourceTrackNearest41(Projectile* p)
{
 Zombie* best=nullptr,*z=nullptr;double distance=0;bool air=false;const double py=GetNativeFusionPixelsY(p->mBoard);
 while(p->mBoard->IterateZombies(z))if(SourceTrackSearch41(z)){
  const bool flying=GetNativeFusionZombieStatus(z)==10;if(air&&!flying)continue;
  float x=0,y=0,cx=0,cy=0;if(!SourceTrackRoot41(z,x,y,cx,cy))continue;
  const double dx=(x-p->mPosX-20)/kFusionBasePixelsX,dy=(y-p->mPosY-20)/py,ds=dx*dx+dy*dy;
  if(!best||(flying&&!air)||ds<distance){best=z;distance=ds;air=flying;}}
 return best;
}
bool SourceTrackTouches41(Projectile* p,Zombie* z)
{
 const auto* d=GetNativeProjectileData(p);double ox=0,oy=0,w=0,h=0,scale=1.7;
 switch(d->kind){
 case253:w=.3075195;h=.16459064;break;
 case198:ox=-.19405252;oy=.005925268;w=.85175836;h=.1974452;break;
 case34:ox=-.19405252;oy=.005925268;w=.4993149;h=.15268683;break;
 case35:ox=-.19679368;w=.41355503;h=.16953081;break;
 case100:w=3.68;h=1.7;scale=.2;break;
 case38:case106:ox=-.114749774;oy=-4.4703484e-8;w=.28635082;h=.16374153;break;
 case47:case102:
 case234:
 case37:ox=-.015957542;oy=-4.4703484e-8;w=.26838857;h=.16374153;break;
 default:return false;}
 // Actual prefab root scales:100=.2, remaining track roots=1.7.
 const double c=std::cos(p->mRotation),s=std::sin(p->mRotation),py=GetNativeFusionPixelsY(p->mBoard);
 std::array<MiasmaPoint41,4> box{};int i=0;
 constexpr double signs[4][2]={{-1,-1},{1,-1},{1,1},{-1,1}};
 for(const auto& q:signs){
  const double x=(ox+q[0]*w*.5)*scale,y=(oy+q[1]*h*.5)*scale;
  box[i++]={float(p->mPosX+20+(c*x-s*y)*kFusionBasePixelsX),float(p->mPosY+20-(s*x+c*y)*py)};}
 std::array<MiasmaPoint41,8> polygon;uint8_t n=0;bool enabled=false;
 if(!(SourceCactus4ProjectileOrigin41(d->sourceFromType41,d->kind)?QueryNativeSourceRawRootCollider41(z,polygon,n,enabled):QueryNativeMiasmaRootCollider41(z,polygon,n,enabled))||!enabled||n<3)return false;
 // Convex source root Polygon/Box SAT, in actual native anisotropic axes.
 const auto separated=[](std::span<const MiasmaPoint41> a,std::span<const MiasmaPoint41> b){
  for(size_t j=0;j<a.size();++j){const auto p=a[j],q=a[(j+1)%a.size()];const double nx=q.y-p.y,ny=p.x-q.x;
   double al=nx*a[0].x+ny*a[0].y,ah=al,bl=nx*b[0].x+ny*b[0].y,bh=bl;
   for(auto v:a){const double k=nx*v.x+ny*v.y;al=(std::min)(al,k);ah=(std::max)(ah,k);}
   for(auto v:b){const double k=nx*v.x+ny*v.y;bl=(std::min)(bl,k);bh=(std::max)(bh,k);}
   if(ah<bl||bh<al)return true;}return false;};
 const std::span<const MiasmaPoint41> target(polygon.data(),n);return !separated(box,target)&&!separated(target,box);
}
struct SourceTrackKey41 {
 LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid;uint16_t id;
 explicit SourceTrackKey41(Projectile* p):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),id(p->mNetId){}
 bool Same()const{return app&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial&&GetNativeContext(board)&&GetNativeContext(board)->epoch==epoch;}
 Projectile* P(bool dead=false)const{if(!Same())return nullptr;auto* p=board->mProjectiles.DataArrayTryToGet(uid);return p&&(dead||!p->mDead)&&p->mNetId==id&&GetNativeProjectileData(p)?p:nullptr;}
};
#include "FusionSourceUltimateCattail180Projectiles41.inc"
#include "FusionSourceCactusSuperProjectiles41.inc"
#include "FusionSourceCactus4Projectiles41.inc"
bool SourceTrackImpact41(Projectile* p,Zombie* z)
{
 if(!SourceTrack41(p))return false;
 if(Cactus4ProjectileHit41(p,z))return true;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 if(z&&!SourceTrackCanHit41(p,z))return true;
 if(UltimateCattail180Hit41(p,z))return true;
 const auto data=*GetNativeProjectileData(p);if(data.hitLatched)return true;
 for(uint16_t s:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(p->mApp,s))return true;
 SourceTrackKey41 key(p);
 if(!z){GetNativeProjectileData(p)->hitLatched=true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(Sexy::Rand(3)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 const auto zuid=p->mBoard->mZombies.DataArrayGetID(z);const auto zid=z->mNetId;
 const auto* zd=GetNativeSourceZombieData(z);if(!zd)return true;const auto token=zd->instanceToken;
 int64_t raw=data.damage;const int type=data.kind==35?4:0;
 if(data.kind==34||data.kind==198)raw*=z->mIceTrapCounter>0?4:z->mChilledCounter>0?2:1;
 if(data.kind==35){const auto* action=GetNativeZombieActionData(z);if(action&&action->jalaedOnDeath)raw*=3;} // HasBuff(EffectType.Jala=1).
 FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
 if(raw<0||raw>(std::numeric_limits<int>::max)()||!CanApplyNativeSourceProjectileDamage41(p,z,type,int(raw),data.sourceFromType41,false)||
  !QueryNativeSource41ArmorFacts(z,facts)||!TryPlanGarlic177ImpactSound41(zd->kind,facts,sound))return true;
 GetNativeProjectileData(p)->hitLatched=true;
 (void)ApplyNativeSourceProjectileDamage41(p,z,type,int(raw),data.sourceFromType41,false);
 if(!key.Same()||!(p=key.P()))return true;
 z=key.board->mZombies.DataArrayTryToGet(zuid);zd=z?GetNativeSourceZombieData(z):nullptr;
 if(z&&z->mNetId==zid&&zd&&zd->instanceToken==token&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(zd->kind,facts,sound))
  for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1.f);
 if(key.Same()&&data.kind==37&&data.sourceFromType41==1488){
  z=key.board->mZombies.DataArrayTryToGet(zuid);zd=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&z->mNetId==zid&&zd&&zd->instanceToken==token&&GetNativeFusionZombieStatus(z)==10)
   (void)ApplyNativeSource41ZombieBeSmall(z,.7f);
 }
 // These finite roots have maxHitCount1. 34/35 explicitly Die,37 retires in base trigger.
 if((p=key.P()))p->Die();return true;
}
bool SourceIceCactusImpact41(Projectile* p,Zombie* z)
{
 const auto* shot=GetNativeProjectileData(p);if(!shot||!shot->sourceRevision41||shot->kind!=234)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 if(!z)return SourceTrackImpact41(p,z);
 if(!SourceTrackCanHit41(p,z))return true;
 const auto data=*shot;const int64_t maximum=int64_t(data.damage)*16;
 const auto* zd=GetNativeSourceZombieData(z);if(!zd||maximum>(std::numeric_limits<int>::max)())return true;
 if(FusionZombieControlPolicy41(zd->kind,FusionControlOperation41::SetCold)==FusionControlVirtual41::Held||
    FusionZombieControlPolicy41(zd->kind,FusionControlOperation41::SetFreeze)==FusionControlVirtual41::Held||
    !CanApplyNativeSourceProjectileDamage41(p,z,5,int(maximum),data.sourceFromType41,false)||!EnsureNativeSourceEffect269(p->mBoard,24))return true;
 for(uint16_t sound:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return true;
 SourceTrackKey41 key(p);const auto zuid=key.board->mZombies.DataArrayGetID(z);const auto zid=z->mNetId;const auto token=zd->instanceToken;
 const int row=z->mRow;const float x=p->mPosX+20,y=p->mPosY+20;
 // ActualB04160: AddfreezeLevel10 precedes BOTH Flying and Freeze multipliers.
 AddNativeColdLevel(z,10,0);
 if(!key.Same()||!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(zuid);zd=GetNativeSourceZombieData(z);
 if(!z||z->mDead||z->mNetId!=zid||!zd||zd->instanceToken!=token)return true;
 const bool air=GetNativeFusionZombieStatus(z)==10;int raw=data.damage*(air?4:1);if(z->mIceTrapCounter>0)raw*=4;
 if(!ApplyNativeSourceProjectileDamage41(p,z,5,raw,data.sourceFromType41,false))return true;
 if(!key.Same()||!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(zuid);zd=GetNativeSourceZombieData(z);
 FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan plan;
 if(z&&z->mNetId==zid&&zd&&zd->instanceToken==token&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(zd->kind,facts,plan))
  for(uint8_t i=0;i<plan.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(plan.first[i]+Sexy::Rand(plan.count[i])),.5f,1.f);
 if(key.Same())SpawnNativeSourceEffect269(key.board,24,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
 if((p=key.P())){++p->mNumPierced;if(!air||p->mNumPierced>=3)p->Die();} // Callback then actual base hitCount++.
 return true;
}

bool UpdateSourceTrack41(Projectile* p)
{
 if(!SourceTrack41(p))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return true;
 if(!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 float age=0;bool expired=false;const auto* d=GetNativeProjectileData(p);
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
 if(SourceCactusSquashSpike41(*d)){
  const float px=float(kFusionBasePixelsX),sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/px-4.8f,lastX=1.35f*(p->mBoard->GetColumnCount()-1)-4.8f;
  if(expired||sx< -10.f||sx>lastX+3.35f){p->Die();return true;}
  if(p->mBoard->mMainCounter&1)return true;
  const float py=float(GetNativeFusionPixelsY(p->mBoard));
  p->mShadowY=p->mBoard->StageHasRoof()?GetNativeFusionRoofRowY350(p->mBoard,p->mPosX+20,p->mRow)+50.f:float(p->mBoard->GridToPixelY(0,p->mRow)+50);
  if(p->mVelY>0&&p->mPosY+20>p->mShadowY-.5f*py){
   const SourceTrackKey41 key(p);(void)SourceTrackImpact41(p,nullptr); // Actual Bullet_cactus.HitLand: sound0..2,Die.
   if((p=key.P(true)))DispatchNativeSourceThrowLandEvent17_41(p);return true;
  }
  p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
  // Actual own37 collider/Type0 NPC receiver remains separate from HitLand.
  Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(SourceTrackCanHit41(p,z)&&SourceTrackTouches41(p,z))return SourceTrackImpact41(p,z);return true;
 }
 if(expired||Outside(p)){p->Die();return true;}
 const double py=GetNativeFusionPixelsY(p->mBoard);
 if(!(p->mBoard->mMainCounter&1)){
  if(d->sourceMovingWay41==3){auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
   if(!SourceTrackSearch41(z)){z=SourceTrackNearest41(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;}
   if(z){float x=0,y=0,cx=0,cy=0;if(!SourceTrackRoot41(z,x,y,cx,cy))return true;
    p->mRotation=float(std::atan2(-(cy-p->mPosY-20)/py,(cx-p->mPosX-20)/kFusionBasePixelsX));}}
  const double speed=d->sourceMovingWay41==3?d->sourceTrackSpeed41:d->sourceNormalSpeed41;
  p->mVelX=float(std::cos(p->mRotation)*speed*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*speed*py*.01);
 }
 p->mShadowY=p->mPosY+20+float(.7*py); // Shared4468C0 -> SetShadowBelowBullet(-.7).
 p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 if(d->kind==234){
  SourceTrackKey41 key(p);std::vector<uint32_t> entered;Zombie* z=nullptr;
  while(key.board->IterateZombies(z))if(!z->mDead&&SourceTrackTouches41(p,z)){
   const auto zid=key.board->mZombies.DataArrayGetID(z);
   if(RememberFusionRollingHit(GetNativeContext(key.board)->rollingHits,key.uid,zid))entered.push_back(zid);}
  for(auto zid:entered){if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(zid);if(z)SourceIceCactusImpact41(p,z);}
 }else if(Cactus4Projectile41(p)){
  SourceTrackKey41 key(p);std::vector<std::pair<uint32_t,uint32_t>> contacts;Zombie*z=nullptr;
  while(key.board->IterateZombies(z))if(SourceTrackCanHit41(p,z)&&SourceTrackTouches41(p,z))contacts.emplace_back(key.board->mZombies.DataArrayGetID(z),GetNativeSourceZombieData(z)->instanceToken);
  for(auto[uid,token]:contacts){if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
   if(z&&zd&&zd->instanceToken==token)(void)Cactus4ProjectileHit41(p,z);}
 }else{Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))if(SourceTrackCanHit41(p,z)&&SourceTrackTouches41(p,z))return SourceTrackImpact41(p,z);}
 return true;
}

bool KelpImplemented(uint16_t k){return (FusionUsesSource41Plant(k)&&SourceTangle41MainKind(k))||k==15||k==1049||k==1156||k==1050||k==1051||k==1056||k==1066;}
bool Sea(uint16_t k){return k==1076||k==1083;}
Zombie* CapturedTarget(const Plant* p)
{
    if(!Current(p))return nullptr;const auto* d=GetNativePlantData(p);
    if(!d->waterTargetId||!d->waterTargetToken)return nullptr;
    if(!p->mApp->NetIsClient())
    {auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);return z&&z->mNetId==d->waterTargetId&&unsigned(p->mTargetZombieID)==d->waterTargetToken?z:nullptr;}
    Zombie* z=nullptr;while(p->mBoard->IterateZombies(z))if(!z->mDead&&z->mNetId==d->waterTargetId)return z;
    return nullptr; // Host token is opaque here; raw/FNS binding validates it.
}
bool ProjectileTarget(Zombie* z,bool retain)
{return z&&!z->mDead&&FusionWater268HomingTarget(GetNativeFusionZombieStatus(z),z->mMindControlled,
    !NativeWater268ZombieCaptured(z),z->mBodyHealth>0,retain);}
bool Touches(double x,double y,double w,double h,const Sexy::Rect& r)
{return x-w*.5<=r.mX+r.mWidth&&x+w*.5>=r.mX&&y-h*.5<=r.mY+r.mHeight&&y+h*.5>=r.mY;}
Zombie* Nearest(Projectile* p)
{
    Zombie* out=nullptr;Zombie* z=nullptr;double best=0;bool air=false;
    const double py=GetNativeFusionPixelsY(p->mBoard),vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,0)+1.85*kFusionBasePixelsX;
    while(p->mBoard->IterateZombies(z))
    {
        const bool flying=z->IsFlying();
        if(!ProjectileTarget(z,flying)||(GetNativeProjectileData(p)->kind==42&&!FusionWater268StarTarget(GetNativeFusionZombieStatus(z),z->mMindControlled,!NativeWater268ZombieCaptured(z),z->mBodyHealth>0)))continue;
        float sx=0,sy=0;if(!z->GetShadowCenter(sx,sy)||sx>=vision)continue;
        if(air&&!flying)continue;
        const auto r=z->GetZombieRect();const double dx=(r.mX+r.mWidth*.5-p->mPosX-20)/kFusionBasePixelsX,dy=(r.mY+r.mHeight*.5-p->mPosY-20)/py;
        const double distance=dx*dx+dy*dy;
        if(!out||(flying&&!air)||distance<best){out=z;best=distance;air=flying;}
    }
    return out;
}
Zombie* PlantAim(Plant* p)
{
    Zombie* z=nullptr;Zombie* first=nullptr;const auto* d=GetNativePlantData(p);const auto k=d->kind;
    float px=0,py=0;p->GetShadowCenter(px,py);const double sceneY=GetNativeFusionPixelsY(p->mBoard);
    const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,0)+1.85*kFusionBasePixelsX;
    if(SourceCattail41(p))return FindNativeSourceCattail41Target(p);
    if(FusionUsesSource41Plant(k)&&(k==1051||k==1066)){
        if(!GetNativeSourcePlantNodePoint(p,"",px,py))return nullptr;
        while(p->mBoard->IterateZombies(z)){
            const auto* zd=GetNativeSourceZombieData(z);float x=0,y=0;
            if(!z->mDead&&zd&&std::abs(z->mRow-p->mRow)<=1&&SourceChomper41CanAcquire(GetNativeFusionZombieStatus(z),z->mMindControlled,zd->beforeDying,NativePlantDisabled363(p))&&GetNativeSourceZombie269NodePoint(z,"",x,y)&&x>px&&x<vision)return z;
        }return nullptr;
    }
    if(k==1085)
    {
        while(p->mBoard->IterateZombies(z))
        {
            float x=0,y=0;
            if(!z->mDead&&FusionWater268StarTarget(GetNativeFusionZombieStatus(z),z->mMindControlled,!NativeWater268ZombieCaptured(z),z->mBodyHealth>0)&&z->GetShadowCenter(x,y)&&x<vision)return z;
        }
        return nullptr;
    }
    if(k==1083)
    {
        for(size_t ray=0;ray<5;++ray)
        {
            Zombie* nearest=nullptr;double best=0;z=nullptr;
            while(p->mBoard->IterateZombies(z))
            {
                const int s=GetNativeFusionZombieStatus(z);
                if(z->mDead||z->mMindControlled||z->mBodyHealth<=0||NativeWater268ZombieCaptured(z)||s==1||s==3||s==7||s==9||s==10||s==12||s==16||s>=20)continue;
                const auto r=z->GetZombieRect();double distance=0;
                const FusionRecipientRect projected{double(r.mX),py+(r.mY-py)*kFusionBasePixelsY/sceneY,double(r.mWidth),r.mHeight*kFusionBasePixelsY/sceneY};
                if(TryGetFusionStarAcquisitionDistance(ray,z->mRow==p->mRow,px,py-.3*kFusionBasePixelsY,projected,distance)&&(!nearest||distance<best)){nearest=z;best=distance;}
            }
            if(nearest)return nearest;
        }
        return nullptr;
    }
    while(p->mBoard->IterateZombies(z))
    {
        if(!z||z->mDead||z->mMindControlled||z->mBodyHealth<=0||NativeWater268ZombieCaptured(z))continue;
        const int status=GetNativeFusionZombieStatus(z);
        if(status==1||status==3||status==7||status==9||status==12||(status>=20&&status<=24))continue;
        float x=0,y=0;if(!z->GetShadowCenter(x,y)||x>=vision)continue;
        if(k==1051||k==1066){if(std::abs(z->mRow-p->mRow)<=1&&x>px)return z;continue;}
        if(k==1076)
        {if(z->mRow!=p->mRow||x<=px||status==13)continue;if(z->IsFlying())return z;if(!first)first=z;continue;}
        return z;
    }
    return first;
}
bool SourceTangle41Plant(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceTangle41MainKind(d->kind);}
bool CaptureSourceTangle41(Plant*p)
{
    if(!SourceTangle41Plant(p)||!NativeSourceDamage41WorldSupported(p->mBoard)||NativePlantDisabled363(p))return false;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;Zombie*z=nullptr;
    while(p->mBoard->IterateZombies(z)){
        const auto*s=GetNativeSourceZombieData(z);if(z->mDead||!s||SourceChomper41Gargantuar(s->kind)||z->mRow!=p->mRow||
            !p->mBoard->IsPoolSquare(p->mPlantCol,z->mRow)||NativeWater268ZombieCaptured(z)||s->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;
        if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
        for(uint8_t i=0;i<count;++i)points[i]={(points[i].x-x)/float(kFusionBasePixelsX),-(points[i].y-y)/float(GetNativeFusionPixelsY(p->mBoard))};
        if(!FusionShulkBoxPolygon41(-.5,-.5,.5,.5,{points.data(),count},touch)||!touch||!CanRetireNativeSourceZombie313(z,2))continue;
        auto*d=GetNativePlantData(p);p->mTargetZombieID=p->mBoard->ZombieGetID(z);d->waterTargetId=z->mNetId;d->waterTargetToken=unsigned(p->mTargetZombieID);
        d->batchMode=d->kind==1050?3:1;
        if(d->kind==1050){TryGetFusionWater268SearchTicks(d->animationSpeed,p->mShootingCounter);d->shootSeconds=0;p->mStateCountdown=0;}
        else TryGetFusionWater268GrabTicks(d->animationSpeed,p->mStateCountdown);
        d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=0;
        z->StopEating();z->mVelX=0;z->ApplyAnimRate(0);LawnNet::NetPlaySourceSound284(p->mApp,62,.5f,1);LawnNet::NetPlaySourceSound284(p->mApp,24,.5f,1);return true;
    }
    return false;
}
void KillSourceTangleCapture41(Plant*p)
{
    auto*d=GetNativePlantData(p);if(!d)return;auto*z=CapturedTarget(p);p->mTargetZombieID=ZOMBIEID_NULL;d->waterTargetId=0;d->waterTargetToken=0;
    if(z&&!z->mDead)(void)RetireNativeSourceZombie313(z,2);
}
void SourceTangleArea41(Plant*p,float radius,int raw,int type,bool sameRow,bool mineBreak,bool fix=false)
{
    if(raw<0||!NativeSourceDamage41WorldSupported(p->mBoard))return;
    float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;auto*b=p->mBoard;auto*app=p->mApp;
    const auto serial=GetNativeContextLifetimeSerial41(b),epoch=uint64_t(GetNativeContext(b)->epoch);const int row=p->mRow,report=GetNativePlantData(p)->kind;
    std::vector<uint32_t> victims;Zombie*z=nullptr;while(b->IterateZombies(z)){
        const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d||z->mMindControlled||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||std::abs(z->mRow-row)>(sameRow?0:1))continue;
        std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;if(!(fix?QueryNativeSourceRawRootCollider41(z,points,count,active):QueryNativeMiasmaRootCollider41(z,points,count,active))||!active)continue;
        for(uint8_t i=0;i<count;++i)points[i]={(points[i].x-x)/float(kFusionBasePixelsX),(points[i].y-y)/float(GetNativeFusionPixelsY(b))};
        if(!TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},touch)||!touch)continue;
        const int status=GetNativeFusionZombieStatus(z);if(mineBreak&&(status==7||status==16||status==21))break;
        if(!CanApplyNativeSourceTypedDamage41(z,type,raw,report,fix))return;victims.push_back(b->mZombies.DataArrayGetID(z));
    }
    for(auto uid:victims){const auto*c=app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;if(!c||c->epoch!=epoch)return;
        if(auto*q=b->mZombies.DataArrayTryToGet(uid);q&&!q->mDead)(void)ApplyNativeSourceTypedDamage41(q,type,raw,report,fix);}
}
void SourceTangleDeath41(Plant*p)
{
    const auto*d=GetNativePlantData(p);if(!d)return;auto*b=p->mBoard;const int raw=d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound?FusionFindPlant(d->kind)->damage:d->sourceAttack41.damage;
    if(d->kind==1049){(void)ApplyNativeSourceJala41(b,p->mRow,1800,1049);return;}
    if(d->kind==1233){SourceTangleArea41(p,2,raw,10,false,true);return;}
    if(d->kind==1414){const float x=float(b->GetCellCenterX(p->mPlantCol,p->mRow)-.3*kFusionBasePixelsX);
        const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,x,p->mRow):float(b->GridToPixelY(0,p->mRow));const float y=land+50-float(.5*GetNativeFusionPixelsY(b));
        (void)ApplyNativeSourceDoom41(b,x,y,p->mPlantCol,p->mRow,false,false,raw,1414);}
}

}
#include "FusionSourceKelpRemainder41.inc"
#include "FusionSourcePresentKelp5003_41.inc"
#include "FusionSourceCattailLour926Projectile41.inc"
namespace {

bool Capture(Plant* p)
{
    if(SourceTangle41Plant(p))return CaptureSourceTangle41(p);
    float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;Zombie* z=nullptr;
    if(GetNativePlantData(p)->kind==1050&&!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
    while(p->mBoard->IterateZombies(z))
    {
        if(z->mDead||z->mBodyHealth<=0||NativeWater268ZombieCaptured(z)||
            !(GetNativePlantData(p)->kind==1050?
                z->mRow==p->mRow&&!z->mMindControlled&&!z->IsDeadOrDying()&&GetNativeFusionZombieStatus(z)!=1&&GetNativeFusionZombieStatus(z)!=10:
                FusionWater268GrabTarget(GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,z->IsDeadOrDying()))||
            !Touches(x,y,2*kFusionBasePixelsX,2*GetNativeFusionPixelsY(p->mBoard),z->GetZombieRect()))continue;
        p->mTargetZombieID=p->mBoard->ZombieGetID(z);
        auto* d=GetNativePlantData(p);d->batchMode=d->kind==1050?3:1;
        d->waterTargetId=z->mNetId;d->waterTargetToken=unsigned(p->mTargetZombieID);
        if(d->kind==1050){TryGetFusionWater268SearchTicks(d->animationSpeed,p->mShootingCounter);d->shootSeconds=0;p->mStateCountdown=0;}
        else TryGetFusionWater268GrabTicks(d->animationSpeed,p->mStateCountdown);
        d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=0;
        // The native captured-target hold owns effective speed/Animator zero;
        // retain the validated source base speed for snapshot adoption.
        if(d->kind!=1050){z->StopEating();z->mVelX=0;z->ApplyAnimRate(0);}
        LawnNet::NetTrace("Fusion native Water268 capture plant=%u token=%u target=%u generation=%u grabTicks=%d tick=%d",
            p->mNetId,d->instanceToken,z->mNetId,unsigned(p->mTargetZombieID),p->mStateCountdown,p->mBoard->mMainCounter);
        return true;
    }
    return false;
}
void KillCapture(Plant* p)
{
    if(SourceTangle41Plant(p)){KillSourceTangleCapture41(p);return;}
    if(auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID))
        if(!z->mDead){z->PoolSplash(false);z->DieWithLoot();}
    p->mTargetZombieID=ZOMBIEID_NULL;
    auto* d=GetNativePlantData(p);d->waterTargetId=0;d->waterTargetToken=0;
}
bool Muzzle(Plant* p,size_t event,float& x,float& y)
{
    const auto* d=GetNativePlantData(p);const char* path="Shoot";
    if(d->kind==252)path=event?"Shoot2":"Shoot1";
    else if(d->kind==1051)path="head1/pos/ThreePeater_mouth_2"; // All3 source calls use shoot1.
    else if(d->kind==1076&&d->batchMode==1)path="Shoot2";
    return GetNativeSourcePlantNodePoint(p,path,x,y);
}
Projectile* Emit(Plant* p,uint16_t kind,int row,uint8_t way,float x,float y,float angle)
{
    auto* b=p->mBoard;const auto* stats=FusionFindPlant(GetNativePlantData(p)->kind);
    if(!stats||!b->IsValidGridCell(0,row)||!EnsureNativeProjectileVisuals(b,kind)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
    const auto type=kind==37?PROJECTILE_SPIKE:(kind==41||kind==42)?PROJECTILE_STAR:kind==9?PROJECTILE_PUFF:PROJECTILE_PEA;
    auto* q=b->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,row,(kind==41||kind==42)?PROJECTILE_PEA:type);if(!q)return nullptr;
    q->mProjectileType=type;q->mMotionType=kind==41||kind==42||way==7?MOTION_STAR:way==4||way==5?MOTION_THREEPEATER:MOTION_STRAIGHT;
    NativeProjectileData data;data.kind=kind;data.damage=stats->damage;data.specialType=way;
    if(FusionUsesSource41Plant(GetNativePlantData(p)->kind)&&(GetNativePlantData(p)->kind==1051||GetNativePlantData(p)->kind==1066)){
        if(!GetNativeSourceAttackDamage41(p,data.damage)||!PrepareNativeProjectileSource41(data,-1,way==4||way==5?2:0)){q->Die();return nullptr;}
    }
    if(!AttachNativeTravelProjectile369(p,q,data)){q->Die();return nullptr;}
    q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mVelZ=0;q->mAccZ=0;q->mShadowY=y;
    q->mVelX=float(std::cos(angle)*6*kFusionBasePixelsX*.01);q->mVelY=float(-std::sin(angle)*6*GetNativeFusionPixelsY(b)*.01);q->mRotation=angle;
    if(way==9)q->mVelX=float(-6*kFusionBasePixelsX*.01);
    q->mRotationSpeed=0;
    if(kind==32&&data.sourceRevision41){
        // Actual parent Bullet_squash.InitData consumes one Random.Range(1.8,2).
        q->mRotationSpeed=RandRangeFloat(1.8f,2.f)*float(kFusionBasePixelsX*.01);q->mVelX=q->mRotationSpeed;
        q->mVelY=float(9.81*GetNativeFusionPixelsY(b)*.01);q->mVelZ=q->mAccZ=0;
        const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,x,row):float(b->GridToPixelY(0,row));q->mShadowY=land+50-.2f*float(GetNativeFusionPixelsY(b));
    }
    else if(kind==32)
    {
        // SquashBullet.Awake draws these independently of its initial way0/4/5.
        q->mRotationSpeed=RandRangeFloat(1.5f,1.9f)*float(kFusionBasePixelsX*.01);
        q->mVelZ=-RandRangeFloat(4.8f,5.2f)*float(GetNativeFusionPixelsY(b)*.01);
        q->mAccZ=float(9.8*GetNativeFusionPixelsY(b)*.0001);
        q->mShadowY=y+float(10*.061242823*GetNativeFusionPixelsY(b));
    }
    q->mX=int(q->mPosX);q->mY=int(q->mPosY);
    LawnNet::NetTrace("Fusion native Water268 emit plant=%u source=%u token=%u projectile=%u kind=%u way=%u row=%d x=%.9g y=%.9g vx=%.9g vy=%.9g tick=%d",p->mNetId,GetNativePlantData(p)->kind,GetNativePlantData(p)->instanceToken,q->mNetId,kind,way,row,x,y,q->mVelX,q->mVelY,b->mMainCounter);
    return q;
}
void Crash(Plant* p)
{
    if(SourceTangle41Plant(p)){SourceTangleArea41(p,1,600,14,true,false,true);return;}
    float x=0,y=0;if(!p->GetShadowCenter(x,y))return;std::vector<ZombieID> targets;Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))
        if(z!=CapturedTarget(p)&&!z->mDead&&z->mBodyHealth>0&&!z->mMindControlled&&z->mRow==p->mRow&&!z->IsFlying()&&
            Touches(x,y,1.5*kFusionBasePixelsX,3*GetNativeFusionPixelsY(p->mBoard),z->GetZombieRect()))targets.push_back(p->mBoard->ZombieGetID(z));
    for(auto id:targets)if((z=p->mBoard->ZombieTryToGet(id)))ApplyNativeSourceSquashDamage(z,600);
}
}
namespace {
Projectile* SpawnSourceTrack41(Plant* source,uint16_t kind,int row,int raw,float x,float y,float angle,uint8_t way)
{
 const auto* pd=GetNativePlantData(source);auto* b=source?source->mBoard:nullptr;
 if(!pd||!b||!source->mApp||source->mApp->mBoard!=b||source->mNetGhost||source->mApp->NetIsClient()||
  !CanApplyNativeFusionGameplay(b)||!NativeSourceDamage41WorldSupported(b)||!FusionUsesSource41Plant(pd->kind)||
  raw<0||!std::isfinite(x+y+angle)||row<0||row>=GetNativeFusionRowCount(b)||
  !((way==3&&(kind==34||(kind==198&&pd->kind==975)||kind==35||kind==37||(kind==253&&pd->kind==1478)))||(way==5&&kind==37)||((way==0||way==4)&&(kind==37||kind==234)))||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 for(uint16_t sound:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(source->mApp,sound))return nullptr;
 if(!EnsureNativeProjectileVisuals(b,kind)||(kind==234&&!EnsureNativeSourceEffect269(b,24)))return nullptr;
 NativeProjectileData data;data.kind=kind;data.damage=raw;data.specialType=way==3?6:way==5?7:0;
 if(!PrepareNativeProjectileSource41(data,pd->kind,way))return nullptr;
 // Actual ordinary mode0 has immutable bigMap=false. InitData gives5;
 // 1488 writes trackSpeed=normalSpeed and1478 HeadShot halves the fresh5.
 data.sourceTrackSpeed41=kind==253?2.5f:pd->kind==1488?data.sourceNormalSpeed41:5.f;
 auto* p=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_SPIKE);
 if(!p)return nullptr;p->mMotionType=way==3?MOTION_HOMING:way==5?MOTION_STAR:MOTION_STRAIGHT;
 if(!AttachNativeTravelProjectile369(source,p,data)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mVelZ=p->mAccZ=0;p->mRotation=angle;p->mShadowY=y;
 p->mTargetZombieID=ZOMBIEID_NULL;p->mRotationSpeed=0;
 const float speed=way==3?data.sourceTrackSpeed41:data.sourceNormalSpeed41;p->mVelX=float(std::cos(angle)*speed*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(angle)*speed*GetNativeFusionPixelsY(b)*.01);
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}
}
Projectile* SpawnNativeSourceCactusFree41(Plant* source,float x,float y,float angle,int raw)
{
 // Derived AnimAttack can retire its own parent before this tail. Full-generation
 // metadata remains the authoritative emitter; never fake a replacement actor.
 if(!source||!source->mBoard||!GetNativePlantData(source)||GetNativePlantData(source)->kind!=1415||
    source->mBoard->mPlants.DataArrayTryToGet(source->mBoard->mPlants.DataArrayGetID(source))!=source)return nullptr;
 return SpawnSourceTrack41(source,37,source->mRow,raw,x,y,angle,5);
}

Zombie* FindNativeSourceCattail41Target(Plant* p)
{
 if(!p||!p->mBoard||!GetNativePlantData(p)||!FusionUsesSource41Plant(GetNativePlantData(p)->kind))return nullptr;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,0)+1.85*kFusionBasePixelsX;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled)continue;
  const int s=GetNativeFusionZombieStatus(z);if(s==1||s==3||s==7||s==9||s==12||(s>=20&&s<=24)||s==44)continue;
  float x=0,y=0;if(GetNativeSourceZombie269NodePoint(z,"",x,y)&&x<vision)return z;}
 return nullptr;
}
Projectile* CreateNativeSourceTrack41(Plant*p,uint16_t kind,int row,int raw,float x,float y,float angle,uint8_t way){return SpawnSourceTrack41(p,kind,row,raw,x,y,angle,way);}
Projectile* CreateNativeSourceGoldIce34_41(Board*b,int row,int raw,float x,float y,uint32_t targetUid)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!FusionUsesSource41Plant(1368)||
    !NativeSourceDamage41WorldSupported(b)||!CanApplyNativeFusionGameplay(b)||raw<0||!std::isfinite(x+y)||
    row<0||row>=GetNativeFusionRowCount(b)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(b,34))return nullptr;
 NativeProjectileData data;data.kind=34;data.damage=raw;data.specialType=6;
 if(!PrepareNativeProjectileSource41(data,1368,3)||!NativeProjectileMetadataValid(data,PROJECTILE_SPIKE,MOTION_HOMING))return nullptr;
 auto*p=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_SPIKE);if(!p)return nullptr;
 p->mMotionType=MOTION_HOMING;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=p->mAccZ=0;
 p->mRotation=p->mRotationSpeed=0;p->mVelX=float(5*kFusionBasePixelsX*.01);p->mVelY=0;p->mShadowY=y;
 p->mTargetZombieID=static_cast<ZombieID>(targetUid);p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 // Source SetBullet then explicit Damage/fromType/target setters. Generic34
 // already accepts actual raw values; this continuation owns no live Plant.
 if(!AttachNativeProjectile(b,p,data)){p->Die();return nullptr;}return p;
}
Projectile* CreateNativeSourceCactus4Projectile41(Plant*p,uint16_t kind,int raw,float x,float y,uint8_t way,int maxHits,bool actualFromPlant,float angle)
{
 const auto*d=GetNativePlantData(p);if(!d||!Host(p)||!SourceCactus4ProjectileOrigin41(d->kind,kind)||
  !NativeSourcePlantDamage41WorldSupported(p->mBoard)||(way!=0&&way!=4&&!(SourceUltimateCactus4Kind41(d->kind)&&way==5))||raw<0||!std::isfinite(x+y+angle)||
  maxHits!=(kind==100?1000000:kind==38||kind==102?3:1)||!EnsureNativeProjectileVisuals(p->mBoard,kind)||p->mBoard->mProjectiles.mSize>=p->mBoard->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;
 if(!PrepareNativeProjectileSource41(shot,d->kind,way)||!MarkNativeSourceCapturedAttack41(shot,p))return nullptr;
 shot.sourcePierceMaxHits41=maxHits;shot.sourceCactusFromPlant41=actualFromPlant;shot.specialType=way==5?7:0;
 const auto motion=way==5?MOTION_STAR:MOTION_STRAIGHT;if(!NativeProjectileMetadataValid(shot,PROJECTILE_SPIKE,motion))return nullptr;
 auto*q=p->mBoard->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_SPIKE);if(!q)return nullptr;
 q->mMotionType=motion;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;
 q->mVelX=float(std::cos(angle)*shot.sourceNormalSpeed41*kFusionBasePixelsX*.01);q->mVelY=float(-std::sin(angle)*shot.sourceNormalSpeed41*GetNativeFusionPixelsY(p->mBoard)*.01);q->mRotation=angle;q->mRotationSpeed=0;
 q->mShadowY=y+float(.7*GetNativeFusionPixelsY(p->mBoard));q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return nullptr;}return q;
}
bool CaptureNativeSourceCactusFromPlant41(const Projectile*p,NativeProjectileData&out)
{
 if(!CactusSuperProjectile41(p))return !out.sourceCactusFromPlant41;
 if(!out.sourceCactusFromPlant41)return true;auto*owner=CactusSuperFromPlant41(p);
 // DTO-only absent-frame projection. Keep the host's actual allocated ref,
 // including held/dead callback tails, until its generation is destroyed.
 if(!owner||owner->mDead||!owner->mIsOnBoard||!NativeSourcePlantListed41(owner))out.sourceCactusFromPlant41=false;
 return true;
}
Projectile* SpawnNativeSourceCactus41(Plant* p,float x,float y,int raw,bool high)
{
 const auto* d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||(d->kind!=21&&d->kind!=1427))return nullptr;
 return SpawnSourceTrack41(p,d->kind==1427?234:37,p->mRow,raw,x,y,0,high?4:0);
}
bool IsNativeWater268ImplementedKind(uint16_t k)
{if(FusionUsesSource41Plant(k)&&SourceKelpCore41Kind(k))return true;return !(FusionUsesSource41Plant(k)&&SourceShooterGrowth3_41Kind(k))&&!((k==1083||k==1085)&&FusionUsesSource41Plant(k))&&((k==1377&&FusionUsesSource41Plant(k))||KelpImplemented(k)||IsFusionWater268HomingPlant(k)||Sea(k)||k==1085);}
const FusionShooterTimingProfile* GetNativeWater268Timing(const Plant* p)
{if(!Current(p)||IsNativeSourceKelpCore41(p))return nullptr;const auto* d=GetNativePlantData(p);if(FusionUsesSource41Plant(d->kind)&&SourceShooterGrowth3_41Kind(d->kind))return nullptr;return FindFusionWater268Timing(d->kind,Sea(d->kind)&&d->batchBagCount>0,d->batchMode==1);}
bool InitializeNativeWater268Plant(Plant* p)
{
    if(IsNativeSourceKelpCore41(p))return InitializeNativeSourceKelpCore41(p);
    if(!Current(p)||!IsNativeWater268ImplementedKind(GetNativePlantData(p)->kind))return false;
    if(!Host(p))return true;auto* d=GetNativePlantData(p);const auto* stats=FusionFindPlant(d->kind);
    if(!stats||!stats->hasStats)return false;
    p->mPlantHealth=p->mPlantMaxHealth=stats->maxHealth;p->mStateCountdown=p->mDoSpecialCountdown=p->mDisappearCountdown=0;
    p->mShootingCounter=0;p->mTargetZombieID=ZOMBIEID_NULL;
    d->batchMode=0;d->batchShotCount=d->batchRageTicks=d->batchBagCount=0;d->productionTicks=d->pendingProductionTicks=0;
    d->shootSeconds=-1;d->idleSeconds=0;d->animationSpeed=1;
    d->waterTargetId=0;d->waterTargetToken=0;
    p->mTargetX=p->mTargetY=0;
    if(const auto* timing=FindFusionWater268Timing(d->kind))InitializeNativeShooterTiming(p,*timing,true);
    else d->animationSpeed=RandRangeFloat(.9f,1.1f);
    if(d->kind==252)p->mStateCountdown=int(std::ceil(double(12.433333f)*double(.8304291f)/(4*d->animationSpeed)*100));
    if(Sea(d->kind))p->mStateCountdown=d->kind==1076?12001:6001;
    d->productionTicks=p->mStateCountdown;
    if(d->kind==1377&&FusionUsesSource41Plant(1377)){
        if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
        Plant* other=nullptr;while(p->mBoard->IteratePlants(other))if(const auto* data=GetNativePlantData(other);data&&(data->kind==941||data->kind==5003)){d->batchBagCount=1;break;}
    }
    if(SourceCattail41(p)&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;
    return true;
}
bool UpdateNativeWater268Plant(Plant* p)
{
    if(IsNativeSourceKelpCore41(p))return UpdateNativeSourceKelpCore41(p);
    if(!Current(p)||!IsNativeWater268ImplementedKind(GetNativePlantData(p)->kind))return false;
    if(!Host(p)||p->mSquished||(FusionUsesSource41Plant(GetNativePlantData(p)->kind)&&(GetNativePlantData(p)->kind==1051||GetNativePlantData(p)->kind==1066)&&NativePlantDisabled363(p)))return true;auto* d=GetNativePlantData(p);
    if(d->kind==1377&&FusionUsesSource41Plant(1377)){
        if(NativePlantDisabled363(p)||p->mIsAsleep||d->batchMode||p->mBoard->mMainCounter%2)return true;
        float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
        Zombie* z=nullptr;while(p->mBoard->IterateZombies(z)){
            if(z->mDead||z->mMindControlled||z->mRow!=p->mRow||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
            std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool active=false,hit=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)continue;
            for(unsigned i=0;i<count;++i)points[i]={(points[i].x-x)/float(kFusionBasePixelsX),(points[i].y-y)/float(GetNativeFusionPixelsY(p->mBoard))};
            if(TryMiasmaCirclePolygon41(0,0,.7,{points.data(),count},hit)&&hit){d->batchMode=1;d->shootSeconds=0;p->mShootingCounter=68;break;}
        }
        return true;
    }
    if(KelpImplemented(d->kind))
    {
        if(d->kind==1050&&d->batchMode==3&&!CapturedTarget(p))
        {d->batchMode=0;d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;p->mShootingCounter=0;d->shootSeconds=-1;}
        if(!d->batchMode)Capture(p);
        else if(d->batchMode==1&&!p->mStateCountdown)
        {
            d->batchMode=2;p->mDoSpecialCountdown=kFusionWater268SinkTicks;d->productionTicks=0;d->pendingProductionTicks=kFusionWater268SinkTicks;
            if(auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID)){if(!SourceTangle41Plant(p))z->DragUnder();z->mPosY+=float(GetNativeFusionPixelsY(p->mBoard)*.01);z->mY=int(z->mPosY);}
            LawnNet::NetTrace("Fusion native Water268 sink plant=%u targetGeneration=%u ticks=50 tick=%d",p->mNetId,unsigned(p->mTargetZombieID),p->mBoard->mMainCounter);
        }
        else if(d->batchMode==2)
        {
            if(!p->mDoSpecialCountdown)
            {
                NativePlant41Key completed;if(!TryBindNativePlant41(p,completed))return true;const bool source=SourceTangle41Plant(p);
                KillCapture(p);
                if(source){const auto*c=completed.app->mBoard==completed.board&&GetNativeContextLifetimeSerial41(completed.board)==completed.lifetimeSerial?GetNativeContext(completed.board):nullptr;
                    if(!c||c->epoch!=completed.epoch)return true;AddNativeSourceStarMissionCount41(completed.board,28);}
                p=ResolveNativeAttributePlant41(completed);if(!p)return true;d=GetNativePlantData(p);
                if((d->kind==1050||(d->kind==1066&&FusionUsesSource41Plant(1066)))&&++d->batchBagCount<3){d->batchMode=0;p->mStateCountdown=0;}
                else {p->Die();return true;}
            }
            else if(auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID))
            {z->mPosY+=float(GetNativeFusionPixelsY(p->mBoard)*.01);z->mY=int(z->mPosY);}
        }
        if(d->kind!=1051&&d->kind!=1066)return true;
    }
    if(Sea(d->kind)&&!p->mStateCountdown)
    {
        if(!d->batchBagCount){d->batchBagCount=1;d->batchMode=2;p->mStateCountdown=int(std::ceil(100./(d->kind==1076?1:d->animationSpeed)));p->mShootingCounter=0;d->shootSeconds=0;}
        else if(d->batchMode==2)
        {
            d->batchMode=0;d->shootSeconds=-1;
            if(p->mTargetX){p->mTargetX=0;if(d->kind==1076)d->batchMode=p->mTargetY?1:0;BeginNativeShooterShot(p,*GetNativeWater268Timing(p));}
        }
    }
    const auto* timing=GetNativeWater268Timing(p);
    if(--p->mLaunchCounter<=0)
    {
        if(d->kind==1076)p->mLaunchCounter=int(std::floor(double(1.5f+RandRangeFloat(-.1f,.1f))*100))+1;else ResetNativeShooterLaunchCounter(p,*timing);
        if(p->mShootingCounter<=0)if(auto* aim=PlantAim(p))
        {
            const bool waiting=(d->kind==252&&p->mStateCountdown)||(Sea(d->kind)&&d->batchMode==2);
            if(waiting){p->mTargetX=1;p->mTargetY=aim->IsFlying()?1:0;}
            else {if(d->kind==1076)d->batchMode=aim->IsFlying()?1:0;BeginNativeShooterShot(p,*GetNativeWater268Timing(p));}
        }
    }
    if(d->kind==252&&!p->mStateCountdown&&p->mTargetX){p->mTargetX=0;BeginNativeShooterShot(p,*timing);}
    return true;
}
bool UpdateNativeWater268Phase(Plant* p)
{
    if(IsNativeSourceKelpCore41(p))return true;
    if(!Current(p)||!IsNativeWater268ImplementedKind(GetNativePlantData(p)->kind))return false;
    if(!Host(p))return true;auto* d=GetNativePlantData(p);
    if(d->kind==1377&&FusionUsesSource41Plant(1377)){d->idleSeconds+=.01f;if(d->batchMode)d->shootSeconds=(68-p->mShootingCounter)*.01f;return true;}
    if(Sea(d->kind)&&d->batchMode==2)
    {d->idleSeconds+=.01f;const int total=int(std::ceil(100./(d->kind==1076?1:d->animationSpeed)));d->shootSeconds=(total-p->mStateCountdown)*.01f;}
    else if(d->kind==1050)
    {d->idleSeconds+=.01f;int total=0;TryGetFusionWater268SearchTicks(d->animationSpeed,total);d->shootSeconds=p->mShootingCounter>0?(total-p->mShootingCounter)*.01f:-1;}
    else if(const auto* timing=GetNativeWater268Timing(p))UpdateNativeShooterPhase(p,*timing);
    else d->idleSeconds+=.01f;
    d->productionTicks=p->mStateCountdown;d->pendingProductionTicks=KelpImplemented(d->kind)?p->mDoSpecialCountdown:0;
    return true;
}
bool ApplyNativeWater268Special(Plant* p)
{return Current(p)&&(KelpImplemented(GetNativePlantData(p)->kind)||(GetNativePlantData(p)->kind==1377&&FusionUsesSource41Plant(1377)));}
bool ExplodeNativeKelpPuff41(Plant* p)
{
    auto* d=GetNativePlantData(p);if(!d||d->kind!=1377||!FusionUsesSource41Plant(1377))return false;
    if(!Host(p)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    int raw=0;float x=0,y=0;auto* b=p->mBoard;
    const uint16_t bullet=d->batchBagCount?115:29;
    if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"",x,y)||!EnsureNativeProjectileVisuals(b,bullet))return true;
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
    for(int i=0;i<30;++i){
        const float sx=x+RandRangeFloat(-.1f,.1f)*px,sy=y-RandRangeFloat(-.1f,.1f)*py;
        const float spin=bullet==115?RandRangeFloat(1.8f,2.f):0;
        auto* q=b->AddProjectile(int(sx-20),int(sy-20),p->mRenderOrder-1,p->mRow,PROJECTILE_PEA);if(!q)continue;
        NativeProjectileData shot;shot.kind=bullet;shot.damage=raw;
        q->mMotionType=MOTION_LOBBED;q->mProjectileType=PROJECTILE_PEA;
        if(!PrepareNativeProjectileSource41(shot,1377,8)||!MarkNativeSourceCapturedAttack41(shot,p)||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();continue;}
        q->mPosX=sx-20;q->mPosY=sy-20;q->mPosZ=0;q->mVelZ=0;q->mRotation=0;q->mRotationSpeed=spin*px*.01f;
        q->mVelX=RandRangeFloat(-2.f,2.f)*px*.01f;q->mVelY=-RandRangeFloat(2.f,3.f)*py*.01f;q->mAccZ=10.f*py*.0001f;
        const float land=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,sx,p->mRow):float(b->GridToPixelY(0,p->mRow));q->mShadowY=land+50-.2f*py;
        q->mX=int(q->mPosX);q->mY=int(q->mPosY);
    }
    (void)SpawnNativeSourceEffect269(b,108,x,y,p->mRenderOrder,true);LawnNet::NetPlaySourceSound284(p->mApp,75,.5f,1.f);p->Die(0);return true;
}
bool DispatchNativeWater268Events(Plant* p)
{
    if(IsNativeSourceKelpCore41(p))return true;
    if(!Current(p))return false;auto* pd=GetNativePlantData(p);
    if(pd->kind==1377&&FusionUsesSource41Plant(1377)){if(pd->batchMode&&p->mShootingCounter==0)ExplodeNativeKelpPuff41(p);return true;}
    if(pd->kind==1050)
    {
        if(!Host(p))return true;
        if(pd->batchMode==3&&FusionWater268SearchEventDue(p->mShootingCounter,pd->animationSpeed,false))
            if(auto* z=CapturedTarget(p)){z->StopEating();z->mVelX=0;z->ApplyAnimRate(0);pd->batchMode=1;TryGetFusionWater268GrabTicks(pd->animationSpeed,p->mStateCountdown);++p->mStateCountdown;}
        if(FusionWater268SearchEventDue(p->mShootingCounter,pd->animationSpeed,true))Crash(p);
        return true;
    }
    const auto* timing=GetNativeWater268Timing(p);
    if(!timing)return false;if(!Host(p))return true;
    for(size_t i=0;i<timing->eventClipSeconds.size();++i)
    {
        bool due=false;if(!TryGetFusionShooterEventAtCounter(*timing,GetNativePlantData(p)->animationSpeed,p->mShootingCounter,i,due)||!due)continue;
        float x=0,y=0;if(timing->kind!=1083&&timing->kind!=1085&&!Muzzle(p,i,x,y))continue;const auto* stats=FusionFindPlant(timing->kind);
        if(IsFusionWater268HomingPlant(timing->kind))
        {
            if(SourceCattail41(p)) {
                SourceAttack41View attack;if(!QueryNativeSourceAttack41(p,attack))continue;
                const bool ice=timing->kind==1068;
                if(ice?!LawnNet::NetSourceSound284Ready(p->mApp,68):
                    (!LawnNet::NetSourceSound284Ready(p->mApp,3)||!LawnNet::NetSourceSound284Ready(p->mApp,4)))continue;
                if(SpawnSourceTrack41(p,timing->projectileKind,p->mRow,attack.damage,x,y,0,3)) {
                    ++pd->batchShotCount;LawnNet::NetPlaySourceSound284(p->mApp,ice?68:uint16_t(3+Sexy::Rand(2)),.5f,1.f);
                }
            }else if(SpawnNativeWater268Homing(p->mBoard,timing->projectileKind,p->mRow,stats->damage,x,y,0))++pd->batchShotCount;
        }
        else if(timing->kind==1051||timing->kind==1066)
        {
            if((timing->kind==1051||timing->kind==1066)&&FusionUsesSource41Plant(timing->kind)){
                if(NativePlantDisabled363(p)||!LawnNet::NetSourceSound284Ready(p->mApp,3)||!LawnNet::NetSourceSound284Ready(p->mApp,4))continue;
                bool emitted=false;
                for(int delta:{-1,1,0}){const bool edge=p->mRow+delta<0||p->mRow+delta>=GetNativeFusionRowCount(p->mBoard);
                    if(Emit(p,timing->projectileKind,edge?p->mRow:p->mRow+delta,edge?0:delta<0?4:delta>0?5:0,x+(edge?float(.5*kFusionBasePixelsX):0),y,0)){++pd->batchShotCount;emitted=true;}}
                if(emitted)LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(3+Sexy::Rand(2)),.5f,1);
            }else for(int delta:{1,0,-1})if(Emit(p,timing->projectileKind,p->mRow+delta,delta>0?5:delta<0?4:0,x,y,0))++pd->batchShotCount;
        }
        else if(timing->kind==1076)
        {if(Emit(p,timing->projectileKind,p->mRow,pd->batchMode==1?7:0,x,y,pd->batchMode==1?.5235987901687622f:0))++pd->batchShotCount;}
        else if(timing->kind==1083||timing->kind==1085)
        {
            constexpr double angle[]={1.5707963267948966,-1.5707963267948966,3.141592653589793,.5235987755982989,-.5235987755982989};
            constexpr const char* paths[]={"Shoot1","Shoot2","Shoot3","Shoot4","Shoot5"};
            for(int ray=0;ray<5;++ray)
            {
                float rotation=float(angle[ray]);
                if(timing->kind==1085)
                {std::array<float,6> transform;if(!GetNativeSourcePlantNodeTransform(p,paths[ray],transform))continue;x=transform[4];y=transform[5];rotation=std::atan2(-transform[1],transform[0]);}
                else if(!GetNativeSourcePlantNodePoint(p,paths[ray],x,y))continue;
                if(Emit(p,timing->projectileKind,p->mRow,ray==2?9:2,x,y,rotation))++pd->batchShotCount;
            }
        }
    }
    return true;
}
void NativeWater268ZombieRemoving(Zombie* z)
{
    if(z&&z->mBoard)if(auto*c=GetNativeContext(z->mBoard)){const auto uid=z->mBoard->mZombies.DataArrayGetID(z);c->sourcePresentKelpDeaths41.erase(uid);c->sourceKelpTransformParents41.erase(uid);}
    if(!z||!z->mBoard||!IsNativeFusionBoard(z->mBoard)||z->mApp->NetIsClient())return;
    Plant* p=nullptr;
    while(z->mBoard->IteratePlants(p))
    {
        auto* d=GetNativePlantData(p);
        if(!p->mDead&&d&&KelpImplemented(d->kind)&&((IsNativeSourceKelpCore41(p)&&d->batchMode==20)||(d->batchMode>=1&&d->batchMode<=3))&&
            d->waterTargetId==z->mNetId&&d->waterTargetToken==unsigned(z->mBoard->ZombieGetID(z)))
        {
            // MoveObject's null-object branch keeps the independent hand coroutine alive.
            d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;
            if(d->batchMode==3){d->batchMode=0;p->mShootingCounter=0;d->shootSeconds=-1;}
            LawnNet::NetTrace("Fusion native Water268 detach plant=%u token=%u target=%u mode=%u grab=%d sink=%d tick=%d",
                p->mNetId,d->instanceToken,z->mNetId,d->batchMode,p->mStateCountdown,p->mDoSpecialCountdown,p->mBoard->mMainCounter);
        }
    }
}
bool NativeWater268ZombieMovementHeld(const Zombie*z){return IsNativeSourceKelpHolding41(z)||NativeWater268ZombieCaptured(z);}
bool NativeWater268ZombieCaptured(const Zombie* z)
{
    if(IsNativeSourceTentacle960Holding41(z))return true;
    const auto* context=z?GetNativeContext(z->mBoard):nullptr;
    if(!context||z->mDead)return false;
    for(const auto& [uid,data]:context->plants)
    {
        if(FusionUsesSource41Plant(data.kind)&&SourceKelpCore41Kind(data.kind))continue; // Actual collider stays enabled; movement has its own query.
        if(!KelpImplemented(data.kind)||(data.batchMode!=1&&data.batchMode!=2&&!(FusionUsesSource41Plant(data.kind)&&data.kind==1050&&data.batchMode==3)))continue;
        // Registry keys are local full DataArray generations, including on clients.
        auto* p=z->mBoard->mPlants.DataArrayTryToGet(uid);
        if(p&&!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)==&data&&CapturedTarget(p)==z)return true;
    }
    return false;
}
void NativeSourceTangle41Removing(Plant*p)
{if(SourceTangle41Plant(p)&&!p->mNetGhost&&!p->mApp->NetIsClient())KillSourceTangleCapture41(p);}
void NativeWater268PlantRemoving(Plant* p,int reason)
{
    if(IsNativeSourceHypnoCattail993_41(p)){NativeSourceHypnoCattail993Death41(p,reason);return;}
    NativeSourcePresentKelp5003OwnerRemoving41(p);
    if(const auto*d=GetNativePlantData(p);d&&d->kind==252&&FusionUsesSource41Plant(252)){NativeSourceCattailGirl252DieEvent41(p,reason);return;}
    if(SourceTangle41Plant(p)){if(!p->mNetGhost&&!p->mApp->NetIsClient())SourceTangleDeath41(p);return;}
    if(!Current(p)||p->mNetGhost||p->mApp->NetIsClient())return;const auto k=GetNativePlantData(p)->kind;
    if(KelpImplemented(k)&&k!=1049)KillCapture(p);
    // Jalakelp overrides DieEvent without calling Tanglekelp.DieEvent.
    if(k==1049)ApplyNativeBatchFireRow(p->mBoard,p->mRow,1800,false);
    if((IsFusionWater268HomingPlant(k)||((k==1478||k==958)&&FusionUsesSource41Plant(k)))&&
       (reason==0||((SourceCattail41(p)||k==1478||k==958)&&reason==7)))
    {
        PlantsOnLawn layers{};p->mBoard->GetPlantsOnLawn(p->mPlantCol,p->mRow,&layers);
        if(layers.mPumpkinPlant&&!layers.mPumpkinPlant->mDead)
        {NativePlantData lily;lily.kind=12;lily.owner=LawnNet::NET_SHARED_OWNER;TrySpawnNativeFusionPlant(p->mBoard,p->mPlantCol,p->mRow,lily);}
    }
}
bool GetNativeWater268VisualPose(const Plant* p,const char*& state,float& seconds)
{
    if(IsNativeSourceKelpCore41(p))return false;
    if(!Current(p)||!IsNativeWater268ImplementedKind(GetNativePlantData(p)->kind))return false;
    const auto* d=GetNativePlantData(p);state="idle";seconds=d->idleSeconds;
    if(d->kind==1377&&FusionUsesSource41Plant(1377)){if(d->batchMode){state="explode";seconds=d->shootSeconds;}return true;}
    if(d->kind==1050&&d->shootSeconds>=0){state="searchzombie";seconds=d->shootSeconds;}
    else if(KelpImplemented(d->kind))return true; // Grab/shoot are independent additive layers.
    else if(d->kind==252&&d->productionTicks>0)
    {state="enter";const int total=int(std::ceil(double(12.433333f)*double(.8304291f)/(4*d->animationSpeed)*100));seconds=(total-d->productionTicks)*.01f;}
    else if(Sea(d->kind)&&d->batchMode==2){state="grow";seconds=d->shootSeconds;}
    else if(d->shootSeconds>=0){if(const auto* timing=GetNativeWater268Timing(p))state=timing->visualState;seconds=d->shootSeconds;}
    else if(Sea(d->kind)&&d->batchBagCount)state="idle2";
    return true;
}
bool GetNativeWater268GrabVisualPose(const Plant* p,const char*& state,float& seconds)
{
    if(IsNativeSourceKelpCore41(p))return false;
    if(!Current(p))return false;const auto* d=GetNativePlantData(p);
    if(!KelpImplemented(d->kind)||(d->batchMode!=1&&d->batchMode!=2))return false;
    int total=0;if(!TryGetFusionWater268GrabTicks(d->animationSpeed,total))return false;
    state="grab";seconds=float(total-d->productionTicks)*.01f+(d->batchMode==2?(kFusionWater268SinkTicks-d->pendingProductionTicks)*.01f:0);return true;
}
bool GetNativeWater268ShootingVisualPose(const Plant* p,const char*& state,float& seconds)
{
    if(IsNativeSourceKelpCore41(p))return false;
    if(!Current(p))return false;const auto* d=GetNativePlantData(p);
    if((d->kind!=1051&&d->kind!=1066)||d->shootSeconds<0)return false;
    state="shoot";seconds=d->shootSeconds;return true;
}
bool GetNativeWater268GrabAnchor(const Plant* p,float& x,float& y)
{
    if(IsNativeSourceKelpCore41(p))return GetNativeSourceKelpGrabAnchor41(p,x,y);
    if(!Current(p)||!KelpImplemented(GetNativePlantData(p)->kind)||(GetNativePlantData(p)->batchMode!=1&&GetNativePlantData(p)->batchMode!=2))return false;
    auto* z=CapturedTarget(p);if(!z)return false;if(SourceTangle41Plant(p)){if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;}else if(!z->GetShadowCenter(x,y))return false;
    x-=float(.75*kFusionBasePixelsX);y-=float(.25*GetNativeFusionPixelsY(p->mBoard));return true;
}
Projectile* SpawnNativeWater268Homing(Board* b,uint16_t kind,int row,int damage,float x,float y,float angle)
{
    if(!b||!CanApplyNativeFusionGameplay(b)||b->mApp->NetIsClient()||!FusionWater268HomingMetadataValid(kind,damage,6)||
        row<0||row>=GetNativeFusionRowCount(b)||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(angle)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
    if(!EnsureNativeProjectileVisuals(b,kind))return nullptr;
    auto* p=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,kind==20?PROJECTILE_PEA:PROJECTILE_SPIKE);
    if(!p)return nullptr;NativeProjectileData d;d.kind=kind;d.damage=damage;d.specialType=6;p->mMotionType=MOTION_HOMING;
    if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
    p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mRotation=angle;p->mVelZ=0;p->mShadowY=y;
    p->mVelX=float(std::cos(angle)*5*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(angle)*5*GetNativeFusionPixelsY(b)*.01);
    p->mTargetZombieID=ZOMBIEID_NULL;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    LawnNet::NetTrace("Fusion native Water268 homing born id=%u kind=%u damage=%d row=%d x=%.9g y=%.9g tick=%d",p->mNetId,kind,damage,row,x,y,b->mMainCounter);
    return p;
}
bool SetNativeWater268Grap(Zombie* z)
{
    if(!z||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(z->mBoard))return false;
    auto* d=GetOrCreateNativeZombieActionData(z);if(!d)return false;
    int ticks=0,count=0;bool percent=false,full=false;
    if(!TryAddFusionWater268Grap(d->waterGrapTicks,d->waterGrapCount,ticks,count,percent,full))return false;
    d->waterGrapTicks=ticks;d->waterGrapCount=count;
    const int maximum=int((std::min)(int64_t((std::numeric_limits<int>::max)()),int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth));
    LawnNet::NetTrace("Fusion native Water268 grap target=%u count=%d ticks=%d percent=%d full=%d tick=%d",z->mNetId,count,ticks,percent,full,z->mBoard->mMainCounter);
    if(percent)z->TakeDamage(int(float(maximum)*.01f),2U);
    if(full&&!z->mDead)z->TakeDamage(maximum,2U);
    return true;
}
void TickNativeWater268ZombieState(Zombie* z)
{
    if(!z||z->mDead||z->mNetGhost||z->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(z->mBoard)||z->mBoard->mPaused)return;
    if(auto* d=GetNativeZombieActionData(z))if(d->waterGrapTicks>0)--d->waterGrapTicks;
}
float GetNativeWater268GrapSpeedFactor(const Zombie* z)
{const auto* d=GetNativeZombieActionData(z);return d&&d->waterGrapTicks>0?.5f:1.f;}
bool SourceKelp29(const Projectile* p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(d->kind==29||d->kind==30);}
bool SourceKelp29SplashAllowed(Zombie* z)
{const auto*d=GetNativeSourceZombieData(z);const int t=NativeSource41ZombieFirstArmorType(z);return d&&t!=1&&(t<3||t>6)&&d->kind!=14;}
bool SourceKelp29Touches(Projectile*p,Zombie*z,bool circle=false,float circleRadius=1.f)
{
    const auto*zd=GetNativeSourceZombieData(z);if(!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
    std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false,touch=false;
    if(!QueryNativeMiasmaRootCollider41(z,points,count,active)||!active)return false;
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
    const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
    for(unsigned i=0;i<count;++i)points[i]={(points[i].x-x)/px,-(points[i].y-y)/py};
    if(circle)return TryMiasmaCirclePolygon41(0,0,circleRadius,{points.data(),count},touch)&&touch;
    if(GetNativeProjectileData(p)->kind==32||GetNativeProjectileData(p)->kind==115){constexpr float s=.061242823f,ox=.04242277f*s,oy=2.6244638f*s,hx=5.310795f*s*.5f,hy=17.018724f*s*.5f;return FusionShulkBoxPolygon41(ox-hx,oy-hy,ox+hx,oy+hy,{points.data(),count},touch)&&touch;}
    if(GetNativeProjectileData(p)->kind==30){constexpr float hx=.27739394f*1.7f*.5f,hy=.24820518f*1.7f*.5f;return FusionShulkBoxPolygon41(-hx,-hy,hx,hy,{points.data(),count},touch)&&touch;}
    constexpr float scale=.828495f,ox=.015661418f*scale,oy=-.0071810186f*scale,hx=.511238f*scale*.5f,hy=.5101826f*scale*.5f;
    return FusionShulkBoxPolygon41(ox-hx,oy-hy,ox+hx,oy+hy,{points.data(),count},touch)&&touch;
}
bool NativeSourceFireSputter41Allowed(Zombie*z){return SourceKelp29SplashAllowed(z);}
bool NativeSourceProjectileCircle41Touches(Projectile*p,Zombie*z,float radius){return SourceKelp29Touches(p,z,true,radius);}
bool SourceKelp29Impact(Projectile*p,Zombie*z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

    if(!SourceKelp29(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*GetNativeProjectileData(p);SourceTrackKey41 key(p);
    for(uint16_t sound:{0,1,2,3,4,12,13,14,15,59,60})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return true;
    if(!z){LawnNet::NetPlaySourceSound284(key.app,uint16_t(Sexy::Rand(3)),.5f,1);if((p=key.P())){if(shot.kind==30){const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;key.app->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);LawnNet::NetBroadcastParticle(key.app,x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);}p->Die();}return true;}
    const auto* zd=GetNativeSourceZombieData(z);if(!zd||!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
    const auto zuid=key.board->mZombies.DataArrayGetID(z),ztoken=zd->instanceToken;const auto zid=z->mNetId;
    const auto target=[&](){auto*q=key.Same()?key.board->mZombies.DataArrayTryToGet(zuid):nullptr;const auto*d=GetNativeSourceZombieData(q);return q&&q->mNetId==zid&&d&&d->instanceToken==ztoken?q:nullptr;};
    (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);
    if(!(p=key.P()))return true;if(!(z=target())){p->Die();return true;}
    if(z->mInPool)(void)SetNativeSourceKelped41(z,2.f,false);
    if(shot.kind==29){
        if(!(p=key.P()))return true;z=target();FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
        if(z&&GetNativeSourceZombieData(z)&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(GetNativeSourceZombieData(z)->kind,facts,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);
        if((p=key.P()))p->Die();return true;
    }
    if(!(p=key.P()))return true;if(!(z=target())){p->Die();return true;}NativeWarmAfterDamage(z);
    if(!(p=key.P()))return true;if(!(z=target())){p->Die();return true;}
    if(SourceKelp29SplashAllowed(z))
    {
        LawnNet::NetPlaySourceSound284(key.app,uint16_t(59+Sexy::Rand(2)),.5f,1);
        const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;
        key.app->AddTodParticle(x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);
        LawnNet::NetBroadcastParticle(key.app,x,y,p->mRenderOrder+1,PARTICLE_FIREBALL_DEATH);
        std::vector<uint32_t> ids;Zombie*q=nullptr;
        while(key.board->IterateZombies(q))if(q!=z&&!q->mDead&&!q->mMindControlled&&q->mRow==p->mRow&&SourceKelp29SplashAllowed(q)&&SourceKelp29Touches(p,q,true))ids.push_back(key.board->mZombies.DataArrayGetID(q));
        if(!ids.empty()){
            int raw=shot.damage/int(ids.size());if(!raw)raw=1;raw=(std::min)(raw,int(float(shot.damage)*.33333334f));
            for(auto id:ids){if(!(p=key.P()))return true;q=key.board->mZombies.DataArrayTryToGet(id);if(!q||q->mDead)continue;
                const auto*qd=GetNativeSourceZombieData(q);if(!qd)continue;const auto token=qd->instanceToken;
                if(!ApplyNativeSourceProjectileDamage41(p,q,0,raw,shot.sourceFromType41,false))continue;
                if(!(p=key.P()))return true;q=key.board->mZombies.DataArrayTryToGet(id);qd=GetNativeSourceZombieData(q);if(!q||!qd||qd->instanceToken!=token)continue;
                if(q->mInPool)(void)SetNativeSourceKelped41(q,2.f,false);
                if(!(p=key.P()))return true;q=key.board->mZombies.DataArrayTryToGet(id);qd=GetNativeSourceZombieData(q);if(q&&qd&&qd->instanceToken==token)NativeWarmAfterDamage(q);
            }
        }
    }
    else {
        FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
        const auto* source=GetNativeSourceZombieData(z);
        if(source&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(source->kind,facts,sound))
            for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);
    }
    if((p=key.P()))p->Die();return true;
}
bool UpdateSourceKelp29(Projectile*p)
{
    if(!SourceKelp29(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;
    if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
    if(expired||Outside(p))return SourceKelp29Impact(p,nullptr);
    const float py=float(GetNativeFusionPixelsY(p->mBoard));
    if(d->sourceMovingWay41==8){p->mVelY+=p->mAccZ;if(p->mPosY+20>=p->mShadowY&&p->mVelY>0)return SourceKelp29Impact(p,nullptr);}
    if(d->sourceMovingWay41==2){const float land=p->mBoard->StageHasRoof()?GetNativeFusionRoofRowY350(p->mBoard,p->mPosX+20,p->mRow):float(p->mBoard->GridToPixelY(0,p->mRow));float step=0;
        if(!TryGetFusionSource41ThreeStep(land+50-py,p->mPosY+20,6,step))return true;p->mVelX=float(6*kFusionBasePixelsX*.01);p->mVelY=step;}
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;if(d->sourceMovingWay41!=8)p->mShadowY=p->mPosY+20+float(.7*py);p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&SourceKelp29Touches(p,z))return SourceKelp29Impact(p,z);
    return true;
}

bool SourceKelp32(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&(d->kind==32||d->kind==115);}
bool SourceKelp32Area(Projectile*p)
{
    const auto shot=*GetNativeProjectileData(p);SourceTrackKey41 key(p);std::vector<uint32_t> victims;Zombie*z=nullptr;
    while(key.board->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&GetNativeFusionZombieStatus(z)!=10&&GetNativeFusionZombieStatus(z)!=12&&SourceKelp29Touches(p,z,true,.5f))
        victims.push_back(key.board->mZombies.DataArrayGetID(z));
    bool hit=false;
    for(auto uid:victims){if(!(p=key.P()))return false;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)continue;const auto token=d->instanceToken;
        const int64_t raw=int64_t(shot.damage)+(shot.kind==115?int(GetNativeContext(key.board)->sourceGoldDropPoints41):0);
        if(raw>(std::numeric_limits<int>::max)()||!ApplyNativeSourceProjectileDamage41(p,z,1,int(raw),shot.sourceFromType41,false))continue;hit=true;
        if(!(p=key.P()))return false;z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);
        if(z&&d&&d->instanceToken==token&&z->mInPool)(void)SetNativeSourceKelped41(z,2.f,false);
        if(shot.kind==115){if(!(p=key.P()))return false;z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);if(z&&d&&d->instanceToken==token)(void)SetNativeSourceGold41(z);}
    }
    if(hit&&key.P())LawnNet::NetPlaySourceSound284(key.app,uint16_t(Sexy::Rand(3)),.5f,1);
    return key.P()!=nullptr;
}
bool SourceKelp32Impact(Projectile*p,Zombie*z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

    if(!SourceKelp32(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    const auto shot=*GetNativeProjectileData(p);if(shot.specialType==255)return true;
    if(!z){LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(Sexy::Rand(3)),.5f,1);p->Die();return true;}
    if(!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
    SourceTrackKey41 key(p);const auto uid=key.board->mZombies.DataArrayGetID(z);const auto*zd=GetNativeSourceZombieData(z);if(!zd)return true;const auto token=zd->instanceToken;
    (void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);
    if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);zd=GetNativeSourceZombieData(z);
    if(z&&zd&&zd->instanceToken==token&&z->mInPool)(void)SetNativeSourceKelped41(z,2.f,false);
    if(!(p=key.P()))return true;
    auto*d=GetNativeProjectileData(p);if(!ChangeNativeProjectileSourceMovingWay41(p,15))return true;d->specialType=255;p->mMotionType=MOTION_LOBBED;
    // Exact42DD10 writes qword velocity=(2.5f,0), not vertical2.5.
    p->mVelX=float(2.5*kFusionBasePixelsX*.01);p->mVelY=p->mVelZ=p->mPosZ=0;p->mAccZ=float(9.81*GetNativeFusionPixelsY(p->mBoard)*.0001);
    z=key.board->mZombies.DataArrayTryToGet(uid);zd=GetNativeSourceZombieData(z);
    FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sound;
    if(z&&zd&&zd->instanceToken==token&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(zd->kind,facts,sound))
        for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sound.first[i]+Sexy::Rand(sound.count[i])),.5f,1);
    return true;
}
bool UpdateSourceKelp32(Projectile*p)
{
    if(!SourceKelp32(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
    auto*d=GetNativeProjectileData(p);float age=0;bool expired=false;
    if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,age,expired))return true;
    if(expired||Outside(p)){LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(Sexy::Rand(3)),.5f,1);p->Die();return true;}
    const float py=float(GetNativeFusionPixelsY(p->mBoard)),land=p->mBoard->StageHasRoof()?GetNativeFusionRoofRowY350(p->mBoard,p->mPosX+20,p->mRow):float(p->mBoard->GridToPixelY(0,p->mRow));
    if(d->sourceMovingWay41==8){
        if(p->mPosY+20>=p->mShadowY&&p->mVelY>0){p->mPosY=p->mShadowY-20;p->mVelY=-4.f*py*.01f;if(!SourceKelp32Area(p))return true;}
        p->mVelY+=p->mAccZ;
    }else if(d->specialType==255){
        p->mShadowY=land+50-.2f*py;
        if(p->mPosY+20>=p->mShadowY&&p->mVelY>0){p->mPosY=p->mShadowY-20;p->mVelY=-4.f*py*.01f;if(!SourceKelp32Area(p))return true;}
        p->mVelY+=p->mAccZ;
    }else if(d->sourceMovingWay41==2){float step=0;if(!TryGetFusionSource41ThreeStep(land+50-py,p->mPosY+20,6,step))return true;p->mVelX=float(6*kFusionBasePixelsX*.01);p->mVelY=step;}
    else{p->mVelX=float(6*kFusionBasePixelsX*.01);p->mVelY=0;}
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    if(d->specialType==255)return true; // Actual root collider disabled after direct hit.
    p->mShadowY=land+50-.2f*py;
    Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&z->mRow==p->mRow&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&SourceKelp29Touches(p,z))return SourceKelp32Impact(p,z);
    return true;
}

bool IsNativeWater268Projectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);
    if(IsNativeSourceHypnoCattail228_41(p))return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
    if(d&&d->sourceRevision41&&(d->kind==41||d->kind==42))return false;
    if(d&&d->sourceRevision41&&d->kind==152)return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
    if(SourceTrack41(p)||SourceKelp29(p)||SourceKelp32(p))return NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
    if(!d||!FusionWater268ProjectileMetadataValid(d->kind,NativeProjectileValidationDamage369(*d),d->specialType))return false;
    // Ordinary puff9 remains owned by its canonical native controller.
    if(d->kind==9)return false;
    if(d->specialType==6)return p->mMotionType==MOTION_HOMING;
    if(d->kind==41||d->kind==42||(d->kind==37&&d->specialType==7))return p->mMotionType==MOTION_STAR;
    if(d->kind!=29&&d->kind!=32)return false;
    return d->specialType==255?p->mMotionType==MOTION_LOBBED:
        d->specialType==0?p->mMotionType==MOTION_STRAIGHT:p->mMotionType==MOTION_THREEPEATER;
}
bool GetNativeWater268ProjectileRect(const Projectile* p,Sexy::Rect& out)
{
    if(!IsNativeWater268Projectile(p))return false;const auto* d=GetNativeProjectileData(p);FusionRecipientRect r;
    if(IsNativeSourceHypnoCattail228_41(p)){FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box))return false;float l=1e30f,t=1e30f,r=-1e30f,bottom=-1e30f;for(auto v:box.corners){const float x=p->mPosX+20+v[0]*float(kFusionBasePixelsX),y=p->mPosY+20-v[1]*float(GetNativeFusionPixelsY(p->mBoard));l=(std::min)(l,x);r=(std::max)(r,x);t=(std::min)(t,y);bottom=(std::max)(bottom,y);}out=Sexy::Rect(int(std::floor(l)),int(std::floor(t)),int(std::ceil(r-l)),int(std::ceil(bottom-t)));return true;}
    if(d->sourceRevision41&&d->kind==152){const float x=p->mPosX+20,y=p->mPosY+20,w=.4f*float(kFusionBasePixelsX),h=.4f*float(GetNativeFusionPixelsY(p->mBoard));out=Sexy::Rect(int(std::floor(x-w)),int(std::floor(y-h)),int(std::ceil(2*w)),int(std::ceil(2*h)));return true;}
    if(Cactus4Projectile41(p)){
        const bool ultimate=d->kind==100,lantern=d->kind==38||d->kind==106;const double ox=ultimate?0:lantern?-.114749774:-.015957542,oy=ultimate?0:-4.4703484e-8;
        const double scale=ultimate?.2:1.7,w=ultimate?3.68:lantern?.28635082:.26838857,h=ultimate?1.7:.16374153,py=GetNativeFusionPixelsY(p->mBoard),c=std::cos(p->mRotation),s=std::sin(p->mRotation);
        double l=1e30,t=1e30,right=-1e30,bottom=-1e30;constexpr double signs[][2]={{-1,-1},{1,-1},{1,1},{-1,1}};
        for(auto&q:signs){const double x=(ox+q[0]*w*.5)*scale,y=(oy+q[1]*h*.5)*scale;
            const double px=p->mPosX+20+(c*x-s*y)*kFusionBasePixelsX,yy=p->mPosY+20-(s*x+c*y)*py;
            l=(std::min)(l,px);right=(std::max)(right,px);t=(std::min)(t,yy);bottom=(std::max)(bottom,yy);}
        out=Sexy::Rect(int(std::floor(l)),int(std::floor(t)),int(std::ceil(right-l)),int(std::ceil(bottom-t)));return true;
    }
    if(!TryMakeFusionWater268ProjectileRect(d->kind==234?37:d->kind==115?32:d->kind,p->mPosX+20,p->mPosY+20,p->mRotation,GetNativeFusionPixelsY(p->mBoard),r))return false;
    out=Sexy::Rect(int(std::floor(r.x)),int(std::floor(r.y)),int(std::ceil(r.width)),int(std::ceil(r.height)));return true;
}
namespace
{
bool WaterCanHit(const Projectile* p,Zombie* z)
{
    if(!z||z->mBoard!=p->mBoard)return false;const auto* d=GetNativeProjectileData(p);
    if(d->specialType==6)return p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z&&ProjectileTarget(z,true);
    return FusionWater268ProjectileCanHit(d->specialType,GetNativeFusionZombieStatus(z),z->mRow-p->mRow,z->mMindControlled,
        !NativeWater268ZombieCaptured(z),!z->mDead&&z->mBodyHealth>0);
}
bool Outside(const Projectile* p)
{
    const double py=GetNativeFusionPixelsY(p->mBoard),pitch=GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
    const double x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8;
    const double y=2.3-(p->mPosY+20-(p->mBoard->GridToPixelY(0,0)+50))/py;
    // Bullet.Awake copies Board limits, then MoveDie applies -2/+1 X.
    return x< -12.||x>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||
        y<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||y>6.5;
}
void Landing(Projectile* p)
{
    std::vector<ZombieID> targets;Zombie* z=nullptr;const double x=p->mPosX+20,y=p->mPosY+20,py=GetNativeFusionPixelsY(p->mBoard);
    while(p->mBoard->IterateZombies(z))
    {
        if(z->mDead||z->mMindControlled||z->mRow!=p->mRow||NativeWater268ZombieCaptured(z))continue;
        const auto r=z->GetZombieRect();
        const double dx=((std::max)(double(r.mX),(std::min)(x,double(r.mX+r.mWidth)))-x)/kFusionBasePixelsX;
        const double dy=((std::max)(double(r.mY),(std::min)(y,double(r.mY+r.mHeight)))-y)/py;
        if(dx*dx+dy*dy<=.25)targets.push_back(p->mBoard->ZombieGetID(z));
    }
    for(auto id:targets)if((z=p->mBoard->ZombieTryToGet(id)))
    {const bool water=z->mInPool;z->TakeDamage(40,2U);if(water&&!z->mDead)SetNativeWater268Grap(z);}
    LawnNet::NetTrace("Fusion native Water268 squash landing id=%u row=%d targets=%zu tick=%d",p->mNetId,p->mRow,targets.size(),p->mBoard->mMainCounter);
}
}
bool UpdateNativeWater268Projectile(Projectile* p)
{
    if(MoveNativeSourceHypnoCattail228_41(p))return true;
    if(UpdateNativeSourceUmbrellaDoom15241(p)||UpdateSourceKelp32(p)||UpdateSourceKelp29(p)||UpdateSourceTrack41(p))return true;
    if(!IsNativeWater268Projectile(p))return false;
    if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return true;
    auto* d=GetNativeProjectileData(p);const double py=GetNativeFusionPixelsY(p->mBoard);
    if(Outside(p)||p->mProjectileAge>2000){p->Die();return true;}
    if(d->kind==41||d->kind==42)
    {
        // Canonical child angle is carried by the existing raw body field.
        // ProjectileAge is host-local and cannot derive a late-join phase.
        constexpr double pi=3.14159265358979323846;
        p->mRotationSpeed=float(std::fmod(double(p->mRotationSpeed)+150*.01*pi/180,2*pi));
    }
    if(d->specialType==6)
    {
        const bool noTarget=p->mTargetZombieID==ZOMBIEID_NULL;auto* z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);
        if(!ProjectileTarget(z,true))
        {
            z=Nearest(p);p->mTargetZombieID=z?p->mBoard->ZombieGetID(z):ZOMBIEID_NULL;
            if(!noTarget)p->mVelX=p->mVelY=0;
            else {p->mVelX=float(std::cos(p->mRotation)*5*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*5*py*.01);}
        }
        else
        {const auto r=z->GetZombieRect();TryGetFusionWater268HomingStep(r.mX+r.mWidth*.5-p->mPosX-20,r.mY+r.mHeight*.5-p->mPosY-20,py,5,p->mVelX,p->mVelY);p->mRotation=float(std::atan2(-p->mVelY/py,p->mVelX/kFusionBasePixelsX));}
    }
    else if(d->specialType==4||d->specialType==5)
        TryGetFusionShooter267ThreeVerticalStep(d->specialType,(std::max)(0,p->mProjectileAge-1),p->mVelY,GetNativeFusionRowCount(p->mBoard)==6?85.:100.);
    else if(d->specialType==7)
    {
        TryGetFusionWater268SkyAngle(p->mProjectileAge,p->mRotation);
        p->mVelX=float(std::cos(p->mRotation)*6*kFusionBasePixelsX*.01);p->mVelY=float(-std::sin(p->mRotation)*6*py*.01);
    }
    else if(d->kind==32&&d->specialType==255)
    {
        float next=p->mPosZ,velocity=p->mVelZ;bool bounce=false;
        if(!TryStepFusionSquashProjectile(p->mPosZ,p->mVelZ,p->mAccZ,float((12.25*.061242823-.15)*py),next,velocity,bounce)){p->Die();return true;}
        p->mPosZ=next;p->mVelZ=velocity;if(bounce)Landing(p);
    }
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mShadowY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    if(d->specialType==6||d->specialType==2)p->mRow=p->mBoard->PixelToGridYKeepOnBoard(p->mX,p->mY);
    if(d->kind==32&&d->specialType==255)return true; // Disabled root collider after its first hit.
    auto* c=GetNativeContext(p->mBoard);const auto generation=p->mBoard->mProjectiles.DataArrayGetID(p);
    std::unordered_set<uint32_t> touching;Zombie* z=nullptr;
    while(p->mBoard->IterateZombies(z))
    {
        if(!WaterCanHit(p,z))continue;const auto r=z->GetZombieRect();
        if(!FusionWater268ProjectileTouchesRect(d->kind,p->mPosX+20,p->mPosY+20,p->mRotation,py,{double(r.mX),double(r.mY),double(r.mWidth),double(r.mHeight)}))continue;
        const auto target=p->mBoard->ZombieGetID(z);touching.insert(target);
        const auto old=c->fireContacts.find(generation);if(old!=c->fireContacts.end()&&old->second.contains(target))continue;
        ApplyNativeWater268ProjectileImpact(p,z);if(p->mDead||d->kind==32)break;
    }
    if(!p->mDead)
    {
        c->fireContacts[generation]=std::move(touching);
        // Shared optimized CactusStarBullet.Update runs StarBullet.Update first.
        if(d->kind==42&&FusionWater268StarTrackingDue(d->specialType,p->mProjectileAge))
        {
            d->specialType=6;p->mMotionType=MOTION_HOMING;
            LawnNet::NetTrace("Fusion native CactusStar268 tracking projectile=%u age=%d rootAngle=%.9g childAngle=%.9g tick=%d",p->mNetId,p->mProjectileAge,p->mRotation,p->mRotationSpeed,p->mBoard->mMainCounter);
        }
    }
    return true;
}
bool ApplyNativeWater268ProjectileImpact(Projectile* p,Zombie* z)
{
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;
 NativeSourceThrowHit1369Scope41 cabbageFumeScope41(p,z);

    if(const auto*d=GetNativeProjectileData(p);d&&d->sourceRevision41&&d->kind==152)return ApplyNativeSourceUmbrellaDoom152Impact41(p);
    if(ImpactNativeSourceHypnoCattail228_41(p,z))return true;
    if(SourceKelp32Impact(p,z)||SourceKelp29Impact(p,z)||SourceIceCactusImpact41(p,z)||SourceTrackImpact41(p,z))return true;
    if(!IsNativeWater268Projectile(p)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!WaterCanHit(p,z))return false;
    auto* d=GetNativeProjectileData(p);int damage=d->damage;const bool water=z->mInPool;
    if(d->kind==34){if(!z->mIceTrapCounter)damage*=4;const FusionColdDamageContext cold{34,FusionColdDamageDelivery::IceShieldless};z->TakeDamage(damage,1U,&cold);AddNativeColdLevel(z,10);}
    else if(d->kind==35){if(z->mChilledCounter||z->mIceTrapCounter)damage*=3;z->TakeDamage(damage,1U);NativeWarmAfterDamage(z);}
    else z->TakeDamage(damage,0U);
    if((d->kind==29||d->kind==32)&&water&&!z->mDead)SetNativeWater268Grap(z);
    p->PlayImpactSound(z);
    LawnNet::NetTrace("Fusion native Water268 hit id=%u kind=%u target=%u damage=%d body=%d helm=%d shield=%d tick=%d",p->mNetId,d->kind,z->mNetId,damage,z->mBodyHealth,z->mHelmHealth,z->mShieldHealth,p->mBoard->mMainCounter);
    if(d->kind==32)
    {d->specialType=255;p->mMotionType=MOTION_LOBBED;p->mVelZ*= -.75f;p->mVelX=p->mRotationSpeed;p->mVelY=0;}
    else p->Die(); // Cactus.SetPenetrationTime=0: first sky/track hit retires it.
    return true;
}
#include "FusionSourceUltimateCattail958_41.inc"
#include "FusionSourceHypnoCattail993_41.inc"
#include "FusionSourceHypnoCattail228_41.inc"
}
