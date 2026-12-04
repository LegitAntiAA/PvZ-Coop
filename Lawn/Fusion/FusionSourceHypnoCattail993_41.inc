// Own HypnoCattailGirl5DD090 and land leaf. Body remains HELD on the genuine
// Spine4.2 mesh/constraint renderer; these tracks do not claim renderer parity.
namespace HypnoCattail993Native41 {
using Animation=SourceHypnoCattailAnimation41;
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceHypnoCattail993Kind41(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool Playing(const Plant*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&!p->mBoard->mPaused&&p->mApp->mGameScene==SCENE_PLAYING&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Noop(const NativePlant41Key&){return true;}
struct RigStepScope993_41 {NativePlant41Key key;~RigStepScope993_41(){if(auto*p=ResolveNativeAttributePlant41(key))(void)AdvanceNativeSourceHypnoCattailRig993_41(p,.01f);}};
bool World(const NativePlant41Key&k){if(!k.app||k.app->mBoard!=k.board||GetNativeContextLifetimeSerial41(k.board)!=k.lifetimeSerial)return false;const auto*c=GetNativeContext(k.board);return c&&c->epoch==k.epoch&&!c->adventureTeardown;}
void Track(SourceHypnoCattailTrack41&t,Animation next,bool idle=false,float carry=0)
{t.previous=t.animation;t.previousTime=t.time;t.mixTime=carry;t.animation=next;t.time=carry;t.queuedIdle=idle;if(t.previous==Animation::None)t.mixTime=0;}
void Complete(SourceHypnoCattail993State41&s,Animation animation)
{if(animation==Animation::Henshin){s.status=0;s.canExplode=true;}} // Both real TrackEntry.Complete delegates.
void Tracks(SourceHypnoCattail993State41&s,float dt)
{
 for(auto&t:s.tracks){if(t.animation==Animation::None)continue;float remaining=dt*s.spineSpeed;
  for(unsigned split=0;remaining>0&&split<8;++split){const float length=SourceHypnoCattailAnimationLength41(t.animation),oldLength=SourceHypnoCattailAnimationLength41(t.previous);float step=remaining;
   if(t.queuedIdle)step=(std::min)(step,(std::max)(0.f,length-.05f-t.time));
   if(t.previous!=Animation::None){step=(std::min)(step,(std::max)(0.f,.05f-t.mixTime));if(t.previousTime<oldLength)step=(std::min)(step,oldLength-t.previousTime);}
   t.time+=step;if(t.previous!=Animation::None){const float before=t.previousTime;t.previousTime+=step;t.mixTime+=step;if(before<oldLength&&t.previousTime>=oldLength)Complete(s,t.previous);if(t.mixTime>=.05f){t.previous=Animation::None;t.previousTime=t.mixTime=0;}}
   remaining-=step;if(t.queuedIdle&&t.time>=length-.05f)Track(t,Animation::Idle);else if(step==0)break;
  }
 }
}
bool Delay(float milliseconds,float speed,float&seconds)
{const float raw=milliseconds/speed;if(!std::isfinite(raw)||raw<0||double(raw)>=2147483648.)return false;seconds=float(int32_t(raw))*.001f;return true;}
bool BeginShot(Plant*p)
{auto&s=GetNativePlantData(p)->sourceHypnoCattail993_41;Track(s.tracks[0],Animation::Attack,true);float remaining=0;if(!Delay(400,s.spineSpeed,remaining))return false;s.shots.push_back({remaining,0});return true;}
bool PendingShots(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;const size_t count=GetNativePlantData(p)->sourceHypnoCattail993_41.shots.size();
 size_t i=0,left=count;for(;left;--left){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&s=GetNativePlantData(p)->sourceHypnoCattail993_41;if(i>=s.shots.size())return false;s.shots[i].remaining=(std::max)(0.f,s.shots[i].remaining-.01f);if(s.shots[i].remaining>0){++i;continue;}const uint8_t stage=s.shots[i].stage;
  if(stage==1)s.shots.erase(s.shots.begin()+i);else{s.shots[i].stage=1;s.shots[i].remaining=0;}
  Projectile*returned=nullptr;if(stage==0){if(!InvokeNativeSourceHypnoCattail993_41(p,true,returned))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&current=GetNativePlantData(p)->sourceHypnoCattail993_41;float delay=0;if(i>=current.shots.size())return false;if(!Delay(700,current.spineSpeed,delay)){current.shots.erase(current.shots.begin()+i);return false;}current.shots[i].remaining=delay;++i;}
  else if(!InvokeNativeSourceHypnoCattail993Shoot2_41(p,returned))return false;
 }return true;
}
bool Skill(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&s=GetNativePlantData(p)->sourceHypnoCattail993_41;if(!s.skillPending)return true;
 s.skillRemaining=(std::max)(0.f,s.skillRemaining-.01f);if(s.skillRemaining>0)return true;s.skillPending=false;s.canExplode=true;
 const int row=s.targetRow;const float x=s.targetX,y=s.targetY-.5f*float(GetNativeFusionPixelsY(key.board));const float radius=HasNativeTravelAdvanced369(key.board,40)?1.5f:1.f;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;std::vector<NativePoisonRecipient41>hits;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=row||(!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))&&GetNativeFusionZombieStatus(z)!=10))continue;
  std::array<MiasmaPoint41,8>shape;uint8_t count=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,shape,count,enabled)||!enabled||!count)continue;for(unsigned i=0;i<count;++i)shape[i]={(shape[i].x-x)/float(kFusionBasePixelsX),(shape[i].y-y)/float(GetNativeFusionPixelsY(key.board))};bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,radius,{shape.data(),count},hit))return false;
  NativePoisonRecipient41 ref;if(hit&&CaptureNativePoisonRecipient41(z,ref))hits.push_back(ref);}
 for(const auto&ref:hits){if(!World(key))return true;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;(void)ApplyNativeSourceMindControl313(z,0);if(!World(key))return true;z=ResolveNativePoisonRecipient41(ref);if(z&&!SetNativeSourceLoveEffect41(z,true))return false;}
 return true;
}
}
bool IsNativeSourceHypnoCattail993_41(const Plant*p){return HypnoCattail993Native41::Owned(p);}
bool InitializeNativeSourceHypnoCattail993_41(Plant*p)
{
 using namespace HypnoCattail993Native41;if(!Owned(p)||!Playing(p)||!EnsureNativePlantVisuals(p->mBoard,GetNativePlantData(p)->kind)||!EnsureNativeProjectileVisuals(p->mBoard,228)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 // Genuine body capability is deliberately required. The source rig/atlas are
 // retained privately; a preview or another Cattail body cannot satisfy this.
 for(uint16_t sound:{0,1,2,3,4,80,154})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 auto*d=GetNativePlantData(p);const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,300,1.5f,1.5f*RandRangeFloat(.2f,.8f),attack))return false;d->sourceAttack41=std::move(attack);
 auto&s=d->sourceHypnoCattail993_41;s={};s.ready=true;s.status=43;s.tracks[0].animation=Animation::Henshin;s.tracks[0].queuedIdle=true;
 d->animationSpeed=speed;d->sourceAttribute41={true,3,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d)&&AdvanceNativeSourceHypnoCattailRig993_41(p,0);
}
bool InvokeNativeSourceHypnoCattail993_41(Plant*p,bool animShoot,Projectile*&returned)
{
 returned=nullptr;using namespace HypnoCattail993Native41;NativePlant41Key key;if(!Owned(p)||!Playing(p)||!TryBindNativePlant41(p,key))return false;if(animShoot&&!DispatchNativeSourcePlantOnShoot41(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot1",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;returned=CreateNativeSourceHypnoCattail228_41(p,x,y,raw);if(!returned)return false;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1);
 p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=EditNativeAttributeClock41(p);if(key.kind==993&&c&&c->remaining>1)c->remaining-=1;return true;
}
bool InvokeNativeSourceHypnoCattail993Shoot2_41(Plant*p,Projectile*&returned)
{
 returned=nullptr;using namespace HypnoCattail993Native41;NativePlant41Key key;if(!Owned(p)||!Playing(p)||!TryBindNativePlant41(p,key))return false;float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot2",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 returned=CreateNativeSourceHypnoCattail228_41(p,x,y,raw);if(!returned)return false;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=EditNativeAttributeClock41(p);if(key.kind==993&&c&&c->remaining>1)c->remaining-=1;return true;
}
bool CanAimNativeSourceHypnoCattail993_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return IsNativeSourceHypnoCattail993_41(p)&&d&&d->sourceHypnoCattail993_41.ready&&d->sourceHypnoCattail993_41.canExplode&&d->sourceAttribute41.remaining<=0&&p->mBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool AimNativeSourceHypnoCattail993_41(Plant*p,int col,int row)
{
 using namespace HypnoCattail993Native41;if(!CanAimNativeSourceHypnoCattail993_41(p)||!Playing(p)||!p->mBoard->IsValidGridCell(col,row))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!LawnNet::NetSourceSound284Ready(key.app,154))return false;
 auto&s=GetNativePlantData(p)->sourceHypnoCattail993_41;float localX=0,localY=0;const float targetX=key.board->GetCellCenterX(col,row),targetY=NativeSourceLobberShadowY41(key.board,targetX,row);if(!QueryNativeSourceHypnoCattailRigSkillLocal993_41(p,targetX,targetY,localX,localY))return false;float delay=0;if(!Delay(1300,s.spineSpeed,delay))return false;const float cooldown=HasNativeTravelAdvanced369(key.board,40)?25.f:50.f;auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,cooldown,next))return false;*c=next;
 GetNativePlantData(p)->sourceHypnoCattailRig993_41.effectsLocalX=localX;GetNativePlantData(p)->sourceHypnoCattailRig993_41.effectsLocalY=localY;s.targetRow=uint8_t(row);s.targetX=targetX;s.targetY=targetY;s.skillBoneOverride=true;s.skillPending=true;s.skillRemaining=delay;s.canExplode=false;Track(s.tracks[1],Animation::Skill);LawnNet::NetPlaySourceSound284(key.app,154,.5f,1);return true;
}
bool SetNativeSourceHypnoCattailBrightness993_41(Plant*p,float value)
{if(!IsNativeSourceHypnoCattail993_41(p)||!HypnoCattail993Native41::Playing(p)||!std::isfinite(value))return false;GetNativePlantData(p)->sourceHypnoCattail993_41.brightness=value;return true;}
bool UpdateNativeSourceHypnoCattail993_41(Plant*p)
{
 using namespace HypnoCattail993Native41;if(!Owned(p))return false;if(!Playing(p))return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!StepNativeSourceAttack41(p,.01f,1,false))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(!(key.board->mMainCounter&1))GetNativePlantData(p)->sourceHypnoCattail993_41.spineSpeed=GetNativePlantData(p)->animationSpeed;
 RigStepScope993_41 rigStep{key};Tracks(GetNativePlantData(p)->sourceHypnoCattail993_41,.01f);if(!PendingShots(key)||!Skill(key))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 const bool active=NativeSourcePlantActiveOrdinary41(p)&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;if(!active)return true;auto*d=GetNativePlantData(p);
 if(!(key.board->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;if(direct){Projectile*q=nullptr;(void)InvokeNativeSourceHypnoCattail993_41(p,true,q);}p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceHypnoCattail993_41;auto&attack=d->sourceAttack41;attack.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(attack.countdown<0){attack.countdown=attack.interval*RandRangeFloat(.95f,1.05f);if(!s.status&&FindNativeSourceCattail41Target(p)){if(!BeginShot(p))return true;s.idleTimer=0;}if(RandRangeInt(0,1)==0)Track(s.tracks[2],Animation::Two);}
 (void)AdvanceNativeAttributeClock41(p,.01f,Noop);p=ResolveNativeAttributePlant41(key);if(!p)return true;auto&state=GetNativePlantData(p)->sourceHypnoCattail993_41;state.idleTimer+=.01f;if(state.idleTimer>=10){Track(state.tracks[0],RandRangeInt(0,1)==0?Animation::Garden1:Animation::Garden2,true);state.idleTimer=-7;}return true;
}
bool ApplyNativeSourceHypnoCattailCardCooldown5_41(Plant*p)
{if(!IsNativeSourceHypnoCattail993_41(p))return false;auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,5,next))return false;*c=next;return true;}
void NativeSourceHypnoCattail993Death41(Plant*p,int reason)
{
 if(!IsNativeSourceHypnoCattail993_41(p)||p->mNetGhost||p->mApp->NetIsClient())return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;float x=0,y=0;if(reason==7&&!GetNativeSourcePlantNodePoint(p,"",x,y))return;
 if(key.kind==993)NativeSourceCattailGirlParentDie41(p,reason); //994 genuinely skips this parent override.
 if(reason!=7||!HypnoCattail993Native41::World(key))return;auto*card=CreateNativeDroppedCard269(key.board,key.kind==993?994:993,0,x,y,true);if(card)if(auto*d=EditNativeDroppedCard269Data(card))d->sourceHypnoCattailCooldown5_41=true;
}
