namespace {
bool ElementNutHost41(const Plant*p)
{return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mDead&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
int HugeNutCount997_41(Board*b)
{std::vector<NativePlant41Key> plants;int count=0;if(!CaptureNativeSourcePlantListOrder41(b,plants,true))return 0;for(const auto&key:plants)if(key.kind==997)++count;return count;}
int HugeNutValue997_41(Board*b,int value)
{
 const float q=float(value)/float(HugeNutCount997_41(b));
 // Source GetPlantCount can be zero for held delegates. Preserve its IEEE
 // division/CVTT result and subsequent unchecked I32 arithmetic, without a cap.
 return PlantDamageSourceInt32(1.f>=q?1.f:q);
}
bool HugeNutTemper997_41(Plant*p,float x,float y)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(owner.board,plants,true))return false;
 float sum=0;for(const auto&key:plants)if(SourceHugeNut997Obsidian41(key.kind))if(auto*q=ResolveNativeAttributePlant41(key)){
  const int percent=int(double(float(q->mPlantHealth)*.1f)*.01);sum+=float((std::max)(1,percent)); // Actual MultiplyPercent B168E0.
 }
 const int raw=PlantDamageSourceInt32(sum*GetNativePlantData(p)->sourceHugeNutTemper997_41);
 // Actual155 is a pure ParticleSystem tail. Use it only when its own package
 // is bound; no native smoke/other effect substitutes for the missing art.
 if(EnsureNativeSourceEffect269(owner.board,155))
  (void)SpawnNativeSourceEffect269(owner.board,155,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,11,0),true);
 std::vector<NativePoisonRecipient41> hits;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(owner.board));
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);if(!z||!GetNativeSourceZombieData(z)||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8> shape;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled))return false;if(!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i){shape[i].x=(shape[i].x-x)/px;shape[i].y=(shape[i].y-y)/py;}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,1.5f,{shape.data(),n},hit))return false;
  if(hit){NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;hits.push_back(key);}
 }
 for(const auto&key:hits){if(!WallNut41Allocated(owner))return true;auto*z=ResolveNativePoisonRecipient41(key);
  if(z&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&!ApplyNativeSourceTypedDamage41(z,14,raw,997,false))return false;
 }
 if(WallNut41Allocated(owner))LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
