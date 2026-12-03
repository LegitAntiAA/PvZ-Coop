namespace Pudding218Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Touches(Plant*p,Projectile*q){
 const auto*d=GetNativeProjectileData(q);if(!d||(GetNativeStar269ProjectileState(q)&&!NativeStar269ProjectileColliderEnabled(q))||(d->kind==267&&d->sourcePeaPultReceiver267_41.active))return false;
 std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard)),cx=q->mPosX+20,cy=q->mPosY+q->mPosZ+20;
 const float radius=NativeSourceBulletRootCircleRadius41(*d);std::array<MiasmaPoint41,4>shot{};
 if(!radius){FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(q,box)||!box.enabled||!box.nodeActive)return false;
  for(unsigned i=0;i<4;++i)shot[i]={cx+box.corners[i][0]*px,cy-box.corners[i][1]*py};}
 for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>body;for(unsigned i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};
  if(radius){for(auto&v:body)v={(v.x-cx)/px,(v.y-cy)/py};bool hit=false;if(TryMiasmaCirclePolygon41(0,0,radius,body,hit)&&hit)return true;}
  else if(SourceMine41PolygonsTouch(body,shot))return true;
 }return false;
}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return false;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1.5f,next))return false;d->sourceAttribute41=next;d->sourceAttributeCount41=0;return true;}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){if(e!=FusionSourceGraph313Event::PlantDefaultStatus41)return false;GetNativePlantData(p)->batchMode=0;return true;}
}
bool IsNativeSourcePudding218_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==218&&FusionUsesSource41Plant(218);}
bool InitializeNativeSourcePudding218_41(Plant*p){
 using namespace Pudding218Native41;if(!IsNativeSourcePudding218_41(p)||!Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f); // Actual Awake372, then factory348; interval0 has no countdown draw.
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);SourceAttributeClock41 clock;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,1.5f,clock))return false;d->sourceAttribute41=clock;d->sourceAttribute41.ready=true;d->sourceAttributeCount41=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourcePudding218_41(Plant*p){
 using namespace Pudding218Native41;if(!IsNativeSourcePudding218_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){(void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;}
 if(!(key.board->mMainCounter&1)){
  const auto previous=GetNativeContext(key.board)->sourcePudding218Contacts41[key.fullUid];std::vector<uint32_t>touching,entered;Projectile*q=nullptr;
  while(key.board->IterateProjectiles(q)){const auto*s=GetNativeProjectileData(q);if(!q->mDead&&!q->mNetGhost&&s&&s->sourceRevision41&&Touches(p,q)){
   const auto uid=key.board->mProjectiles.DataArrayGetID(q);touching.push_back(uid);if(std::find(previous.begin(),previous.end(),uid)==previous.end())entered.push_back(uid);}}
  GetNativeContext(key.board)->sourcePudding218Contacts41[key.fullUid]=std::move(touching);
  for(auto uid:entered){p=ResolveNativeAttributePlant41(key);if(!p)return true;q=key.board->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeProjectileData(q);auto*d=GetNativePlantData(p);
   if(!q||q->mDead||!s||!s->sourceRevision41||s->isZombieBullet||(s->lastTorchId==p->mNetId&&s->lastTorchToken==key.instanceToken)||!CanAttractNativeSourceBullet41(q))continue;
   const auto way=s->sourceMovingWay41;if(way!=3&&way!=5&&way!=12&&way!=16&&q->mRow!=p->mRow)continue; // Actual TorchWood.CheckFire.
   d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+1u);if(d->sourceAttributeCount41>=30)continue;
   if(!RedirectNativeSourceBulletByPudding41(q,p->mRow,p->mNetId,key.instanceToken))continue;
   p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(d->batchMode!=25){d->sourceAttack41.timeline.shootQueued=true;d->batchMode=25;}
  }
 }
 p=ResolveNativeAttributePlant41(key);if(p)(void)AdvanceNativeSourcePlantGraph41(key,SourcePudding218Graph41::profile,NativePlantDisabled363(p)||p->mIsAsleep?0.f:.01f,false,Event);return true;
}
void RemoveNativeSourcePudding218_41(Plant*p){if(!IsNativeSourcePudding218_41(p)||!p->mBoard)return;if(auto*c=GetNativeContext(p->mBoard))c->sourcePudding218Contacts41.erase(p->mBoard->mPlants.DataArrayGetID(p));}
bool GetNativeSourcePudding218Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);if(!IsNativeSourcePudding218_41(p)||!d->sourceAttack41.timeline.ready||!SourcePudding218AttackValid41(d->sourceAttack41,d->batchShotCount,d->batchMode))return false;
 const auto&t=d->sourceAttack41.timeline;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&st=SourcePudding218Graph41::states[SourcePlantGraph41Index(SourcePudding218Graph41::profile,phase)];name=st.nativeTrack;clock=float((double(loops)*st.duration+seconds)/(st.speedParameter?d->animationSpeed:1.f));};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
