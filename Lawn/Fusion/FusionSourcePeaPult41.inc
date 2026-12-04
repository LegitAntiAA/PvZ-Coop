// Own PeaMelon1496/PeaCabbage1499 and inherited real head callbacks.
namespace {
bool PeaPultActive41(Plant*p)
{return IsNativeSourcePeaPult41(p)&&Host(p)&&!p->mDead&&p->mIsOnBoard&&!p->mIsAsleep&&!p->mSquished&&p->mPlantHealth>0&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE&&!NativePlantDisabled363(p)&&Winter957World(p->mBoard);}
Plant*PeaPultResolve41(const NativePlant41Key&key,bool live=true)
{NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||(live&&f.dead))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
Plant*PeaPultPlantRef41(Board*b,FusionWorld269Reference ref,bool live=true)
{Plant*p=nullptr;while(b->mPlants.IterateNext(p)){const auto*d=GetNativePlantData(p);if(p->mNetId==ref.id&&d&&d->instanceToken==ref.token&&(!live||!p->mDead)&&FusionUsesSource41Plant(d->kind))return p;}return nullptr;}
bool PeaPultCanReceive41(Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&d->kind==26&&FusionUsesSource41Plant(26)&&!p->mDead&&p->mIsOnBoard&&p->mPlantHealth>0;}
Plant*PeaPultFindReceiver41(Plant*p)
{for(int col=p->mPlantCol+1;col<p->mBoard->GetColumnCount();++col){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,p->mRow,cell))return nullptr;
 for(const auto&key:cell)if(auto*q=PeaPultResolve41(key);PeaPultCanReceive41(q))return q;}return nullptr;}
bool PeaPultDetect41(Plant*p)
{return Thrower8Enemy41(p,p->mRow)!=nullptr||(GetNativePlantData(p)->kind==1499&&GetNativePlantData(p)->sourcePlantStage41>=15&&PeaPultFindReceiver41(p));}
struct PeaPultSaved41 {NativePlant41Key owner;SourcePlantModifierSnapshot41 dictionaries;SourcePeaPultCarry41 carry;int health=0,shield=0,attribute=0;bool star=false;};
bool PeaPultSave41(Plant*p,PeaPultSaved41&save)
{if(!TryBindNativePlant41(p,save.owner)||!CaptureNativeSourcePlantModifierDictionaries41(p,save.dictionaries))return false;
 const auto*d=GetNativePlantData(p);save.carry=d->sourcePeaPultCarry41;save.health=p->mPlantHealth;save.shield=d->sourceDamage41.shield;save.attribute=d->sourceAttributeCount41;save.star=d->sourceStarUp41;return true;}
bool PeaPultRestore41(Plant*p,const PeaPultSaved41&save,bool loadData)
{if(!p)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);d->sourcePeaPultCarry41=save.carry;d->sourceStarUp41=save.star;
 if(loadData){d->sourcePlantStage41=0;d->sourceAttributeCount41=save.attribute;p->mPlantHealth=save.health;}
 if(!ReplayNativeSourcePlantModifierDictionaries41(p,save.dictionaries))return false;p=PeaPultResolve41(key);if(!p)return true;d=GetNativePlantData(p);
 p->mPlantHealth=(std::min)(save.health,p->mPlantMaxHealth);d->sourceDamage41.shield=save.shield;d->sourceAttack41.countdown=d->sourceAttack41.interval;
 float x=0,y=0;if(GetNativeSourcePlantNodePoint(p,"",x,y))(void)SpawnNativeNpc41Effect(p->mBoard,11,x,y-.5f*GetNativeFusionPixelsY(p->mBoard),p->mRenderOrder+1,true);return true;}
bool PeaPultReceive41(Plant*p)
{if(!PeaPultCanReceive41(p)||!CanCreateNativeSourceFreeSet41(p->mBoard,1499))return false;PeaPultSaved41 save;if(!PeaPultSave41(p,save))return false;const int col=p->mPlantCol,row=p->mRow;
 GetNativePlantData(p)->sourcePeaPultCarry41.dieMeansLose=false;p->Die(3);if(!PeaPultResolve41(save.owner,false))return true;
 auto*q=TryCreateNativeSourceFreeSet41(save.owner.board,col,row,1499);return q&&PeaPultRestore41(q,save,true);}
