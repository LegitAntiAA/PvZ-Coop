// Own FumeChomper:PeaChomper:Chomper:Attacker:Plant. No Shooter parent/event5.
namespace FumeChomper1458Native41 {
struct Owner {
 NativePlant41Key key;uint16_t net=0;bool bound=false;explicit Owner(Plant*p):net(p?p->mNetId:0),bound(TryBindNativePlant41(p,key)){}
 bool Same()const{if(!bound||!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return false;const auto*c=GetNativeContext(key.board);return c&&c->epoch==key.epoch;}
 Plant*Get()const{if(!Same())return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->instanceToken==key.instanceToken&&d->kind==1458?p:nullptr;}
};
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mDead&&p->mIsOnBoard&&!p->mNetGhost&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Box(Plant*p,Zombie*z,const char*node,float length,float width){float x=0,y=0;std::array<MiasmaPoint41,8>a;uint8_t n=0;bool enabled=false,hit=false;
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
 if(!GetNativeSourcePlantNodePoint(p,node,x,y)||!QueryNativeSourceRawRootCollider41(z,a,n,enabled)||!enabled)return false;const float py=float(GetNativeFusionPixelsY(p->mBoard));return FusionShulkBoxPolygon41(x,y-width*.5f*py,x+length*float(kFusionBasePixelsX),y+width*.5f*py,{a.data(),n},hit)&&hit;}
bool Search(Plant*p){Zombie*z=nullptr;bool boss=false;while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d)continue;const int status=GetNativeFusionZombieStatus(z);if((d->kind==44||d->kind==46)&&status!=21)boss=true;if(z->mRow==p->mRow&&SourceBamboo41LandStatus(status)&&Box(p,z,"Shoot",7,5))return true;}return boss||NativeGoldMagnet269CanTrigger(p);}
bool Attribute(const NativePlant41Key&key){if(auto*p=ResolveNativeAttributePlant41(key)){GetNativePlantData(p)->batchMode=0;AddNativeSourceStarMissionCount41(key.board,6);}return true;}
void Bite(Plant*p){Owner owner(p);auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID);const auto*zd=GetNativeSourceZombieData(z);bool eat=false;
 if(z&&!z->mDead&&zd){if(SourceChomper41Gargantuar(zd->kind))(void)ApplyNativeSourceTypedDamage41(z,4,40,1458,false);
  else if(SourceChomper41BiteCanChomp(GetNativeFusionZombieStatus(z),z->mMindControlled,zd->beforeDying))eat=RetireNativeSourceZombie313(z,2);}
 if(!(p=owner.Get()))return;auto*d=GetNativePlantData(p);p->mTargetZombieID=ZOMBIEID_NULL;
 if(eat){SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,d->sourceChomperDerived41.digestInterval,next))return;d->sourceAttribute41=next;d->batchMode=23;}
 else d->batchMode=0; // Real inherited PeaChomper.ChompBack clears status, unbound back trigger has no controller edge.
 LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1.f);
}
bool AnimShoot(Plant*p){Owner owner(p);if(!owner.bound)return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::FumeChomper1458Attack41;a.remaining=.1f;a.initialNativeTick=p->mBoard->mMainCounter;a.epoch=owner.key.epoch;a.lifetimeSerial=owner.key.lifetimeSerial;a.ownerFullUid=owner.key.fullUid;a.ownerToken=owner.key.instanceToken;a.ownerNetId=owner.net;a.capturedReport=1458;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(p->mBoard)->sourceDelayedActions41.push_back(a);
 (void)SpawnNativeSourceEffect269(p->mBoard,GetNativePlantData(p)->sourceAttribute41.remaining==0?130:162,x,y,p->mRenderOrder,true);LawnNet::NetPlaySourceSound284(p->mApp,58,.5f,1.f);return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){if(e==FusionSourceGraph313Event::PlantAnimShoot41)return AnimShoot(p);if(e==FusionSourceGraph313Event::PlantChompBite41){Bite(p);return true;}return false;}
}
bool IsNativeSourceFumeChomper1458_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1458&&FusionUsesSource41Plant(1458);}
bool InitializeNativeSourceFumeChomper1458_41(Plant*p){
 if(!IsNativeSourceFumeChomper1458_41(p)||!FumeChomper1458Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 for(uint16_t sound:{0,1,2,49,58})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=1.5f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,initial))return false;d=GetNativePlantData(p);d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttribute41={};d->sourceAttribute41.ready=true;d->sourceChomperDerived41.digestInterval=40;d->sourceAttributeCount41=0;d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->mTargetZombieID=ZOMBIEID_NULL;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceFumeChomper1458_41(Plant*p){
 using namespace FumeChomper1458Native41;if(!IsNativeSourceFumeChomper1458_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;Owner owner(p);if(!owner.bound)return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);if(!(p=owner.Get()))return true;const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;
 if(!StepNativeSourceAttack41(p,.01f,1.f,active)||!(p=owner.Get()))return true;auto*d=GetNativePlantData(p);
 if(active&&d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);if(Search(p))d->sourceAttack41.timeline.shootQueued=true;}
 if(active&&!(p->mBoard->mMainCounter&1)&&d->batchMode==0){if(auto*z=SourceChomperTarget41(p)){p->mTargetZombieID=p->mBoard->ZombieGetID(z);d->batchMode=22;d->sourceAttack41.timeline.shoot2Queued=true;}}
 (void)AdvanceNativeSourcePlantGraph41(owner.key,FumeChomper1458Graph41::profile,NativePlantDisabled363(p)?0.f:.01f,true,Event);if((p=owner.Get()))GetNativePlantData(p)->idleSeconds+=.01f;return true;
}
bool GetNativeSourceFumeChomper1458Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);if(!IsNativeSourceFumeChomper1458_41(p)||!d->sourceAttack41.timeline.ready||!SourceFumeChomper1458AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=FumeChomper1458Graph41::states[SourcePlantGraph41Index(FumeChomper1458Graph41::profile,phase)];name=st.nativeTrack;time=float((double(loops)*st.duration+seconds)/d->animationSpeed);};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void ResumeNativeSourceFumeChomper1458_41(Board*b,const SourceDelayedAction41&a){
 using namespace FumeChomper1458Native41;if(!b||a.kind!=SourceDelayedAction41Kind::FumeChomper1458Attack41||!SourceDelayedAction41Valid(a))return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);if(!p||p->mDead||p->mNetId!=a.ownerNetId||!d||d->kind!=1458||d->instanceToken!=a.ownerToken||GetNativeContextLifetimeSerial41(b)!=a.lifetimeSerial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=a.epoch)return;
 Owner owner(p);if(!owner.bound)return;const bool digest=d->sourceAttribute41.remaining!=0;const int raw=digest?int32_t(uint32_t(d->sourceAttack41.damage)*2u):d->sourceAttack41.damage;
 // The source captures the collider array once, then checks row/status and (normal branch) current attack per recipient.
 std::vector<NativePoisonRecipient41>victims;Zombie*z=nullptr;while(b->IterateZombies(z)){
  if(z->mDead||!GetNativeSourceZombieData(z)||!Box(p,z,"Shoot",7,5))continue;NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return;
  if(z->mRow==p->mRow&&SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z))&&(!CanApplyNativeSourceTypedDamage41(z,1,raw,1458,false)||(digest&&!CanApplyNativeSourceKnockBackAllocated41(ref,1))))return;victims.push_back(ref);}
 int lastDamage=d->sourceAttack41.damage,lastRow=p->mRow;bool hit=false;
 for(auto ref:victims){if(!owner.Same())return;z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  auto*current=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*now=GetNativePlantData(current);
  if(current&&current->mNetId==a.ownerNetId&&now&&now->instanceToken==a.ownerToken&&now->kind==1458){lastDamage=now->sourceAttack41.damage;lastRow=current->mRow;}
  if(z->mRow!=lastRow||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  (void)ApplyNativeSourceTypedDamage41(z,1,digest?raw:lastDamage,1458,false);if(!owner.Same())return;
  if(digest)(void)ApplyNativeSourceKnockBackAllocated41(ref,.2f,1);hit=true;}
 if(hit&&owner.Same())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
}
