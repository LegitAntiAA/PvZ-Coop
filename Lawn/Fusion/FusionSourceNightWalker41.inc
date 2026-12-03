// Plantwalker's actual reverse-facing NightSnow descendants. Tumble retains
// its own graph/search override; only the common native actor state is shared.
namespace {
thread_local const NativePlant41Key* nightWalkerBaseDie41=nullptr;
bool NightWalker41Owned(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==4000&&FusionUsesSource41Plant(4000);}
bool NightWalker41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 if(event==FusionSourceGraph313Event::Destroy){
  struct Scope{const NativePlant41Key*old;Scope(const NativePlant41Key&k):old(nightWalkerBaseDie41){nightWalkerBaseDie41=&k;}~Scope(){nightWalkerBaseDie41=old;}}scope(owner);
  p->Die(0);return true; // Actual Leigon.AnimDie calls nonvirtual Plant.Die0.
 }
 if(event!=FusionSourceGraph313Event::PlantAnimAttack41)return false;
 auto*z=Tumble41Target(p);if(!Tumble41Enemy(p,z))return true;
 if(owner.kind==4001)return SourceSnowBird4001Attack41(p,z);
 const int raw=GetNativePlantData(p)->sourceAttack41.damage;
 World world(owner.board);if(!ApplyNativeSourceTypedDamage41(z,1,raw,owner.kind,false))return false;
 if(world.Same())LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(129,130)),.5f,1.f);
 return true;
}
bool NightWalker41Attribute(const NativePlant41Key&owner)
{
 auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;auto*d=GetNativePlantData(p);d->sourcePlantwalker41.startMove=true;
 const auto&profile=SourceNightWalker41Profile(d->kind);
 const int from=SourcePlantGraph41Index(profile,d->sourceAttack41.timeline.phase);if(from<0)return false;
 const float seconds=profile.graph->states[d->kind==4001?from:0].duration*.1f;
 if(!CrossFadeNativeSourcePlantGraph41(owner,profile,SourceAttackPhase41::GatlingShooting,seconds,NightWalker41Event))return false;
 // Source RemoveFromGrid + selector walkingPlants.Add: list order remains.
 if(Tumble41Resolve(owner))std::erase(GetNativeContext(owner.board)->sourceGridPlantOrder41,owner.fullUid);return true;
}
bool NightWalker41Fixed(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourcePlantwalker41;if(s.dying||!s.startMove)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 const bool search=SourceSnowBird4001SearchEnabled41(p);
 Zombie*nearest=search?nullptr:Tumble41Target(p);float closest=(std::numeric_limits<float>::max)();
 if(search)for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Tumble41Enemy(p,z))continue;
  bool touching=false;if(!Tumble41Contact(p,z,touching))return false;if(!touching)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
  if(std::abs(zx-x)<closest){nearest=z;closest=std::abs(zx-x);}
 }
 d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(nearest);d->waterTargetId=nearest?nearest->mNetId:0;d->waterTargetToken=zd?zd->instanceToken:0;
 const float first=float(p->mBoard->GetCellCenterX(0,p->mRow));
 d->sourcePlantwalker41.column=int((x-first+float(kFusionBasePixelsX)*.5f)/float(kFusionBasePixelsX));
 p->mPlantCol=(std::max)(0,(std::min)(p->mBoard->GetColumnCount()-1,d->sourcePlantwalker41.column));
 const float left=first-float(kFusionBasePixelsX),right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+2.35*kFusionBasePixelsX);
 if(x<left||x>right){p->Die(0);return true;}
 if(search&&!nearest){float shootX=0,shootY=0;bool found=false;if(!GetNativeSourcePlantNodePoint(p,d->kind==4001?"body":"Shoot",shootX,shootY)||!Tumble41SearchSide(p,shootX,shootY,-1,found))return false;
  GetNativePlantData(p)->sourcePlantwalker41.towards=found?0:1;
 }return true;
}
}
bool ReadNativeSourceNightWalker41Graph(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||(d->kind!=4000&&d->kind!=4001))return false;input.attacking=Tumble41Target(p)!=nullptr;return true;}
bool MoveNativeSourceNightWalker41Root(Plant*p,const SourceAttackTimeline41&before,const SourceAttackTimeline41&after,float)
{
 auto*d=GetNativePlantData(p);if(!d||!d->sourcePlantwalker41.ready)return false;const auto kind=d->kind;
 const auto delta=[&](SourceAttackPhase41 phase,uint32_t a,float at,uint32_t b,float bt){return SourceNightWalker41RootAt(kind,phase,b,bt)-SourceNightWalker41RootAt(kind,phase,a,at);};
 double movement=delta(before.phase,before.loops,before.seconds,after.loops,after.seconds);
 if(before.blending){const float weight=(std::min)(1.f,(before.fadeElapsed+after.fadeElapsed)*.5f/before.fadeDuration);movement=delta(before.outgoing,before.outgoingLoops,before.outgoingSeconds,after.outgoingLoops,after.outgoingSeconds)*(1.-weight)+movement*weight;}
 auto&s=d->sourcePlantwalker41;const float previous=s.worldX;
 s.worldX+=float(movement*(kind==4000?1.25:.35)*kFusionBasePixelsX*(s.towards==1?-1:1));
 s.worldY+=p->mBoard->GetPosYBasedOnRow(s.worldX,p->mRow)-p->mBoard->GetPosYBasedOnRow(previous,p->mRow);Tumble41NativePosition(p);return true;
}
bool InitializeNativeSourceNightWalker41(Plant*p)
{
 const auto*old=GetNativePlantData(p);if(!old||(old->kind!=4000&&old->kind!=4001)||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 auto*d=GetNativePlantData(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 d->sourcePlantwalker41={};auto&s=d->sourcePlantwalker41;s.ready=true;s.worldX=x;s.worldY=y;s.column=p->mPlantCol;
 d->sourceAttribute41={true,1,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 (void)RandRangeFloat(.9f,1.1f);const auto*def=FusionFindPlant(d->kind);if(def&&def->attackIntervalSeconds!=0)(void)RandRangeFloat(.2f,.8f);
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->productionTicks=d->pendingProductionTicks=d->waterTargetId=d->waterTargetToken=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;
 (void)Tumble41Terrain(p);return d->kind!=4001||SourceSnowBird4001Initialize41(p);
}
bool UpdateNativeSourceNightWalker41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||(d->kind!=4000&&d->kind!=4001))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner)||!NativeSourceDamage41WorldSupported(owner.board))return true;
 if(owner.kind==4001&&!(owner.board->mMainCounter&1)){if(!SourceSnowBird4001Physics41(p))return true;if(!(p=Tumble41Resolve(owner)))return true;}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 if(owner.kind==4001){if(!SourceSnowBird4001OnUpdate41(p))return true;if(!(p=Tumble41Resolve(owner)))return true;}
 (void)AdvanceNativeAttributeClock41(p,.01f,NightWalker41Attribute);if(!(p=Tumble41Resolve(owner)))return true;
 if(!(owner.board->mMainCounter&1)){if(!NightWalker41Fixed(p))return true;if(!(p=Tumble41Resolve(owner)))return true;}
 (void)AdvanceNativeSourcePlantGraph41(owner,SourceNightWalker41Profile(owner.kind),.01f,false,NightWalker41Event);return true;
}
bool TryNativeSourceLegionDie4000_41(Plant*p,int reason)
{
 if(!NightWalker41Owned(p)||reason!=0||p->mDead||p->mNetGhost||p->mApp->NetIsClient())return false;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 if(nightWalkerBaseDie41&&nightWalkerBaseDie41->board==owner.board&&nightWalkerBaseDie41->fullUid==owner.fullUid&&nightWalkerBaseDie41->instanceToken==owner.instanceToken&&nightWalkerBaseDie41->lifetimeSerial==owner.lifetimeSerial)return false;
 auto*d=GetNativePlantData(p);if(!d->sourcePlantwalker41.ready)return false;
 if(!d->sourcePlantwalker41.dying){d->sourcePlantwalker41.dying=true;d->sourcePlantwalker41.towards=0;d->sourceAttack41.timeline.shootQueued=true;}
 p->mPlantHealth=1;return true;
}
bool GetNativeSourceNightWalker41Pose(const Plant*p,const char*&state,float&seconds,const char*&previous,float&outSeconds,float&weight)
{
 const auto*d=GetNativePlantData(p);if(!d||(d->kind!=4000&&d->kind!=4001)||!SourceNightWalker41AttackValid(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 const auto&profile=SourceNightWalker41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float clock,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=s.speed*(s.speedParameter?d->animationSpeed:1.f);time=float((double(loops)*s.duration+clock)/rate);};
 sample(t.phase,t.loops,t.seconds,state,seconds);previous=nullptr;outSeconds=0;weight=1;
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,previous,outSeconds);weight=t.fadeElapsed/t.fadeDuration;}return true;
}