bool PeaPultHeadImpact41(Plant*p)
{const auto*d=GetNativePlantData(p);if(!IsNativeSourcePeaPult41(p)||!d->sourcePeaPult41.headThrown||p->mDead||!Winter957World(p->mBoard))return true;
 const uint16_t base=d->kind==1499?26:32;if(!CanCreateNativeSourceFreeSet41(p->mBoard,base))return false;PeaPultSaved41 save;if(!PeaPultSave41(p,save))return false;const int col=p->mPlantCol,row=p->mRow;
 GetNativePlantData(p)->sourcePeaPultCarry41.dieMeansLose=false;p->Die(3);if(!PeaPultResolve41(save.owner,false))return true;
 auto*q=TryCreateNativeSourceFreeSet41(save.owner.board,col,row,base);return q&&PeaPultRestore41(q,save,false);}
bool PeaPultHeadLocalScale41(Plant*p,SourcePultSprite41&scale)
{std::array<float,6>body{},head{};if(!GetNativeSourcePlantNodeTransform(p,"Body",body)||!GetNativeSourcePlantNodeTransform(p,"Body/PeaHead",head))return false;
 const float det=body[0]*body[3]-body[1]*body[2];if(!std::isfinite(det)||std::abs(det)<1e-12f)return false;
 const float a=(body[3]*head[0]-body[2]*head[1])/det,b=(-body[1]*head[0]+body[0]*head[1])/det;
 const float c=(body[3]*head[2]-body[2]*head[3])/det,d=(-body[1]*head[2]+body[0]*head[3])/det;
 scale={std::hypot(a,b),std::hypot(c,d),0};return std::isfinite(scale.x)&&std::isfinite(scale.y);}
bool PeaPultPlan41(Plant*p,float x,float y,FusionLobberLaunch&launch,uint32_t&relay)
{NativePlant41Key key;bool redirected=false;if(!Thrower8Relay41(p,p->mRow,x,key,redirected))return false;
 if(redirected){NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||!f.rootBoardPointAvailable)return false;relay=key.fullUid;return TryMakeFusionLobberVelocityLaunch({x,y},{f.rootBoardX,f.rootBoardY-.75*GetNativeFusionPixelsY(p->mBoard)},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(p->mBoard));}
 auto*z=Thrower8Enemy41(p,p->mRow);return z?MakeNativeSourceLobberThrowTo41(p->mBoard,x,y,z,1.5f,launch):TryMakeFusionLobberVelocityLaunch({x,y},{float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)),float(p->mBoard->GridToPixelY(p->mBoard->GetColumnCount()-1,p->mRow)+50)},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(p->mBoard));}
Projectile*PeaPultEmit41(Plant*p,bool head)
{NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return nullptr;auto*d=GetNativePlantData(p);auto&s=d->sourcePeaPult41;
 const uint16_t kind=d->kind==1496?(head?265:264):(head?267:266);const char*node=head?"Body/PeaHead":"Body/PeaHead/Mouth/Shoot";
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,node,x,y))return nullptr;FusionLobberLaunch launch;uint32_t relay=0;
 Plant*receiver=head&&owner.kind==1499?PeaPultFindReceiver41(p):nullptr;float receiverX=0,receiverY=0;
 if(receiver){float tx=0,ty=0;if(!GetNativeSourcePlantNodePoint(receiver,"",tx,ty)||!TryMakeFusionLobberVelocityLaunch({x,y},{tx,ty-.75f*GetNativeFusionPixelsY(p->mBoard)},{},1.5f,nullptr,launch,GetNativeFusionPixelsY(p->mBoard)))return nullptr;receiverX=tx;receiverY=ty-.75f*GetNativeFusionPixelsY(p->mBoard);}
 else if(!PeaPultPlan41(p,x,y,launch,relay))return nullptr;
 if(!head){const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));float tx=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow))+.5f*1.35f*px,ty=float(p->mBoard->GridToPixelY(p->mBoard->GetColumnCount()-1,p->mRow)+50)-.5f*1.67f*py,vx=0,vy=0;
  if(relay){if(auto*q=p->mBoard->mPlants.DataArrayTryToGet(relay))GetNativeSourcePlantNodePoint(q,"",tx,ty);ty-=.75f*py;}
  else if(auto*z=p->mBoard->ZombieTryToGet(p->mTargetZombieID)){if(!GetNativeSourceZombie269NodePoint(z,"",tx,ty))return nullptr;float nativeVx=0,nativeVy=0;if(!QueryNativeSourceZombieKinematics41(z,nativeVx,nativeVy))return nullptr;vx=nativeVx/px;vy=-nativeVy/py;}
  const float time=(std::max)(.3f,((tx-x)/px)/(std::max)(1.f,12.f-vx)),height=(std::max)(.05f,(y-ty)/-py-vy*time);
  launch.spawn={x,y};launch.velocityX=((tx-x)/px/time+vx)*px*.01f;launch.velocityY=0;launch.accelerationY=(height*2.f/(time*time))*py*.0001f;
 }
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;if(head)raw=std::bit_cast<int32_t>(uint32_t(raw)*5u);
 float sx=0,baseline=0;if(!p->GetShadowCenter(sx,baseline))return nullptr;SourcePultSprite41 scale;if(head&&!PeaPultHeadLocalScale41(p,scale))return nullptr;
 auto*q=EmitLobberChild(p->mBoard,p->mRow,baseline,launch,kind,raw,d->sourceMelonSputter41,0,true,owner.kind,p,1,false,0,0,head?&scale:nullptr);if(!q)return nullptr;SourceThrowerChild41Ref child(q);
 if(relay)GetNativeContext(owner.board)->lobberPlantTargets[child.uid]=relay;
 if(receiver){auto*rd=GetNativePlantData(receiver);auto&target=GetNativeProjectileData(q)->sourcePeaPultReceiver267_41;target.plant={receiver->mNetId,rd->instanceToken};target.x=receiverX;target.y=receiverY;target.remaining=1.5f;target.active=true;}
 if((p=PeaPultResolve41(owner))){auto&own=GetNativePlantData(p)->sourcePeaPult41;if(head){own.bouncing=false;own.headThrown=true;}else ++own.airborneShots;LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(3,4)),.5f,1.f);}return child.Get();}
