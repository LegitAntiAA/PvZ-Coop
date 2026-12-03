namespace {
bool Tower41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceTower41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
Plant* Tower41Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
const char* Tower41Muzzle(uint16_t kind)
{return kind==350||kind==352||kind==355||kind==358||kind==360||kind==362?"Shoot":kind==351?"FumeShroom_head/Shoot":kind==353?"Shoot":kind==357?"body/C1":kind==365?"ball":kind==368?"headwhite/headred":nullptr;}
bool Tower41Damage(Plant*p,int&raw)
{const auto*d=GetNativePlantData(p);return d&&NativePlantSourceAttack41Valid(*d)&&SourceTower41Damage(d->sourceTower41,d->sourceAttack41.damage,raw);}
bool TowerWater365Check41(Plant*,Zombie*);
bool Tower41CheckZombie(Plant*p,Zombie*z)
{
 if(GetNativePlantData(p)->kind==365)return TowerWater365Check41(p,z);
 const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||(GetNativePlantData(p)->kind==368?std::abs(z->mRow-p->mRow)>1:z->mRow!=p->mRow)||
  !FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,d->beforeDying))return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
 return GetNativePlantData(p)->sourceTower41.towards==1?zx>x:zx<x;
}
bool Tower41Circle(Zombie*z,float x,float y,double radius)
{std::array<MiasmaPoint41,8> v;uint8_t n=0;bool on=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,v,n,on)||!on)return false;
 for(unsigned i=0;i<n;++i){v[i].x=(v[i].x-x)/float(kFusionBasePixelsX);v[i].y=(v[i].y-y)/float(GetNativeFusionPixelsY(z->mBoard));}
 return TryMiasmaCirclePolygon41(0,0,radius,{v.data(),n},hit)&&hit;}
