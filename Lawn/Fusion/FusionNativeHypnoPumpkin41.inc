// Actual HypnoPumpkin1205 / UltimateHypnoPumpkin967. Included by NativeDefender.
namespace {
bool HypnoPumpkin41Owned(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceHypnoPumpkin41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool HypnoPumpkin41World(const NativePlant41Key& key)
{
 if(!key.app||key.app->mBoard!=key.board||key.app->NetIsClient()||!key.lifetimeSerial||
    GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return false;
 const auto*c=GetNativeContext(key.board);return c&&c->epoch==key.epoch&&!c->adventureTeardown;
}
Plant* HypnoPumpkin41Allocated(const NativePlant41Key& key)
{NativePlant41Facts facts;return HypnoPumpkin41World(key)&&TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
bool HypnoPumpkin41Authority(Plant*p,NativePlant41Key& key)
{return HypnoPumpkin41Owned(p)&&p->mApp&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard)&&TryBindNativePlant41(p,key)&&HypnoPumpkin41World(key);}
struct HypnoPumpkin41ZombieRef {uint32_t uid=0,token=0;uint16_t id=0,kind=0xffff;};
HypnoPumpkin41ZombieRef HypnoPumpkin41Capture(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&d?HypnoPumpkin41ZombieRef{z->mBoard->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId,d->kind}:HypnoPumpkin41ZombieRef{};}
Zombie* HypnoPumpkin41Resolve(const NativePlant41Key& key,const HypnoPumpkin41ZombieRef& ref)
{
 if(!HypnoPumpkin41World(key)||!ref.uid||!ref.token)return nullptr;
 auto*z=key.board->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&z->mApp==key.app&&z->mBoard==key.board&&!z->mNetGhost&&z->mNetId==ref.id&&d&&
  d->instanceToken==ref.token&&d->kind==ref.kind?z:nullptr;
}
Zombie* HypnoPumpkin41Target(const NativePlant41Key& key)
{
 auto*p=HypnoPumpkin41Allocated(key);const auto*d=GetNativePlantData(p);if(!d||!d->waterTargetId||!d->waterTargetToken)return nullptr;
 auto*z=key.board->mZombies.DataArrayTryToGet(uint32_t(p->mTargetZombieID));const auto*s=GetNativeSourceZombieData(z);
 // The field's Unity !=null test is independent of HP, beforeDying and col.
 return z&&z->mApp==key.app&&z->mBoard==key.board&&!z->mNetGhost&&!z->mDead&&z->mNetId==d->waterTargetId&&s&&s->instanceToken==d->waterTargetToken?z:nullptr;
}
void HypnoPumpkin41Clear(Plant*p)
{auto*d=GetNativePlantData(p);if(!d)return;d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;}
bool HypnoPumpkin41Circle(const NativePlant41Key& key,float x,float y,float radius,MiasmaSourceLayer41 layer,
 std::vector<HypnoPumpkin41ZombieRef>& output)
{
 if(!HypnoPumpkin41World(key)||!std::isfinite(x)||!std::isfinite(y))return false;
 const auto*c=GetNativeContext(key.board);if(!c||!c->zombieVisuals)return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 std::vector<HypnoPumpkin41ZombieRef> result;
 for(auto uid:order){
  auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||z->mDead||z->mNetGhost||d->collisionLayer41!=layer)continue;
  std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true))return false;
  if(!enabled)continue;
  for(unsigned i=0;i<count;++i)polygon[i]={(polygon[i].x-x)/float(kFusionBasePixelsX),-(polygon[i].y-y)/float(GetNativeFusionPixelsY(key.board))};
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,radius,std::span(polygon.data(),count),hit))return false;
  if(hit)result.push_back(HypnoPumpkin41Capture(z));
 }
 output=std::move(result);return true;
}
bool HypnoPumpkin41Fixed(const NativePlant41Key& key)
{
 auto*p=HypnoPumpkin41Allocated(key);if(!p)return true;
 float ownerX=0,ownerY=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",ownerX,ownerY))return false;
 if(auto*z=HypnoPumpkin41Target(key);z&&z->mRow==p->mRow){
  float x=0,y=0,delta=0;
  if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||!QueryNativeSourceAnimatorRootX41(z,delta))return false;
  if(std::abs((x-ownerX)/float(kFusionBasePixelsX))<std::abs(delta)+.5f)return true;
 }
 HypnoPumpkin41Clear(p);
 std::vector<HypnoPumpkin41ZombieRef> overlaps;
 if(!HypnoPumpkin41Circle(key,ownerX+.3f*float(kFusionBasePixelsX),ownerY,.2f,MiasmaSourceLayer41::Plant,overlaps))return false;
 // Existing native physics uses stable birth order. Preserve the source's
 // LAST eligible result; no nearest/health priority or Unity Z-order claim.
 for(const auto& ref:overlaps){
  auto*z=HypnoPumpkin41Resolve(key,ref);p=HypnoPumpkin41Allocated(key);if(!p)return true;
  if(!z||z->mDead||GetNativeFusionZombieStatus(z)==10||!z->mMindControlled||z->mRow!=p->mRow||SourceHypnoPumpkin41Boss(ref.kind))continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  if(std::abs((x-ownerX)/float(kFusionBasePixelsX))>=.5f)continue;
  auto*d=GetNativePlantData(p);d->waterTargetId=z->mNetId;d->waterTargetToken=ref.token;p->mTargetZombieID=ZombieID(ref.uid);
 }
 return true;
}
bool HypnoPumpkin41Pin(const NativePlant41Key& key)
{
 auto*p=HypnoPumpkin41Allocated(key);auto*z=HypnoPumpkin41Target(key);if(!p||!z)return true;
 float x=0,y=0,ownerX=0,ownerY=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",ownerX,ownerY)||!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 const float dx=ownerX+.3f*float(kFusionBasePixelsX)-x;if(!std::isfinite(z->mPosX+dx))return false;
 z->mPosX+=dx;z->mX=int(z->mPosX);return true; // Actual AdjustPosition keeps target ShadowY.
}
bool HypnoPumpkin41Forward(const NativePlant41Key& key,int raw)
{
 auto*z=HypnoPumpkin41Target(key);if(!z)return true;
 // Actual virtual Zombie.TakeDamage(type0,raw,maker=this,report=-1,fix=false).
 // Shared typed pipeline owns the real MC/armor/death/event behavior.
 return ApplyNativeSourceTypedDamage41(z,0,raw,-1,false);
}
void HypnoPumpkin41Energy(const NativePlant41Key& key,int value)
{
 auto*p=HypnoPumpkin41Allocated(key);auto*d=GetNativePlantData(p);if(!d||key.kind!=967)return;
 d->sourceAttributeCount41=SourceHypnoPumpkin41Energy(d->sourceAttributeCount41,value);
 d->batchMode=d->sourceAttributeCount41<50?4:5; // Actual ordinary GetEnergy; text remains shared presentation debt.
}
bool HypnoPumpkin41Attribute(const NativePlant41Key& key)
{
 auto*p=HypnoPumpkin41Allocated(key);if(!p)return true;
 if(key.kind!=967)return true; // Actual inherited Plant.AttributeEvent is RET; its Awake1 clock stops at0.
 auto*clock=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!clock||!TryAssignSourceAttributeCountdown41(*clock,1.f,next))return false;*clock=next;
 if(auto*z=HypnoPumpkin41Target(key)){
  const int64_t total=int64_t(z->mBodyMaxHealth)+int64_t(z->mHelmMaxHealth);
  const int raw=PlantDamageSourceInt32(float(total)*.1f);
  if(!ApplyNativeSourceTypedDamage41(z,4,raw,-1,false))return false;
  HypnoPumpkin41Energy(key,4); // Allocated owner tail, even after lethal target callback.
 }
 p=HypnoPumpkin41Allocated(key);auto*d=GetNativePlantData(p);if(!d)return true;
 const auto status=d->batchMode;const float adder=SourceHypnoPumpkin41Adder(status);
 HypnoPumpkin41Energy(key,status==4?-1:-2);
 p=HypnoPumpkin41Allocated(key);if(!p)return true;
 std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,p->mPlantCol,p->mRow,cell))return false;
 for(const auto& ref:cell){auto*q=ResolveNativeAttributePlant41(ref);
  if(q&&ref.kind==924&&!ModifyNativeSourcePlantDamage41(q,20,adder,false))return false;
 }
 return true;
}
bool HypnoPumpkin41Pulse(const NativePlant41Key& key,int column,int row,float x,float y,float adder)
{
 std::vector<HypnoPumpkin41ZombieRef> overlaps;
 if(!HypnoPumpkin41Circle(key,x,y,2.f,MiasmaSourceLayer41::Zombie,overlaps))return false;
 for(const auto& ref:overlaps){
  auto*z=HypnoPumpkin41Resolve(key,ref);if(!z||z->mDead||z->mMindControlled||!SourceBamboo41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  z->StartMindControlled(); // Actual virtual SetMindControl(level0); no factory or fake friendly flag.
  z=HypnoPumpkin41Resolve(key,ref);if(!z||z->mDead||!z->mMindControlled)continue;
  // Actual PS99=HypnoEmperorSkinCloud is deferred presentation. Legacy99 is
  // ElectricSplat and must never be substituted for this source callback.
  std::vector<NativePlant41Key> cell;if(!CaptureNativeSourcePlantGridCellOrder41(key.board,column,row,cell))return false;
  for(const auto& recipient:cell){auto*q=ResolveNativeAttributePlant41(recipient);
   if(q&&recipient.kind!=924&&!ModifyTempNativeSourcePlantDamage41(q,20,adder,1.f,true))return false;
  }
  if(!HypnoPumpkin41World(key))return true;
 }
 return true;
}
bool HypnoPumpkin41HypnoUpdate(const NativePlant41Key& key)
{
 auto*p=HypnoPumpkin41Allocated(key);auto*d=GetNativePlantData(p);if(!d||d->sourceHypnoPumpkinTimer41<=0)return true;
 d->sourceHypnoPumpkinTimer41-=.01f;if(d->sourceHypnoPumpkinTimer41>0)return true;
 const auto status=d->batchMode;d->sourceHypnoPumpkinTimer41=SourceHypnoPumpkin41Reset(status);
 const float adder=SourceHypnoPumpkin41Adder(status);float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!HypnoPumpkin41Pulse(key,p->mPlantCol,p->mRow,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),adder))return false;
 p=HypnoPumpkin41Allocated(key);if(!p)return true;
 std::vector<Plant*> group;if(!QueryNativeSourceMagnetRecipients41(p,group))return false;
 std::vector<NativePlant41Key> members;
 for(auto*q:group){NativePlant41Key ref;if(TryBindNativePlant41(q,ref))members.push_back(ref);}
 for(const auto& ref:members){
  if(ref.kind!=911&&ref.kind!=922)continue;auto*q=ResolveNativeAttributePlant41(ref);if(!q)continue;
  if(!GetNativeSourcePlantNodePoint(q,"Shadow",x,y)||!HypnoPumpkin41Pulse(key,q->mPlantCol,q->mRow,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),adder))return false;
 }
 return true;
}
bool InitializeHypnoPumpkin41(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d||!SourceHypnoPumpkin41Kind(d->kind))return false;
 HypnoPumpkin41Clear(p);d->sourceAttribute41={true,1.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;
 d->batchMode=d->kind==967?4:0;d->sourceHypnoPumpkinTimer41=d->kind==967?RandRangeFloat(6.f,15.f):0.f;
 d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=0;
 p->mLaunchCounter=p->mLaunchRate=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;p->mState=STATE_READY;
 return InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f);
}
}
bool UpdateNativeSourceHypnoPumpkin41(Plant*p)
{
 if(!HypnoPumpkin41Owned(p))return false;NativePlant41Key key;
 if(!HypnoPumpkin41Authority(p,key)||key.board->mPaused||key.app->mGameScene!=SCENE_PLAYING)return true;
 // Own FixedUpdate follows WallNut.FixedUpdate; neither depends on Active.
 if(!(key.board->mMainCounter&1)&&!HypnoPumpkin41Fixed(key))return true;
 p=HypnoPumpkin41Allocated(key);if(!p||p->mDead)return true;
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep;
 if(active)(void)AdvanceNativeAttributeClock41(p,.01f,HypnoPumpkin41Attribute); // Actual Plant.Update first.
 p=HypnoPumpkin41Allocated(key);if(!p||p->mDead)return true;
 if(!HypnoPumpkin41Pin(key))return true; // Own Update pins even with inactive Animator.
 p=HypnoPumpkin41Allocated(key);if(!p||p->mDead)return true;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){GetNativePlantData(p)->idleSeconds+=.01f;if(key.kind==967)(void)HypnoPumpkin41HypnoUpdate(key);}
 return true;
}
bool PrefixNativeSourceHypnoPumpkinDamage41(Plant*p,int raw)
{
 if(!HypnoPumpkin41Owned(p))return false;NativePlant41Key key;
 if(!HypnoPumpkin41Authority(p,key))return true;
 if(!HypnoPumpkin41Forward(key,raw))return true;
 p=HypnoPumpkin41Allocated(key);return !p||p->mDead;
}
bool InsteadNativeSourceHypnoPumpkinDamage41(Plant*p,int raw)
{
 if(!HypnoPumpkin41Owned(p))return false;NativePlant41Key key;
 if(!HypnoPumpkin41Authority(p,key))return true;
 if(!HypnoPumpkin41Target(key))return false;
 (void)HypnoPumpkin41Forward(key,raw);return true; // Actual own Instead returns true after its virtual hit.
}
void NativeSourceHypnoPumpkinMoved41(Plant*p)
{if(HypnoPumpkin41Owned(p))HypnoPumpkin41Clear(p);}
void NativeSourceHypnoPumpkinDeathMust41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(reason!=7||!d||d->kind!=967||!FusionUsesSource41Plant(967)||p->mNetGhost||!TryBindNativePlant41(p,key)||!HypnoPumpkin41World(key))return;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!HypnoPumpkin41Allocated(key))return;
 (void)CreateNativeDroppedCard269(key.board,924,0,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),true);
}