bool PeaPultShoot1_41(Plant*p)
{if(!PeaPultActive41(p))return false;auto*d=GetNativePlantData(p);auto&s=d->sourcePeaPult41;if(s.bouncing||s.headThrown||d->sourcePlantStage41>=15)return true;
 ++d->sourcePlantStage41;s.attackInProgress=s.bouncing=true;s.airborneShots=0;
 if(auto*shell=p->mBoard->GetPumpkinAt(p->mPlantCol,p->mRow);GetNativePlantData(shell)&&GetNativePlantData(shell)->kind==1352){float x=0,y=0,shadowX=0,baseline=0;if(GetNativeSourcePlantNodePoint(p,"Body/PeaHead/Mouth/Shoot",x,y)&&p->GetShadowCenter(shadowX,baseline))(void)Thrower8PumpkinMelon41(p,p->mRow,x,y,baseline,*FindSourceThrowerEmission41(32),d->sourceMelonSputter41);}return true;}
bool PeaPultAnimShoot41(Plant*p)
{if(!PeaPultActive41(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto&parent=GetNativePlantData(p)->sourceAttack41.parent;auto next=parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(next,true,false,false,true,plan)||(plan.event5&&!NativeSourcePlantShootEvent5Bindings41(p->mBoard)))return false;parent=next;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;p=PeaPultResolve41(key);return !p||PeaPultShoot1_41(p);}
bool PeaPultEvent41(Plant*p,FusionSourceGraph313Event event,int32_t)
{auto*d=GetNativePlantData(p);if(!d)return false;auto&s=d->sourcePeaPult41;
 if(event==FusionSourceGraph313Event::PlantAnimShoot41)return PeaPultAnimShoot41(p);
 if(event==FusionSourceGraph313Event::PlantAnimBounceOver41){s.attackInProgress=s.bouncing=false;return true;}
 if(event==FusionSourceGraph313Event::PlantAnimFirePea41){if(PeaPultActive41(p)&&s.bouncing&&!s.headThrown&&s.airborneShots<4)(void)PeaPultEmit41(p,false);return true;}
 if(event==FusionSourceGraph313Event::PlantAnimThrowHead41){if(PeaPultActive41(p)&&!s.headThrown&&d->sourcePlantStage41>=15)(void)PeaPultEmit41(p,true);return true;}return false;}
}
bool IsNativeSourcePeaPult41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourcePeaPult41Kind(d->kind);}
bool CanInvokeNativeSourcePeaPult41(const Plant*p)
{return IsNativeSourcePeaPult41(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready&&SourcePeaPult41AttackValid(GetNativePlantData(p)->kind,GetNativePlantData(p)->sourceAttack41,GetNativePlantData(p)->batchShotCount)&&NativeSourcePlantShootEvent5Bindings41(p->mBoard);}
bool ReadNativeSourcePeaPult41Graph(const Plant*p,FusionSourceGraph313Parameters&)
{return IsNativeSourcePeaPult41(p);}
bool InitializeNativeSourcePeaPult41(Plant*p)
{if(!IsNativeSourcePeaPult41(p)||!Host(p)||!Winter957World(p->mBoard))return false;auto*d=GetNativePlantData(p);const uint16_t first=d->kind==1496?264:266;
 if(!EnsureNativeNpc41Effect(p->mBoard,11)||!LawnNet::NetSourceSound284Ready(p->mApp,3)||!LawnNet::NetSourceSound284Ready(p->mApp,4))return false;
 for(uint16_t kind:{first,uint16_t(first+1)})if(!PrepareNativeGeneratedLobber41(p->mBoard,kind))return false;
 const float origin=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=1.5f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,initial))return false;d=GetNativePlantData(p);d->animationSpeed=origin;d->sourcePeaPult41={};d->sourcePlantStage41=0;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttribute41={};d->sourceAttributeCount41=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 return InitializeNativeSourcePotEffects41(p);}
