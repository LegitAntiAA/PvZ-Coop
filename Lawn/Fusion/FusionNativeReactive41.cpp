#include "FusionNativeReactive41.h"
#include "FusionNative.h"
#include "FusionNativeAttributeClock41.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeCold.h"
#include "FusionNativeVisual.h"
#include "FusionNativeShooterTiming.h"
#include "FusionNativeProducer.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeZombieVisual.h"
#include "FusionMiasmaCollision41.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionNativeDefender.h"
#include "FusionNativeExtras268.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <vector>
#include <array>
namespace LawnFusion {
namespace {
bool Owned(const Plant* p) {const auto* d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceReactive41ClockKind(d->kind);}
struct Ref {uint32_t uid;uint16_t id;};
struct World {
 Board* b;LawnApp* app;uint64_t serial;uint32_t epoch;
 explicit World(Board* p):b(p),app(p?p->mApp:nullptr),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)?GetNativeContext(p)->epoch:0){}
 bool Same()const {if(!app||app->mBoard!=b||!serial||serial!=GetNativeContextLifetimeSerial41(b))return false;const auto* c=GetNativeContext(b);return c&&c->epoch==epoch;}
 Zombie* Resolve(Ref r)const {if(!Same())return nullptr;auto* z=b->mZombies.DataArrayTryToGet(r.uid);return z&&!z->mDead&&z->mNetId==r.id?z:nullptr;}
};
bool RootPoint(const Plant* p,float& x,float& y) {return GetNativeSourcePlantNodePoint(p,"",x,y);}
bool CircleHit(Zombie* z,float x,float y,float radius,bool& hit) {
 std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool on=false;
 if(!QueryNativeMiasmaRootCollider41(z,v,n,on))return false;hit=false;if(!on)return true;
 for(unsigned i=0;i<n;++i){v[i].x=float((v[i].x-x)/kFusionBasePixelsX);v[i].y=float((v[i].y-y)/GetNativeFusionPixelsY(z->mBoard));}
 return TryMiasmaCirclePolygon41(0,0,radius,{v.data(),n},hit);
}
bool Trigger(Plant* p) {
 std::array<float,6> m{};if(!GetNativeSourcePlantNodeTransform(p,"",m))return false;
 const auto kind=GetNativePlantData(p)->kind;Zombie* z=nullptr;
 while(p->mBoard->IterateZombies(z)) {
  const auto* d=GetNativeSourceZombieData(z);
  if(!d||z->mDead||!SourceMine41TriggerTarget(GetNativeFusionZombieStatus(z),z->mRow==p->mRow,z->mMindControlled,d->beforeDying))continue;
  std::array<MiasmaPoint41,8> v{};uint8_t n=0;bool on=false;
  if(!QueryNativeMiasmaRootCollider41(z,v,n,on)||!on)continue;
  for(auto box:kSourceMine41Boxes)if(box.kind==kind) {
   std::array<MiasmaPoint41,4> b{};
   for(unsigned i=0;i<4;++i){const float x=box.x+(i==0||i==3?-.5f:.5f)*box.w,y=box.y+(i<2?-.5f:.5f)*box.h;b[i]={m[0]*x+m[2]*y+m[4],m[1]*x+m[3]*y+m[5]};}
   if(SourceMine41PolygonsTouch(b,{v.data(),n}))return true;
  }
 }
 return false;
}
bool ExplodeMine(Plant* p) {
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 auto* b=p->mBoard;World world(b);float x=0,y=0;if(!RootPoint(p,x,y))return false;
 SourceAttack41View attack;if(!QueryNativeSourceAttack41(p,attack))return false;const int raw=attack.damage,row=p->mRow,order=p->mRenderOrder;
 std::vector<Ref> refs;Zombie* z=nullptr;
 while(b->IterateZombies(z)) {
  const auto* d=GetNativeSourceZombieData(z);
  if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourceMine41BombTarget(GetNativeFusionZombieStatus(z),z->mRow==row,z->mMindControlled))continue;
  bool hit=false;if(!CircleHit(z,x,y,1,hit))return false;if(!hit)continue;
  if(!CanApplyNativeSourceTypedDamage41(z,10,raw,key.kind,false))return false;
  refs.push_back({b->mZombies.DataArrayGetID(z),z->mNetId});
 }
 // Source PotatoMine.Explode4F0A50: Die0 -> virtual BombEffect. Callback
 // continuations own captured immutable raw/report/position, not a dead Plant*.
 p->Die(0);if(!world.Same())return true;
 for(auto ref:refs)if((z=world.Resolve(ref))) {
  if(key.kind==1231) {
   z->StartMindControlled();z=world.Resolve(ref);if(!world.Same())return true;
   if(!z||z->mMindControlled)continue;
  }
  ApplyNativeSourceTypedDamage41(z,10,raw,key.kind,false);if(!world.Same())return true;
 }
 b->mApp->AddTodParticle(x,y,order+1,PARTICLE_POTATO_MINE);LawnNet::NetBroadcastParticle(b->mApp,x,y,order+1,PARTICLE_POTATO_MINE);
 b->mApp->PlaySample(Sexy::SOUND_POTATO_MINE);b->ShakeBoard(3,-4);return true;
}
bool Attribute(const NativePlant41Key& key) {
 auto* p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(SourceMine41Kind(key.kind)){p->mState=STATE_POTATO_RISING;p->mStateCountdown=0;GetNativePlantData(p)->shootSeconds=0;p->mApp->PlayFoley(FOLEY_DIRT_RISE);return true;}
 float x=0,y=0;if(!RootPoint(p,x,y))return false;
 if(!CanApplyNativeSourceGlobalFreeze41(key.board,key.kind==1367?500:400))return false;
 ApplyNativeSourceGlobalFreeze41(key.board,x,y,key.kind==1367?500:400);
 if((p=ResolveNativeAttributePlant41(key)))p->Die(0);return true;
}
bool FreezeSlowStatus(int status){return status==10||status==20||status==22||status==23||status==24||status==44;}
bool GatherFreeze(Board* b,int ticks,std::vector<Ref>& refs) {
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||ticks<0||ticks>1500)return false;
 // Source1436 may intercept CreateFreeze before its normal receiver loop.
 // That custom interception is an explicit future capability, not a no-op.
 Plant* plant=nullptr;while(b->IteratePlants(plant))if(!plant->mDead)if(const auto* p=GetNativePlantData(plant);p&&p->kind==1436)return false;
 Zombie* z=nullptr;while(b->IterateZombies(z)) {
  const auto* d=GetNativeSourceZombieData(z);const int status=GetNativeFusionZombieStatus(z);
  if(z->mDead||!d||z->mMindControlled||status==1||status==12)continue;
  if(!FreezeSlowStatus(status)&&d->kind!=111) {
   const int raw=d->kind==126||d->kind==127?int((int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth)/3):20;
   if(!CanApplyNativeSourceTypedDamage41(z,1,raw,-1,d->kind==126||d->kind==127))return false;
  }
  refs.push_back({b->mZombies.DataArrayGetID(z),z->mNetId});
 }
 return true;
}
}
bool CanApplyNativeSourceGlobalFreeze41(Board* b,int ticks) {std::vector<Ref> refs;return GatherFreeze(b,ticks,refs);}
bool ApplyNativeSourceGlobalFreeze41(Board* b,float x,float y,int ticks) {
 if(!std::isfinite(x)||!std::isfinite(y))return false;std::vector<Ref> refs;if(!GatherFreeze(b,ticks,refs))return false;World world(b);
 NativeDefenderElementPulse(b,FusionDefenderElement::Freeze);NativeMachine268Element(b,-1,1);if(!world.Same())return true;
 for(auto ref:refs)if(auto* z=world.Resolve(ref)) {
  const auto* d=GetNativeSourceZombieData(z);const int kind=d->kind,status=GetNativeFusionZombieStatus(z);
  if(FreezeSlowStatus(status)){ApplyNativeColdSlowFor41(z,1500);continue;}
  if(kind==111)continue;
  if(kind==126||kind==127){ApplyNativeSourceTypedDamage41(z,1,int((int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth)/3),-1,true);continue;}
  if(ticks)ApplyNativeColdFreeze(z,ticks);else ApplyNativeColdSlowFor41(z,1500);
  z=world.Resolve(ref);if(!world.Same())return true;if(z)ApplyNativeSourceTypedDamage41(z,1,20,-1,false);
 }
 if(!world.Same())return true;b->mApp->PlayFoley(FOLEY_FROZEN);b->mApp->AddTodParticle(x,y,RENDER_LAYER_TOP,PARTICLE_ICE_TRAP);
 LawnNet::NetBroadcastParticle(b->mApp,x,y,RENDER_LAYER_TOP,PARTICLE_ICE_TRAP);return true;
}
bool IsNativeReactive41(const Plant* p) {return Owned(p);}
bool InitializeNativeReactiveBlast41(Plant* p) {
 const auto* d=GetNativePlantData(p);
 if(!d||!FusionUsesSource41Plant(d->kind)||!SourceReactive41BlastKind(d->kind))return true;
 if(p->mNetGhost||p->mApp->NetIsClient())return true;
 return NativeSourceDamage41WorldSupported(p->mBoard)&&InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f);
}
bool ApplyNativeReactiveBlast41(Plant* p) {
 const auto* d=GetNativePlantData(p);
 if(!d||!FusionUsesSource41Plant(d->kind)||!SourceReactive41BlastKind(d->kind))return false;
 if(p->mNetGhost||p->mApp->NetIsClient()||p->mDead)return true;
 //1040's effect1 Board.freezeRemaining10 is a separate canonical join; the
 // main7 source cohort excludes it until that actual world state is wired.
 if(d->kind==1040)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 SourceAttack41View attack;if(!QueryNativeSourceAttack41(p,attack))return true;
 auto* b=p->mBoard;World world(b);const int row=p->mRow,col=p->mPlantCol;
 if(key.kind==16) {
  if(!CanApplyNativeSourceJala41(b,row,attack.damage,key.kind))return true;
  ApplyNativeSourceJala41(b,row,attack.damage,key.kind);
  if((p=ResolveNativeAttributePlant41(key)))p->Die(0);return true;
 }
 // SetDoom's zero-position tail: GetBoxX(col)-.3, GetLandY(adjustedX,row)+.5.
 // Native calibration's cell Shadow Y is land+.7; sourceY is inverted here.
 const float x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));
 if(!CanApplyNativeSourceDoom41(b,x,y,col,row,true,false,attack.damage,key.kind))return true;
 p->Die(0);if(world.Same())ApplyNativeSourceDoom41(b,x,y,col,row,true,false,attack.damage,key.kind);return true;
}
bool InitializeNativeReactive41(Plant* p) {
 if(!Owned(p))return false;if(p->mNetGhost||p->mApp->NetIsClient())return true;
 if(!NativeSourceDamage41WorldSupported(p->mBoard)){p->Die(255);return true;}
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f)){p->Die(255);return true;}
 auto* d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f); // Base Awake RNG precedes derived Mine Awake.
 if(SourceMine41ProducerKind(d->kind))InitializeNativeProducer(p);
 const float countdown=SourceMine41Kind(d->kind)?RandRangeFloat(14,16):1.5f;
 d->sourceAttribute41={true,countdown,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->shootSeconds=-1;d->idleSeconds=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;p->mDoSpecialCountdown=0;p->mStateCountdown=0;p->mState=STATE_NOTREADY;return true;
}
bool UpdateNativeReactive41(Plant* p) {
 if(!Owned(p))return false;if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 auto* d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;
 if(SourceIceInstant41Kind(d->kind)||p->mState==STATE_NOTREADY){AdvanceNativeAttributeClock41(p,.01f,Attribute);return true;}
 if(p->mState==STATE_POTATO_RISING) {
  d->shootSeconds+=.01f*d->animationSpeed;
  if(d->shootSeconds>=.8333333f){p->mState=STATE_POTATO_ARMED;d->shootSeconds=-1;d->idleSeconds=0;}
 } else if(p->mState==STATE_POTATO_ARMED&&Trigger(p))ExplodeMine(p);
 return true;
}
bool GetNativeReactive41VisualPose(const Plant* p,const char*& state,float& elapsed) {
 if(!Owned(p))return false;const auto* d=GetNativePlantData(p);
 state=SourceIceInstant41Kind(d->kind)?"idle":p->mState==STATE_POTATO_RISING?"rise":p->mState==STATE_POTATO_ARMED?"armed":"idle";
 elapsed=p->mState==STATE_POTATO_RISING?d->shootSeconds:d->idleSeconds;return true;
}
}
