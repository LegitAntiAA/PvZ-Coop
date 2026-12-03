// Genuine ThreeMine1240. Source ThreePeater shoots/event5, independent body layer.
namespace ThreeMine1240Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1240&&FusionUsesSource41Plant(1240);}
Plant* Allocated(const NativePlant41Key&key){NativePlant41Facts f;if(!TryReadNativePlant41(key,f))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
bool Enemy(Plant*p,Zombie*z){if(!z||!GetNativeSourceZombieData(z)||z->mMindControlled||z->mRow!=p->mRow)return false;
 switch(GetNativeFusionZombieStatus(z)){case 3:case 9:case 10:case 16:case 20:case 21:case 23:case 24:case 31:case 44:return false;default:return true;}}
void Knock(const NativePoisonRecipient41&target){(void)ApplyNativeSourceKnockBackAllocated41(target,1.f);}
bool Explode(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;const int row=p->mRow;const uint32_t bits=uint32_t(GetNativePlantData(p)->sourceAttack41.damage)*180u;
 const int raw=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 if(!CanApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1240))return false;
 LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);
 // Source Particle8 and camera .15 are explicit cosmetic tails, no stock alias.
 (void)ApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,1240,nullptr,1.f,Knock);
 p=Allocated(key);if(!p)return true;auto*d=GetNativePlantData(p);d->batchMode=30;d->sourceThreeMine1240_41.invincible=false;d->sourceThreeMine1240_41.body.shoot2Queued=true;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,15.f,next))return false;d->sourceAttribute41=next;return true;
}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 d->sourceThreeMine1240_41.body.shootQueued=true;d->batchMode=30;d->sourceThreeMine1240_41.invincible=true;LawnNet::NetPlaySourceSound284(key.app,48,.5f,1.f);
 return true; // Actual Particle9 is cosmetic deferred, no legacy effect alias.
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){auto*d=GetNativePlantData(p);
 if(e==FusionSourceGraph313Event::PlantPotatoRaised41){d->batchMode=31;return true;}
 if(e==FusionSourceGraph313Event::PlantPotatoRising41){d->batchMode=30;return true;}
 return e==FusionSourceGraph313Event::PlantAnimShoot41&&ThreePeaterLeafNative41::Event(p,e,0);
}
bool Fixed(Plant*p){auto*d=GetNativePlantData(p);if(d->batchMode!=31)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 float x=0,y=0,px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"monthwhite",x,y)||!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;Zombie*first=nullptr;float closest=std::numeric_limits<float>::infinity();
 for(uint32_t uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!Enemy(p,z)||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>points;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,points,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i)points[i]={(points[i].x-x)/float(kFusionBasePixelsX),-(points[i].y-y)/float(GetNativeFusionPixelsY(key.board))};
  double hit=0;if(!TrySourceInfiniteRayPolygon41(1,0,{points.data(),n},hit))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))continue;const float distance=std::abs(zx-px);if(distance<closest){closest=distance;first=z;}
 }
 if(first)d->sourceAttack41.interval=(std::clamp)(closest/(10.f*float(kFusionBasePixelsX)),0.f,1.f)*1.2f+.3f;
 // Exact OnTriggerStay of either actual authored BoxCollider2D. Root rotation
 // is identity in this stationary prefab; convert its sampled corners to bounds.
 std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 for(uint32_t uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!Enemy(p,z)||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>points;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,points,n,enabled)||!enabled||n<3)continue;
  for(const auto&box:boxes){float left=box.corners[0][0],right=left,top=box.corners[0][1],bottom=top;for(const auto&a:box.corners){left=(std::min)(left,a[0]);right=(std::max)(right,a[0]);top=(std::min)(top,a[1]);bottom=(std::max)(bottom,a[1]);}
   bool hit=false;if(FusionShulkBoxPolygon41(left,top,right,bottom,{points.data(),n},hit)&&hit)return Explode(p);}
 }return true;
}
}
Projectile* EmitNativeSourceThreeMine1240Bullet41(Plant*p,int raw,int row,uint8_t way,float x,float y){return EmitPotatoPea7_41(p,raw,x,y,0,way,false,row);}
bool ReadNativeSourceThreeMine1240Body41(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){const auto*d=GetNativePlantData(p);if(!ThreeMine1240Native41::Owned(p))return false;t=d->sourceThreeMine1240_41.body;e=d->sourceThreeMine1240_41.events;return true;}
bool WriteNativeSourceThreeMine1240Body41(Plant*p,const SourceAttackTimeline41&t,uint32_t e){if(!ThreeMine1240Native41::Owned(p))return false;auto&s=GetNativePlantData(p)->sourceThreeMine1240_41;s.body=t;s.events=e;return true;}
bool InitializeNativeSourceThreeMine1240_41(Plant*p){if(!ThreeMine1240Native41::Owned(p)||!ThreePeaterLeafNative41::World(p))return false;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"monthwhite",x,y)||!GetNativeSourcePlantNodePoint(p,"",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,7))return false;
 auto*d=GetNativePlantData(p);SourcePlantAttack41State s;const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,30,1.5f,1.5f*RandRangeFloat(.2f,.8f),s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(s);next.sourceThreeMine1240_41={};next.sourceThreeMine1240_41.body.ready=true;next.sourceThreeMine1240_41.body.phase=SourceAttackPhase41::ShooterEmpty;
 next.sourceAttribute41={true,15,-1,0,false,0};next.animationSpeed=origin;next.idleSeconds=0;next.shootSeconds=-1;next.batchMode=29;next.batchShotCount=next.batchBagCount=next.batchRageTicks=next.damageStage=next.productionTicks=next.pendingProductionTicks=next.sourceAttributeCount41=0;
 if(!NativePlantSourceAttack41Valid(next)||!NativePlantSourceAttribute41Valid(next))return false;*d=std::move(next);p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;return true;
}
bool UpdateNativeSourceThreeMine1240_41(Plant*p){if(!ThreeMine1240Native41::Owned(p))return false;
 if(!ThreePeaterLeafNative41::World(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 const bool running=!NativeSourcePlantAnimatorStopped36341(p);if(!running)return true;
 if(AdvanceNativeAttributeClock41(p,.01f,ThreeMine1240Native41::Attribute)==NativeAttributeStep41Result::Refused||!(p=ResolveNativeAttributePlant41(key)))return true;
 auto*d=GetNativePlantData(p);const bool active=!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&GetNativeSourceAttackSpeedFactor41(p)>0;
 if(active&&!(key.board->mMainCounter&1)){
  auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceThreePeaterLeaf41(p,true,q);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);}
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true)||!ThreeMine1240Native41::Fixed(p)||!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 }
 d->sourceAttack41.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p)*GetNativeSourceAttributeSpeedFactor41(p);
 // Own PlantShootUpdate is reached only while raised and not in rogue burst.
 if(active&&d->batchMode==31&&d->sourceAttack41.countdown<0){d->sourceAttack41.countdown=d->sourceAttack41.interval*RandRangeFloat(.95f,1.05f);if(ThreePeaterLeafNative41::Enemy(p))d->sourceAttack41.timeline.shootQueued=true;}
 // Distinct names on these layers: rise/down never consume inherited shoot.
 if(!AdvanceNativeSourcePlantGraph41(key,SourceThreeMine1240Graphs41::body,.01f,true,ThreeMine1240Native41::Event))return true;
 if((p=ResolveNativeAttributePlant41(key)))(void)AdvanceNativeSourcePlantGraph41(key,SourceThreeMine1240Graphs41::shooting,.01f,false,ThreeMine1240Native41::Event);return true;
}
bool NativeSourceThreeMine1240Invincible41(const Plant*p){return ThreeMine1240Native41::Owned(p)&&GetNativePlantData(p)->sourceThreeMine1240_41.invincible;}
bool CrashedNativeSourceThreeMine1240_41(Plant*p){if(!ThreeMine1240Native41::Owned(p))return false;if(!ThreePeaterLeafNative41::World(p)||NativeSourcePlantInvincible366(p))return true;
 auto*d=GetNativePlantData(p);if(d->crushFlags366&1)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;d->crushFlags366|=1;
 if(d->batchMode==31)(void)ThreeMine1240Native41::Explode(p);if((p=ThreeMine1240Native41::Allocated(key)))p->Die(0);return true;
}
bool GetNativeSourceThreeMine1240BodyPose41(const Plant*p,SourceAttackTimelinePose41&out){if(!ThreeMine1240Native41::Owned(p))return false;const auto*d=GetNativePlantData(p);const auto&s=d->sourceThreeMine1240_41;const auto&profile=SourceThreeMine1240Graphs41::body;
 if(!SourcePlantGraph41TimelineValid(profile,s.body,s.events,true))return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,s.body,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=state.nativeTrack;const float rate=FusionSourceGraph313Rate(state,FusionSourceGraph313Multiplier(state,input));time=rate>0?float((double(loops)*state.duration+seconds)/rate):0;};out={};sample(s.body.phase,s.body.loops,s.body.seconds,out.state,out.seconds);
 if(s.body.blending){sample(s.body.outgoing,s.body.outgoingLoops,s.body.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=s.body.fadeElapsed/s.body.fadeDuration;}else out.incomingWeight=1;return true;
}
