namespace {
bool BloverGatling41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1471&&FusionUsesSource41Plant(1471);}
Plant* BloverGatling41Reference(const NativePlant41Key&key,const FusionWorld269Reference&ref)
{
 if(!ref.id||!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial||
  !GetNativeContext(key.board)||GetNativeContext(key.board)->epoch!=key.epoch)return nullptr;
 Plant*p=nullptr;while(key.board->mPlants.IterateNext(p)){const auto*d=GetNativePlantData(p);
  if(p->mNetId==ref.id&&d&&d->instanceToken==ref.token&&FusionUsesSource41Plant(d->kind))return p;}
 return nullptr;
}
bool BloverGatling41CanFollow(Plant*p)
{const auto*d=GetNativePlantData(p);uint32_t tags=0;return p&&d&&!p->mDead&&p->mPlantHealth>0&&FusionUsesSource41Plant(d->kind)&&
 SourceGatlingBaby1471HostKind41(d->kind)&&TryGetNativeSourcePlantTags41(p,tags)&&!(tags&Source41Generated::Tag41_pumpkinPlant);}
bool BloverGatling41Bind(Plant*p,Plant*host)
{
 NativePlant41Key key;if(!BloverGatling41Plant(p)||p->mDead||!BloverGatling41CanFollow(host)||p->mBoard!=host->mBoard||!TryBindNativePlant41(p,key))return false;
 auto*d=GetNativePlantData(p);const auto*hd=GetNativePlantData(host);auto*prior=BloverGatling41Reference(key,hd->sourceFollowPlant41);
 if(prior&&prior!=p)return false;
 if(auto*old=BloverGatling41Reference(key,d->sourceTargetPlant41)){
  auto*data=GetNativePlantData(old);if(data->sourceFollowPlant41.id==p->mNetId&&data->sourceFollowPlant41.token==d->instanceToken)data->sourceFollowPlant41={};
 }
 if(!d->batchMode){RemoveNativeSourcePlantListOrder41(p);d=GetNativePlantData(p);d->batchMode=1;}
 d->sourceTargetPlant41={host->mNetId,hd->instanceToken};GetNativePlantData(host)->sourceFollowPlant41={p->mNetId,d->instanceToken};
 // Source BindHost writes cell/status after removing actual list/grid links.
 // Native allocation remains on Board and continues its own update/physics.
 p->mPlantCol=host->mPlantCol;p->mRow=host->mRow;return true;
}
void BloverGatling41Search(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*d=GetNativePlantData(p);
 if(BloverGatling41Reference(key,d->sourceTargetPlant41)||p->mDead||d->batchMode)return;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(key.board,plants))return;
 for(const auto&candidate:plants){auto*host=ResolveNativeAttributePlant41(candidate);
  if(!BloverGatling41CanFollow(host))continue;const auto*data=GetNativePlantData(host);
  if(!BloverGatling41Reference(key,data->sourceFollowPlant41)&&BloverGatling41Bind(p,host))break;
 }
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceHostSearch1471_41=3;
}
bool BloverGatling41OnUpdate(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);auto*host=BloverGatling41Reference(key,d->sourceTargetPlant41);
 if(host&&!BloverGatling41CanFollow(host)){p->Die(0);return true;}
 if(!host){if(d->batchMode){p->Die(0);return true;}
  d->sourceHostSearch1471_41-=.01f;if(d->sourceHostSearch1471_41<=0){d->sourceHostSearch1471_41=0;BloverGatling41Search(p);}return true;}
 p->mPlantCol=host->mPlantCol;p->mRow=host->mRow;
 float hx=0,hy=0,x=0,y=0;if(!GetNativeSourcePlantNodePoint(host,"Shadow",hx,hy)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float py=float(GetNativeFusionPixelsY(key.board));const float dx=(hx-.5f*float(kFusionBasePixelsX)-x)/float(kFusionBasePixelsX),dy=(hy+.5f*py-y)/py;
 const float distance=std::sqrt(dx*dx+dy*dy),fraction=distance>.1f?.1f/distance:1.f;
 // Original PvZ Plant positions are integer Board pixels. Project the actual
 // source MoveTowards(10*delta) step onto that native coordinate domain.
 p->mX+=int(std::lround(dx*fraction*float(kFusionBasePixelsX)));p->mY+=int(std::lround(dy*fraction*py));
 if(host->mRenderOrder<(std::numeric_limits<int>::max)())p->mRenderOrder=host->mRenderOrder+1;return true;
}
bool BloverGatling41Bindings(Plant*p)
{float x=0,y=0;return BloverGatling41Plant(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard)&&
 GetNativeSourcePlantNodePoint(p,"paokou3_mid",x,y)&&GetNativeSourcePlantNodePoint(p,"Shadow",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,0);}
