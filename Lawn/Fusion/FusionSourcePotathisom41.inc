namespace {
bool Potathisom41Alive(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1364&&FusionUsesSource41Plant(1364)&&!p->mDead&&!(d->crushFlags366&2);}
bool Potathisom41NoEvent(Plant*,FusionSourceGraph313Event,int32_t){return false;} // Actual two layers contain no animation events.
bool Potathisom41Attribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);
 d->sourcePotathisom41.invincible=true;d->sourceAttack41.timeline.shootQueued=true;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::PotatoMineRiseOver41;a.remaining=.5f;a.initialNativeTick=key.board->mMainCounter;
 a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=1364;
 if(!SourceDelayedAction41Valid(a))return false;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);
 LawnNet::NetPlaySourceSound284(key.app,48,.5f,1.f);return true;
}
bool Potathisom41Initialize(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,RandRangeFloat(14,16),-1.f,0.f,false,0};
 (void)RandRangeFloat(.9f,1.1f); // Factory writes current348; FixedUpdate restores origin372. Interval0 has no countdown draw.
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourcePotathisom41={};
 auto&s=d->sourcePotathisom41;s.ready=true;s.flashInterval=s.flashTime=2;s.flash.ready=true;s.flash.phase=SourceAttackPhase41::ShooterEmpty;
 auto&t=d->sourceAttack41.timeline;t.ready=true;t.phase=SourceAttackPhase41::GatlingShooting; // Start.Play("unrised").
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->damageStage=0;d->productionTicks=d->pendingProductionTicks=0;d->shootSeconds=-1;d->idleSeconds=0;
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool Potathisom41FreeCells(Board*b,std::vector<std::pair<int,int>>&cells)
{
 cells.clear();for(int col=0;col<b->GetColumnCount();++col)for(int row=0;row<GetNativeFusionRowCount(b);++row){
  std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantGridCellOrder41(b,col,row,plants))return false;bool blocked=false;
  for(const auto&key:plants){auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return false;
   // Exact source predicate at offsets404/418/408 (PlantTag bits0/14/4).
   if(!(tags&((1u<<0)|(1u<<14)|(1u<<4)))){blocked=true;break;}}
  if(!blocked)cells.emplace_back(col,row);
 }return true;
}
bool Potathisom41Explode(Plant*p)
{
 NativePlant41Key key;if(!Potathisom41Alive(p)||!TryBindNativePlant41(p,key))return false;
 const int col=p->mPlantCol,row=p->mRow,raw=GetNativePlantData(p)->sourceAttack41.damage;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize<5||
  !CanCreateNativeSourcePotatoSeed41(key,col,row))return false;
 const float blastX=float(key.board->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);
 const float blastY=float(key.board->GetPosYBasedOnRow(blastX,row)+50-.2*GetNativeFusionPixelsY(key.board));
 if(!CanApplyNativeSourceDoom41(key.board,blastX,blastY,col,row,true,false,raw,1364))return false;
 World world(key.board);p->Die(0);if(!world.Same())return true;
 (void)ApplyNativeSourceDoom41(key.board,blastX,blastY,col,row,true,false,raw,1364);if(!world.Same())return true;
 std::vector<std::pair<int,int>>cells;if(!Potathisom41FreeCells(key.board,cells))return false;
 // Source GetRandomFreeBoxes draws/removes one index per selected cell, up to5.
 std::vector<std::pair<int,int>>selected;for(int i=0;i<5;++i)if(!cells.empty()){
  const auto index=size_t(RandRangeInt(0,int(cells.size()-1)));selected.push_back(cells[index]);cells.erase(cells.begin()+index);}
 y-=.5f*float(GetNativeFusionPixelsY(key.board));
 for(const auto&cell:selected){if(!world.Same())return true;
  if(!CreateNativeSourcePotatoSeed41(key,cell.first,cell.second,x,y,(std::max)(cell.second,row)))return false;}
 if(world.Same())LawnNet::NetPlaySourceSound284(key.app,47,.5f,1.f);return true;
}
bool Potathisom41Update(Plant*p)
{
 if(!Potathisom41Alive(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Potathisom41Attribute);
 if(!(p=ResolveNativeAttributePlant41(key))||!Potathisom41Alive(p))return true;auto*d=GetNativePlantData(p);
 if(d->sourcePotathisom41.isAready&&!d->sourceMineExploded41&&!(key.board->mMainCounter&1)){bool touch=false;if(SeaMine41Contact(p,touch)&&touch){d->sourceMineExploded41=true;(void)Potathisom41Explode(p);return true;}}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 if(d->sourceAttribute41.remaining<=0)d->sourceAttack41.timeline.shootQueued=true;
 float interval=0;if(!SeaMine41NearestInterval(p,interval))return true;d->sourcePotathisom41.flashInterval=interval;
 // PotatoMine.PotatoUpdate and this override deliberately step the SAME timer.
 if(d->sourcePotathisom41.isAready)for(unsigned pass=0;pass<2;++pass){auto&s=GetNativePlantData(p)->sourcePotathisom41;s.flashTime+=.01f;
  if(s.flashTime>s.flashInterval){s.flashTime=0;if(!PlayNativeSourcePlantGraph41(key,SourceMine1364Graph41::flashProfile,SourceAttackPhase41::ShooterShoot,Potathisom41NoEvent))return true;
   if(!(p=ResolveNativeAttributePlant41(key)))return true;}}
 const SourcePlantGraph41Profile*profiles[]={&SourceMine1364Graph41::mainProfile,&SourceMine1364Graph41::flashProfile};const bool second[]={false,false};
 (void)AdvanceNativeSourcePlantGraphs41(key,profiles,2,.01f,second,Potathisom41NoEvent);return true;
}
}
bool ReadNativeSourceMine1364Flash41(const Plant*p,SourceAttackTimeline41&t,uint32_t&events)
{const auto*d=GetNativePlantData(p);if(!d||(d->kind!=1364&&d->kind!=983))return false;t=d->sourcePotathisom41.flash;events=d->sourcePotathisom41.flashEvents;return true;}
bool WriteNativeSourceMine1364Flash41(Plant*p,const SourceAttackTimeline41&t,uint32_t events)
{auto*d=GetNativePlantData(p);if(!d||(d->kind!=1364&&d->kind!=983))return false;d->sourcePotathisom41.flash=t;d->sourcePotathisom41.flashEvents=events;return true;}
void ResumeNativeSourcePotatoMineRise41(Board*b,const SourceDelayedAction41&a)
{
 if(a.capturedReport==983){ResumeNativeSourceDeathMine983Rise41(b,a);return;}
 if(a.capturedReport==1353){ResumeNativeSourcePotatoSquashBody1353_41(b,a);return;}
 if(a.capturedReport==1007){ResumeNativeSourcePeaMine1007Rise41(b,a);return;}
 const auto*c=GetNativeContext(b);if(a.capturedReport!=1364||!c||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);auto*d=GetNativePlantData(p);if(!p||!d||!Potathisom41Alive(p)||d->instanceToken!=a.ownerToken||p->mNetId!=a.ownerNetId)return;
 d->sourcePotathisom41.isAready=true;p->mState=STATE_POTATO_ARMED;
}
bool CrashedNativeSourcePotathisom41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1364||!FusionUsesSource41Plant(1364)||!d->sourcePotathisom41.isAready)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;(void)Potathisom41Explode(p);return true;
}
bool NativeSourcePotathisomInvincible41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&(d->kind==1364||d->kind==983||d->kind==1401)&&FusionUsesSource41Plant(d->kind)&&d->sourcePotathisom41.invincible;}
bool GetNativeSourcePotathisomPose41(const Plant*p,SourceAttackTimelinePose41&out,bool flash)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1364||!FusionUsesSource41Plant(1364))return false;
 const auto&profile=flash?SourceMine1364Graph41::flashProfile:SourceMine1364Graph41::mainProfile;
 const auto&t=flash?d->sourcePotathisom41.flash:d->sourceAttack41.timeline;const auto events=flash?d->sourcePotathisom41.flashEvents:d->batchShotCount;
 if(!SourcePlantGraph41TimelineValid(profile,t,events,false))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,clip.speedParameter?d->animationSpeed:1.f);time=name&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
