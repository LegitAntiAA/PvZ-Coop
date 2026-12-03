namespace {
bool SourceHypnoMagnet1157_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1157&&FusionUsesSource41Plant(1157);}
uint16_t HypnoMagnet1157Choice41(unsigned item,unsigned draw,bool water)
{
 constexpr uint16_t land[12][3]={{4,106,114},{118,9,109},{24,24,30},{28,28,28},{40,40,40},{210,210,210},
  {32,32,34},{33,33,33},{38,38,38},{39,39,39},{8,8,114},{52,52,52}};
 constexpr uint16_t wet[]={13,13,13,12,14,14,12,12,14,14,11,0};
 return water?wet[item]:land[item][draw];
}
bool HypnoMagnet1157Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event!=FusionSourceGraph313Event::PlantAnimSummon41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const auto*d=GetNativePlantData(p);if(d->batchBagCount>11)return false;
 // Source consumes its0..3 random draw even for the deterministic item cases.
 const auto draw=unsigned(BoardRandomInteger(key.board,0,3));
 const bool water=key.board->GetGridSquareTypeAt(p->mPlantCol,p->mRow)==GRIDSQUARE_POOL;
 const uint16_t kind=HypnoMagnet1157Choice41(d->batchBagCount,draw,water);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 const FusionSummon269Choice choice{kind,FusionSummon269Post::None,true,true};
 auto*z=TrySpawnNativeSummon269(p,choice,p->mRow,x);if(!z)return false;
 const uint32_t uid=key.board->mZombies.DataArrayGetID(z);const auto*zd=GetNativeSourceZombieData(z);if(!zd)return false;const uint32_t token=zd->instanceToken;
 // Virtual offset0x658 is LoseJumper(slot82), not a jump-start callback.
 if(kind==28){auto*s=EditNativeHeavyZombie313B(z);if(!s||!NativeMiner313BRise41(z,*s,GetNativeHeavyZombie313BHooks()))return false;}
 else if(kind==32||kind==34)(void)NativeHeavyZombie313BActorLoseObject(z,0);
 if(key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||GetNativeContext(key.board)->epoch!=key.epoch)return true;
 z=key.board->mZombies.DataArrayTryToGet(uid);auto*current=GetNativeSourceZombieData(z);
 if(z&&current&&current->instanceToken==token){
  // Lawnf.ReduceZombieHealth88A3D0 directly writes all six health fields.
  current->health=float(int64_t(float(current->health)*.4f));z->mBodyHealth=NativeSourceZombieLivenessHealth(current->health);
  z->mBodyMaxHealth=int(float(z->mBodyMaxHealth)*.4f);
  z->mHelmHealth=int(float(z->mHelmHealth)*.4f);z->mHelmMaxHealth=int(float(z->mHelmMaxHealth)*.4f);
  z->mShieldHealth=int(float(z->mShieldHealth)*.4f);z->mShieldMaxHealth=int(float(z->mShieldMaxHealth)*.4f);
 }
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->batchMode=0;
 return true;
}
bool HypnoMagnet1157Initialize41(Plant*p)
{
 auto*d=GetNativePlantData(p);(void)RandRangeFloat(.9f,1.1f); // Factory current-speed draw, independent of Awake origin.
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;
 d->batchShotCount=d->productionTicks=d->pendingProductionTicks=0;d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool HypnoMagnet1157Update41(Plant*p)
{
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);d->idleSeconds+=.01f;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceHypnoMagnet1157Graph41::profile,.01f*d->animationSpeed,false,HypnoMagnet1157Event41);return true;
}
}
bool GetNativeSourceHypnoMagnet1157Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!SourceHypnoMagnet1157_41(p)||!d->sourceAttack41.timeline.ready||d->animationSpeed<=0)return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceHypnoMagnet1157Graph41::profile;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;time=(float(loops)*s.duration+seconds)/d->animationSpeed;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