bool BloverGatling41Attribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0;int raw=0;
 if(!BloverGatling41Bindings(p)||!GetNativeSourcePlantNodePoint(p,"paokou3_mid",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 for(unsigned i=0;i<3;++i){const float angle=RandRangeFloat(-15,15),speed=RandRangeFloat(12,14),dx=RandRangeFloat(-.1f,.1f),dy=RandRangeFloat(-.1f,.1f);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  (void)SourceGatlingRage41Emit(p,0,raw,x+dx*float(kFusionBasePixelsX),y-dy*float(GetNativeFusionPixelsY(key.board)),speed,angle,16);}
 if(!(p=ResolveNativeAttributePlant41(key)))return true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*d=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,d->sourceGatlingTimer41==0&&!d->batchBagCount?0.f:.02f,next))return false;d->sourceAttribute41=next;return true;
}
bool BloverGatling41Start(Plant*p,float timer)
{return BloverGatling41Bindings(p)&&StartSourceGatling41Core(p,timer,BloverGatling41Attribute);}
Projectile* BloverGatling41Shoot1(Plant*p)
{
 if(!BloverGatling41Bindings(p))return nullptr;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return nullptr;
 const int draw=RandRangeInt(0,99);if(draw<2||GetNativePlantData(p)->batchBagCount){(void)BloverGatling41Start(p,5);return nullptr;}
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"paokou3_mid",x,y)||!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 auto*q=SourceGatlingRage41Emit(p,0,raw,x+.1f*float(kFusionBasePixelsX),y,6,0,0);
 if(key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
}
bool BloverGatling41AnimShoot(Plant*p,Projectile*&returned)
{returned=nullptr;NativePlant41Key key;if(!BloverGatling41Bindings(p)||!TryBindNativePlant41(p,key)||!DispatchNativeSourcePlantOnShoot41(p))return false;
 if((p=ResolveNativeAttributePlant41(key)))returned=BloverGatling41Shoot1(p);return true;}
bool BloverGatling41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;Projectile*q=nullptr;return BloverGatling41AnimShoot(p,q);}
bool InitializeBloverGatling41(Plant*p)
{
 if(!BloverGatling41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(1471);if(!def||!def->hasStats)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 SourcePlantAttack41State state;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,def->damage,def->attackIntervalSeconds,countdown,state))return false;
 state.timeline.ready=true;state.timeline.phase=SourceAttackPhase41::ShooterEmpty;auto next=*d;next.sourceAttack41=std::move(state);
 next.animationSpeed=speed;next.idleSeconds=0;next.shootSeconds=-1;next.damageStage=0;next.batchMode=next.batchBagCount=next.batchShotCount=next.batchRageTicks=next.sourceAttributeCount41=0;
 next.sourceAttribute41={true,0,-1,0,false,0};next.sourceFurnace41={};next.sourceGatlingTimer41=0;next.sourceHostSearch1471_41=0;next.sourceTargetPlant41={};next.sourceFollowPlant41={};
 if(!NativePlantSourceAttack41Valid(next))return false;*d=std::move(next);p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 BloverGatling41Search(p);return true;
}
bool UpdateBloverGatling41(Plant*p)
{
 if(!BloverGatling41Plant(p))return false;if(!Host(p)||p->mDead||!BloverGatling41Bindings(p))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter||!StepNativeSourceAttack41(p,.01f,1,false))return true;
 const bool active=!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p)&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 if(active&&!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!BloverGatling41AnimShoot(p,q))return true;}
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 if(active&&d->sourceGatlingTimer41==0){auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
  // Own UpdateAttackCountDown adds this source expression after base WorkSpeed subtraction.
  if(!BloverGatling41Reference(key,d->sourceTargetPlant41))s.countdown+=.01f*((s.speedAdder+1.f)*.5f);
  if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);if(Shooter33BaseShootable41(p))s.timeline.shootQueued=true;}}
 const auto result=AdvanceNativeAttributeClock41(p,.01f,BloverGatling41Attribute);if(result==NativeAttributeStep41Result::Refused||!(p=ResolveNativeAttributePlant41(key)))return true;
 // Source Plant.PlantUpdate calls OnUpdate even when Active=false. Follow,
 // search and host-loss death must not pause with the attack/Animator gate.
 if(!BloverGatling41OnUpdate(p)||!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 if(active&&d->sourceGatlingTimer41>0&&!d->batchBagCount){d->sourceGatlingTimer41-=.01f;if(d->sourceGatlingTimer41<=0)d->sourceGatlingTimer41=0;}
 if(active){d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,SourceBloverGatling41Profile(),.01f,false,BloverGatling41Event);}return true;
}
}
bool ReadNativeSourceBloverGatling41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!BloverGatling41Plant(p))return false;input.shooting=d->sourceGatlingTimer41>0;return true;}
bool IsNativeSourceBloverGatling41(const Plant*p){return BloverGatling41Plant(p);}
bool UpdateNativeSourceBloverGatling41(Plant*p){return UpdateBloverGatling41(p);}
bool BindNativeSourceBloverGatling41(Plant*p,Plant*host){return BloverGatling41Bindings(p)&&BloverGatling41Bind(p,host);}
void NativeSourceBloverGatling41Removing(Plant*p)
{
 if(!BloverGatling41Plant(p)||!p->mApp||p->mApp->NetIsClient()||p->mNetGhost)return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 auto*d=GetNativePlantData(p);if(auto*host=BloverGatling41Reference(key,d->sourceTargetPlant41)){auto*hd=GetNativePlantData(host);
  if(hd->sourceFollowPlant41.id==p->mNetId&&hd->sourceFollowPlant41.token==d->instanceToken)hd->sourceFollowPlant41={};}
 GetNativePlantData(p)->sourceTargetPlant41={};
}
bool GetNativeSourceBloverGatling41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!BloverGatling41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready&&d->sourceAttack41.policy==SourcePlantAttack41Policy::Unbound){out={};return true;}
 const auto&profile=SourceBloverGatling41Profile();if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;out={};
 if(t.phase!=SourceAttackPhase41::ShooterEmpty){out.state=profile.graph->states[SourcePlantGraph41Index(profile,t.phase)].nativeTrack;out.seconds=t.seconds/d->animationSpeed;}return true;
}
