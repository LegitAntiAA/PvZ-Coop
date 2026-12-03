namespace GoldMagnet1150Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard;}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,5,next))return false;d->sourceAttribute41=next;d->sourceAttack41.timeline.shootQueued=true;return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){auto*d=GetNativePlantData(p);if(!d)return false;
 if(event==FusionSourceGraph313Event::PlantAnimSummon41){d->sourceGoldCaptured1150_41=0;LawnNet::NetPlaySourceSound284(p->mApp,83,.5f,1.f);d->batchMode=1;return true;}
 if(event!=FusionSourceGraph313Event::PlantEndShooting41)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 d->batchMode=0;const int count=(std::min)(20,d->sourceGoldCaptured1150_41);if(count<=0)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 (void)SpawnNativeSourceEffect269(p->mBoard,69,x,y-.75f*float(GetNativeFusionPixelsY(p->mBoard)),p->mRenderOrder,true);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 LawnNet::NetPlaySourceSound284(p->mApp,97,.5f,1.f);
 for(int i=0;i<count;++i){p=ResolveNativeAttributePlant41(key);if(!p)return true;(void)EmitNativeMoneyItem(key.board,float(p->mX+20),float(p->mY+20),38);}return true;
}
bool Capture(Plant*p){NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;const int row=p->mRow;Projectile*q=nullptr;
 while(key.board->IterateProjectiles(q)){const auto*s=GetNativeProjectileData(q);if(!s||q->mDead||s->goldAttracted||std::abs(q->mRow-row)!=1||(s->sourceMovingWay41!=0&&s->sourceMovingWay41!=2))continue;
  // Source scans the whole bullet list: no range, collider or allegiance filter.
  if(RedirectNativeSourceBulletByGold41(q,row)){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->sourceGoldCaptured1150_41=std::bit_cast<int32_t>(uint32_t(d->sourceGoldCaptured1150_41)+1u);}
 }return true;
}
}
bool IsNativeSourceGoldMagnet1150_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1150&&FusionUsesSource41Plant(1150);}
bool InitializeNativeSourceGoldMagnet1150_41(Plant*p){using namespace GoldMagnet1150Native41;
 if(!IsNativeSourceGoldMagnet1150_41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!EnsureNativeSourceEffect269(p->mBoard,69))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;d=GetNativePlantData(p);d->animationSpeed=speed;d->sourceAttribute41={true,2.5f,-1,0,false,0};d->sourceAttributeCount41=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceGoldCaptured1150_41=0;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceGoldMagnet1150_41(Plant*p){using namespace GoldMagnet1150Native41;
 if(!IsNativeSourceGoldMagnet1150_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 if(NativePlantDisabled363(p)||p->mIsAsleep)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!(p->mBoard->mMainCounter&1)&&GetNativePlantData(p)->batchMode==1)(void)Capture(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceGoldMagnet1150Graph41::profile,.01f,false,Event);return true;
}
bool GetNativeSourceGoldMagnet1150Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourceGoldMagnet1150_41(p)||!d->sourceAttack41.timeline.ready||!SourceGoldMagnet1150AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,SourceGoldMagnet1150Graph41::profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourceGoldMagnet1150Graph41::states[SourcePlantGraph41Index(SourceGoldMagnet1150Graph41::profile,phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