bool Tower41FumeTarget(Plant*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||!d||z->mDead||z->mRow!=p->mRow||z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
 const auto&t=GetNativePlantData(p)->sourceTower41;const float distance=(zx-x)/float(kFusionBasePixelsX),range=t.upgradeType==3?14.f:7.f;
 return t.towards==1?distance>0&&distance<range:distance<0&&distance> -range;
}
bool Tower41CheckGrave(Plant*p)
{
 if(GetNativePlantData(p)->kind==365)return false;
 GridItem*g=nullptr;while(p->mBoard->mGridItems.IterateNext(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_GRAVESTONE&&(GetNativePlantData(p)->kind==368?std::abs(g->mGridY-p->mRow)<=1:g->mGridY==p->mRow)&&
  (GetNativePlantData(p)->sourceTower41.towards==1?g->mGridX>=p->mPlantCol:g->mGridX<=p->mPlantCol))return true;
 return false;
}
bool Tower41Event(Plant*,FusionSourceGraph313Event,int32_t);
bool Tower41Shootable(Plant*p)
{
 const auto kind=GetNativePlantData(p)->kind;if(kind==368&&(GetNativePlantData(p)->batchMode!=31||GetNativePlantData(p)->sourceTowerThreeTimer41>0))return false;if(kind==353||kind==354||kind==356||kind==357||kind==367)return false;if(kind==351||kind==359)return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Tower41CheckZombie(p,z))continue;
  if(kind==355){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!Tower41Circle(z,x,y,2))continue;}
  return true;}
 // Actual Plant.Shootable fallbacks precede virtual CheckGrave.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p)||Tower41CheckGrave(p);
}
bool Tower41ProjectileBindings(Plant*p)
{
 const auto kind=GetNativePlantData(p)->kind;
 if(kind==368)return EnsureNativeProjectileVisuals(p->mBoard,7);
 if(kind==365)return EnsureNativeProjectileVisuals(p->mBoard,164);
 if(kind==353)return EnsureNativeProjectileVisuals(p->mBoard,39);
  if(kind==350)return EnsureNativeProjectileVisuals(p->mBoard,8);
 if(kind==352)return EnsureNativeProjectileVisuals(p->mBoard,3);
 if(kind==358)return EnsureNativeProjectileVisuals(p->mBoard,10)&&EnsureNativeProjectileVisuals(p->mBoard,50);
 if(kind==362)return EnsureNativeProjectileVisuals(p->mBoard,9);
 return kind==351||kind==354||kind==355||kind==356||kind==357||kind==359||kind==360||kind==367;
}
bool Tower41Bindings(Plant*p)
{
 float x=0,y=0;const auto*d=GetNativePlantData(p);if(!Tower41Plant(p)||!Live(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||
  !FindSourceTower41GraphProfile(d->kind)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!Tower41ProjectileBindings(p))return false;
 const auto*m=Tower41Muzzle(d->kind);return !m||GetNativeSourcePlantNodePoint(p,m,x,y);
}
bool TowerPrism357Search41(Plant*);
bool Tower41Grow(Plant*p)
{if(!p||GetNativePlantData(p)->kind!=359)return false;auto*d=GetNativePlantData(p);d->batchMode=0;d->sourceAttack41.timeline.shootQueued=true;
 LawnNet::NetPlaySourceSound284(p->mApp,56,.5f,1.f);return true;}
bool Tower41Attribute(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(key.kind==353&&GetNativePlantData(p)->sourceTower41.upgradeType==3){
  (void)RecoverNativeSourcePlantTyped41(p,100,0);if(!(p=ResolveNativeAttributePlant41(key)))return true;
  SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(GetNativePlantData(p)->sourceAttribute41,3,next))return false;
  GetNativePlantData(p)->sourceAttribute41=next;return true;
 }
 if(key.kind==368){auto*d=GetNativePlantData(p);d->batchRageTicks|=1;d->batchMode=30;d->sourceTowerMineInvincible41=true;LawnNet::NetPlaySourceSound284(p->mApp,48,.5f,1.f);return true;}
 if(key.kind==356){GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;return true;}
 if(key.kind==357){if(!GetNativePlantData(p)->batchMode&&!TowerPrism357Search41(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
  SourceAttributeClock41 c;if(!TryAssignSourceAttributeCountdown41(GetNativePlantData(p)->sourceAttribute41,1.5f,c))return false;GetNativePlantData(p)->sourceAttribute41=c;return true;}
 return key.kind!=359||GetNativePlantData(p)->batchMode!=34||Tower41Grow(p);}
bool Tower41Area(Plant*p,uint16_t kind)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;if(kind!=355)std::reverse(order.begin(),order.end());
 bool any=false;
 for(auto uid:order){if(!(p=Tower41Allocated(owner)))return true;auto*z=owner.board->mZombies.DataArrayTryToGet(uid);if(!z)continue;
  if(kind==362?!Tower41FumeTarget(p,z):!Tower41CheckZombie(p,z))continue;
  if(kind==355&&!Tower41Circle(z,x,y,2))continue;
  int raw=0;NativePoisonRecipient41 victim;if(!Tower41Damage(p,raw)||!CaptureNativePoisonRecipient41(z,victim)||!CanApplyNativeSourceTypedDamage41(z,14,raw,kind,false))return false;
  any=true;(void)ApplyNativeSourceTypedDamage41(z,14,raw,kind,false);
  if(kind==355){p=Tower41Allocated(owner);if(!p)return true;const auto upgrade=GetNativePlantData(p)->sourceTower41.upgradeType;
   (void)ApplyNativeColdSlowAllocated41(victim,upgrade==3?200:100);
   if(!(p=Tower41Allocated(owner)))return true;if(GetNativePlantData(p)->sourceTower41.upgradeType==2)
    if((z=ResolveNativePoisonRecipient41(victim)))(void)AddNativeColdLevel(z,10,0,true);}
 }
 if(any&&kind!=362&&Tower41Allocated(owner))LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 return true;
}

#include "FusionSourceTowerNut41.inc"
#include "FusionSourceTowerFive41.inc"
#include "FusionSourceWatercan164_41.inc"
#include "FusionSourceTowerThree368_41.inc"
bool Tower41AnimShoot(Plant*p)
{
 if(!Tower41Bindings(p))return false;const auto*d=GetNativePlantData(p);const auto kind=d->kind;
 if(kind==368)return TowerThree368AnimShoot41(p);
 if(kind==365)return TowerWater365AnimShoot41(p);
 if(kind==357)return TowerPrism357AnimShoot41(p);
 if(kind==355||kind==360){
  // Own39 (355) / GameAPP.particles31 (360) are pure presentation tails.
  // Preserve genuine typed14/SetCold/Addfreeze semantics without an FX alias.
  if(kind==360)LawnNet::NetPlaySourceSound284(p->mApp,58,.5f,1.f);
  return Tower41Area(p,kind);
 }
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,Tower41Muzzle(kind),x,y)||!Tower41Damage(p,raw))return false;
 const uint8_t way=d->sourceTower41.towards==1?0:6;Projectile*q=nullptr;
 if(kind==352)q=EmitNativeSourceFlatCherry3_41(p,raw,x,y,0,6,way,d->sourceTower41.upgradeType==2?3:0);
 else if(kind==350||kind==358||kind==362){const auto bullet=kind==350?8:kind==362?9:d->sourceTower41.upgradeType==2?50:10;
  q=CreateSourceFlat8_10_50_41(p,uint16_t(bullet),raw,x,y,way,0);
  if(q&&kind==350){auto*edit=GetNativePlantData(p);if(++edit->sourceAttributeCount41>=3){edit->sourceAttributeCount41=0;GetNativeProjectileData(q)->sourceBulletStatus41=3;}}
 }
 if(!q)return false;LawnNet::NetPlaySourceSound284(p->mApp,kind==362?57:uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
}
bool Tower41ProduceSun(Plant*p)
{
 if(!p||!Live(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||(key.kind!=351&&key.kind!=359))return false;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.3f,1.f);
 const auto emit=[&](uint16_t item){p=ResolveNativeAttributePlant41(key);int value=0;if(!p||!TryGetFusionSourceSunValue(item,value))return false;
  NativeSourceSunBirth41Scope birth41(key.kind==351?2:0);
  auto*coin=key.board->AddCoin(p->mX,p->mY,value<25?COIN_SMALLSUN:COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
  if(!Tower41Allocated(key))return false;if(NativeSourceSetCoinSunNull41(key.board))return true;if(!coin||!AttachNativeCoinValue(key.board,coin,value))return false;
  GetNativeContext(key.board)->coinValues[key.board->mCoins.DataArrayGetID(coin)].sourceSunItem41=item;NativeSourceProducerSunBorn41(coin);return true;};
 if(key.kind==351){if(!emit(0))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
  if(GetNativePlantData(p)->sourceAttributeCount41>25)do{
   if(!emit(0))return false;if(!(p=ResolveNativeAttributePlant41(key)))return true;GetNativePlantData(p)->sourceAttributeCount41-=25;
  }while(GetNativePlantData(p)->sourceAttributeCount41>=25);return true;
 }
 const auto*d=GetNativePlantData(p);const uint16_t item=d->batchMode==34?13:2;const bool twice=d->sourceTower41.upgradeType==3;
 if(!emit(item))return false;return !twice||!ResolveNativeAttributePlant41(key)||emit(item);
}
bool Tower41Shoot(Plant*p)
{
 if(!Tower41Bindings(p))return false;auto*d=GetNativePlantData(p);
 if(d->kind==351||d->kind==359){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;SourceDelayedAction41 a;
  a.kind=SourceDelayedAction41Kind::TowerProduceSun41;a.remaining=.5f;a.initialNativeTick=key.board->mMainCounter;a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;
  a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=key.kind;
  if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true; // Actual SunBright color coroutine deferred, no gameplay alias.
 }
 if(d->kind==360){if(d->batchMode)return true;d->sourceTower41.attackTimer=FusionFindPlant(360)->attackIntervalSeconds;d->batchMode=15;}
 if(d->kind==362&&d->sourceTower41.upgradeType!=2){std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
  for(auto uid:order)if(Tower41FumeTarget(p,p->mBoard->mZombies.DataArrayTryToGet(uid))){d->sourceAttack41.timeline.shoot2Queued=true;return true;}}
 d->sourceAttack41.timeline.shootQueued=true;return true;
}
bool Tower41Event(Plant*p,FusionSourceGraph313Event e,int32_t)
{
 if(e==FusionSourceGraph313Event::PlantPotatoRaised41){GetNativePlantData(p)->batchMode=31;return true;}
 if(e==FusionSourceGraph313Event::PlantPotatoRising41){GetNativePlantData(p)->batchMode=30;return true;}
 if(e==FusionSourceGraph313Event::PlantStartRise41){GetNativePlantData(p)->sourceTowerMineInvincible41=true;LawnNet::NetPlaySourceSound284(p->mApp,48,.5f,1.f);return TowerMine354Invoke41(p,SourceDelayedAction41Kind::TowerMineRiseOver41,1.f);}
 if(e==FusionSourceGraph313Event::PlantRiseOver41){GetNativePlantData(p)->sourceTowerMineReady41=true;return true;}
 if(e==FusionSourceGraph313Event::PlantChompBite41)return TowerChomp356Bite41(p);
 if(e==FusionSourceGraph313Event::PlantToChew41){auto*d=GetNativePlantData(p);if(!d->sourceTowerChompCanChew41)return true;d->sourceTowerChompCanChew41=false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
  return PlayNativeSourcePlantGraph41(key,*FindSourceTower41GraphProfile(356),SourceAttackPhase41::TowerAction2_41,Tower41Event);}
 if(e==FusionSourceGraph313Event::PlantStartJump41)return true; // Collider gate reads the already committed first marker.
 if(e==FusionSourceGraph313Event::PlantAnimCrash41)return TowerNut41Crash(p);
 if(e==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}
 if(e==FusionSourceGraph313Event::PlantAnimShoot2_41){LawnNet::NetPlaySourceSound284(p->mApp,58,.5f,1.f);return Tower41Area(p,362);}
 return e==FusionSourceGraph313Event::PlantAnimShoot41&&Tower41AnimShoot(p);
}
bool InitializeTower41(Plant*p)
{
 if(!Tower41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::TowerIdle41;
 auto next=*d;next.sourceAttack41=std::move(s);next.sourceTower41={};next.sourceAttribute41={true,d->kind==359?120.f:0.f,-1,0,false,0};
 next.animationSpeed=RandRangeFloat(.9f,1.1f);next.sourceTowerNutSpeed41=d->kind==353?next.animationSpeed:0;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;
 if(d->kind==368){next.sourceAttribute41.remaining=15.f;next.shootSeconds=0;next.sourceTowerThreeTimer41=next.sourceTowerThreeCooldown41=next.sourceTowerThreeFade41=0;}
 if(d->kind==354)next.sourceAttribute41.remaining=RandRangeFloat(14.f,16.f);
 if(d->kind==357)next.sourceAttribute41.remaining=1.5f;
 next.batchMode=d->kind==359?34:d->kind==368?29:0;next.batchShotCount=next.batchBagCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 if(!NativePlantSourceAttack41Valid(next)||!NativePlantSourceAttribute41Valid(next))return false;*d=std::move(next);
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateTower41(Plant*p)
{
 if(!Tower41Plant(p))return false;if(!Host(p)||p->mDead||!Tower41Bindings(p))return true;NativePlant41Key owner;
 if(!TryBindNativePlant41(p,owner))return true;
 // Source354.Update tests its old countdown BEFORE Plant.Update decrements it.
 if(owner.kind==354&&GetNativePlantData(p)->sourceAttribute41.remaining<=0)GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=true;
 // Shared NativeAbilities already spends exactly one DamageOnly lease delta.
 if(AdvanceNativeAttributeClock41(p,.01f,Tower41Attribute)==NativeAttributeStep41Result::Refused||!(p=ResolveNativeAttributePlant41(owner)))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(!UpdateTowerNut41Fixed(p,active))return true;
 if(owner.kind==354&&!TowerMine354Fixed41(p))return true;
 if(owner.kind==368&&!TowerThree368Fixed41(p))return true;
 if(!(p=ResolveNativeAttributePlant41(owner)))return true;
 if(owner.kind==356&&active&&!TowerChomp356Search41(p))return true;
 auto*d=GetNativePlantData(p);bool due=false;
 if(active&&d->kind==360){if(d->sourceTower41.attackTimer>0)d->sourceTower41.attackTimer=(std::max)(0.f,d->sourceTower41.attackTimer-.01f*d->sourceTower41.attackSpeed);}
 else if(!StepSourceTower41Timer(d->sourceTower41,.01f,active,due))return true;
 if(due){const auto*def=FusionFindPlant(d->kind);if(!def||!ResetSourceTower41Timer(d->sourceTower41,def->attackIntervalSeconds,RandRangeFloat(.95f,1.05f)))return true;
  if(Tower41Shootable(p))(void)Tower41Shoot(p);}
 if((p=ResolveNativeAttributePlant41(owner))&&active){d=GetNativePlantData(p);
  if(d->kind==368){TowerThree368SuperUpdate41(p);const SourcePlantGraph41Profile*profiles[]={FindSourceTower41GraphProfile(368),FindSourceTower368ShootProfile41()};const bool secondary[]={false,false};
   (void)AdvanceNativeSourcePlantGraphs41(owner,profiles,2,.01f,secondary,Tower41Event);return true;}
  d->idleSeconds+=.01f*d->animationSpeed;const auto*profile=FindSourceTower41GraphProfile(d->kind);
  if(profile)(void)AdvanceNativeSourcePlantGraph41(owner,*profile,.01f,d->kind==362||d->kind==356,Tower41Event);}return true;
}
}
bool IsNativeSourceTower41(const Plant*p){return Tower41Plant(p);}
bool NativeSourceTowerMineInvincible41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&(d->kind==354||d->kind==368)&&d->sourceTowerMineInvincible41;}
void CaptureNativeSourceTowerReferences41(const Plant*p,NativePlantData&captured)
{
 if(!p||!Tower41Plant(p)||(captured.kind!=356&&captured.kind!=357))return;
 if(captured.waterTargetId){auto*z=p->mBoard->mZombies.DataArrayTryToGet(captured.waterTargetToken);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->instanceToken!=captured.waterTargetToken||z->mNetId!=captured.waterTargetId){captured.waterTargetId=0;captured.waterTargetToken=0;}}
}
void ResumeNativeSourceTowerMine41(Board*b,const SourceDelayedAction41&a)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!SourceDelayedAction41Valid(a)||
  (a.kind!=SourceDelayedAction41Kind::TowerMineRiseOver41&&a.kind!=SourceDelayedAction41Kind::TowerMineDelayDie41)||
  !GetNativeContext(b)||GetNativeContext(b)->epoch!=a.epoch||GetNativeContextLifetimeSerial41(b)!=a.lifetimeSerial)return;
 NativePlant41Key key{b->mApp,b,a.ownerFullUid,a.ownerToken,a.epoch,a.lifetimeSerial,354};auto*p=ResolveNativeAttributePlant41(key);if(!p||p->mNetId!=a.ownerNetId)return;
 if(a.kind==SourceDelayedAction41Kind::TowerMineRiseOver41)GetNativePlantData(p)->sourceTowerMineReady41=true;else p->Die(0);
}
bool NativeSourceTowerNut367ColliderEnabled41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=367||!FusionUsesSource41Plant(367))return true;
 const auto&t=d->sourceAttack41.timeline;return !t.ready||t.phase!=SourceAttackPhase41::TowerShoot41||(d->batchShotCount&255)!=1;
}
bool TryNativeSourceTowerNutDamage41(Plant*p,int damage,int sourceType)
{
 const auto*d=GetNativePlantData(p);if(!Tower41Plant(p)||!TowerNut41Kind(d->kind)||!Host(p)||p->mDead)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!NativeSourcePlantDamage41WorldSupported(key.board))return true;
 // Both actual overrides call Plant.TakeDamage directly, replacing maker with
 // this, report with -1 and fix with false; the existing plant API carries type.
 ApplyNativeSourcePlantBaseDamage41(p,damage,sourceType);
 if(!(p=Tower41Allocated(key)))return true;TowerNut41ReplaceSprite(p);
 if(key.kind==353){constexpr float angles[]={30,-30,180,90,-90};
  for(unsigned i=0;i<5;++i){if(!(p=Tower41Allocated(key)))return true;float x=0,y=0;int raw=0;
   if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y)||!Tower41Damage(p,raw))return true;
   (void)EmitNativeSourceTowerNutStar39_41(key,raw,x,y,i==2?6:5,angles[i]);}}
 return true;
}
bool InitializeNativeSourceTower41(Plant*p){return Tower41Plant(p)&&InitializeTower41(p);}
bool UpdateNativeSourceTower41(Plant*p){return UpdateTower41(p);}
bool CrashedNativeSourceTower368_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||d->kind!=368||!FusionUsesSource41Plant(368))return false;
 if(!Host(p)||p->mDead||NativeSource41PotBlocksCrush(p)||d->crushFlags366&1)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;GetNativePlantData(p)->crushFlags366|=1;
 (void)TowerThree368Explode41(p);if((p=Tower41Allocated(key)))p->Die(0);return true;
}
bool ReadNativeSourceTower368Base41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=368)return false;t=d->sourceAttack41.timeline;events=0;return true;}
bool WriteNativeSourceTower368Base41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=368||events)return false;d->sourceAttack41.timeline=t;return true;}
bool ReadNativeSourceTower368Shoot41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=368)return false;events=d->batchShotCount;
 return SourceTower368ShootTimeline41(d->shootSeconds,d->idleSeconds,d->sourceTowerThreeFade41,d->batchBagCount,d->sourceAttack41.timeline.shootQueued,t);}
