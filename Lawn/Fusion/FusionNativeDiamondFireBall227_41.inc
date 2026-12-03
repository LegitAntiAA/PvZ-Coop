// ZombieBall728EC0/7295E0/729610/7292A0/729190, exact plant59 branch.
namespace DiamondFireBall227Native41 {
struct Key {
 LawnApp* app;Board* board;uint64_t serial;uint32_t epoch,uid,token;uint16_t net;
 explicit Key(Projectile*p):app(p->mApp),board(p->mBoard),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),token(GetNativeSourceObstacle313(p)->instanceToken),net(p->mNetId){}
 Projectile* Get()const{if(!app||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return nullptr;const auto*c=GetNativeContext(board);if(!c||c->epoch!=epoch||c->adventureTeardown)return nullptr;auto*p=board->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeSourceObstacle313(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->instanceToken==token&&d->zombieBallPlant41?p:nullptr;}
};
FusionSourceObstacle313Spawn Request(int row,float x,float y){
 FusionSourceObstacle313Spawn s;s.kind=FusionSourceObstacle313Kind::MachineBall;s.row=row;s.centerX=x;s.centerY=y;s.groundY=y;s.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0);s.zombieBallPlant41=true;s.zombieBallDamage41=40;return s;
}
}
bool CanCreateNativeSourceDiamondFireBall227_41(Board*b,int row,float x,float y)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&FusionUsesSource41Plant(227)&&NativeSourceDamage41WorldSupported(b)&&LawnNet::NetSourceSound284Ready(b->mApp,59)&&LawnNet::NetSourceSound284Ready(b->mApp,60)&&CanSpawnNativeSourceObstacle313(b,DiamondFireBall227Native41::Request(row,x,y));}
Projectile* CreateNativeSourceDiamondFireBall227_41(Board*b,int row,float x,float y)
{return CanCreateNativeSourceDiamondFireBall227_41(b,row,x,y)?SpawnNativeSourceObstacle313(b,DiamondFireBall227Native41::Request(row,x,y)):nullptr;}
bool StepNativeSourceDiamondFireBall227_41(Projectile*p,NativeSourceObstacle313Data&d)
{
 using namespace DiamondFireBall227Native41;const Key key(p);
 if(d.zombieBallStartPending41){d.zombieBallStartPending41=false;p->mVelX=float(kFusionBasePixelsX)*.01f;} // Start sets Vx=1 after plant=true.
 // Update creates a real FireOcean106 immediately, then every1.5s. It has its
 // own Board lifetime, source damage40, row and untouched constructor report0.
 const float timer=d.zombieBallTimer41-.01f;
 if(timer<=0){
  if(!p->mBoard->mProjectiles.mBlock||p->mBoard->mProjectiles.mSize>=p->mBoard->mProjectiles.mMaxSize)return false;
  d.zombieBallTimer41=1.5f;
  if(!CreateNativeSourceFireOcean41(p->mBoard,p->mRow,p->mPosX+20,p->mPosY+20,d.zombieBallDamage41,0,0))return false;
  p=key.Get();if(!p)return true;
 }else d.zombieBallTimer41=timer;
 auto*current=EditNativeSourceObstacle313(p);if(!current)return false;
 float sx=0,sy=0;if(!Point(p,sx,sy))return false;
 const float vx=p->mVelX/(float(kFusionBasePixelsX)*.01f);
 // plant=true skips both ordinary deceleration branches, including roof slope.
 const bool slope=p->mBoard->StageHasRoof()&&sx<1.5f;const float vy=slope?.22f*vx:0;
 auto*r=Clock(p,*current);if(!r||r->mDead||r->mFrameCount<=0)return false;
 const float speed=-vx*.5f;r->mAnimRate=speed*.3f*r->mFrameCount;r->mLastFrameTime=r->mAnimTime;
 const double phase=double(r->mAnimTime)+double(speed)*.003;const int loops=int(std::floor(phase));r->mAnimTime=float(phase-loops);r->mLoopCount+=loops;
 p->mVelY=-vy*float(GetNativeFusionPixelsY(p->mBoard))*.01f;
 if(!Place(p,sx+vx*.01f,sy+vy*.01f))return false;
 // Board.SetBoundaries47C5C0 writes boardMaxX=lastColumnX+2.35 and
 // boardMinX=-10. NativeSourceBounds313's high is the DIFFERENT zombieMaxX.
 const float high=-4.8f+float(p->mBoard->GetColumnCount()-1)*1.35f+2.35f;
 if(sx+vx*.01f>high+2||sx+vx*.01f< -12.f)return DieBall(p,*current);
 if(p->mBoard->mMainCounter&1)return true; // Actual Unity trigger contacts at50Hz.
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceObstacle313Box(p,box))return false;
 std::vector<NativeSourceObstacle313Contact> hits;
 if(box.enabled&&box.nodeActive){
  // This real root Box61 has identity rotation; the sampled AABB is its exact
  // rectangle, not a stand-in for an arbitrary rotated source collider.
  const float x=p->mPosX+20,y=p->mPosY+20;
  const GeneratedKernel41Rect area={x+60*box.aabb[0],y-60*box.aabb[3],x+60*box.aabb[2],y-60*box.aabb[1]};
  std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
  auto*c=GetNativeContext(p->mBoard);if(!c||!c->zombieVisuals)return false;
  for(auto id:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(id);if(!z||z->mDead||z->mMindControlled||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
   std::array<MiasmaPoint41,8> polygon{};uint8_t count=0;bool enabled=false;
   if(!c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true))return false;
   if(enabled&&GeneratedKernel41Touches(area,std::span<const MiasmaPoint41>(polygon.data(),count)))hits.push_back({id,2});
  }
 }
 const auto previous=current->entered;current->entered=hits;
 for(const auto&hit:hits){if(std::any_of(previous.begin(),previous.end(),[&](const auto&q){return q.entity==2&&q.generation==hit.generation;}))continue;
  p=key.Get();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(hit.generation);if(!z||z->mDead||z->mMindControlled||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target)||!CanSetNativeSourceJalaed41(z)||!CanApplyNativeSourceTypedDamage41(z,1,40,-1,false))return false;
  // OnTriggerEnter plant branch: virtual SetJalaed FIRST, then type1/rawdmg.
  if(!SetNativeSourceJalaedAllocated41(target))return false;if(!key.Get())return true;
  z=ResolveNativePoisonRecipient41(target);if(z&&!ApplyNativeSourceTypedDamage41(z,1,40,-1,false))return false;
  if(!key.Get())return true;
 }
 return true;
}
