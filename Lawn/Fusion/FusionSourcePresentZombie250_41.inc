namespace {
bool PresentZombie250Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event!=FusionSourceGraph313Event::PlantPresentZombie250_41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const int col=p->mPlantCol,row=p->mRow;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!EnsureNativeSourceEffect269(key.board,11))return false;
 // BoardTag.pvpRandom and Travel29 are absent from this ordinary source
 // campaign profile; neither invents an extra random draw here.
 World world(key.board);
 SpawnNativeSourceEffect269(key.board,11,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),p->mRenderOrder,true);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 p->Die(0); // Actual source retires before looking up current cell terrain/RNG.
 if(!world.Same()||!key.board->IsValidGridCell(col,row))return true;
 uint16_t kind=110;
 if(key.board->mPlantRow[row]==PLANTROW_POOL){
  const int selected=RandRangeInt(0,2);kind=selected==0?0:selected==1?2:4;
 }
 NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=row;
 request.positioned=true;request.shadowX=x;request.friendly=false;
 return SpawnNativeSourceZombie(key.board,request)!=nullptr;
}
bool InitializePresentZombie250_41(Plant*p)
{
 (void)RandRangeFloat(.9f,1.1f); // Actual factory current348 draw; interval0 has no countdown draw.
 auto*d=GetNativePlantData(p);d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;
 d->batchShotCount=0;d->productionTicks=d->pendingProductionTicks=0;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterShoot; // Start.Play("idle").
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=0;
 p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdatePresentZombie250_41(Plant*p)
{
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeSourcePlantGraph41(key,SourcePresentZombie250Graph41::profile,.01f,false,PresentZombie250Event41);return true;
}
}
bool GetNativeSourcePresentZombie250Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=250||!FusionUsesSource41Plant(250))return false;
 const auto&t=d->sourceAttack41.timeline;if(!SourcePresentZombie250AttackValid41(d->sourceAttack41,d->batchShotCount)||!t.ready)return false;
 out={};const auto&state=SourcePresentZombie250Graph41::graph.states[SourcePlantGraph41Index(SourcePresentZombie250Graph41::profile,t.phase)];
 out.state=state.nativeTrack;out.seconds=(float(t.loops)*state.duration+t.seconds)/(state.speedParameter?d->animationSpeed:1.f);return true;
}
