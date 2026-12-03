namespace {
Plant* WallNut41Allocated(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
bool WallNut41Bindings(Plant*p)
{
 return IsNativeSourceWallNut41(p)&&Host(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard)&&
  ((GetNativePlantData(p)->kind==1151||GetNativePlantData(p)->kind==1279||GetNativePlantData(p)->kind==945)||(EnsureNativePlantVisuals(p->mBoard,251)&&EnsureNativeSourceEffect269(p->mBoard,11)))&&
  (GetNativePlantData(p)->kind!=963||EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::LoonNut41,uint8_t(SourceLoonNut41Variant(1006))));
}
void WallNut41BirthFX(Plant*p)
{
 float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"Shadow",x,y))
  (void)SpawnNativeSourceEffect269(p->mBoard,11,x,y-.5f*float(GetNativeFusionPixelsY(p->mBoard)),p->mRenderOrder,true);
}
Plant* WallNut41Target(const NativePlant41Key&owner)
{
 auto*p=WallNut41Allocated(owner);if(!p)return nullptr;
 const auto ref=GetNativePlantData(p)->sourceTargetPlant41;if(!ref.id)return nullptr;
 Plant*q=nullptr;while(owner.board->mPlants.IterateNext(q)){
  const auto*d=GetNativePlantData(q);if(!d||q->mNetId!=ref.id||d->instanceToken!=ref.token)continue;
  NativePlant41Key key;if(TryBindNativePlant41(q,key)&&key.epoch==owner.epoch&&key.lifetimeSerial==owner.lifetimeSerial&&
   key.kind==251&&!q->mDead&&GetNativePlantData(q)->batchMode==0)return q;return nullptr;
 }return nullptr;
}
bool WallNut41Energy(const NativePlant41Key&owner,int value)
{
 auto*p=WallNut41Allocated(owner);if(!p)return true;auto*d=GetNativePlantData(p);
 if(owner.kind!=963&&owner.kind!=969)return true;
 if(owner.kind==969&&d->sourceNutCooldown969_41>0)return true;
 d->sourceAttributeCount41=SourcePlantDamage41Subtract(d->sourceAttributeCount41,-value);
 if(owner.kind==963?d->sourceAttributeCount41<=100:d->sourceAttributeCount41<100)return true;d->sourceAttributeCount41-=100;
 const int column=p->mPlantCol+1,row=p->mRow;
 auto*child=SpawnNativeRollingActor269(owner.board,251,column,row);if(!WallNut41Allocated(owner))return true;
 if(child){NativePlant41Key born;if(!TryBindNativePlant41(child,born))return false;
  if(owner.kind==969&&!SetNativeSourceBigSunNut251Flags41(child,true,true))return false;WallNut41BirthFX(child);
  for(unsigned i=0;i<5;++i){child=WallNut41Allocated(born);if(!child)return true;if(!GrowNativeSourceBigSunNut251_41(child))return false;}}
 return true;
}
bool WallNut41Attribute(const NativePlant41Key&key)
{
 auto*p=WallNut41Allocated(key);if(!p)return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 c;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,3,c))return false;d->sourceAttribute41=c;
 if(p->mPlantHealth>p->mPlantMaxHealth)
  p->mPlantHealth=(std::max)(p->mPlantMaxHealth,int(float(p->mPlantHealth)*.9f));
 return true; // Actual UpdateText only; no Recover/event/ReplaceSprite here.
}
bool WallNut41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event!=FusionSourceGraph313Event::PlantDefaultStatus41||GetNativePlantData(p)->kind!=307)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 WallNut41BirthFX(p);
 if((p=WallNut41Allocated(key))){GetNativePlantData(p)->batchMode=0;ReplaceNativeSourceWallNutSprite41(p);}return true;
}
bool WallNut41Touches(Plant*p,Zombie*z)
{
 std::vector<FusionAnimationBoxCollider303> boxes;std::array<MiasmaPoint41,8> polygon;uint8_t count=0;bool enabled=false;
 if(!GetNativeSourcePlantRootBoxes41(p,boxes)||!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled)||!enabled)return false;
 for(const auto&box:boxes)if(box.enabled&&box.nodeActive){std::array<MiasmaPoint41,4> plant;
  for(unsigned i=0;i<4;++i)plant[i]={box.corners[i][0],box.corners[i][1]};
  if(SourceMine41PolygonsTouch(plant,{polygon.data(),count}))return true;}return false;
}
bool WallNut41EatingStop41(Plant*p)
{
 auto*d=GetNativePlantData(p);std::vector<uint32_t> order;
 if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);
  if(z&&GetNativeSourceZombieData(z)&&z->mRow==p->mRow&&GetNativeFusionZombieStatus(z)!=1&&
   z->FindPlantTarget(ATTACKTYPE_CHEW)==p&&WallNut41Touches(p,z)){d->sourceTowerNutSpeed41=0;break;}}
 return true;
}
bool WallNut41Fixed(Plant*p,bool stopEating=true)
{
 if(p->mBoard->mMainCounter&1)return true;auto*d=GetNativePlantData(p);
 d->sourceTowerNutSpeed41=d->animationSpeed;if(stopEating&&!WallNut41EatingStop41(p))return false;
 if(d->kind==969&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&d->sourceNutCooldown969_41>0)
  d->sourceNutCooldown969_41=(std::max)(0.f,d->sourceNutCooldown969_41-.02f);
 return true;
}
}
bool StepNativeSourceWallNutFixed41(Plant*p){return IsNativeSourceWallNut41(p)&&Host(p)&&WallNut41Fixed(p);}
bool IsNativeSourceWallNut41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceWallNut41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool ReadNativeSourceWallNut41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{if(!IsNativeSourceWallNut41(p))return false;input.speed=GetNativePlantData(p)->sourceTowerNutSpeed41;return true;}
void ReplaceNativeSourceWallNutSprite41(Plant*p)
{
 if(!IsNativeSourceWallNut41(p))return;auto*d=GetNativePlantData(p);
 if(d->kind==307&&d->batchMode==25)return;
 d->damageStage=SourceWallNut41Crack(p->mPlantHealth,p->mPlantMaxHealth,d->damageStage);
}
bool InitializeNativeSourceWallNut41(Plant*p)
{
 if(!WallNut41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,s))return false;
 s.timeline.ready=true;s.timeline.phase=d->kind==307?SourceAttackPhase41::GatlingShooting:SourceAttackPhase41::ShooterEmpty;
 d->sourceAttack41=std::move(s);d->animationSpeed=RandRangeFloat(.9f,1.1f);
 d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f); // Actual separate SetPlant455A00 transient348 draw before Start.
 d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->batchMode=d->kind==307?25:0;
 d->productionTicks=d->pendingProductionTicks=0;d->sourceAttributeCount41=0;d->sourceTargetPlant41={};
 d->sourceAttribute41=SourceWallNut41JalaKind(d->kind)?SourceAttributeClock41{true,3,-1,3,false,0}:SourceAttributeClock41{};
 d->sourceNutCooldown969_41=d->kind==969?.1f:0;
 if(d->kind==1151){d->sourceMachineNutLinked1151_41={};p->mPlantHealth=std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)*8u);}
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceWallNut41(Plant*p)
{
 if(!IsNativeSourceWallNut41(p))return false;
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!WallNut41Fixed(p))return true;
 if(SourceWallNut41JalaKind(key.kind)){
  if(AdvanceNativeAttributeClock41(p,.01f,WallNut41Attribute)==NativeAttributeStep41Result::Refused)return true;
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
 }
 GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->sourceTowerNutSpeed41;
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceWallNut41Profile(key.kind),.01f,false,WallNut41Event);return true;
}
bool CanActivateNativeSourceWallNut41(const Plant*p)
{return IsNativeSourceWallNut41(p)&&GetNativePlantData(p)->kind!=1151&&GetNativePlantData(p)->kind!=1279&&GetNativePlantData(p)->kind!=945&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)->sourceAttack41.timeline.ready;}
void NativeSourceWallNutOnGetSun41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b))return;
 std::vector<NativePlant41Key> keys;if(!CaptureNativeSourcePlantListOrder41(b,keys,false))return;
 for(const auto&key:keys)if(key.kind==963&&ResolveNativeAttributePlant41(key))if(!WallNut41Energy(key,1))return;
}
bool CanInfluenceNativeSourceWallNutByFire41(Plant*p)
{
 NativePlant41Key key;return IsNativeSourceWallNut41(p)&&SourceWallNut41JalaKind(GetNativePlantData(p)->kind)&&
  Host(p)&&NativeSourcePlantDamage41WorldSupported(p->mBoard)&&TryBindNativePlant41(p,key);
}
bool InfluenceNativeSourceWallNutByFire41(Plant*p)
{
 if(!CanInfluenceNativeSourceWallNutByFire41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 (void)RecoverNativeSourcePlantAllocated41(key,3000);
 return !WallNut41Allocated(key)||key.kind!=969||WallNut41Energy(key,10);
}
bool ActivateNativeSourceWallNut41(Plant*p)
{
 if(!CanActivateNativeSourceWallNut41(p)||!WallNut41Bindings(p)||p->mBoard->mPaused)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const bool jala=SourceWallNut41JalaKind(key.kind);
 if(jala){if(p->mPlantHealth<=500)return true;
  if(!WallNut41Energy(key,10))return false;if(!(p=WallNut41Allocated(key)))return true;
  p->mPlantHealth=SourcePlantDamage41Subtract(p->mPlantHealth,500);ReplaceNativeSourceWallNutSprite41(p);
 }else {
  if(key.board->mSunMoney<500||(key.kind==307&&GetNativePlantData(p)->batchMode!=0))return true;
  if(key.kind==963){if(!WallNut41Energy(key,10))return false;if(!(p=WallNut41Allocated(key)))return true;}
  key.board->mSunMoney=SourcePlantDamage41Subtract(key.board->mSunMoney,500);
  (void)RecoverNativeSourcePlantAllocated41(key,p->mPlantMaxHealth);if(!(p=WallNut41Allocated(key)))return true;
 }
 auto*waiting=key.kind==307?nullptr:WallNut41Target(key);
 if(waiting){if(!GrowNativeSourceBigSunNut251_41(waiting))return false;if(key.kind!=963)return true;}
 else {
  auto*child=SpawnNativeRollingActor269(key.board,251,p->mPlantCol+1,p->mRow);if(!(p=WallNut41Allocated(key)))return true;
  if(child){
   if(key.kind==307){auto*d=GetNativePlantData(child);SourceAttributeClock41 c;
    if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,.01f,c))return false;d->sourceAttribute41=c;
    return ScaleNativeSourceBigSunNut251_41(child,1.5f);
   }
   auto*born=GetNativePlantData(child);GetNativePlantData(p)->sourceTargetPlant41={child->mNetId,born->instanceToken};
   if((jala||key.kind==963)&&!SetNativeSourceBigSunNut251Flags41(child,key.kind==969||key.kind==963,jala))return false;
   WallNut41BirthFX(child);
  }
 }
 if(key.kind==963)for(uint8_t direction:{uint8_t(1),uint8_t(2)}){
  if(!(p=WallNut41Allocated(key)))return true;
  auto*loon=CreateNativeSourceLoonNut41(key.board,p->mPlantCol+1,p->mRow,1006,&key);
  if(!loon)return false;if(!(p=WallNut41Allocated(key)))return true;
  if(!SetNativeSourceLoonNutDirection41(loon,direction)||!SetNativeSourceLoonNutDamage41(loon,p->mPlantHealth))return false;
 }
 return true;
}
bool TryNativeSourceWallNutDamage41(Plant*p,int raw,int sourceType)
{
 if(!IsNativeSourceWallNut41(p))return false;
 NativePlant41Key key;if(!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||
  !NativeSourcePlantDamage41WorldSupported(p->mBoard)||!TryBindNativePlant41(p,key))return true;
 if(key.kind==969){if(!WallNut41Energy(key,2))return true;if(!(p=WallNut41Allocated(key)))return true;}
 if(SourceWallNut41JalaKind(key.kind)&&key.board->mSunMoney>15){
  (void)RecoverNativeSourcePlantAllocated41(key,50);
  if(WallNut41Allocated(key))key.board->mSunMoney=SourcePlantDamage41Subtract(key.board->mSunMoney,15);return true;
 }
 if(key.kind==307||key.kind==905||key.kind==963){
  (void)CreateNativeSourceSunItemAt41(key.board,2,float(p->mX+20),float(p->mY+20),0);
  if(!(p=WallNut41Allocated(key)))return true;raw=50;
 }
 ApplyNativeSourcePlantBaseDamage41(p,raw,sourceType);
 if((p=WallNut41Allocated(key)))ReplaceNativeSourceWallNutSprite41(p);return true;
}
bool GetNativeSourceWallNut41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceWallNut41(p))return false;const auto*d=GetNativePlantData(p);const auto&g=*FindSourceWallNut41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourceWallNut41AttackValid(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 const auto input=SourcePlantGraph41Input(g,t,d->animationSpeed);
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=g.graph->states[SourcePlantGraph41Index(g,phase)];state=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));
  time=float((double(loops)*clip.duration+seconds)/rate);
 };out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
