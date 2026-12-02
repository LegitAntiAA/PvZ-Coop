// Actual SniperPuff1290 and DoomSniper1272 receivers;309/946 extend below.
namespace {
struct SniperLeavesRayHit41 {NativePoisonRecipient41 recipient;double distance=0;};
int SniperLeavesI32_41(uint32_t bits)
{return bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);}
const char*SniperLeavesMuzzle41(uint16_t kind,bool second=false)
{return kind==1272?"PeaShooter_Head/gun_lower/Shoot":kind==309?(second?"leftWeapon/paokou3_mid":"head/gun_lower/Shoot"):kind==946?"HeadPos/head/Shoot":"Shadow";}
bool SniperLeavesCollider41(Zombie*z,std::array<MiasmaPoint41,8>&shape,uint8_t&n,bool&enabled)
{const auto*c=GetNativeContext(z?z->mBoard:nullptr);return c&&c->zombieVisuals&&c->zombieVisuals->MiasmaRootCollider41(z,shape,n,enabled,true);}
bool SniperLeavesPuffCheck41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->beforeDying||z->mMindControlled)return false;
 const int s=GetNativeFusionZombieStatus(z);if(s==12||s==13||s==21||s==23||s==24||s==27||s==44)return false;
 std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;return SniperLeavesCollider41(z,shape,n,enabled)&&enabled;
}
bool SniperLeavesDoomCheck41(Plant*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,SniperLeavesMuzzle41(1272),x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<=x)return false;
 std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;return SniperLeavesCollider41(z,shape,n,enabled)&&enabled;
}
bool SniperLeaves309Check41(Plant*p,Zombie*z)
{
 if(!Shooter33Alive41(z)||z->mMindControlled)return false;const int status=GetNativeFusionZombieStatus(z);
 if(!ShooterGroup41Land(status)&&status!=10)return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,SniperLeavesMuzzle41(309),x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<=x)return false;
 std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;return SniperLeavesCollider41(z,shape,n,enabled)&&enabled;
}
Zombie*SniperLeavesAcquire41(Plant*p,uint16_t kind)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,SniperLeavesMuzzle41(kind),x,y))return nullptr;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*best=nullptr;double closest=(std::numeric_limits<double>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!(kind==1272?SniperLeavesDoomCheck41(p,z):kind==309?SniperLeaves309Check41(p,z):SniperLeavesPuffCheck41(z)))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;const double dx=(zx-x)/kFusionBasePixelsX,dy=(zy-y)/GetNativeFusionPixelsY(p->mBoard),distance=dx*dx+dy*dy;
  if(distance<closest){closest=distance;best=z;}}
 return best;
}
bool SniperLeavesRay41(Board*b,float x,float y,double dx,double dy,std::vector<SniperLeavesRayHit41>&out)
{
 const double length=std::hypot(dx,dy);if(!std::isfinite(length))return false;if(length==0)return true;dx/=length;dy/=length;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;const double py=GetNativeFusionPixelsY(b);
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;if(!SniperLeavesCollider41(z,shape,n,enabled))return false;if(!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i){shape[i].x=float((shape[i].x-x)/kFusionBasePixelsX);shape[i].y=float(-(shape[i].y-y)/py);}
  double distance=0;if(!TrySourceInfiniteRayPolygon41(dx,dy,{shape.data(),n},distance))return false;if(!std::isfinite(distance))continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return false;out.push_back({ref,distance});
 }
 std::stable_sort(out.begin(),out.end(),[](const auto&a,const auto&b){return a.distance<b.distance;});return true;
}
bool SniperLeavesAssignAttribute41(Plant*p,float seconds)
{auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 after;if(!c||!TryAssignSourceAttributeCountdown41(*c,seconds,after))return false;*c=after;return true;}
bool SniperPuff1290Attribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p||key.kind!=1290)return false;auto*d=GetNativePlantData(p);d->sourceAttack41.timeline.shoot2Queued=false;d->batchMode=0;return true;}
bool SniperPuff1290Shoot41(Plant*p,bool secondary)
{
 Shooter33Owner41 owner(p);auto*z=SniperLeavesAcquire41(p,1290);if(!z)return true;NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 if(!secondary){
  auto*d=GetNativePlantData(p);int count=SniperLeavesI32_41(uint32_t(d->sourceSniperLeaves41.shootCount1290)+1u);const bool critical=count==6;
  d->sourceSniperLeaves41.shootCount1290=critical?0:count;
  // Real PS0 at victim.col.bounds.center is a deferred cosmetic tail.
  if(!CanApplyNativeSourceTypedDamage41(z,critical?14:4,critical?1000000:raw,1290,false))return false;
  (void)ApplyNativeSourceTypedDamage41(z,critical?14:4,critical?1000000:raw,1290,false);if(!owner.World())return true;
  LawnNet::NetPlaySourceSound284(owner.key.app,40,.2f);p=owner.P(false);if(!p)return true;d=GetNativePlantData(p);
  d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)+1u);
  if(d->sourceAttributeCount41>14){d->sourceAttack41.timeline.shoot2Queued=true;
   if(!SniperLeavesAssignAttribute41(p,15.f))return false;d=GetNativePlantData(p);d->sourceAttributeCount41=0;d->batchMode=25;}
  return true;
 }
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;std::vector<NativePoisonRecipient41> area;
 if(!SeaMelee5Circle41(owner.key.board,x,y,2.f,area))return false;
 for(auto ref:area){p=owner.P(false);z=ResolveNativePoisonRecipient41(ref);if(!p)return true;if(!SniperLeavesPuffCheck41(z))continue;
  raw=GetNativePlantData(p)->sourceAttack41.damage;raw=SniperLeavesI32_41(uint32_t(raw)*3u);
  if(!CanApplyNativeSourceTypedDamage41(z,1,raw,1290,false))return false;(void)ApplyNativeSourceTypedDamage41(z,1,raw,1290,false);if(!owner.World())return true;}
 // Actual PS113 uses the original victim's current collider center after AOE.
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,40,.2f);return true;
}
bool DoomSniper1272Shoot41(Plant*p)
{
 Shooter33Owner41 owner(p);const float pitch=RandRangeFloat(.9f,1.1f);LawnNet::NetPlaySourceSound284(owner.key.app,140,.5f,pitch);
 auto*z=SniperLeavesAcquire41(p,1272);if(!z)return true;NativePoisonRecipient41 original;if(!CaptureNativePoisonRecipient41(z,original))return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,SniperLeavesMuzzle41(1272),x,y)||!Shooter33ZombieCenter41(z,zx,zy))return false;
 std::vector<SniperLeavesRayHit41> hits;if(!SniperLeavesRay41(owner.key.board,x,y,(zx-x)/kFusionBasePixelsX,-(zy-y)/GetNativeFusionPixelsY(owner.key.board),hits))return false;
 int attack=0;if(!GetNativeSourceAttackDamage41(p,attack))return false;
 // Source TravelUltimate12002 forces critical; its global modifier is held.
 const bool critical=RandRangeInt(0,9)==5;const int base=critical?SniperLeavesI32_41(uint32_t(attack)*6u):attack;
 for(auto hit:hits){p=owner.P(false);auto*originalZombie=ResolveNativePoisonRecipient41(original);z=ResolveNativePoisonRecipient41(hit.recipient);if(!p)return true;if(!z||!originalZombie)continue;
  // Exact source quirk: InLandStatus reads ORIGINAL nearest target, not hit.
  if(!ShooterGroup41Land(GetNativeFusionZombieStatus(originalZombie)))continue;
  const auto*action=GetNativeZombieActionData(z);const int raw=action&&action->sourceEmberActive41?SniperLeavesI32_41(uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*6u):base;
  if(!CanApplyNativeSourceTypedDamage41(z,1,raw,1272,false))return false;(void)ApplyNativeSourceTypedDamage41(z,1,raw,1272,false);if(!owner.World())return true;
  p=owner.P(false);if(!p)return true;auto*d=GetNativePlantData(p);d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)+1u);
  if(d->sourceSniperLeaves41.crazeTimer1272==0)d->sourceSniperLeaves41.craze1272=SniperLeavesI32_41(uint32_t(d->sourceSniperLeaves41.craze1272)+1u);
 }
 p=owner.P(false);if(!p)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttributeCount41>300){d->sourceAttributeCount41=0;z=ResolveNativePoisonRecipient41(original);if(!z)return true;
  float ax=0,ay=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",ax,ay))return false;const int row=z->mRow,col=owner.key.board->PixelToGridX(int(ax),int(ay));
  const float sx=1.35f*col-4.8f;float sy=0;if(!NativeSourceRowLandY313(owner.key.board,sx,row,sy))return false;
  const float dx=float(owner.key.board->GetCellCenterX(0,0)+(sx+4.8f)*kFusionBasePixelsX),dy=float(owner.key.board->GridToPixelY(0,0)+50+(2.3f-sy)*GetNativeFusionPixelsY(owner.key.board));
  const int raw=SniperLeavesI32_41(uint32_t(d->sourceAttack41.damage)*72u*(uint32_t(d->sourceShootingLevel41)+1u));
  if(!CanApplyNativeSourceDoom41(owner.key.board,dx,dy,col,row,false,false,raw,1272))return false;
  (void)ApplyNativeSourceDoom41(owner.key.board,dx,dy,col,row,false,false,raw,1272);if(!owner.World())return true;p=owner.P(false);if(!p)return true;d=GetNativePlantData(p);
 }
 if(d->sourceSniperLeaves41.craze1272>=100){d->sourceSniperLeaves41.crazeTimer1272=8;d->sourceSniperLeaves41.craze1272=0;}
 return true;
}
bool SniperLeavesBossShootable41(Plant*);
#include "FusionSourceBigSniper946_41.inc"
bool SniperGatling309Shoot41(Plant*p,bool secondary)
{
 Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);
 if(secondary){
  if(d->sourceSniperLeaves41.superShoot309)return Sniper309SuperShoot41(p);
  if(!CreateSniperChomper240_41(p,"leftWeapon/paokou3_mid",3,false))return false;
  if(!(p=owner.P()))return true;if(!CreateSniperChomper240_41(p,"rightWeapon/paokou3_mid2",3,false))return false;
  if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return true;
 }
 auto*z=SniperLeavesAcquire41(p,309);if(!z)return true;NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;
 p->mTargetZombieID=owner.key.board->ZombieGetID(z);
 d->sourceAttributeCount41=SniperLeavesI32_41(uint32_t(d->sourceAttributeCount41)+1u);
 const int threshold=SniperLeavesI32_41(6u-uint32_t(d->sourceShootingLevel41));const bool critical=d->sourceAttributeCount41>=threshold;
 const int raw=critical?1000000:d->sourceAttack41.damage;
 if(!CanApplyNativeSourceTypedDamage41(z,critical?14:4,raw,309,false))return false;
 (void)ApplyNativeSourceTypedDamage41(z,critical?14:4,raw,309,false);if(!(p=owner.P(false)))return true;d=GetNativePlantData(p);
 d->sourceSniperLeaves41.superShoot309=critical;
 if(critical){d->sourceAttributeCount41=0;(void)RecoverNativeSourcePlantTyped41(p,p->mPlantMaxHealth,0);if(!(p=owner.P(false)))return true;}
 if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,40,.2f,1.f);
 if((p=owner.P(false)))GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;
 return true; // Actual DrawLine and ReplaceSprite are deferred cosmetic tails.
}
}
bool ReadNativeSourcePuff1290Graph41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=1290)return false;input.plantGather41=d->sourceAttack41.timeline.shoot2Queued;return true;}
bool ReadNativeSourceSniperSideInput41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||(d->kind!=309&&d->kind!=946))return false;input.triggers=d->sourceAttack41.timeline.shoot2Queued?FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot2):FusionSourceGraph313TriggerMask{};
 if(d->kind==946&&d->sourceAttack41.timeline.shootQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);return true;}
