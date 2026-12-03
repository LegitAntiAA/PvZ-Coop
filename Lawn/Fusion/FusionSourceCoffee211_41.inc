namespace {
bool Coffee211Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event!=FusionSourceGraph313Event::PlantCoffee211Die41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const int col=p->mPlantCol,row=p->mRow;World world(key.board);
 p->Die(0); // Actual525800: retire Coffee FIRST, then obtain current cell plants/cards.
 if(!world.Same())return true;
 if(!ApplyNativeSourceCoffeeCardCosts211_41(key.board,col,row))GetNativeContext(key.board)->adventure.schedulerFailed=true;
 return true;
}
bool Coffee211Attribute41(const NativePlant41Key&key)
{return PlayNativeSourcePlantGraph41(key,SourceCoffee211Graph41::profile,SourceAttackPhase41::ShooterShoot,Coffee211Event41);}
bool InitializeCoffee211_41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f); // Actual SetPlant currentSpeed draw; attackInterval0 has no countdown draw.
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,1.5f,-1,0,false,0};
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->idleSeconds=0;d->shootSeconds=-1;
 d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->batchShotCount=0;d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->mLaunchCounter=p->mShootingCounter=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateCoffee211_41(Plant*p)
{
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Coffee211Attribute41);
 if((p=ResolveNativeAttributePlant41(key)))
  (void)AdvanceNativeSourcePlantGraph41(key,SourceCoffee211Graph41::profile,.01f,false,Coffee211Event41);
 return true;
}
}
bool GetNativeSourceCoffee211Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=211||!FusionUsesSource41Plant(211)||!SourceCoffee211AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;if(!t.ready)return false;
 const auto&state=SourceCoffee211Graph41::states[SourcePlantGraph41Index(SourceCoffee211Graph41::profile,t.phase)];
 out={};out.state=state.nativeTrack;out.seconds=(float(t.loops)*state.duration+t.seconds)/d->animationSpeed;return true;
}
