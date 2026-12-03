namespace SourceStarRemainderNative41 {
bool World(const NativePlant41Key&key)
{const auto*c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
Plant*Owner(const NativePlant41Key&key,bool live=true)
{if(!World(key)||(key.kind!=909&&key.kind!=311))return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&p->mApp==key.app&&p->mBoard==key.board&&(!live||!p->mDead)&&d&&d->kind==key.kind&&d->instanceToken==key.instanceToken?p:nullptr;}
bool Active(Plant*p)
{return p&&!p->mDead&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;}
bool AirBound(const NativeSourceAirProjectile41Key&key,Projectile*&p,const NativeSourceObstacle313Data*&v)
{
 const auto*c=key.app&&key.app->mBoard==key.board&&key.lifetimeSerial&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;
 if(!c||c->epoch!=key.epoch||c->adventureTeardown)return false;p=key.board->mProjectiles.DataArrayTryToGet(key.uid);v=GetNativeSourceObstacle313(p);
 return p&&p->mNetId==key.id&&v&&v->instanceToken==key.instanceToken&&uint8_t(v->kind)==key.kind;
}
bool DrownTarget(const NativeSourceAirProjectile41Key&key,bool list)
{
 Projectile*p=nullptr;const NativeSourceObstacle313Data*v=nullptr;if(!AirBound(key,p,v)||key.kind!=uint8_t(FusionSourceObstacle313Kind::DrownWeapon)||v->landed||(list&&(v->variant&2)))return false;
 // DrownProjectile68 is the actual Plant target, not its Zombie owner.
 auto*target=key.board->mPlants.DataArrayTryToGet(v->targetPlantToken);const auto*d=GetNativePlantData(target);
 return target&&!target->mDead&&target->mNetId==v->targetPlantId&&d&&d->instanceToken==v->targetPlantToken;
}
bool AirTouches(const NativeSourceAirProjectile41Key&key,float x,float y,float radius,bool&touches)
{
 NativeSourceAirCollider41 shape;if(!QueryNativeSourceAirProjectileCollider41(key,shape))return false;touches=false;if(!shape.hasCol||!shape.enabled)return true;
 // The existing native Air physical space is60px/source unit; retain the
 // genuine circle/rotated polygon instead of testing an integer AABB.
 const float nativeRadius=radius*60.f;
 if(shape.shape==NativeSourceAirCollider41Shape::Circle){const float dx=shape.centerX-x,dy=shape.centerY-y;touches=dx*dx+dy*dy<=(nativeRadius+shape.radius)*(nativeRadius+shape.radius);return true;}
 std::array<MiasmaPoint41,4>box;for(unsigned i=0;i<4;++i)box[i]={shape.corners[i][0],shape.corners[i][1]};
 return TryMiasmaCirclePolygon41(x,y,nativeRadius,box,touches);
}
bool QueryAir(Plant*p,float x,float y,float radius,bool list,std::vector<NativeSourceAirProjectile41Key>&out)
{
 std::vector<NativeSourceAirProjectile41Key>candidates;if(!CaptureNativeSourceAirProjectileList41(p->mBoard,candidates))return false;out.clear();
 for(const auto&key:candidates){if(list?key.kind!=uint8_t(FusionSourceObstacle313Kind::SpiderWeapon)&&!DrownTarget(key,true):!DrownTarget(key,false))continue;bool hit=false;if(!AirTouches(key,x,y,radius,hit))return false;if(hit){out.push_back(key);if(!list)break;}}
 return true;
}
bool Search(Plant*p)
{
 const float vision=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float x=0,y=0;
  if(z&&!z->mDead&&d&&!z->mMindControlled&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),false,false)&&GetNativeSourceZombie269NodePoint(z,"",x,y)&&x<vision)return true;}
 float x=0,y=0;std::vector<NativeSourceAirProjectile41Key>air;if(GetNativeSourcePlantNodePoint(p,"",x,y)&&QueryAir(p,x,y,8,false,air)&&!air.empty())return true;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;}
 return NativeGoldMagnet269CanTrigger(p);
}
bool Raw(Plant*p,int&out)
{int light=0;if(!GetNativeSourcePlantLight31641(p,light))return false;const int attack=GetNativePlantData(p)->sourceAttack41.damage;out=SourceUltimateStar909Raw41(attack,light,GetNativeStar269MagnetCount(p));return out>=0;}
bool Emit(const NativePlant41Key&key,uint16_t kind,int raw,float x,float y,float angle,uint8_t way,bool fromSelf)
{
 auto*p=Owner(key,false);if(!p||raw<0||(key.kind==909?(kind!=49&&kind!=199):kind!=249)||(fromSelf&&key.kind!=909)||!EnsureNativeProjectileVisuals(key.board,kind)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return false;
 NativeProjectileData shot;shot.kind=kind;shot.damage=raw;shot.specialType=way==6?9:2;
 if(!PrepareNativeProjectileSource41(shot,key.kind,way)||!MarkNativeSourceCapturedAttackAllocated41(shot,key))return false;
 if(fromSelf){shot.sourceParentId41=p->mNetId;shot.sourceParentToken41=key.instanceToken;}
 if(!NativeProjectileMetadataValid(shot,PROJECTILE_STAR,MOTION_STAR))return false;
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_STAR);if(!q)return false;
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=0;q->mShadowY=y;q->mRotation=angle;q->mRotationSpeed=0;
 q->mVelX=std::cos(angle)*6.f*float(kFusionBasePixelsX)*.01f;q->mVelY=-std::sin(angle)*6.f*float(GetNativeFusionPixelsY(key.board))*.01f;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
 if(!AttachNativeProjectile(key.board,q,shot)||!NativeStar269ProjectileCreated(q)){q->Die();return false;}
 if(fromSelf){auto*s=EditNativeStar269ProjectileState(q);if(!s){q->Die();return false;}s->sourceHitFilters41.push_back(4);
  float rootX=0,rootY=0;std::vector<NativeSourceAirProjectile41Key>air;
  if(!GetNativeSourcePlantNodePoint(p,"",rootX,rootY)||!QueryAir(p,rootX,rootY-2.f*float(GetNativeFusionPixelsY(key.board)),11,true,air)||!SetNativeSourceStarAirTargets41(q,air)){q->Die();return false;}
  s=EditNativeStar269ProjectileState(q);if(!s)return false;s->trackSpeed+=3.f;
 }return true;
}
bool IFV(const NativePlant41Key&key,int raw,float x,float y,float distance)
{
 constexpr int degrees[]={30,-30,90,-90,180};for(int degreesValue:degrees){const float angle=float(degreesValue)*.017453292f;
  (void)Emit(key,199,raw,x+distance*std::cos(angle)*float(kFusionBasePixelsX),y-distance*std::sin(angle)*float(GetNativeFusionPixelsY(key.board)),angle,5,false);if(!Owner(key))return true;}
 return true;
}
bool Shoot1(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&ref:cell)if(ref.kind==976){auto*q=ResolveNativeAttributePlant41(ref);int attack=0;if(q&&GetNativeSourceAttackDamage41(q,attack))IFV(key,attack,x,y,0);break;}
 p=Owner(key,false);if(!p)return true;int raw=0;if(!Raw(p,raw))return false;
 // Ordinary TravelAdvanced15001 is false. Re-read the genuine shared level
 // after each callback; every volley is five fresh class199, with no owner.
 for(int i=0;(p=Owner(key,false))&&i<GetNativePlantData(p)->sourceShootingLevel41;++i){if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;IFV(key,std::bit_cast<int32_t>(uint32_t(raw)*2u),x,y,float(i)*.1f);}
 for(unsigned i=0;i<5;++i){p=Owner(key,false);if(!p)return true;char path[]="Shoot1";path[5]=char('1'+i);std::array<float,6>pose;if(!GetNativeSourcePlantNodeTransform(p,path,pose)||!Raw(p,raw))return false;
  const uint8_t way=i==2?6:5;const float angle=i==2?3.14159265358979323846f:std::atan2(-pose[1],pose[0]);(void)Emit(key,49,raw,pose[4],pose[5],angle,way,true);}
 if(Owner(key,false))LawnNet::NetPlaySourceSound284(key.app,uint16_t(3+Sexy::Rand(2)),.5f,1.f);return true; // Actual StarFruit.Shoot1 returns null.
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{return event!=FusionSourceGraph313Event::PlantAnimShoot41||ShootNativeSourceUltimateStar909_41(p,true);}
}
bool IsNativeSourceUltimateStar909_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==909&&FusionUsesSource41Plant(909);}
bool CanInvokeNativeSourceUltimateStar909_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return IsNativeSourceUltimateStar909_41(p)&&d->sourceAttack41.timeline.ready&&SourceUltimateStar909Attack41Valid(d->sourceAttack41,d->batchShotCount)&&NativeSourceStar41WorldSupported(p->mBoard)&&SourceUltimateStar909LayerValid41(909,true,d->sourceUltimateStar909Summon41);}
bool ShootNativeSourceUltimateStar909_41(Plant*p,bool animShoot)
{NativePlant41Key key;if(!CanInvokeNativeSourceUltimateStar909_41(p)||!TryBindNativePlant41(p,key))return false;if(animShoot&&!DispatchNativeSourcePlantOnShoot41(p))return false;p=SourceStarRemainderNative41::Owner(key,false);return !p||SourceStarRemainderNative41::Shoot1(p);}
bool InitializeNativeSourceUltimateStar909_41(Plant*p)
{
 if(!IsNativeSourceUltimateStar909_41(p)||!Host(p)||!NativeSourceStar41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float countdown=RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);d->sourceAttack41.interval=1;d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceUltimateStar909Summon41={};d->sourceUltimateStar909Summon41.timeline.ready=true;d->sourceUltimateStar909Summon41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->animationSpeed=origin;d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return InitializeNativeSourcePlantLight31641(p)&&NativePlantSourceAttack41Valid(*d);
}
bool UpdateNativeSourceUltimateStar909_41(Plant*p)
{
 using namespace SourceStarRemainderNative41;if(!IsNativeSourceUltimateStar909_41(p))return false;if(!Playing(p)||p->mDead||!p->mIsOnBoard||!CanInvokeNativeSourceUltimateStar909_41(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 if(!Active(p))return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct&&!ShootNativeSourceUltimateStar909_41(p,true))return true;p=Owner(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval;if(Search(p))s.timeline.shootQueued=true;} // Own657380 has no .95..1.05 RNG reset.
 s.interval=1.f;d->idleSeconds+=.01f*d->animationSpeed;const SourcePlantGraph41Profile*profiles[]={&SourceUltimateStar909Profile41(),&SourceUltimateStar909Profile41(true)};const bool second[]={true,false};(void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,second,Event);return true;
}
bool GetNativeSourceUltimateStar909Pose41(const Plant*p,SourceAttackTimelinePose41&out,bool summon)
{
 if(!CanInvokeNativeSourceUltimateStar909_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=summon?d->sourceUltimateStar909Summon41.timeline:d->sourceAttack41.timeline;const auto&profile=SourceUltimateStar909Profile41(summon);out={};
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=s.nullMotion?nullptr:s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,d->animationSpeed);time=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool CollideNativeSourceStarAirTargets41(Projectile*p)
{
 using namespace UltimateStar41Native;const auto*d=GetNativeProjectileData(p);if(!p||!d||!d->sourceRevision41||d->sourceMovingWay41!=3||!GetNativeStar269ProjectileState(p)||!Playing(p)||p->mDead)return false;
 Key owner(p);const auto found=GetNativeContext(owner.board)->sourceStarTargetProjectiles41.find(owner.uid);if(found==GetNativeContext(owner.board)->sourceStarTargetProjectiles41.end())return false;
 const auto targets=found->second;FusionAnimationBoxCollider303 collider;if(!GetNativeSourceProjectileBox41(p,collider)||!collider.enabled||!collider.nodeActive)return true;
 std::array<MiasmaPoint41,4>box;for(unsigned i=0;i<4;++i)box[i]={p->mPosX+20+collider.corners[i][0]*float(kFusionBasePixelsX),p->mPosY+p->mPosZ+20-collider.corners[i][1]*float(GetNativeFusionPixelsY(owner.board))};
 for(const auto&target:targets){if(!(p=owner.P()))return true;NativeSourceAirCollider41 air;if(!QueryNativeSourceAirProjectileCollider41(target,air)||!air.hasCol||!air.enabled)continue;bool hit=false;
  if(air.shape==NativeSourceAirCollider41Shape::Circle){if(!TryMiasmaCirclePolygon41(air.centerX,air.centerY,air.radius,box,hit))return true;}
  else{std::array<MiasmaPoint41,4>other;for(unsigned i=0;i<4;++i)other[i]={air.corners[i][0],air.corners[i][1]};hit=SourceMine41PolygonsTouch(box,other);}
  if(!hit)continue;const int raw=GetNativeProjectileData(p)->damage,maxHits=1;if(p->mNumPierced>=maxHits)return true;
  (void)DamageNativeSourceAirProjectile41(target,raw);p=owner.P();if(!p)return true;p->mNumPierced=maxHits;p->DoImpact(nullptr);if((p=owner.P()))p->Die();return true;
 }return true;
}

bool ReadNativeSourceUltimateStar909Summon41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceUltimateStar909_41(p))return false;t=d->sourceUltimateStar909Summon41.timeline;events=d->sourceUltimateStar909Summon41.events;return true;}
bool WriteNativeSourceUltimateStar909Summon41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!IsNativeSourceUltimateStar909_41(p))return false;d->sourceUltimateStar909Summon41={t,events};return true;}
bool ReadNativeSourceUltimateStar909Parameters41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourceUltimateStar909_41(p))return false;if(d->sourceAttack41.timeline.shoot2Queued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSummon41);return true;}
bool TriggerNativeSourceUltimateStar909Summon41(Plant*p)
{if(!CanInvokeNativeSourceUltimateStar909_41(p)||!Host(p)||p->mDead)return false;GetNativePlantData(p)->sourceAttack41.timeline.shoot2Queued=true;return true;}
bool EmitNativeSourceUltimateMeteorite49_41(Board*b,float x,float y,float angle)
{
 if(!b||!b->mApp||b->mApp->NetIsClient()||!NativeSourceStar41WorldSupported(b)||!FusionUsesSource41Plant(909)||!EnsureNativeProjectileVisuals(b,49)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 NativeProjectileData data;data.kind=49;data.damage=100;data.specialType=2;
 if(!PrepareNativeProjectileSource41(data,909,5))return false;data.sourceCapturedAttack41=true; // Actual BigStar.CreateStars local raw100, from=null.
 if(!NativeProjectileMetadataValid(data,PROJECTILE_STAR,MOTION_STAR))return false;
 auto*p=b->AddProjectile(int(x-20),int(y-20),0,2,PROJECTILE_STAR);if(!p)return false;
 p->mMotionType=MOTION_STAR;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=p->mAccZ=0;p->mShadowY=y;p->mRotation=angle;p->mRotationSpeed=0;
 p->mVelX=std::cos(angle)*.06f*float(kFusionBasePixelsX);p->mVelY=-std::sin(angle)*.06f*float(GetNativeFusionPixelsY(b));p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 if(!AttachNativeProjectile(b,p,data)||!NativeStar269ProjectileCreated(p)){p->Die();return false;}return true;
}
