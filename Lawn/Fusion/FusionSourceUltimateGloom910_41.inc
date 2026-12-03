// Source UltimateGloom640370, IceGloom5E1070 and actual500ms owner-cancelled task.
namespace UltimateGloom910Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==910&&FusionUsesSource41Plant(910);}
bool Circle(Board*b,Zombie*z,float x,float y,float radius){
 const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
 std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled)||!enabled||count<3)return false;
 for(unsigned n=0;n<count;++n){points[n].x=(points[n].x-x)/float(kFusionBasePixelsX);points[n].y=-(points[n].y-y)/float(GetNativeFusionPixelsY(b));}
 bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{points.data(),count},hit)&&hit;
}
bool Land(Zombie*z){return z&&!z->mDead&&!z->mMindControlled&&SourceGloom910AttackLandStatus41(GetNativeFusionZombieStatus(z));}
bool Shootable(Plant*p){
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(Land(z)&&std::abs(z->mRow-p->mRow)<=1&&Circle(p->mBoard,z,x,y,GetNativePlantData(p)->sourceGloomRange910_41))return true;}
 // GloomShroom.SearchBoss is RET-null; actual final GoldMagnet predicate remains.
 return NativeGoldMagnet269CanTrigger(p);
}
bool Hit(const NativePlant41Key&key,float x,float y,float radius,bool adjacent){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;const int row=p->mRow;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;bool any=false;
 for(auto uid:order){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!Land(z)||!d||(adjacent&&std::abs(z->mRow-row)>1)||!Circle(key.board,z,x,y,radius))continue;
  const uint32_t token=d->instanceToken;const uint16_t net=z->mNetId;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!CanApplyNativeSourceTypedDamage41(z,3,raw,910,false))return false;
  any=true;(void)ApplyNativeSourceTypedDamage41(z,3,raw,910,false);if(!ResolveNativeAttributePlant41(key))return true;
  z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&d->instanceToken==token&&z->mNetId==net)(void)AddNativeColdLevel(z,5);
 }
 if(adjacent&&any&&ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
bool Shoot1(Plant*p){
 NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 auto*d=GetNativePlantData(p);d->sourceGloomRange910_41=PlantDamageF32(PlantDamageF32(float(d->sourceAttributeCount41)*.5f)+4.f);if(d->sourceGloomRange910_41>4)d->sourceAttack41.interval=2;
 const float range=d->sourceGloomRange910_41,radius=PlantDamageF32(PlantDamageF32(float(d->sourceAttributeCount41)*.5f)+1.5f);
 if(!SpawnNativeSourceEffect269(key.board,52,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,p->mRow,0),true))return false;
 SourceDelayedAction41 task;task.kind=SourceDelayedAction41Kind::UltimateGloomSpores910_41;task.remaining=.5f;task.initialNativeTick=key.board->mMainCounter;task.lifetimeSerial=key.lifetimeSerial;task.epoch=key.epoch;task.ownerFullUid=key.fullUid;task.ownerToken=key.instanceToken;task.ownerNetId=p->mNetId;task.capturedReport=910;task.gloomRadius910=radius;
 // Lawnf.GetCirclePoints(center,2.2,8,0), independently of visual particle52 children.
 for(unsigned n=0;n<8;++n){const float degrees=float(n)*45.f,angle=degrees*.017453292f;
  task.gloomCenters910[n]={x+std::cos(angle)*2.2f*float(kFusionBasePixelsX),y-std::sin(angle)*2.2f*float(GetNativeFusionPixelsY(key.board))};}
 if(!Hit(key,x,y,range,true))return false;if(!ResolveNativeAttributePlant41(key))return true;
 if(!SourceDelayedAction41Valid(task))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(task);return true;
}
bool AnimShoot(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;return !(p=ResolveNativeAttributePlant41(key))||Shoot1(p);}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){return event==FusionSourceGraph313Event::PlantAnimShoot41&&AnimShoot(p);}
bool Attribute(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41<=0)return true;
 --d->sourceAttributeCount41;const int count=d->sourceAttributeCount41;
 if(count>100&&RandRangeFloat(0,1)<(std::clamp)(float(count-100)/300.f,0.f,1.f)){p->Die(0);return true;}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;SourceAttributeClock41 next;auto*c=EditNativeAttributeClock41(p);if(!c||!TryAssignSourceAttributeCountdown41(*c,1,next))return false;*c=next;return true;
}
}
bool IsNativeSourceUltimateGloom910_41(const Plant*p){return UltimateGloom910Native41::Owned(p);}
bool InitializeNativeSourceUltimateGloom910_41(Plant*p){
 using namespace UltimateGloom910Native41;if(!Owned(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard)||!EnsureNativePlantVisuals(p->mBoard,910)||!EnsureNativeSourceEffect269(p->mBoard,52))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;const auto*def=FusionFindPlant(910);const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(state);d->sourceGloomRange910_41=2; // Actual inherited constructor, before first Shoot1 raises it to4.
 d->animationSpeed=speed;d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceUltimateGloom910_41(Plant*p){
 using namespace UltimateGloom910Native41;if(!Owned(p))return false;if(!Playing(p)||p->mDead)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 const bool active=!NativeSourcePlantAnimatorStopped36341(p)&&GetNativeSourceAttackSpeedFactor41(p)>0&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct&&!AnimShoot(p))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);s.timeline.shootQueued=Shootable(p);}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceUltimateGloom910Graph41::profile,.01f,false,Event);return true;
}
void ResumeNativeSourceUltimateGloom910_41(Board*b,const SourceDelayedAction41&task){
 if(!b||!b->mApp||b->mApp->NetIsClient()||GetNativeContextLifetimeSerial41(b)!=task.lifetimeSerial)return;const auto*c=GetNativeContext(b);if(!c||c->epoch!=task.epoch)return;
 NativePlant41Key key{b->mApp,b,task.ownerFullUid,task.ownerToken,task.epoch,task.lifetimeSerial,910};auto*p=ResolveNativeAttributePlant41(key);if(!p||p->mNetId!=task.ownerNetId)return;
 LawnNet::NetPlaySourceSound284(key.app,57,.5f,1.f);for(const auto&center:task.gloomCenters910){if(!ResolveNativeAttributePlant41(key))return;(void)UltimateGloom910Native41::Hit(key,center[0],center[1],task.gloomRadius910,false);}
}
void RemoveNativeSourceUltimateGloom910_41(Plant*p,int reason){
 if(!IsNativeSourceUltimateGloom910_41(p)||!Host(p)||reason==2||reason==10||reason==255)return;Board*b=p->mBoard;const int col=p->mPlantCol,row=p->mRow;
 const float x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX),y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));
 (void)ApplyNativeSourceDoom41(b,x,y,col,row,false,true,1800,910);
}
bool TryNativeSourceUltimateGloom910Damage41(Plant*p,int raw,int sourceType){
 if(!IsNativeSourceUltimateGloom910_41(p))return false;if(!Host(p))return true;
 // Actual ordinary6407D0 explicitly discards incoming maker, retaining type.
 ApplyNativeSourcePlantBaseDamage41(p,raw,sourceType);return true;
}
bool GetNativeSourceUltimateGloom910Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 if(!IsNativeSourceUltimateGloom910_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceUltimateGloom910Graph41::profile;
 if(!SourceUltimateGloom910AttackValid41(d->sourceAttack41,d->batchShotCount)||!t.ready)return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
