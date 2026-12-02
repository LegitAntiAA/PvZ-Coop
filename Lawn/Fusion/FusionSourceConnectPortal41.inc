// Included by FusionNativeWorldRemainder269.cpp in namespace LawnFusion.
namespace {
struct ConnectPortalWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit ConnectPortalWorld41(Board*board):b(board),app(board->mApp),serial(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(0),net(0){}
 explicit ConnectPortalWorld41(Projectile*p):ConnectPortalWorld41(p->mBoard){uid=b->mProjectiles.DataArrayGetID(p);net=p->mNetId;}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile* P()const{if(!Same()||!uid)return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
  return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::ConnectPortal41?p:nullptr;}
};
struct ConnectPortalTarget41 {uint32_t uid,token;uint16_t net;float distance;};
Zombie* ConnectPortalTarget41Get(const ConnectPortalWorld41&w,const ConnectPortalTarget41&r)
{if(!w.Same())return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&z->mNetId==r.net&&d&&d->instanceToken==r.token?z:nullptr;}
float ConnectPortalLandY41(Board*b,float sourceX,int row)
{
 if(b->StageHasRoof()&&sourceX<=1.5f)return 2.3f-float(row)*1.45f+sourceX*.22f-.33f;
 return 2.3f-float(row)*(GetNativeFusionRowCount(b)==6||b->StageHasRoof()?1.45f:1.67f);
}
int ConnectPortalRow41(Board*b,float x,float y)
{
 const float sx=float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8);
 const float sy=float(2.3-(y-b->GridToPixelY(0,0)-50)/GetNativeFusionPixelsY(b));
 if(b->StageHasRoof()){
  if(sx<=1.5f){const float value=sy-sx*.22f-.5f;return value>1.6f?0:int((1.6f-value)/1.4f)+1;}
  return sy>3.7f?0:(std::min)(int((4.f-sy)/1.45f),GetNativeFusionRowCount(b)-1);
 }
 return sy>3.7f?0:(std::min)(int((3.7f-sy)/(GetNativeFusionRowCount(b)==6?1.45f:1.67f)),GetNativeFusionRowCount(b)-1);
}
void ConnectPortalShoot41(SourceConnectPortal41State&s,unsigned portal,int age,float actualInY)
{
 auto&n=s.nodes[portal];if(!n.shotsRemaining||s.balls.size()>=400)return;
 SourceConnectPortal41Ball ball;ball.x=n.x;ball.y=actualInY;ball.portal=uint8_t(portal);
 ball.moveSpeed=RandRangeFloat(8.f,12.f);ball.rotateSpeed=RandRangeFloat(4.f,9.f);
 if(RandRangeInt(0,1)==0)ball.rotateSpeed=-ball.rotateSpeed;
 s.balls.push_back(ball);--n.shotsRemaining;
 // Source Shooting always draws its last wait too, before checking count.
 const float wait=RandRangeFloat(.1f,.2f);n.nextShotAge=n.shotsRemaining?age+int(std::ceil(wait*100.f)):-1;
}
void ConnectPortalAccept41(SourceConnectPortal41State&s,SourceConnectPortal41Ball&ball)
{
 if(s.portalCount==1){ball.y=ball.direction?s.outY:s.inY;return;}
 unsigned next=unsigned(RandRangeInt(0,int(s.portalCount)-2));if(next>=ball.portal)++next;
 ball.portal=uint8_t(next);ball.direction=RandRangeFloat(0.f,1.f)<.5f?1:0;
 ball.x=s.nodes[next].x;ball.y=ball.direction?s.outY:s.inY;
 // Child1 ParticleSystem disable/one-yield/reactivate is a deferred visual
 // tail. The actual Sprite and all movement remain active throughout.
}
bool ConnectPortalFixed41(const ConnectPortalWorld41&w,const SourceConnectPortal41Ball&ball,int damage)
{
 auto*p=w.P();if(!p)return false;const auto*s=GetNativeWorldRemainder269AuxState(p);const auto&cp=s->connectPortal41;
 const float tx=cp.nodes[ball.portal].x,ty=ball.direction?cp.inY:cp.outY;
 float dx=float((tx-ball.x)/kFusionBasePixelsX),dy=float((ty-ball.y)/GetNativeFusionPixelsY(w.b));
 const float length=std::sqrt(dx*dx+dy*dy);if(length>1e-5f){dx=dx/length*.1f;dy=dy/length*.1f;}else dx=dy=0;
 std::vector<ConnectPortalTarget41> targets;Zombie*z=nullptr;
 while(w.b->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(z->mDead||z->mNetGhost||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> shape{};uint8_t count=0;bool active=false;
  const auto*c=GetNativeContext(w.b);if(!c||!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,active,true))return false;if(!active)continue;
  for(unsigned i=0;i<count;++i){shape[i].x=float((shape[i].x-ball.x)/kFusionBasePixelsX);shape[i].y=float((shape[i].y-ball.y)/GetNativeFusionPixelsY(w.b));}
  float distance=2;if(!TrySourceConnectPortal41RayPolygon(dx,dy,{shape.data(),count},distance))return false;if(distance>1)continue;
  // Physics2D.RaycastAll(Zombie) has no team, row or InLandStatus filter.
  if(!CanSetNativeSourcePortaled41(z,1.f)||!CanApplyNativeSourceTypedDamage41(z,5,damage/360,981,false))return false;
  targets.push_back({w.b->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId,distance});
 }
 std::stable_sort(targets.begin(),targets.end(),[](auto a,auto b){return a.distance<b.distance;});
 for(const auto&r:targets){if(!w.P())return false;z=ConnectPortalTarget41Get(w,r);if(!z)continue;
  if(!SetNativeSourcePortaled41(z,1.f))return false;
  if(!w.P())return false;if((z=ConnectPortalTarget41Get(w,r)))if(!ApplyNativeSourceTypedDamage41(z,5,damage/360,981,false))return false;
  if(!w.P())return false;LawnNet::NetPlaySourceSound284(w.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 }
 return true;
}
bool ConnectPortalExpire41(const ConnectPortalWorld41&w)
{
 auto*p=w.P();if(!p)return true;auto*s=EditNativeWorldRemainder269AuxState(p);if(s->impacted)return true;
 const auto state=s->connectPortal41;
 // This variant3 bridge already represents the source caller's sole
 // onZombie SetFreeze10 BEFORE TimeBomb.Charge and Charred. No after hook.
 for(const auto&ball:state.balls)if(!CanApplyNativeSourceCherry269ExplosionAt(w.b,ball.x,ball.y,ConnectPortalRow41(w.b,ball.x,ball.y),3,981,state.damage))return true;
 // Consumed before the first callback. Teardown cancellation simply removes
 // the carrier and never executes this source lifetime continuation.
 s->impacted=true;
 for(const auto&ball:state.balls){if(!w.Same())return true;
  (void)ApplyNativeSourceCherry269ExplosionAt(w.b,ball.x,ball.y,ConnectPortalRow41(w.b,ball.x,ball.y),3,981,state.damage);
 }
 if((p=w.P()))p->Die();return true;
}
bool UpdateSourceConnectPortal41(Projectile*p)
{
 const ConnectPortalWorld41 w(p);auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||!NativeSourceDamage41WorldSupported(w.b))return true;
 if(s->impacted)return true;if(p->mProjectileAge>=s->connectPortal41.expireAge)return ConnectPortalExpire41(w);
 if(!(w.b->mMainCounter&1)){
  // Source main.FixedUpdate walks the real main.balls list in birth order.
  const auto balls=s->connectPortal41.balls;const int damage=s->connectPortal41.damage;
  for(const auto&ball:balls)if(!ConnectPortalFixed41(w,ball,damage))return true;
 }
 if(!(p=w.P()))return true;s=EditNativeWorldRemainder269AuxState(p);auto&cp=s->connectPortal41;
 for(unsigned i=0;i<cp.portalCount;++i)if(cp.nodes[i].shotsRemaining&&p->mProjectileAge>=cp.nodes[i].nextShotAge)ConnectPortalShoot41(cp,i,p->mProjectileAge,cp.inY);
 for(auto&ball:cp.balls){const float tx=cp.nodes[ball.portal].x,ty=ball.direction?cp.inY:cp.outY;
  const float dx=float((tx-ball.x)/kFusionBasePixelsX),dy=float((ty-ball.y)/GetNativeFusionPixelsY(w.b));
  const float length=std::sqrt(dx*dx+dy*dy),step=ball.moveSpeed*.01f;
  if(length==0||length<=step){ball.x=tx;ball.y=ty;}else{ball.x+=float(dx/length*step*kFusionBasePixelsX);ball.y+=float(dy/length*step*GetNativeFusionPixelsY(w.b));}
  ball.angle=std::fmod(ball.angle+ball.rotateSpeed*.01f,2*pi);
  const float rx=float((tx-ball.x)/kFusionBasePixelsX),ry=float((ty-ball.y)/GetNativeFusionPixelsY(w.b));
  if(std::sqrt(rx*rx+ry*ry)<.1f)ConnectPortalAccept41(cp,ball);
 }
 return true;
}
}
namespace {
bool ConnectPortalBirthReady41(Board*b,int count,int shots,int raw)
{
 return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b)&&
  count>=1&&count<=5&&shots>=1&&shots<=80&&raw>=0&&b->mProjectiles.mSize<b->mProjectiles.mMaxSize&&
  LawnNet::NetSourceSound284Ready(b->mApp,95)&&LawnNet::NetSourceSound284Ready(b->mApp,0)&&LawnNet::NetSourceSound284Ready(b->mApp,1)&&LawnNet::NetSourceSound284Ready(b->mApp,2)&&
  EnsureNativeWorldRemainder269AuxVisual(b,NativeWorldRemainder269Family::ConnectPortal41,0)&&EnsureNativeWorldRemainder269AuxVisual(b,NativeWorldRemainder269Family::ConnectPortal41,1);
}
}
bool CanCreateNativeSourceConnectPortal41(Board*b,int count,int shots,int raw)
{return CanApplyNativeFusionGameplay(b)&&ConnectPortalBirthReady41(b,count,shots,raw);}
Projectile* CreateNativeSourceConnectPortal41(Board*b,int count,int shots,float sourceX,int raw,const NativePlant41Key* continuation)
{
 if(!std::isfinite(sourceX))return nullptr;
 if(continuation){NativePlant41Facts owner;
  if(continuation->board!=b||!continuation->app||continuation->app->mBoard!=b||continuation->app->NetIsClient()||!TryReadNativePlant41(*continuation,owner))return nullptr;
  const auto*c=GetNativeContext(b);if(!c||c->adventureTeardown||!ConnectPortalBirthReady41(b,count,shots,raw))return nullptr;
 }else if(!CanCreateNativeSourceConnectPortal41(b,count,shots,raw))return nullptr;
 const float top=ConnectPortalLandY41(b,sourceX,0),bottom=ConnectPortalLandY41(b,sourceX,GetNativeFusionRowCount(b));
 const float center=(top+bottom)*.5f+1.2f,half=std::abs(top-bottom)*5.f*.5f*.2f;
 const float x=BoardX(b,sourceX),y=BoardY(b,center);const ConnectPortalWorld41 world(b);
 auto*p=continuation?CreateNativeAuxiliary269Continuation41(*continuation,GetNativeFusionRowCount(b)/2,x,y):CreateNativeAuxiliary269Carrier(b,GetNativeFusionRowCount(b)/2,x,y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::ConnectPortal41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);
 auto&cp=s->connectPortal41;cp.ready=true;cp.damage=raw;cp.expireAge=400;cp.portalCount=uint8_t(count);cp.inY=BoardY(b,center-half);cp.outY=BoardY(b,center+half);
 for(int i=0;i<count;++i){float offset=float((i+1)/2)*1.5f;if(!(i&1))offset=-offset;cp.nodes[i].x=BoardX(b,sourceX+offset);cp.nodes[i].shotsRemaining=uint8_t(shots);cp.nodes[i].nextShotAge=0;}
 LawnNet::NetPlaySourceSound284(world.app,95,1.f,1.f);
 if(!world.Same())return nullptr;
 // Async Shooting's first Shoot precedes Start. Its actual prefab endpoint
 // is local(-6.95,0), scale.2 and Rotate90; Start writes distance afterward.
 // Only the main owns the balls; later shots use the post-Start endpoints.
 const float firstInY=BoardY(b,center-6.95f*.2f);
 for(int i=0;i<count;++i)ConnectPortalShoot41(cp,unsigned(i),0,firstInY);
 return p;
}
