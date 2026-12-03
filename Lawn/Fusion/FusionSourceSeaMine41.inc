// Source SeaMine1339/1340: one inherited flashTime is deliberately stepped
// twice, with a separate comparison between the increments. Grow is an actual
// root Transform write, so collider queries and presentation sample it together.
namespace {
bool SeaMine41GrowAttribute(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);auto&s=d->sourceSeaMine41;
 if(s.grow>=2)return true;
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,RandRangeFloat(29.f,31.f),next))return false;
 d->sourceAttribute41=next;++s.grow;
 LawnNet::NetPlaySourceSound284(key.app,56,.5f,1.f);
 // The coroutine executes its first non-yielding scale addition immediately.
 const float target=s.grow==1?.2f:.25f;if(s.rootScale<target)s.rootScale+=.01f*.2f;
 return true;
}
bool SeaMine41Initialize(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceSeaMine41;
 (void)RandRangeFloat(14.f,16.f); // Actual first Awake draw is overwritten.
 d->sourceAttribute41={true,RandRangeFloat(29.f,31.f),-1.f,0.f,false,0};
 d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;
 d->productionTicks=d->pendingProductionTicks=0;d->shootSeconds=-1;d->idleSeconds=0;d->damageStage=0;
 s={true,0,.15f,2.f,2.f};
 p->mState=STATE_POTATO_ARMED;p->mStateCountdown=p->mDoSpecialCountdown=0;
 p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool SeaMine41NearestInterval(Plant*p,float&interval)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 float nearest=(std::numeric_limits<float>::max)();Zombie*selected=nullptr;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)==1)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;if(zx<x)continue;
  const float dx=(zx-x)/float(kFusionBasePixelsX),dy=(zy-y)/float(GetNativeFusionPixelsY(p->mBoard));
  const float distance=std::sqrt(dx*dx+dy*dy);if(distance<nearest){nearest=distance;selected=z;}
 }
 interval=6.f;if(selected){float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(selected,"",zx,zy))return false;
  const float delta=(zx-x)/float(kFusionBasePixelsX);interval=delta>6.f?6.f:delta<1.f?.2f:delta*.5f;}
 return true;
}
bool SeaMine41Contact(Plant*p,bool&hit)
{
 hit=false;std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||
     !SourceMine41TriggerTarget(GetNativeFusionZombieStatus(z),z->mRow==p->mRow,z->mMindControlled,d->beforeDying))continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t count=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled))return false;if(!enabled||count<3)continue;
  for(const auto&box:boxes)if(box.enabled&&box.nodeActive){std::array<MiasmaPoint41,4>mine;
   for(unsigned i=0;i<4;++i)mine[i]={box.corners[i][0],box.corners[i][1]};
   if(SourceMine41PolygonsTouch(mine,{polygon.data(),count})){hit=true;return true;}}
 }return true;
}
bool SeaMine41Explode(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const auto*d=GetNativePlantData(p);if(!d->sourceSeaMine41.ready)return false;
 const int stage=d->sourceSeaMine41.grow,raw=stage?d->sourceAttack41.damage:d->sourceAttack41.damage/2;
 const float radius=stage==2?2.f:1.f;const int rows=stage==2?1:0,row=p->mRow;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||
  !CanApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,key.kind,radius,rows))return false;
 World world(key.board);p->Die(0);if(!world.Same())return true;
 return ApplyNativeSourcePotatoArea41(key.board,x,y,row,raw,key.kind,nullptr,radius,nullptr,rows);
}
bool SeaMine41Update(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);if(!d->sourceSeaMine41.ready)return true;
 // A previously yielded Grow resumes once; a newly started coroutine has
 // already executed its first step in the attribute callback below.
 auto&s=d->sourceSeaMine41;const float target=s.grow==1?.2f:s.grow==2?.25f:.15f;
 if(s.rootScale<target)s.rootScale+=.01f*.2f;
 (void)AdvanceNativeAttributeClock41(p,.01f,SeaMine41GrowAttribute);
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 // TriggerStay is a Physics callback; stopping the main Animator does not
 // disarm this already armed mine or stop its independently yielded growth.
 if(!d->sourceMineExploded41&&!(p->mBoard->mMainCounter&1)){bool touch=false;if(SeaMine41Contact(p,touch)&&touch){d->sourceMineExploded41=true;(void)SeaMine41Explode(p);return true;}}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 d->idleSeconds+=.01f*d->animationSpeed;
 if(d->shootSeconds>=0){d->shootSeconds+=.01f;if(d->shootSeconds>=.1f)d->shootSeconds=-1;}
 auto&current=d->sourceSeaMine41;float interval=0;if(!SeaMine41NearestInterval(p,interval))return true;
 current.flashInterval=interval;
 current.flashTime+=.01f;
 if(current.flashTime>current.flashInterval)current.flashTime=0; // Parent OnFlash: absent "flash" state, no actor effect.
 current.flashTime+=.01f;
 if(current.flashTime>current.flashInterval){current.flashTime=0;d->shootSeconds=0;}
 return true;
}
}
bool CrashedNativeSourceSeaMine41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!SourceSeaMine41Kind(d->kind)||!FusionUsesSource41Plant(d->kind))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;
 (void)SeaMine41Explode(p);return true;
}
