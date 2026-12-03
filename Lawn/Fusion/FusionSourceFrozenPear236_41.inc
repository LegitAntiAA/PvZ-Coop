namespace FrozenPear236Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard;}
bool Contact(Plant*p){std::vector<FusionAnimationBoxCollider303>boxes;if(!NativeSourcePlantColliderEnabled(p)||!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)==1||!EatingThisPlant(p,z))continue;
  bool hit=false;if(!CornCaltrop1337Native41::Touch(boxes,z,hit))return false;if(hit)return true;
 }return false;
}
bool Ready(Zombie*z,void*){return z&&GetNativeColdPolicy(z).coldImplemented;}
void Action(Zombie*z,void*){NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref))return;
 // Vtable518 is slot62 SetCold(15,0,false), not slot59 SetFreeze.
 (void)ApplyNativeColdSlowAllocated41(ref,1500,0);(void)AddNativeColdLevelAllocated41(ref,35,0,true);
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 NativeSourceBlastAfter41 action;action.ready=Ready;action.beforeDamage=Action;action.overrideDefaultCallback=true;
 // The source supplies its own Action<Zombie>; it replaces IceCherry's default
 // callback. The actual common BombCherry owns damage.
 return ApplyNativeSourceCherry269ExplosionAt(p->mBoard,x,y-.5f*float(GetNativeFusionPixelsY(p->mBoard)),p->mRow,3,236,raw,false,&action);
}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 const bool eaten=d->batchMode==24;if(eaten)d->sourceAttack41.timeline.shootQueued=true;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,eaten?3.f:1.5f,next))return false;d->sourceAttribute41=next;return true;
}
}
bool IsNativeSourceFrozenPear236_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==236&&FusionUsesSource41Plant(236);}
bool InitializeNativeSourceFrozenPear236_41(Plant*p){using namespace FrozenPear236Native41;
 if(!IsNativeSourceFrozenPear236_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;d=GetNativePlantData(p);
 d->sourceAttribute41={true,1.5f,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceFrozenPear236_41(Plant*p){using namespace FrozenPear236Native41;
 if(!IsNativeSourceFrozenPear236_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 // Own FixedUpdate resets DefaultStatus before OnTriggerStay supplies24.
 if(!(p->mBoard->mMainCounter&1))d->batchMode=Contact(p)?24:0;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){(void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);d->idleSeconds+=.01f;
  (void)AdvanceNativeSourcePlantGraph41(key,SourceFrozenPear236Graph41::profile,.01f,false,Event);
 }return true;
}
bool GetNativeSourceFrozenPear236Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourceFrozenPear236_41(p)||!d->sourceAttack41.timeline.ready||!SourceFrozenPear236AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourceFrozenPear236Graph41::states[SourcePlantGraph41Index(SourceFrozenPear236Graph41::profile,phase)];name=st.nativeTrack;time=float(double(loops)*st.duration+seconds);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