bool ReadNativeSourceSniperSideState41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||(d->kind!=309&&d->kind!=946))return false;t=d->sourceSniperLeaves41.secondary;events=d->sourceSniperLeaves41.secondaryEvents;return true;}
bool WriteNativeSourceSniperSideState41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d||(d->kind!=309&&d->kind!=946))return false;d->sourceSniperLeaves41.secondary=t;d->sourceSniperLeaves41.secondaryEvents=events;return true;}
namespace {
bool SniperLeaves41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceSniperLeaves41Profile(d->kind);}
bool SniperLeaves41Bindings(Plant*p)
{
 if(!SniperLeaves41Plant(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 float x=0,y=0;return (GetNativePlantData(p)->kind!=946||(GetNativeSourcePlantNodePoint(p,"HeadPos",x,y)&&GetNativeSourcePlantNodePoint(p,"HeadPos/head/Shoot/T3_1/Start",x,y)&&
  LawnNet::NetSourceSound284Ready(p->mApp,135)&&LawnNet::NetSourceSound284Ready(p->mApp,95)))&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&GetNativeSourcePlantNodePoint(p,SniperLeavesMuzzle41(GetNativePlantData(p)->kind),x,y)&&
  LawnNet::NetSourceSound284Ready(p->mApp,40)&&(GetNativePlantData(p)->kind!=1272||LawnNet::NetSourceSound284Ready(p->mApp,140))&&
  (GetNativePlantData(p)->kind!=309||(GetNativeSourcePlantNodePoint(p,"leftWeapon/paokou3_mid",x,y)&&GetNativeSourcePlantNodePoint(p,"rightWeapon/paokou3_mid2",x,y)&&
   EnsureNativeProjectileVisuals(p->mBoard,240)&&CanCreateNativeSourceBigWallNut255_41(p->mBoard)&&
   LawnNet::NetSourceSound284Ready(p->mApp,3)&&LawnNet::NetSourceSound284Ready(p->mApp,4)&&LawnNet::NetSourceSound284Ready(p->mApp,49)));
}
bool SniperLeaves41Shoot(Plant*p,bool secondary=false)
{return GetNativePlantData(p)->kind==946?(secondary||Sniper946Shoot1_41(p)):GetNativePlantData(p)->kind==309?SniperGatling309Shoot41(p,secondary):GetNativePlantData(p)->kind==1272?(!secondary&&DoomSniper1272Shoot41(p)):SniperPuff1290Shoot41(p,secondary);}
bool SniperLeaves41AnimShoot(Plant*p,Projectile*&returned,bool secondary=false)
{
 returned=nullptr;if(!SniperLeaves41Bindings(p))return false;if(secondary)return SniperLeaves41Shoot(p,true);Shooter33Owner41 owner(p);auto parent=GetNativePlantData(p)->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;GetNativePlantData(p)->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=owner.P();return !p||SniperLeaves41Shoot(p,secondary);
}
bool SniperLeaves41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{Projectile*returned=nullptr;if(GetNativePlantData(p)->kind==946){switch(event){
 case FusionSourceGraph313Event::PlantRestShoots946_41:return Sniper946Pulse41(p);
 case FusionSourceGraph313Event::PlantFadeLine946_41:Sniper946ClearLines41(p);return true;
 case FusionSourceGraph313Event::PlantAnimShoot2Start946_41:LawnNet::NetPlaySourceSound284(p->mApp,95,.5f,1.f);return true;
 case FusionSourceGraph313Event::PlantAnimShoot2ing946_41:LawnNet::NetPlaySourceSound284(p->mApp,135,.3f,RandRangeFloat(.8f,1.2f));LawnNet::NetPlaySourceSound284(p->mApp,40,.5f,1.f);return true;
 default:break;}}
 switch(event){case FusionSourceGraph313Event::PlantAnimShoot41:return SniperLeaves41AnimShoot(p,returned);
 case FusionSourceGraph313Event::PlantAnimShoot2_41:return SniperLeaves41AnimShoot(p,returned,true);default:return false;}}
bool SniperLeavesBossShootable41(Plant*p)
{std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}return false;}
bool InitializeSniperLeaves41(Plant*p)
{
 if(!SniperLeaves41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto kind=d->kind;const float speed=RandRangeFloat(.9f,1.1f),interval=kind==1272?.3f:kind==309?1.5f:3.f;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,interval*RandRangeFloat(.95f,1.05f)))return false;
 d=GetNativePlantData(p);d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchRageTicks=d->batchBagCount=0;d->sourceAttributeCount41=0;d->sourceSniperLeaves41={};
 auto&t=d->sourceAttack41.timeline;t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;
 if(kind==946)d->batchMode=8;
 if(kind==309||kind==946){auto&side=d->sourceSniperLeaves41.secondary;side.ready=true;side.phase=SourceAttackPhase41::ShooterEmpty;}
 d->sourceAttribute41={};d->sourceAttribute41.ready=kind==1290;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateSniperLeaves41(Plant*p)
{
 if(!SniperLeaves41Plant(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=SniperLeaves41Bindings(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);const auto kind=d->kind;
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!SniperLeaves41AnimShoot(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 if(kind==1272&&d->sourceSniperLeaves41.crazeTimer1272>0){d->sourceSniperLeaves41.crazeTimer1272=(std::max)(0.f,d->sourceSniperLeaves41.crazeTimer1272-.01f);d->sourceAttack41.countdown-=.01f;}
 // Actual UpdateAttackCountDown clamps the current countdown to.5 in status25, then calls the base.
 if(kind==1290&&d->batchMode==25)d->sourceAttack41.countdown=(std::min)(d->sourceAttack41.countdown,.5f);
 if(kind==946){if(!Sniper946ShootUpdate41(p))return true;}else {
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);
  if(SniperLeavesAcquire41(p,kind)||SniperLeavesBossShootable41(p)||NativeGoldMagnet269CanTrigger(p))d->sourceAttack41.timeline.shootQueued=true;}
 }
 if(kind==1290){(void)AdvanceNativeAttributeClock41(p,.01f,SniperPuff1290Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 if(kind==1272)d->idleSeconds+=.01f*d->animationSpeed*1.3f;
 if(kind==946)d->idleSeconds+=.01f*d->animationSpeed;
 if(kind==309||kind==946){const SourcePlantGraph41Profile*layers[]={FindSourceSniperLeaves41Profile(kind),kind==309?&SourceSniperLeaves41::g309sprofile:&SourceSniperLeaves41::g946sprofile};const bool secondary[]={true,false};
  (void)AdvanceNativeSourcePlantGraphs41(owner.key,layers,2,.01f,secondary,SniperLeaves41Event);}
 else (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceSniperLeaves41Profile(kind),.01f,kind==1290,SniperLeaves41Event);return true;
}
}
bool IsNativeSourceSniperLeaves41Plant(const Plant*p){return SniperLeaves41Plant(p);}
bool RestoreNativeSourceSniperLeaves41Clock(Plant*p)
{if(!SniperLeaves41Plant(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool InvokeNativeSourceSniperLeaves41Shoot1(Plant*p)
{return SniperLeaves41Bindings(p)&&SniperLeaves41Shoot(p,false);}
bool GetNativeSourceSniperLeaves41Pose(const Plant*p,SourceAttackTimelinePose41&out,const char*&base,float&baseSeconds,bool&additive)
{
 const auto*d=GetNativePlantData(p);if(!d||!SniperLeaves41Plant(p)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=*FindSourceSniperLeaves41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,d->kind==1290||d->kind==309||d->kind==946))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nullMotion?nullptr:s.nativeTrack;
  const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));time=name&&rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}
 additive=profile.additive;base=additive?profile.baseIdle:nullptr;const float rate=profile.baseIdleSpeed*d->animationSpeed;baseSeconds=additive&&rate>0?d->idleSeconds/rate:0;return true;
}

bool GetNativeSourceSniperLeaves41SecondaryPose(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||!SniperLeaves41Plant(p)||(d->kind!=309&&d->kind!=946))return false;
 const auto&profile=d->kind==309?SourceSniperLeaves41::g309sprofile:SourceSniperLeaves41::g946sprofile;const auto&t=d->sourceSniperLeaves41.secondary;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->sourceSniperLeaves41.secondaryEvents,false))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

void CaptureNativeSourceSniperLeaves41Target(const Plant*p,NativePlantData&out)
{
 if(!p||out.kind!=309||!FusionUsesSource41Plant(309))return;out.waterTargetId=0;out.waterTargetToken=0;
 const auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);const auto*d=GetNativeSourceZombieData(z);
 if(z&&!z->mDead&&z->mNetId&&d){out.waterTargetId=z->mNetId;out.waterTargetToken=d->instanceToken;}
}

void RemoveNativeSourceBigSniper946Lines41(Plant*p){Sniper946ClearLines41(p);}
bool CanAimNativeSourceBigSniper946_41(const Plant*p)
{return p&&SniperLeaves41Plant(p)&&GetNativePlantData(p)->kind==946&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard;}
bool AimNativeSourceBigSniper946_41(Plant*p,int col,int row)
{return CanAimNativeSourceBigSniper946_41(p)&&Host(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard)&&p->mBoard->IsValidGridCell(col,row)&&Sniper946SetTarget41(p,col,row);}