bool HugeNutEnergy997_41(const NativePlant41Key&key,int value,float x,float y,bool hasCD)
{
 auto*p=WallNut41Allocated(key);if(!p)return true;auto*d=GetNativePlantData(p);
 d->sourceAttributeCount41=std::bit_cast<int32_t>(uint32_t(d->sourceAttributeCount41)+uint32_t(HugeNutValue997_41(key.board,value)));
 if(d->sourceAttributeCount41<300)return true;d->sourceAttributeCount41-=300;
 if(hasCD){if(d->sourceHugeNutCooldown997_41>0)return true;d->sourceHugeNutCooldown997_41=.02f;}
 return HugeNutTemper997_41(p,x,y);
}
bool ElementNutAttribute41(const NativePlant41Key&key)
{
 auto*p=WallNut41Allocated(key);if(!p)return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 c;
 if(key.kind==997){(void)RecoverNativeSourcePlantAllocated41(key,1500);if((p=WallNut41Allocated(key)))GetNativePlantData(p)->sourceAttribute41.remaining=15;return true;}
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,10,c))return false;d->sourceAttribute41=c;
 d->sourceAttributeCount41=SourcePlantDamage41Subtract(d->sourceAttributeCount41,-2000);
 if(d->sourceAttributeCount41<6000){p->mPlantMaxHealth=SourcePlantDamage41Subtract(p->mPlantMaxHealth,-2000);p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,-2000);}
 else {d->sourceAttack41.timeline.shootQueued=true;d->batchMode=25;
  LawnNet::NetPlaySourceSound284(key.app,53,.5f,1.f);
  if((p=WallNut41Allocated(key)))std::erase(GetNativeContext(key.board)->sourceGridPlantOrder41,key.fullUid);
 }return true;
}
bool ElementNutEvent41(Plant*,FusionSourceGraph313Event,int32_t){return false;}
bool SeaNutContacts1293_41(Plant*p)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(owner.board,order))return false;
 std::vector<NativePoisonRecipient41> contacts;
 for(auto uid:order){auto*z=owner.board->mZombies.DataArrayTryToGet(uid);if(z&&GetNativeSourceZombieData(z)&&WallNut41Touches(p,z)){
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;contacts.push_back(key);}}
 auto&state=GetNativeContext(owner.board)->sourceSeaNut1293Contacts41[owner.fullUid];
 auto previous=state.token==owner.instanceToken&&state.epoch==owner.epoch&&state.lifetime==owner.lifetimeSerial?state.victims:std::vector<std::pair<uint32_t,uint32_t>>{};
 state={owner.instanceToken,owner.epoch,owner.lifetimeSerial,{}};
 for(const auto&key:contacts)state.victims.emplace_back(key.localUID,key.instanceToken); // Commit enter/exit state before gameplay callbacks.
 for(const auto&key:contacts){p=WallNut41Allocated(owner);auto*z=ResolveNativePoisonRecipient41(key);if(!p)return true;
  if(!z||z->mRow!=p->mRow||z->mMindControlled||!SourceSeaNut1293ContactStatus41(GetNativeFusionZombieStatus(z)))continue;
  if(std::find(previous.begin(),previous.end(),std::pair{key.localUID,key.instanceToken})==previous.end()){
   LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(54,55)),.5f,1.f);owner.board->ShakeBoard(1,1);
  }
  p=WallNut41Allocated(owner);z=ResolveNativePoisonRecipient41(key);if(!p)return true;if(!z)continue;
  if(!ApplyNativeSourceTypedDamage41(z,14,GetNativePlantData(p)->sourceAttack41.damage,1293,false))return false;
 }return true;
}
}
bool IsNativeSourceElementWallNut41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceElementWallNut41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool ReadNativeSourceElementWallNut41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{if(!IsNativeSourceElementWallNut41(p))return false;input.speed=GetNativePlantData(p)->sourceTowerNutSpeed41;return true;}
bool InitializeNativeSourceElementWallNut41(Plant*p)
{
 if(!IsNativeSourceElementWallNut41(p)||!ElementNutHost41(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(s);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f);
 d->sourceAttributeCount41=0;d->sourceAttribute41={true,d->kind==997?15.f:10.f,-1,0,false,0};
 d->sourceHugeNutCooldown997_41=0;d->sourceHugeNutTemper997_41=1;d->sourceSeaNut1293_41={};
 if(d->kind==1293){float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;d->sourceSeaNut1293_41.axisX=x;d->sourceSeaNut1293_41.axisY=y;}
 d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=d->pendingProductionTicks=0;
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool MoveNativeSourceSeaNut1293Root41(Plant*p,const SourceAttackTimeline41&before,const SourceAttackTimeline41&after,float)
{
 auto*d=GetNativePlantData(p);if(!d||d->kind!=1293)return false;
 const auto delta=[](SourceAttackPhase41 phase,uint32_t a,float at,uint32_t b,float bt){return phase==SourceAttackPhase41::ShooterShoot?SourceSeaNut1293RootAt41(b,bt)-SourceSeaNut1293RootAt41(a,at):0.;};
 double movement=delta(before.phase,before.loops,before.seconds,after.loops,after.seconds);
 if(before.blending){const double weight=(std::min)(1.f,(before.fadeElapsed+after.fadeElapsed)*.5f/before.fadeDuration);
  movement=movement*weight+delta(before.outgoing,before.outgoingLoops,before.outgoingSeconds,after.outgoingLoops,after.outgoingSeconds)*(1.-weight);}
 auto&s=d->sourceSeaNut1293_41;const float old=s.axisX;s.axisX+=float(movement*.2*s.scaleRatio*kFusionBasePixelsX);
 s.axisY+=p->mBoard->GetPosYBasedOnRow(s.axisX,p->mRow)-p->mBoard->GetPosYBasedOnRow(old,p->mRow);
 float x=0,y=0;if(p->GetShadowCenter(x,y)){p->mX+=int(s.axisX-x);p->mY+=int(s.axisY-y);}return true;
}
bool UpdateNativeSourceElementWallNut41(Plant*p)
{
 if(!IsNativeSourceElementWallNut41(p))return false;
 if(!ElementNutHost41(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(AdvanceNativeAttributeClock41(p,.01f,ElementNutAttribute41)==NativeAttributeStep41Result::Refused)return true;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 if(!(p->mBoard->mMainCounter&1)){
  if(!WallNut41Fixed(p,key.kind==997||d->batchMode==0))return true;
  if(key.kind==997&&NutWeaponActive41(p)&&GetNativeSourceAttributeSpeedFactor41(p)>0&&d->sourceHugeNutCooldown997_41>0)d->sourceHugeNutCooldown997_41=(std::max)(0.f,d->sourceHugeNutCooldown997_41-.02f);
  if(key.kind==1293&&d->batchMode==25&&!SeaNutContacts1293_41(p))return true;
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);d->idleSeconds+=.01f*d->sourceTowerNutSpeed41;
 if(key.kind==1293){auto&s=d->sourceSeaNut1293_41;
  if(d->batchMode==0){const float target=(std::max)(1.f,(1.f+float(d->sourceAttributeCount41)*.3f/2000.f)*float(p->mPlantHealth)/float(p->mPlantMaxHealth));s.scaleRatio+=(target-s.scaleRatio)*.01f;}
  else {const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+2.35*kFusionBasePixelsX);if(s.axisX>right){p->Die(0);return true;}}
 }
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceElementWallNut41Profile(key.kind),.01f,false,ElementNutEvent41);return true;
}
bool NativeSourceSeaNut1293Rolling41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1293&&FusionUsesSource41Plant(1293)&&d->batchMode==25;}
bool NativeSourceSeaNut1293Ground41(const Plant*p,float&x,float&y)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=1293||!FusionUsesSource41Plant(1293)||!d->sourceAttack41.timeline.ready)return false;x=d->sourceSeaNut1293_41.axisX;y=d->sourceSeaNut1293_41.axisY;return true;}
bool NativeSourceSeaNut1293ContactBounds41(const Plant*p,float&left,float&top,float&right,float&bottom)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1293||!FusionUsesSource41Plant(1293)||!d->sourceAttack41.timeline.ready)return false;
 left=top=right=bottom=0;std::vector<FusionAnimationBoxCollider303> boxes;
 if(!GetNativeSourcePlantRootBoxes41(p,boxes))return true;bool first=true;
 for(const auto&box:boxes)if(box.enabled&&box.nodeActive)for(const auto&point:box.corners){
  if(first){left=right=point[0];top=bottom=point[1];first=false;}
  else{left=(std::min)(left,point[0]);right=(std::max)(right,point[0]);top=(std::min)(top,point[1]);bottom=(std::max)(bottom,point[1]);}}
 return true;
}
void NativeSourceSeaNut1293Moved41(Plant*p)
{if(!IsNativeSourceElementWallNut41(p)||GetNativePlantData(p)->kind!=1293||p->mApp->NetIsClient())return;float x=0,y=0;if(!p->GetShadowCenter(x,y))return;auto&s=GetNativePlantData(p)->sourceSeaNut1293_41;s.axisX=x;s.axisY=y;}
bool TryNativeSourceElementWallNutDamage41(Plant*p,int raw,int type)
{if(!IsNativeSourceElementWallNut41(p))return false;if(GetNativePlantData(p)->kind!=1293||GetNativePlantData(p)->batchMode==0)ApplyNativeSourcePlantBaseDamage41(p,raw,type);return true;}
void RemoveNativeSourceElementWallNut41(Plant*p)
{if(IsNativeSourceElementWallNut41(p)&&GetNativePlantData(p)->kind==1293)if(auto*c=GetNativeContext(p->mBoard))c->sourceSeaNut1293Contacts41.erase(p->mBoard->mPlants.DataArrayGetID(p));}
bool GetNativeSourceElementWallNutPose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceElementWallNut41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready||!SourceElementWallNutAttack41Valid(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 const auto&g=*FindSourceElementWallNut41Profile(d->kind);out={};
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&state=g.graph->states[SourcePlantGraph41Index(g,phase)];name=state.nativeTrack;time=float((double(loops)*state.duration+seconds)/d->animationSpeed);};
 sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void NativeSourceHugeNut997PlantHealth41(Plant*changed,int value,bool recovery,bool real)
{
 const auto*d=GetNativePlantData(changed);if(!changed||!d||!FusionUsesSource41Plant(d->kind)||!SourceHugeNut997Obsidian41(d->kind)||(!value&&!recovery&&!real)||
  !changed->mApp||changed->mApp->mBoard!=changed->mBoard||changed->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(changed->mBoard))return;
 NativePlant41Key donor;if(!TryBindNativePlant41(changed,donor))return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(changed,"Shadow",x,y))return;y-=.7f*float(GetNativeFusionPixelsY(donor.board));
 std::vector<NativePlant41Key> listeners;if(!CaptureNativeSourcePlantListOrder41(donor.board,listeners,false))return;
 for(const auto&key:listeners)if(key.kind==997&&ResolveNativeAttributePlant41(key))if(!HugeNutEnergy997_41(key,value,x,y,true))return;
}
void NativeSourceHugeNut997ZombieDamage41(Plant*p,Zombie*z,int report)
{
 if(!IsNativeSourceElementWallNut41(p)||GetNativePlantData(p)->kind!=997||report==997||!SourceHugeNut997Obsidian41(report))return;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return;const auto*d=GetNativeSourceZombieData(z);if(!z||!d)return;
 NativePoisonRecipient41 target;target.app=z->mApp;target.board=z->mBoard;target.lifetimeSerial=owner.lifetimeSerial;target.epoch=owner.epoch;
 target.localUID=z->mBoard->mZombies.DataArrayGetID(z);target.instanceToken=d->instanceToken;target.netId=z->mNetId;target.kind=d->kind;
 float x=0,y=0;if(QueryNativeSourceZombieShadowAllocated41(target,x,y))(void)HugeNutEnergy997_41(owner,300,x,y-.7f*float(GetNativeFusionPixelsY(owner.board)),false);
}
bool InfluenceNativeSourceHugeNut997_41(Plant*p)
{
 if(!IsNativeSourceElementWallNut41(p)||GetNativePlantData(p)->kind!=997||!ElementNutHost41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 GetNativePlantData(p)->sourceHugeNutTemper997_41+=.1f;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::HugeNutMultiplier997_41;a.remaining=3;a.initialNativeTick=key.board->mMainCounter;
 a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedX=.1f;a.capturedReport=997;
 GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true;
}
void ResumeNativeSourceHugeNut997_41(Board*b,const SourceDelayedAction41&a)
{
 if(!b||a.kind!=SourceDelayedAction41Kind::HugeNutMultiplier997_41||!SourceDelayedAction41Valid(a)||GetNativeContextLifetimeSerial41(b)!=a.lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(!p||p->mDead||p->mNetId!=a.ownerNetId||!d||d->kind!=997||d->instanceToken!=a.ownerToken||!TryBindNativePlant41(p,key)||key.epoch!=a.epoch)return;
 GetNativePlantData(p)->sourceHugeNutTemper997_41-=a.capturedX;
}
bool TryUseNativeSourceHugeNut997Energy41(Plant*p,float x,float y,bool hasCD)
{
 if(!IsNativeSourceElementWallNut41(p)||GetNativePlantData(p)->kind!=997||!ElementNutHost41(p))return false;auto*d=GetNativePlantData(p);
 if(d->sourceAttributeCount41<300)return false;d->sourceAttributeCount41-=300;
 if(hasCD){if(d->sourceHugeNutCooldown997_41>0)return false;d->sourceHugeNutCooldown997_41=.02f;}
 return HugeNutTemper997_41(p,x,y);
}
void NativeSourceWallNutRecoverSprite41(Plant*p)
{
 if(IsNativeSourceWallNutWeapon41(p))NutWeaponReplace41(p);
 else if(IsNativeSourceTemporalWallNut41(p))TemporalNutReplace41(p);
 else if(IsNativeSourceWallNut41(p))ReplaceNativeSourceWallNutSprite41(p);
 // Actual997/1293 ReplaceSprite are RET.
}
