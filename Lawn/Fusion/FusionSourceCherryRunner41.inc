// Included in the native FireAction unit. Source222/1179 share one actual class.
bool IsNativeSourceCherryRunner41(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceCherryRunner41Kind(d->kind)&&Profile(p);}
bool NativeSourcePlantListed41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!p||!d||!FusionUsesSource41Plant(d->kind))return true;
 if(NativeSourcePuffChomper1459Started41(p))return false;
 if(NativeSourcePlantwalker41Moving(p))return false; // Actual shared AttributeEvent RemoveFromList.
 if(d->kind==1293)return !NativeSourceSeaNut1293Rolling41(p);
 if(d->kind==1471)return d->batchMode==0; // Actual BindHost removes this allocation from source lists/grid once.
 if(IsNativeSourceCherryRunner41(p))return p->mState!=STATE_DOINGSPECIAL;
 // Actual base Squash.AnimMove removes itself before adopting target.row.
 if(FindSourceSquash41Profile(d->kind))return p->mState!=STATE_SQUASH_RISING&&p->mState!=STATE_SQUASH_FALLING&&p->mState!=STATE_SQUASH_DONE_FALLING;
 return true;
}
namespace {
bool InitializeSourceCherryRunner41(Plant*p)
{
 if(!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!LawnNet::NetSourceSound284Ready(p->mApp,39)||
    !InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;
 auto*d=GetNativePlantData(p);SourceAttributeClock41 initial;initial.ready=true;SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(initial,1.f,next))return false;
 d->sourceAttribute41=next;d->sourceAttributeCount41=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;
 p->mTargetX=p->mX;p->mTargetY=p->mY;
 LawnNet::NetPlaySourceSound284(p->mApp,39,.5f,1.f);return true;
}
bool SourceCherryRunnerAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 // Actual status12/RemoveFromList/freeMoving=false. Native grid queries use
 // NativeFireActionUntargetable while the actor retains its update/snapshot.
 p->mState=STATE_DOINGSPECIAL;p->mTargetX=p->mX;p->mTargetY=p->mY;p->mLaunchCounter=0;
 p->mDisappearCountdown=2000;return true;
}
bool SourceCherryRunnerTarget41(const Plant*p,const Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);
 return z&&!z->mDead&&d&&z->mRow==p->mRow&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&
  SourceGloomStatus41(GetNativeFusionZombieStatus(z),z->mMindControlled,true)&&!SourceCherryRunner41Excluded(d->kind);
}
struct SourceCherryRunnerVictim41 {uint32_t uid,token;uint16_t id,kind;};
Zombie* ResolveSourceCherryRunnerVictim41(const NativePlant41Key&key,const SourceCherryRunnerVictim41&v)
{
 const auto*c=key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;
 if(!c||c->epoch!=key.epoch)return nullptr;
 auto*z=key.board->mZombies.DataArrayTryToGet(v.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&!z->mDead&&z->mNetId==v.id&&d&&d->instanceToken==v.token&&d->kind==v.kind?z:nullptr;
}
bool SourceCherryRunnerTouches41(const std::vector<FusionAnimationBoxCollider303>&boxes,const Zombie*z,bool&hit)
{
 std::array<MiasmaPoint41,8> points;uint8_t count=0;bool active=false;hit=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,count,active))return false;if(!active)return true;
 for(const auto&box:boxes){std::array<MiasmaPoint41,4> corners;
  for(unsigned i=0;i<4;++i)corners[i]={box.corners[i][0],box.corners[i][1]};
  if(SourceMine41PolygonsTouch(corners,{points.data(),count})){hit=true;break;}
 }return true;
}
bool UpdateSourceCherryRunner41(Plant*p)
{
 if(!IsNativeSourceCherryRunner41(p))return false;
 if(!Playing(p)||p->mDead||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 // Plant.Update executes the actual AttributeEvent before derived movement.
 if(!NativePlantDisabled363(p))(void)AdvanceNativeAttributeClock41(p,.01f,SourceCherryRunnerAttribute41);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;
 if(p->mState==STATE_DOINGSPECIAL){
  ++p->mLaunchCounter;p->mX=p->mTargetX+int(double(p->mLaunchCounter)*.1*PX);
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
  const float start=x-float(p->mX-p->mTargetX);
  // Source GetLandY/AdjustPositionY. Aggregate native origins retain the
  // fractional movement across100Hz ticks, including the native roof slope.
  p->mY=p->mTargetY+int(key.board->GetPosYBasedOnRow(x,p->mRow)-key.board->GetPosYBasedOnRow(start,p->mRow));
 }
 float rootX=0,rootY=0;if(!GetNativeSourcePlantNodePoint(p,"",rootX,rootY))return true;
 // Awake's vision is Board.plantMaxVisionX: final cell sourceX+2.35.
 const double edge=key.board->GetCellCenterX(key.board->GetColumnCount()-1,p->mRow)+2.35*PX;
 if(rootX>edge){p->Die(0);return true;}
 // Actual OnTriggerStay2D also runs during the initial one-second wait.
 if(key.board->mMainCounter&1)return true;
 std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return true;
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return true;
 std::vector<SourceCherryRunnerVictim41> contacts;Zombie*z=nullptr;
 while(key.board->IterateZombies(z))if(SourceCherryRunnerTarget41(p,z)){
  bool hit=false;if(!SourceCherryRunnerTouches41(boxes,z,hit))return true;if(!hit)continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||!CanApplyNativeSourceCherry269ExplosionAt(key.board,x,y,p->mRow,2,key.kind,raw))return true;
  const auto*d=GetNativeSourceZombieData(z);
  if(d->kind==48){const int64_t extra=int64_t(raw)*15;if(extra>(std::numeric_limits<int>::max)()||!CanApplyNativeSourceTypedDamage41(z,0,int(extra),key.kind,false))return true;}
  contacts.push_back({key.board->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId,d->kind});
 }
 for(const auto&victim:contacts){
  if(!(p=ResolveNativeAttributePlant41(key)))return true;z=ResolveSourceCherryRunnerVictim41(key,victim);
  if(!z||!SourceCherryRunnerTarget41(p,z))continue;
  // Earlier contact callbacks may move/retire another captured contact.
  boxes.clear();bool hit=false;if(!GetNativeSourcePlantRootBoxes41(p,boxes)||!SourceCherryRunnerTouches41(boxes,z,hit))return true;if(!hit)continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||!GetNativeSourceAttackDamage41(p,raw))return true;
  if(!CanApplyNativeSourceCherry269ExplosionAt(key.board,x,y,p->mRow,2,key.kind,raw))return true;
  (void)ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,p->mRow,2,key.kind,raw);
  if(!(p=ResolveNativeAttributePlant41(key)))return true;
  z=ResolveSourceCherryRunnerVictim41(key,victim);if(!z)continue;
  KnockBack(z,.8); // Actual virtual79, reason2; shared receiver honors RET overrides.
  if(!(p=ResolveNativeAttributePlant41(key)))return true;z=ResolveSourceCherryRunnerVictim41(key,victim);if(!z)continue;
  if(victim.kind==48&&GetNativeSourceAttackDamage41(p,raw)){
   // Source passes this Plant as maker. Its inherited Entity.CanAttack
   // returns true; the actual caller stack supplies DamageType.Normal0.
   const int64_t extra=int64_t(raw)*15;if(extra<=(std::numeric_limits<int>::max)()&&CanApplyNativeSourceTypedDamage41(z,0,int(extra),key.kind,false))
    (void)ApplyNativeSourceTypedDamage41(z,0,int(extra),key.kind,false);
  }
 }
 return true;
}
}
