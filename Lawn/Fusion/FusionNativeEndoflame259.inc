// Actual259 callbacks on the existing Extended347/Graph313 world.
namespace {
bool Endoflame259Current(Board*b,LawnApp*a,uint64_t serial,uint32_t epoch)
{return a->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
bool Endoflame259Fire(Zombie*z,const NativeExtendedZombie313Hooks&h)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"OpenHead/P_2_H4",x,y))return false;
 // Source shoot.Add(x:-.5), world Vector2.left, length7,width4.
 std::vector<NativeExtendedZombie313Ref> hits;if(!h.contacts(z,{x-4.f,y,7,4},hits))return false;
 auto*b=z->mBoard;auto*a=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const int row=z->mRow,raw=GetNativeSourceZombieBiteDamage(z,100);
 for(const auto&ref:hits)if(!ref.zombie)
 {auto*p=b->mPlants.DataArrayTryToGet(ref.localUID);if(!p||p->mDead||p->mRow!=row||!NativeSourcePlantColliderEnabled(p))continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&1u)continue; // Source plantLayer excludes AirPlant.
  ApplyNativeSourcePlantDamage(p,raw,0);if(!Endoflame259Current(b,a,serial,epoch))return true;}
 return true;
}
bool Endoflame259Event(Zombie*z,FusionSourceGraph313Event event,const NativeExtendedZombie313Hooks&h)
{
 if(event==FusionSourceGraph313Event::Shoot){auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v.endoflameFireDelay41=10;h.sound(z,61,.5f);return true;}
 if(event==FusionSourceGraph313Event::Shoot2){h.sound(z,uint16_t(h.randomInt(z->mBoard,59,61)),.5f);return true;}
 return true; // Other source layers carry no gameplay callback.
}
bool UpdateEndoflame259(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 auto*b=z->mBoard;auto*d=GetNativeSourceZombieData(z);auto&v=GetNativeContext(b)->nextZombies343[d->instanceToken];
 if(s.sourceStatus==1)return true;
 if(v.endoflameMorph41>0)v.endoflameMorph41=(std::max)(0.f,v.endoflameMorph41-.01f);
 const bool fireDue=v.endoflameFireDelay41&&!--v.endoflameFireDelay41;
 s.attributeCountdown-=.01f;
 if(s.attributeCountdown<=0)
 {s.attributeCountdown=5.f;if(s.sourceStatus==43)
  {if(!CreateNativeSourceFertilize41(b,float(b->GetCellCenterX(0,0)-kNativeFusionCellPitchX),float(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)+50+(6-GetNativeFusionRowCount(b))*(GetNativeFusionRowCount(b)==6?85:100)),true))return false;
   h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);h.sound(z,66,.5f);}}
 if(s.sourceStatus==0)
 {v.endoflameBud41-=.01f;if(v.endoflameBud41<=0){v.endoflameBud41=15;v.endoflameMorph41=1;s.sourceStatus=43;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Rise);}}
 else if(s.sourceStatus==43)
 {v.endoflameBloom41-=.01f;if(v.endoflameBloom41<=0){v.endoflameBloom41=30;v.endoflameMorph41=1;s.sourceStatus=0;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Fall);}}
 return !fireDue||Endoflame259Fire(z,h);
}
bool Endoflame259Death(Zombie*z)
{
 auto*b=z->mBoard;auto*a=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 std::vector<uint32_t> frozen;GridItem*g=nullptr;while(b->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_FUSION_FREEZED&&g->mFusionFrozen41.fired)frozen.push_back(b->mGridItems.DataArrayGetID(g));
 for(auto id:frozen){if(auto*actual=b->mGridItems.DataArrayTryToGet(id);actual&&!actual->mDead)ThawNativeFrozenPlant41(actual,0);if(!Endoflame259Current(b,a,serial,epoch))return true;}return true;
}
}
bool ApplyNativeSourceEndoflame259Recoil(Zombie*z,int raw)
{
 if(!Host(z)||Kind(z)!=259||raw<0)return false;const float ratio=float(raw)/300.f;
 const float distance=raw<=300?ratio*.02f:.02f+(std::max)(0.f,(std::min)(1.f,std::log(ratio)/std::log(10.f)))*.03f;
 return ApplyNativeSourceRealKnockBack41(z,distance);
}
bool CheckNativeSourceEndoflame259Collision(Projectile*p)
{
 const auto*pd=GetNativeProjectileData(p);if(!p||p->mDead||p->mNetGhost||!pd||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;
 auto*b=p->mBoard;if(!NativeSourceDamage41WorldSupported(b))return false;
 FusionAnimationBoxCollider303 shot;std::array<MiasmaPoint41,4> projectile;
 if(GetNativeSourceProjectileBox41(p,shot)&&shot.enabled&&shot.nodeActive)
  for(unsigned i=0;i<4;++i)projectile[i]={p->mPosX+20+shot.corners[i][0]*float(kFusionBasePixelsX),p->mPosY+p->mPosZ+20-shot.corners[i][1]*float(GetNativeFusionPixelsY(b))};
 else{const auto r=p->GetProjectileRect();projectile={{{float(r.mX),float(r.mY)},{float(r.mX+r.mWidth),float(r.mY)},{float(r.mX+r.mWidth),float(r.mY+r.mHeight)},{float(r.mX),float(r.mY+r.mHeight)}}};}
 Zombie*z=nullptr;while(b->IterateZombies(z))
 {auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(z->mDead||!d||d->kind!=259||!FusionUsesSource41Zombie(259)||!s||s->sourceStatus!=0)continue;
  auto&v=GetNativeContext(b)->nextZombies343[d->instanceToken];if(v.endoflameMorph41>0)continue;
  FusionAnimationBoxCollider303 box;float x=0,y=0;if(!GetNativeSourceZombieBox313(z,box)||!box.enabled||!box.nodeActive||!GetNativeSourceZombie269NodePoint(z,"",x,y))continue;
  std::array<MiasmaPoint41,4> body;for(unsigned i=0;i<4;++i)body[i]={x+60*z->mScaleZombie*box.corners[i][0],y-60*z->mScaleZombie*box.corners[i][1]};
  if(!SourceMine41PolygonsTouch(projectile,body))continue;
  const auto uid=b->mZombies.DataArrayGetID(z);auto*a=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
  p->Die();if(!Endoflame259Current(b,a,serial,epoch))return true;z=b->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d)return true;
  ++d->sourceEndoflameBlocks41;const auto&h=GetNativeExtendedZombie313Hooks();h.sound(z,uint16_t(h.randomInt(b,59,61)),.5f);
  const int threshold=int(std::pow(float(z->mBodyMaxHealth),.33000001311302185f))+50;if(d->sourceEndoflameBlocks41<threshold)return true;
  d->sourceEndoflameBlocks41=0;ApplyNativeSourceRealKnockBack41(z,2.f);
  NativePlantData plant;plant.kind=254;plant.owner=LawnNet::NET_SHARED_OWNER;
  float gx=0,gy=0;if(!NativeSourceGroundAnchor313(z,gx,gy))return true;const int col=(std::max)(0,(std::min)(b->GetColumnCount()-1,b->PixelToGridX(int(gx),int(gy))));
  if(auto*made=TrySpawnNativeFusionPlant(b,col,z->mRow,plant))made->Die(8);
  if(!Endoflame259Current(b,a,serial,epoch))return true;z=b->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)return true;
  BeginNativeSourceGarliced41(z,false);z->TakeBodyDamage(int(float(z->mBodyMaxHealth)*.03f),0U);return true;
 }
 return false;
}
