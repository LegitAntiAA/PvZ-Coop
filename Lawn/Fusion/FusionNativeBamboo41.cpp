#include "FusionSourceUltimateBamboo980_41Rules.h"
#include "FusionNativeDefender.h"
#include "FusionNativeEquipment268.h"
#include "FusionNativeBamboo41.h"
#include "FusionNativeSpruce41.h"
#include "FusionNative.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativePlantDisable363.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeVisual.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionMiasmaCollision41.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionBamboo41Geometry.generated.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <vector>
namespace LawnFusion {
namespace {
struct World {
 Board* b;LawnApp* app;uint64_t serial;uint32_t epoch;
 explicit World(Board* p):b(p),app(p?p->mApp:nullptr),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)?GetNativeContext(p)->epoch:0){}
 bool Same()const {if(!app||app->mBoard!=b||!serial||GetNativeContextLifetimeSerial41(b)!=serial)return false;const auto* c=GetNativeContext(b);return c&&c->epoch==epoch;}
 Zombie* ZombieAt(uint32_t uid,uint16_t net)const {if(!Same())return nullptr;auto* z=b->mZombies.DataArrayTryToGet(uid);return z&&!z->mDead&&z->mNetId==net?z:nullptr;}
 Plant* PlantAt(uint32_t uid,uint16_t net,uint32_t token)const {if(!Same())return nullptr;auto* p=b->mPlants.DataArrayTryToGet(uid);const auto* d=GetNativePlantData(p);return p&&p->mNetId==net&&d&&d->instanceToken==token?p:nullptr;}
};
bool Host(const Plant* p) {return IsNativeBamboo41(p)&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Touches(Plant* p,Zombie* z) {
 std::array<float,6> m{};if(!GetNativeSourcePlantNodeTransform(p,"",m))return false;
 std::array<MiasmaPoint41,8> poly{};uint8_t n=0;bool active=false;if(!(GetNativePlantData(p)->kind==980?QueryNativeSourceRawRootCollider41(z,poly,n,active):QueryNativeMiasmaRootCollider41(z,poly,n,active))||!active)return false;
 const auto kind=GetNativePlantData(p)->kind;
 for(auto box:kBamboo41Boxes)if(box.kind==kind){std::array<MiasmaPoint41,4> b{};
  for(unsigned i=0;i<4;++i){const float x=box.x+(i==0||i==3?-.5f:.5f)*box.w,y=box.y+(i<2?-.5f:.5f)*box.h;b[i]={m[0]*x+m[2]*y+m[4],m[1]*x+m[3]*y+m[5]};}
  if(SourceMine41PolygonsTouch(b,{poly.data(),n}))return true;
 }return false;
}
int Neighbours(Plant* p) {
 int count=0;
 constexpr int directions[][2]={{-1,0},{1,0},{0,-1},{0,1}};
 for(const auto& offset:directions){
  Plant* q=nullptr;while(p->mBoard->IteratePlants(q)){
   const auto* d=GetNativePlantData(q);if(q->mDead||!q->mIsOnBoard||!d||!SourceBamboo41Type(d->kind))continue;
   if(q->mPlantCol==p->mPlantCol+offset[0]&&q->mRow==p->mRow+offset[1]){++count;break;}
  }
 }return count;
}
void Recover(Plant* p,int amount) {
 if(!Host(p)||amount<=0||!NativeSourcePlantRecoveryAllowed41(p))return;
 // Ordinary profile: no Travel/heal-conversion modifiers. The actual Plant
 // Recover adds truncated health then virtual LimHealth clamps to maximum.
 p->mPlantHealth=int((std::min)(int64_t(p->mPlantMaxHealth),int64_t(p->mPlantHealth)+amount));NativePlantHealthChanged(p,amount,true,false);
}
bool Attribute(const NativePlant41Key& key) {
 auto* p=ResolveNativeAttributePlant41(key);if(!p)return true;auto* d=GetNativePlantData(p);
 if(key.kind==980){
  if(p->mPlantHealth<p->mPlantMaxHealth)(void)RecoverNativeSourcePlant41(p,PlantDamageF32(float(p->mPlantMaxHealth)*.1f));
  p=ResolveNativeAttributePlant41(key);if(!p)return true;
  if(GetNativePlantData(p)->sourceDamage41.shield<p->mPlantMaxHealth)(void)AddNativeSourcePlantShield41(p,PlantDamageF32(float(p->mPlantMaxHealth)*.1f));
 }
 else if(key.kind==1258)Recover(p,40*(Neighbours(p)+1));
 else if(key.kind==1264){auto& shield=d->sourceDamage41.shield;
  shield=int(int64_t(shield)+60);if(shield>=p->mPlantMaxHealth)shield=p->mPlantMaxHealth;
 }
 p=ResolveNativeAttributePlant41(key);if(p)if(auto* c=EditNativeAttributeClock41(p)){SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*c,1.5f,next))*c=next;}
 return true;
}
bool UltimateBamboo980Crash41(Plant*,Zombie*);
bool Crash(Plant* p,Zombie* z) {
 if(GetNativePlantData(p)&&GetNativePlantData(p)->kind==980)return UltimateBamboo980Crash41(p,z);
 auto* pd=GetNativePlantData(p);const auto* zd=GetNativeSourceZombieData(z);if(!pd||!zd||SourceBamboo41ImmuneKind(zd->kind))return false;
 World w(p->mBoard);const auto puid=w.b->mPlants.DataArrayGetID(p),zuid=w.b->mZombies.DataArrayGetID(z);
 const uint32_t token=pd->instanceToken;const uint16_t pid=p->mNetId,zid=z->mNetId,kind=pd->kind;const int maximum=p->mPlantMaxHealth;
 float factor=1.f;if(kind==1258)factor+=float(Neighbours(p))*.3f;
 if(kind==1259){if(pd->sourceAttributeCount41>0)factor=3.f;else if(z->mChilledCounter>0)factor=2.f;} // Actual HasBuff(Cold0).
 int thornsRaw=0;float thornsX=0,thornsY=0;const bool thorns=kind==1402&&GetNativeSourceAttackDamage41(p,thornsRaw)&&GetNativeSourcePlantNodePoint(p,"",thornsX,thornsY);const int sourceRow=p->mRow;
 const int64_t current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth;
 const bool kill=float(current)<=float(maximum)*factor;
 const int raw=kill?1:int(float(maximum)*factor);
 if(!CanApplyNativeSourceTypedDamage41(z,kill?1:4,raw,kind,false))return false;
 const auto finish=[&](){if(thorns&&w.Same())EmitNativeSourceThornsRing41(w.b,thornsRaw,kind,sourceRow,thornsX,thornsY-.5f*float(GetNativeFusionPixelsY(w.b)),pid,token);return true;};
 if(kind==1259&&pd->sourceAttributeCount41>0)--pd->sourceAttributeCount41;
 if(kill){
  LawnNet::NetPlaySourceSound284(w.app,RandRangeInt(0,2),.5f,1.f);
  ApplyNativeSourcePlantDamage(p,int(float(current)/factor),0);
  if(!w.Same()||!(z=w.ZombieAt(zuid,zid)))return finish();
  // Exact Bamboo50E400 stores all three health fields zero before TakeDamage1
  // and Die0. Armor enum/reference facts remain for the real virtual pipeline.
  z->mBodyHealth=0;z->mHelmHealth=0;z->mShieldHealth=0;
  ApplyNativeSourceTypedDamage41(z,1,1,kind,false);
  if(!w.Same())return finish();if((z=w.ZombieAt(zuid,zid))){RetireNativeSourceZombie313(z,0);if(w.Same())AddNativeSourceStarMissionCount41(w.b,66);}
 }else{
  // Source pooled109 steam is presentation, not an independent damage actor.
  float x=0,y=0;const bool pose=GetNativeSourcePlantNodePoint(p,"",x,y);const int order=p->mRenderOrder;
  p->Die(0);if(!w.Same()||!(z=w.ZombieAt(zuid,zid)))return finish();
  ApplyNativeSourceTypedDamage41(z,4,raw,kind,false);if(!w.Same())return finish();
  if(pose){w.app->AddTodParticle(x,y,order+1,PARTICLE_POWIE);LawnNet::NetBroadcastParticle(w.app,x,y,order+1,PARTICLE_POWIE);}
  LawnNet::NetPlaySourceSound284(w.app,RandRangeInt(8,9),.5f,1.f);
 }
 // Parent identity is captured even when its source continuation survives Die.
 (void)w.PlantAt(puid,pid,token);return finish();
}
}
#include "FusionSourceUltimateBamboo980_41.inc"
bool IsNativeBamboo41(const Plant* p) {const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceBamboo41Kind(d->kind);}
bool NativeBamboo41UsesOwnDamage(const Plant* p) {return IsNativeBamboo41(p);}
bool InitializeNativeBamboo41(Plant* p) {
 if(!IsNativeBamboo41(p))return false;if(p->mNetGhost||p->mApp->NetIsClient())return true;
 if(!Host(p)){p->Die(255);return true;}auto* d=GetNativePlantData(p);
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->animationSpeed=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;
 if(d->kind==1402&&!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return true;
 if(SourceBamboo41ClockKind(d->kind))d->sourceAttribute41={true,1.5f,-1.f,0.f,false,0};
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 if(d->kind==980&&!UltimateBamboo980Initialize41(p))p->Die(255);return true;
}
bool UpdateNativeBamboo41(Plant* p) {
 if(!IsNativeBamboo41(p))return false;if(!Host(p)||p->mBoard->mPaused)return true;
 if(GetNativePlantData(p)->kind==980){if(p->mApp->mGameScene!=SCENE_PLAYING)return true;if(UltimateBamboo980Active41(p))GetNativePlantData(p)->idleSeconds+=.01f*GetNativeSourceAttackSpeedFactor41(p);}
 if(!NativePlantDisabled363(p)&&(GetNativePlantData(p)->kind!=980||UltimateBamboo980Active41(p))&&SourceBamboo41ClockKind(GetNativePlantData(p)->kind)){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;AdvanceNativeAttributeClock41(p,.01f,Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 if(p->mBoard->mMainCounter&1)return true;
 if(!UltimateBamboo980Fixed41(p))return true;
 struct Target{uint32_t uid;uint16_t net;};std::vector<Target> targets;World w(p->mBoard);Zombie* z=nullptr;
 while(w.b->IterateZombies(z)){
  const int s=GetNativeFusionZombieStatus(z);
  // Actual Bamboo.OnTriggerStay has no Alive/beforeDying check.
  if(z->mDead||z->mMindControlled||z->mRow!=p->mRow||!SourceBamboo41LandStatus(s)||!Touches(p,z))continue;
  targets.push_back({w.b->mZombies.DataArrayGetID(z),z->mNetId});
 }
 const uint32_t uid=w.b->mPlants.DataArrayGetID(p),token=GetNativePlantData(p)->instanceToken;const uint16_t net=p->mNetId;
 for(auto r:targets){if(!w.Same())return true;p=w.PlantAt(uid,net,token);if(!p||p->mDead)return true;if((z=w.ZombieAt(r.uid,r.net)))Crash(p,z);}
 return true;
}
void InfluenceNativeBamboo41ByIce(Plant* p) {
 if(!Host(p))return;
 if(GetNativePlantData(p)->kind==980){GetNativePlantData(p)->sourceStoredDamage980_41=0;return;}
 if(GetNativePlantData(p)->kind!=1259)return;
 auto* d=GetNativePlantData(p);d->sourceAttributeCount41=int32_t(uint32_t(d->sourceAttributeCount41)+14u);
 // Actual vtable+2B8 is slot24 TryBeDisable(1,false), not Recover.
 DisableNativePlant363(p,100);
}
bool ChargeNativeBamboo41(Plant* p) {
 if(UltimateBamboo980Own41(p))return ChargeNativeSourceUltimateBamboo980_41(p);
 if(!IsNativeBamboo41(p)||GetNativePlantData(p)->kind!=1258)return false;
 if(Host(p))Recover(p,50);return true;
}
bool GetNativeBamboo41Visual(const Plant* p,unsigned& crack,bool& ice) {
 if(!IsNativeBamboo41(p))return false;crack=SourceBamboo41Crack(p->mPlantHealth,p->mPlantMaxHealth);
 ice=GetNativePlantData(p)->kind==1259&&GetNativePlantData(p)->sourceAttributeCount41>0;return true;
}
}
