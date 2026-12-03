// Source StarBlover57E7E0..57FD40 / UltimateStarBlover5AEAB0..5AF180 /
// SuperHurricaneBlover5830B0..583DC3. Ordinary source modes only.
namespace SourceBloverFamily3Native41 {
bool PlantOwned(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceBloverFamily3Kind41(d->kind);}
bool PlayingPlant(const Plant*p)
{return Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourceBlover41WorldSupported(p->mBoard);}
Plant* Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
bool SameOwner(const Projectile*q,const NativePlant41Key&key)
{const auto*s=GetNativeStar269ProjectileState(q);const auto*p=Allocated(key);return p&&s&&s->ownerId==p->mNetId&&s->ownerToken==key.instanceToken;}
void Compact(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*s=EditNativeStar269PlantState(p);if(!s)return;unsigned to=0;
 const auto refs=s->slots;
 for(const auto ref:refs)if(auto*q=Resolve(p->mBoard,ref))if(SameOwner(q,key)){
  s->slots[to]=ref;EditNativeStar269ProjectileState(q)->ownerSlot=uint16_t(to);++to;
 }
 while(to<s->slots.size())s->slots[to++]={};
}
void ReleaseStar(Projectile*q,uint16_t ownerKind,bool boost)
{
 auto*d=GetNativeProjectileData(q);auto*s=EditNativeStar269ProjectileState(q);if(!d||!s||!d->sourceRevision41)return;
 // Release enables the actual collider BEFORE changing movement, then restores
 // the copied list. Remove removes one occurrence only; Solar duplicates live.
 s->colliderEnabled=true;
 if(!ChangeNativeProjectileSourceMovingWay41(q,3))return;s=EditNativeStar269ProjectileState(q);d=GetNativeProjectileData(q);
 if(boost)s->trackSpeed*=ownerKind==920?2.f:1.5f;
 s->sourceHitFilters41=s->sourceBeforeHitFilters41;
 auto&f=s->sourceHitFilters41;if(auto i=std::find(f.begin(),f.end(),uint8_t(0));i!=f.end())f.erase(i);
 for(uint8_t kind:{uint8_t(2),uint8_t(1)})if(std::find(f.begin(),f.end(),kind)==f.end())f.push_back(kind);
 s->sourceBeforeHitFilters41.clear();Unlink(q,*s);d->specialType=6;q->mMotionType=MOTION_HOMING;
}
void AdvanceStars(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;Compact(p);const auto*ps=GetNativeStar269PlantState(p);if(!ps)return;const auto refs=ps->slots;
 for(size_t n=refs.size();n-->0;){p=ResolveNativeAttributePlant41(key);if(!p)return;auto*q=Resolve(key.board,refs[n]);if(!q||!SameOwner(q,key))continue;
  auto*s=EditNativeStar269ProjectileState(q);const float accelerate=key.kind==920?GetNativeStar269PlantState(p)->sourceAccelerateTime92041:1.5f;
  if(s->elapsed>=accelerate){
   if(key.kind==1084)AddNativeSourceStarMissionCount41(key.board,41);
   p=ResolveNativeAttributePlant41(key);if(!p)return;q=Resolve(key.board,refs[n]);if(q&&SameOwner(q,key))ReleaseStar(q,key.kind,true);continue;
  }
  s->elapsed+=.01f;s->colliderEnabled=false;
  const auto*parent=GetNativeStar269PlantState(p);const FusionStar269Point center{parent->sourceCenterX41,parent->sourceCenterY41,0};auto point=Source(key.board,q->mPosX+20,q->mPosY+q->mPosZ+20);
  if(s->movingToCircle){const double dx=point.x-center.x,dy=point.y-center.y,length=std::hypot(dx,dy);
   s->targetX=center.x+(length>1e-5?float(dx/length*.8):0);s->targetY=center.y+(length>1e-5?float(dy/length*.8):0);
   if(TryAdvanceFusionStar269Approach(center,point,.01f,point,s->movingToCircle,s->angle))Position(q,point);
  }else if(TryAdvanceFusionStar269Orbit(center,.01f,s->angularSpeed,s->angle,point))Position(q,point);
 }
 p=ResolveNativeAttributePlant41(key);if(p)Compact(p);
}
bool CaptureStars(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;Compact(p);auto*ps=EditNativeStar269PlantState(p);if(!ps||!ps->attracting)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Blover_head",x,y))return false;const auto center=Source(key.board,x,y);ps->sourceCenterX41=center.x;ps->sourceCenterY41=center.y;
 std::vector<uint32_t> candidates;Projectile*q=nullptr;while(key.board->IterateProjectiles(q)){
  const auto*d=GetNativeProjectileData(q);const auto*s=GetNativeStar269ProjectileState(q);if(!d||!d->sourceRevision41||!s||q->mDead||!s->colliderEnabled||s->accelerated||d->sourceMovingWay41==11)continue;
  int team=0;if(!TryReadNativeSourceBulletTeam41(q,team))return false;if(team!=0)continue;
  bool hit=false;auto*c=GetNativeContext(key.board);if(!c||!c->visuals||!c->visuals->SourceProjectileCircle41(q,x,y,3,hit))return false;
  if(hit)candidates.push_back(key.board->mProjectiles.DataArrayGetID(q));
 }
 for(auto uid:candidates){p=ResolveNativeAttributePlant41(key);if(!p)return true;Compact(p);ps=EditNativeStar269PlantState(p);size_t slot=0;while(slot<ps->slots.size()&&ps->slots[slot].id)++slot;
  if(slot>=ps->sourceMaxBullets41||slot>=ps->slots.size())break;
  q=key.board->mProjectiles.DataArrayTryToGet(uid);auto*d=GetNativeProjectileData(q);auto*s=EditNativeStar269ProjectileState(q);if(!q||q->mDead||!d||!s||s->accelerated||d->sourceMovingWay41==11)continue;
  const bool tracked=d->sourceMovingWay41==3;const bool backwards=s->backwardShot41||d->sourceMovingWay41==6;
  int capturedRaw=d->damage;
  if(key.kind==920)capturedRaw=SourceBloverFamily3ScaleRaw41(capturedRaw,2.f);
  else{if(tracked)capturedRaw=SourceBloverFamily3ScaleRaw41(capturedRaw,1.5f);if(GetNativePlantData(p)->batchMode==25)capturedRaw=SourceBloverFamily3ScaleRaw41(capturedRaw,1.2f);}
  // The actual cvttss2si overflow tail needs negative projectile SDK damage.
  // That shared receiver currently refuses it; refuse before capture, no clamp.
  if(capturedRaw<0)return false;
  const auto filters=s->sourceHitFilters41;if(!ChangeNativeProjectileSourceMovingWay41(q,11))return false;
  s=EditNativeStar269ProjectileState(q);d=GetNativeProjectileData(q);ps=EditNativeStar269PlantState(p);
  s->sourceBeforeHitFilters41=filters;s->backwardShot41=backwards;s->ownerId=p->mNetId;s->ownerToken=key.instanceToken;s->ownerSlot=uint16_t(slot);
  s->accelerated=true;s->colliderEnabled=false;ps->slots[slot]={q->mNetId,s->instanceToken};
  if(d->kind==243){s->sourceIceSpiral41=false;s->elapsed=0;}
  d->specialType=10;q->mMotionType=MOTION_STAR;q->mVelX=q->mVelY=q->mVelZ=q->mAccZ=0;
  // AddDamage is virtual and executes at capture, after accelerate=true.
  if(key.kind==920)ps->sourceAccelerateTime92041=1.5f;d->damage=capturedRaw;
 }
 return true;
}
bool BlowAll(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<uint32_t> ids;if(!GetNativeSourceZombieBirthOrder313(key.board,ids))return false;
 for(auto uid:ids){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&!z->mMindControlled&&GetNativeFusionZombieStatus(z)==10)if(!AttachNativeSourceBlow41(z))return false;
 }
 if(ResolveNativeAttributePlant41(key))key.board->mFogBlownCountDown=4000;return true;
}
bool Launched(const Zombie*z)
{const auto*a=GetNativeZombieActionData(z);return a&&a->launch41.active;}
bool HurricaneTargets(Plant*p,std::vector<NativePoisonRecipient41>&out)
{
 const auto*pd=GetNativePlantData(p);if(!pd)return false;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 struct Candidate{NativePoisonRecipient41 key;float x;};std::vector<Candidate> found;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||z->mMindControlled||std::abs(z->mRow-p->mRow)>1||GetNativeFusionZombieStatus(z)==12)continue;
  const int status=GetNativeFusionZombieStatus(z);if(status!=10&&!Launched(z))continue;
  float x=0,y=0;if(!GetNativeBaseZombieGroundAnchor(z,x,y))return false;
  if(p->mBoard->PixelToGridX(int(x),int(y))<p->mPlantCol)continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;found.push_back({key,x});
 }
 std::stable_sort(found.begin(),found.end(),[](const auto&a,const auto&b){return a.x<b.x;});
 for(size_t i=0;i<found.size()&&i<15;++i)out.push_back(found[i].key);return true;
}
bool HurricaneStart(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);d->batchMode=25;
 LawnNet::NetPlaySourceSound284(key.app,87,.5f,1.f);
 if(!d->sourceHurricaneBlowed99841){d->sourceHurricaneBlowed99841=true;if(!BlowAll(p))return false;}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;std::vector<NativePoisonRecipient41> targets;if(!HurricaneTargets(p,targets))return false;
 for(const auto&ref:targets){if(!ResolveNativeAttributePlant41(key))return true;auto*z=ResolveNativePoisonRecipient41(ref);auto*zd=GetNativeSourceZombieData(z);if(!z||!zd)continue;
  if(GetNativeFusionZombieStatus(z)==10)zd->sourceTakeDamageMultiplier41+=.2f;
  if(Launched(z)){auto*a=GetNativeZombieActionData(z);a->launch41.velocity+=.02f;zd->sourceTakeDamageMultiplier41+=.2f;}
  if(ref.kind==26||(ref.kind>=327&&ref.kind<=329))zd->sourceAirCrashCount41+=1.f; // Real IAirCrashable.CurrentCount setter, not AirProjectile.
 }
 return true;
}
bool HurricaneStep(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;std::vector<NativePoisonRecipient41> targets;if(!HurricaneTargets(p,targets))return false;
 for(const auto&ref:targets){if(!ResolveNativeAttributePlant41(key))return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  float factor=GetNativeFusionZombieStatus(z)==10?2.f:1.f;if(Launched(z))factor*=3.f;
  if(SourceHurricaneHeavy41(ref.kind))factor*=.33f;
  if(!ApplyNativeSourceKnockBackAllocated41(ref,.02f*factor,1))return false;
 }return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t)
{
 const auto*d=GetNativePlantData(p);if(!d)return false;
 if(d->kind==998){if(e==FusionSourceGraph313Event::PlantAnimStartBlow41)return HurricaneStart(p);if(e==FusionSourceGraph313Event::PlantAnimEndBlow41){GetNativePlantData(p)->batchMode=0;return true;}return false;}
 if(e!=FusionSourceGraph313Event::PlantAnimBlow41)return false;auto*s=EditNativeStar269PlantState(p);if(!s)return false;
 LawnNet::NetPlaySourceSound284(p->mApp,87,.5f,1.f);
 s->sourceMaxBullets41=uint16_t((d->kind==920?60:20)*(Pumpkin(p)?4:1));p->mBoard->mFogBlownCountDown=4000;s->attracting=true;return true;
}
bool Attribute998(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=EditNativeAttributeClock41(p);if(!c)return false;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(*c,10.f,next))return false;*c=next;
 Plant*result=nullptr;const auto status=TryCreateNativeSourceSetPlant41(key.board,p->mPlantCol+1,p->mRow,22,result);
 if(status==NativeSourceExistingPlacement41Result::Unavailable)return false;
 if(status==NativeSourceExistingPlacement41Result::Rejected){p=ResolveNativeAttributePlant41(key);return !p||BlowAll(p);}
 return status==NativeSourceExistingPlacement41Result::Placed;
}
bool Shootable998(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;if(!z||z->mDead||!d||!z->GetShadowCenter(zx,zy))continue;
  if((d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
  if(!z->mMindControlled&&z->mRow==p->mRow&&zx>x&&zx<right&&(FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,false)||GetNativeFusionZombieStatus(z)==10))return true;
 }
 return NativeGoldMagnet269CanTrigger(p);
}
}
bool IsNativeSourceBloverFamily3_41(const Plant*p){return SourceBloverFamily3Native41::PlantOwned(p);}
bool InitializeNativeSourceBloverFamily3_41(Plant*p)
{
 using namespace SourceBloverFamily3Native41;if(!PlantOwned(p)||!Host(p)||!NativeSourceBlover41WorldSupported(p->mBoard))return false;
 auto*d=GetNativePlantData(p);const auto kind=d->kind;const auto*def=FusionFindPlant(kind);if(!def||!EnsureNativePlantVisuals(p->mBoard,kind)||!LawnNet::NetSourceSound284Ready(p->mApp,87))return false;
 const float speed=RandRangeFloat(.9f,1.1f);
 (void)RandRangeFloat(.9f,1.1f); // Actual independent SetPlant+348 draw; source Fixed restores origin+372.
 const float countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 if(kind==998){if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;}
 else{SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,0,0,0,attack))return false;d->sourceAttack41=std::move(attack);}
 d=GetNativePlantData(p);d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttack41.timeline.shootQueued=kind!=998;d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=kind!=998&&GetNativeSourceStarMissionResult41(p->mBoard,41,1)?25:0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=d->pendingProductionTicks=d->sourceAttributeCount41=0;
 d->sourceHurricaneBlowed99841=false;d->sourceAttribute41={};
 if(kind==998){auto*c=EditNativeAttributeClock41(p);if(!c)return false;c->ready=true;SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(*c,10,next))return false;*c=next;}
 else{auto*s=EditNativeStar269PlantState(p,true);if(!s)return false;*s={};s->sourceMaxBullets41=20;}
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceBloverFamily3_41(Plant*p)
{
 using namespace SourceBloverFamily3Native41;if(!PlantOwned(p))return false;if(!PlayingPlant(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);const auto kind=d->kind;const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished;
 if(kind==998){
  if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;
  if(!(p->mBoard->mMainCounter&1)){
   if(d->batchMode==25){(void)HurricaneStep(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
   auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
   if(direct){SourceShooterParent41Plan plan;if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return true;d->sourceAttack41.parent=parent;if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return true;}
   p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;
  }
  auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);s.timeline.shootQueued=Shootable998(p);}
  (void)AdvanceNativeAttributeClock41(p,.01f,Attribute998);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 }else{
  // StarsUpdate is an own Update tail; Plant's active gate does not suppress it.
  if(!(p->mBoard->mMainCounter&1))(void)CaptureStars(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;
  AdvanceStars(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 }
 d->idleSeconds+=.01f*d->animationSpeed;
 if(active)(void)AdvanceNativeSourcePlantGraph41(key,SourceBloverFamily3Profile41(kind),.01f,false,Event);return true;
}
bool GetNativeSourceBloverFamily3Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceBloverFamily3_41(p)||!SourceBloverFamily3Attack41Valid(d->kind,d->sourceAttack41,d->batchShotCount)||!d->sourceAttack41.timeline.ready)return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceBloverFamily3Profile41(d->kind);
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));time=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void NativeSourceBloverFamily3Removing41(Plant*p)
{
 using namespace SourceBloverFamily3Native41;if(!PlantOwned(p)||!Host(p)||GetNativePlantData(p)->kind==998)return;
 const auto*s=GetNativeStar269PlantState(p);if(!s)return;const auto refs=s->slots;const auto kind=GetNativePlantData(p)->kind;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 for(const auto ref:refs){if(!Allocated(key))return;if(auto*q=Resolve(key.board,ref))if(SameOwner(q,key))ReleaseStar(q,kind,false);}
 if((p=Allocated(key)))if(auto*state=EditNativeStar269PlantState(p)){state->slots={};state->attracting=false;}
}