bool WriteNativeSourceTower368Shoot41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{
 auto*d=GetNativePlantData(p);const auto*profile=FindSourceTower368ShootProfile41();
 if(!d||d->kind!=368||!SourcePlantGraph41TimelineValid(*profile,t,events,false))return false;
 const int state=SourcePlantGraph41Index(*profile,t.phase),outgoing=t.blending?SourcePlantGraph41Index(*profile,t.outgoing):0;
 d->shootSeconds=t.seconds;d->idleSeconds=t.outgoingSeconds;d->sourceTowerThreeFade41=t.fadeElapsed;
 d->batchBagCount=uint16_t(state|(outgoing<<2)|(t.blending?16:0));d->batchShotCount=events;
 d->sourceAttack41.timeline.shootQueued=t.shootQueued;return true;
}
bool ReadNativeSourceTower368Parameters41(const Plant*p,FusionSourceGraph313Parameters&input)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=368||!ReadNativeSourceTower41Parameters(p,input))return false;
 input.triggers&=~FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);
 if(d->batchRageTicks&1)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantRise41);
 if(d->batchRageTicks&2)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantDown41);return true;
}
bool ReadNativeSourceTower41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{
 const auto*d=GetNativePlantData(p);if(!Tower41Plant(p)||!SourceTower41StateValid(d->sourceTower41))return false;input.attackSpeed=d->sourceTower41.attackSpeed;
 if(d->kind==353)input.speed=d->sourceTowerNutSpeed41;
 if(d->kind==354){input.triggers&=~FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);if(d->sourceAttack41.timeline.shootQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantRise41);}
 if(d->kind==356){input.triggers&=~FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);if(d->sourceAttack41.timeline.shootQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantBite41);
  if(d->sourceAttack41.timeline.phase==SourceAttackPhase41::TowerShoot41&&(d->batchShotCount&255)>=1&&!d->sourceTowerChompCanChew41&&!d->waterTargetId)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantChompBack41);}

 if(d->kind==367){input.triggers&=~FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);if(d->sourceAttack41.timeline.shootQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantJump41);}
 if(d->kind==359){input.triggers&=~FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);if(d->sourceAttack41.timeline.shootQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantGrow41);}
 if(d->kind==360&&d->batchMode==15&&d->sourceTower41.attackTimer==0)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantBackToIdle41);return true;
}
bool ConsumeNativeSourceTower41Parameters(Plant*p,FusionSourceGraph313TriggerMask consumed)
{auto*d=GetNativePlantData(p);if(!Tower41Plant(p))return false;
 if(d->kind==368){if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantRise41))d->batchRageTicks&=~uint16_t(1);if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantDown41))d->batchRageTicks&=~uint16_t(2);}
 if((d->kind==354&&bool(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantRise41)))||(d->kind==356&&bool(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantBite41))))d->sourceAttack41.timeline.shootQueued=false;if(d->kind==356&&bool(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSwallow41)))d->sourceAttack41.timeline.shoot2Queued=false;if(d->kind==367&&bool(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantJump41)))d->sourceAttack41.timeline.shootQueued=false;if(d->kind==359&&bool(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantGrow41)))d->sourceAttack41.timeline.shootQueued=false;return true;}