bool UpdateNativeSourcePeaPult41(Plant*p)
{if(!IsNativeSourcePeaPult41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 if(!StepNativeSourceAttack41(p,.01f,1,false)||!PeaPultActive41(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct&&!PeaPultAnimShoot41(p))return true;p=PeaPultResolve41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);if(!d->sourcePeaPult41.attackInProgress&&!d->sourcePeaPult41.headThrown&&s.countdown<=0&&PeaPultDetect41(p)){
  s.countdown=s.interval;d->sourcePeaPult41.attackInProgress=true;if(d->sourcePlantStage41>=15)s.timeline.shoot2Queued=true;else s.timeline.shootQueued=true;}
 d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(key,*FindSourcePeaPult41Profile(d->kind),.01f,true,PeaPultEvent41);return true;}
bool InvokeNativeSourcePeaPult41(Plant*p,bool anim,Projectile*&out)
{out=nullptr;return anim?PeaPultAnimShoot41(p):PeaPultShoot1_41(p);}
bool GetNativeSourcePeaPult41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{if(!IsNativeSourcePeaPult41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=*FindSourcePeaPult41Profile(d->kind);
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;clock=float((double(loops)*clip.duration+seconds)/d->animationSpeed);};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;}
bool NativeSourcePeaPultBeforeProjectileDie41(Projectile*q)
{const auto*d=GetNativeProjectileData(q);if(!q||q->mDead||!d||!d->sourceRevision41||(d->kind!=265&&d->kind!=267)||!Host(q))return false;
 SourceThrowerChild41Ref ref(q);Plant*parent=PeaPultPlantRef41(q->mBoard,{d->sourceParentId41,d->sourceParentToken41});
 q->mDead=true; // Consume actual OnDeath before any reentrant owner Die3.
 if(IsNativeSourcePeaPult41(parent))(void)PeaPultHeadImpact41(parent);return !ref.Same();}
bool StepNativeSourcePeaPultReceiver267_41(Projectile*q)
{auto*d=GetNativeProjectileData(q);if(!d||!d->sourceRevision41||d->kind!=267)return false;auto&s=d->sourcePeaPultReceiver267_41;if(!Host(q)||q->mDead||!s.active)return false;
 auto*p=PeaPultPlantRef41(q->mBoard,s.plant);if(!PeaPultCanReceive41(p)||p->mRow!=q->mRow){s.active=false;s.plant={};GetNativeContext(q->mBoard)->lobberPlantTargets.erase(q->mBoard->mProjectiles.DataArrayGetID(q));return false;}
 if(!(q->mBoard->mMainCounter&1)){s.remaining-=.02f;if(s.remaining<=0){s.remaining=0;SourceThrowerChild41Ref ref(q);float x=0,y=0;
  if(GetNativeSourcePlantNodePoint(p,"",x,y)){y-=.75f*GetNativeFusionPixelsY(q->mBoard);const float dx=(x-s.x)/kFusionBasePixelsX,dy=(y-s.y)/GetNativeFusionPixelsY(q->mBoard);if(std::hypot(dx,dy)<.25f)(void)PeaPultReceive41(p);}
  if((q=ref.Get()))q->Die();return true;}}
 return true; // Collider disabled during the actual receiver throw.
}

void ProjectNativeSourcePeaPult41Frame(NativeSnapshotFrame&frame)
{for(auto&record:frame.projectiles){auto&d=record.data;if(!d.sourceRevision41||d.kind!=267)continue;auto&s=d.sourcePeaPultReceiver267_41;
 const bool present=std::any_of(frame.plants.begin(),frame.plants.end(),[&](const auto&p){return p.id==s.plant.id&&p.data.instanceToken==s.plant.token&&p.data.kind==26&&FusionUsesSource41Plant(26);});
 if(!present){s.active=false;s.plant={};} // DTO only: never replace the host's retained Unity reference.
}}
