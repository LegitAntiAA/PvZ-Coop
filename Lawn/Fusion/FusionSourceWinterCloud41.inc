// Actual UltimateWinterCloud ordinary (raised/lianxie false) receiver.
namespace {
struct WinterCloudWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit WinterCloudWorld41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::WinterCloud41?p:nullptr;}
};
Projectile* WinterCloudInstance41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||!GetNativeContext(b))return nullptr;
 Projectile*p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead)if(const auto*s=GetNativeWorldRemainder269AuxState(p);s&&s->family==NativeWorldRemainder269Family::WinterCloud41&&s->instanceToken==b->mProjectiles.DataArrayGetID(p))return p;
 return nullptr;
}
bool UpdateSourceWinterCloud41(Projectile*p)
{
 const WinterCloudWorld41 world(p);auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||!NativeSourceDamage41WorldSupported(world.b))return true;
 auto state=s->winterCloud41;const float py=float(GetNativeFusionPixelsY(world.b));
 // Source Translate(+2*deltaTime,0,0), independently of any source plant.
 Position(p,p->mPosX+20+float(.02f*kFusionBasePixelsX),p->mPosY+20);
 const float sourceX=float((p->mPosX+20-world.b->GetCellCenterX(0,0))/kFusionBasePixelsX)-4.8f;
 const float sourceY=float(2.3-(p->mPosY+20-world.b->GridToPixelY(0,0)-50)/py);
 const bool destroyed=sourceX>16.f;
 state.shootTimer-=.01f;
 const bool shoot=state.shootTimer<=0.f;if(shoot)state.shootTimer=.5f;
 s=EditNativeWorldRemainder269AuxState(p);s->winterCloud41=state;
 // Unity queues Destroy before continuing this Update. Its last out-of-field
 // candidate X draws still occur, although none can produce a valid rain drop.
 if(destroyed)p->Die();if(!shoot||!world.Same())return true;
 const int columns=world.b->GetColumnCount(),rows=GetNativeFusionRowCount(world.b),density=SourceWinterCloud41Density(columns,state.status);
 if(density<1)return true;const float first=-4.8f,last=-4.8f+float(columns-1)*1.35f;
 for(int i=0;i<density*rows;++i){if(!world.Same())return true;
  const int row=i/density;const float rainX=sourceX+RandRangeFloat(first,last)+2.f;
  // Source ValueBetween has strict lower/inclusive upper bounds and checks
  // rainX-2, not the final spawn X. Rejected candidates draw nothing else.
  if(!(first<rainX-2.f&&rainX-2.f<=last))continue;
  const float rainY=sourceY+float(rows-row)*RandRangeFloat(1.f,3.f);
  const int vx=RandRangeInt(2,2); // Unity Range(2,3) exclusive maximum, still a draw.
  const float gravity=9.81f*RandRangeFloat(.9f,1.1f),scale=.4f*RandRangeFloat(.4f,.8f);
  if(destroyed)continue;
  FusionLobberLaunch launch;launch.spawn={BoardX(world.b,rainX),BoardY(world.b,rainY)};launch.velocityX=float(vx*.01f*kFusionBasePixelsX);launch.velocityY=0;launch.accelerationY=float(gravity*.0001f*py);
  const float baseline=float(world.b->GetPosYBasedOnRow(float(launch.spawn.x),row)+50);
  // InitData/factory is real176, report defaults-1, no parent. Scale and
  // melonSputter are committed before Prepare/Attach, never client-derived.
  (void)EmitNativeSourceWinterMelon176_41(world.b,row,baseline,launch,300,-1,scale,state.melonSputter,nullptr);
 }
 return true;
}
}
bool HasNativeSourceWinterCloud41(const Board*b)
{return WinterCloudInstance41(const_cast<Board*>(b))!=nullptr;}
bool CanSetNativeSourceWinterCloud41(Board*b)
{
 return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b)&&
  GetNativeContext(b)&&!GetNativeContext(b)->adventureTeardown&&(WinterCloudInstance41(b)||b->mProjectiles.mSize<b->mProjectiles.mMaxSize)&&
  SourceWinterCloud41Density(b->GetColumnCount(),35)>0&&EnsureNativeProjectileVisuals(b,176)&&EnsureNativeLobberEffect41(b,56);
}
Projectile* SetNativeSourceWinterCloud41(const NativePlant41Key&owner,bool sputter,uint8_t status)
{
 NativePlant41Facts facts;if(owner.kind!=957||status<35||status>37||!TryReadNativePlant41(owner,facts)||!CanSetNativeSourceWinterCloud41(owner.board))return nullptr;
 auto*b=owner.board;
 if(auto*p=WinterCloudInstance41(b)){
  // Actual SetCloud(existing) changes only position. The caller then writes
  // theStatus; neither shootTimer nor existing melonSputter is refreshed.
  Position(p,BoardX(b,-20.f),BoardY(b,4.5f));EditNativeWorldRemainder269AuxState(p)->winterCloud41.status=status;return p;
 }
 auto*p=CreateNativeAuxiliary269Continuation41(owner,GetNativeFusionRowCount(b)/2,BoardX(b,-16.f),BoardY(b,4.5f));if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::WinterCloud41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->winterCloud41={true,sputter,status,0.f};return p;
}