bool SetNativeSourceTower41Towards(Plant*p,uint8_t towards)
{if(!Tower41Plant(p)||!Live(p)||towards>1)return false;GetNativePlantData(p)->sourceTower41.towards=towards;return true;}
bool AddNativeSourceTower41Damage(Plant*p,float value)
{return Tower41Plant(p)&&Live(p)&&AddSourceTower41BasicDamage(GetNativePlantData(p)->sourceTower41,value);}
bool SetNativeSourceTower41Speed(Plant*p,float value)
{return Tower41Plant(p)&&Live(p)&&SetSourceTower41Speed(GetNativePlantData(p)->sourceTower41,value);}
bool CanNativeSourceTower41Upgrade(const Plant*p,uint8_t type,int&price)
{const auto*d=GetNativePlantData(p);const auto*def=d?FusionFindPlant(d->kind):nullptr;return Tower41Plant(p)&&def&&def->hasStats&&SourceTower41UpgradeCost(def->sunCost,d->sourceTower41.upgradeType,type,price);}
bool UpgradeNativeSourceTower41(Plant*p,uint8_t type)
{
 if(!Tower41Bindings(p))return false;auto*d=GetNativePlantData(p);auto next=d->sourceTower41;int price=0;
 if(!CanNativeSourceTower41Upgrade(p,type,price)||!UpgradeSourceTower41Simple(d->kind,type,next))return false;
 if(d->kind==359&&type==2&&!NativeSourceSunCoinCanFit41(p->mBoard,1))return false;
 if(d->kind==353){
  if(type==1){p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,-2000);p->mPlantMaxHealth=SourcePlantDamage41Subtract(p->mPlantMaxHealth,-2000);}
  else if(type==2){const auto triple=[](int value){const uint32_t bits=uint32_t(value)*3u;return bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);};p->mPlantHealth=triple(p->mPlantHealth);p->mPlantMaxHealth=triple(p->mPlantMaxHealth);}
  else if(type==3){SourceAttributeClock41 clock;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1,clock))return false;d->sourceAttribute41=clock;}
 }
 d->sourceTower41=next;
 if(d->kind==359&&type==2){if(!Tower41Grow(p))return false;return Tower41ProduceSun(p);}return true;
 // Base Upgrade levelIcon43/45 presentation is independent of these actual
 // state/speed writes; never replace it with an unrelated native particle.
}
bool ShootNativeSourceTower41(Plant*p){return Tower41Shoot(p);}
bool ChargeNativeSourceTower351_41(Plant*p,int value)
{
 if(!Tower41Plant(p)||!Live(p)||GetNativePlantData(p)->kind!=351)return false;auto*d=GetNativePlantData(p);
 const float amplifier=d->sourceTower41.upgradeType==3?.6f:.3f;
 const float result=float(value)*(1.f+amplifier);const int32_t delta=!std::isfinite(result)||double(result)<-2147483648.||double(result)>=2147483648.?(std::numeric_limits<int32_t>::min)():int32_t(result);
 const uint32_t bits=uint32_t(d->sourceAttributeCount41)+uint32_t(delta);d->sourceAttributeCount41=bits&0x80000000u?int32_t(int64_t(bits)-0x100000000LL):int32_t(bits);return true;
}
void ResumeNativeSourceTowerSun41(Board*b,const SourceDelayedAction41&a)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!SourceDelayedAction41Valid(a)||a.kind!=SourceDelayedAction41Kind::TowerProduceSun41||
  GetNativeContextLifetimeSerial41(b)!=a.lifetimeSerial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=a.epoch)return;
 NativePlant41Key key{b->mApp,b,a.ownerFullUid,a.ownerToken,a.epoch,a.lifetimeSerial,uint16_t(a.capturedReport)};auto*p=ResolveNativeAttributePlant41(key);
 if(p&&p->mNetId==a.ownerNetId)(void)Tower41ProduceSun(p);
}
bool GetNativeSourceTower41Pose(const Plant*p,SourceAttackTimelinePose41&out,bool&additive)
{
 if(!Tower41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto*profile=FindSourceTower41GraphProfile(d->kind);if(!profile)return false;
 out={};additive=profile->additive;const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){if(!additive)out.state="idle";return true;}
 if(!SourceTower41GraphValid(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 FusionSourceGraph313Parameters params;params.speed=d->animationSpeed;params.attackSpeed=d->sourceTower41.attackSpeed;
 const auto name=[&](SourceAttackPhase41 phase){const auto i=SourcePlantGraph41Index(*profile,phase);return i<0?nullptr:profile->graph->states[i].nullMotion?nullptr:profile->graph->states[i].name;};
 const auto time=[&](SourceAttackPhase41 phase,float seconds){const auto i=SourcePlantGraph41Index(*profile,phase);if(i<0)return 0.f;
  const auto&s=profile->graph->states[i];const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,params));return rate>0?seconds/rate:0.f;};
 out.state=name(t.phase);out.seconds=time(t.phase,t.seconds);
 if(t.blending){out.outgoing=name(t.outgoing);out.outgoingSeconds=time(t.outgoing,t.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

bool GetNativeSourceTower368ShootPose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=368||!Tower41Plant(p))return false;
 SourceAttackTimeline41 t;uint32_t events=0;if(!ReadNativeSourceTower368Shoot41(p,t,events)||
  !SourcePlantGraph41TimelineValid(*FindSourceTower368ShootProfile41(),t,events,false))return false;
 const auto*profile=FindSourceTower368ShootProfile41();FusionSourceGraph313Parameters params;params.speed=d->animationSpeed;out={};
 const auto name=[&](SourceAttackPhase41 phase){const auto&state=profile->graph->states[SourcePlantGraph41Index(*profile,phase)];return state.nullMotion?nullptr:state.name;};
 const auto time=[&](SourceAttackPhase41 phase,float seconds){const auto&state=profile->graph->states[SourcePlantGraph41Index(*profile,phase)];const float rate=FusionSourceGraph313Rate(state,FusionSourceGraph313Multiplier(state,params));return rate>0?seconds/rate:0.f;};
 out.state=name(t.phase);out.seconds=time(t.phase,t.seconds);
 if(t.blending){out.outgoing=name(t.outgoing);out.outgoingSeconds=time(t.outgoing,t.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
