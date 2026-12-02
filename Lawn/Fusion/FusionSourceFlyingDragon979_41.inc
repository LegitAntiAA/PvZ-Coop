// Genuine BambooDragon.FlyingDragon GameObject, not a Bullet-kind alias.
namespace {
struct FlyingDragonWorld41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit FlyingDragonWorld41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&serial==GetNativeContextLifetimeSerial41(b)?GetNativeContext(b):nullptr;return serial&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);
  return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==uid&&s->family==NativeWorldRemainder269Family::FlyingDragon979_41?p:nullptr;}
 Plant*Parent()const{
  auto*p=P();if(!p)return nullptr;const auto ref=GetNativeWorldRemainder269AuxState(p)->parent;
  // Unity reference survives glove removal and Component disable. Actual
  // native Destroy (mDead/full generation gone) cancels the object.
  for(const auto&[uid,d]:GetNativeContext(b)->plants)if(d.kind==979&&d.instanceToken==ref.token){
   auto*q=b->mPlants.DataArrayTryToGet(uid);if(q&&!q->mDead&&q->mNetId==ref.id)return q;}
  return nullptr;
 }
};
bool FlyingDragonFixed41(const FlyingDragonWorld41&w)
{
 auto*p=w.P();auto*owner=w.Parent();if(!p||!owner)return false;
 const auto*c=GetNativeContext(w.b);if(!c||!c->zombieVisuals)return false;
 const float py=float(GetNativeFusionPixelsY(w.b)),x=p->mPosX+20,y=p->mPosY+20+.5f*py;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(w.b,order))return false;
 std::vector<NativePoisonRecipient41>victims;
 for(auto uid:order){auto*z=w.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t count=0;bool enabled=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,shape,count,enabled,true))return false;if(!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i){shape[i].x=(shape[i].x-x)/kFusionBasePixelsX;shape[i].y=(shape[i].y-y)/py;}
  bool hit=false;if(!TryMiasmaCirclePolygon41(0,0,1,{shape.data(),count},hit))return false;if(!hit)continue;
  if(z->mRow!=owner->mRow||z->mMindControlled)continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key)||!CanApplyNativeSourceKnockBackAllocated41(key,2))return false;victims.push_back(key);
 }
 for(const auto&key:victims){owner=w.Parent();auto*z=ResolveNativePoisonRecipient41(key);if(!owner||!w.P())return true;if(!z)continue;
  (void)ApplyNativeSourceKnockBackAllocated41(key,.1f,2);owner=w.Parent();z=ResolveNativePoisonRecipient41(key);if(!owner||!w.P())return true;if(!z)continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return false;
  const int row=z->mRow,raw=GetNativePlantData(owner)->sourceAttack41.damage;zy-=.5f*py;
  if(!CanApplyNativeSourceCherry269ExplosionAt(w.b,zx,zy,row,5,979,raw))return false;
  (void)ApplyNativeSourceCherry269ExplosionAt(w.b,zx,zy,row,5,979,raw);if(!w.Same())return true;
 }
 return true;
}
bool UpdateNativeSourceFlyingDragon979_41(Projectile*p)
{
 FlyingDragonWorld41 w(p);auto*owner=w.Parent();if(!owner){p->Die();return true;}
 auto*s=EditNativeWorldRemainder269AuxState(p);
 if(!SourceFlyingDragon979Valid41(s->flyingDragon979_41,p->mProjectileAge))return true;
 // Physics FixedUpdate uses the preceding Update position and attack flag.
 if(!(w.b->mMainCounter&1)&&s->flyingDragon979_41.attack){if(!FlyingDragonFixed41(w))return true;
  p=w.P();owner=w.Parent();if(!p)return true;if(!owner){p->Die();return true;}}
 auto&v=EditNativeWorldRemainder269AuxState(p)->flyingDragon979_41;
 p->mRow=owner->mRow;p->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,1);
 const float sx=float((p->mPosX+20-w.b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8);
 const float sy=float(2.3-(p->mPosY+20-w.b->GridToPixelY(0,0)-50)/GetNativeFusionPixelsY(w.b));
 float tx=sx,ty=sy;
 if(v.status==0){
  tx=-4.8f-3.f+v.moreX;if(!NativeSourceRowLandY313(w.b,tx,owner->mRow,ty))return true;ty+=.8f;
  v.speed-=.01f*.5f;v.moreX+=.01f*6.f;
  if(sx>-4.8f){v.status=1;v.speed+=3.f;v.attack=true;v.shootAnchorAge=p->mProjectileAge;}
 }else if(v.status==1){
  // Mouse.GetX(Board.columnNum); actual Board+154 is the column count.
  tx=1.35f*float(w.b->GetColumnCount())-4.8f+3.f;
  if(!NativeSourceRowLandY313(w.b,tx,owner->mRow,ty))return true;ty+=.8f;
  if(sx>tx-.1f)v.status=2;v.speed+=.01f*v.speed;
 }else {p->Die();return true;}
 const float dx=tx-sx,dy=ty-sy,distance=std::hypot(dx,dy),step=.01f*v.speed;
 float nx=tx,ny=ty;if(distance>0&&!(step>=0&&distance<=step)){nx=sx+dx/distance*step;ny=sy+dy/distance*step;}
 Position(p,BoardX(w.b,nx),BoardY(w.b,ny));
 const float weight=(std::clamp)(step,0.f,1.f);p->mRotation=std::atan2(std::sin(p->mRotation),std::cos(p->mRotation))*(1.f-weight);
 return true;
}
}
bool CanCreateNativeSourceFlyingDragon979_41(const NativePlant41Key&key)
{
 NativePlant41Facts facts;return key.kind==979&&FusionUsesSource41Plant(979)&&TryReadNativePlant41(key,facts)&&!facts.dead&&
  key.app&&!key.app->NetIsClient()&&GetNativeContext(key.board)&&!GetNativeContext(key.board)->adventureTeardown&&
  key.board->mProjectiles.mSize<key.board->mProjectiles.mMaxSize&&EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::FlyingDragon979_41,0);
}
Projectile*CreateNativeSourceFlyingDragon979_41(const NativePlant41Key&key)
{
 if(!CanCreateNativeSourceFlyingDragon979_41(key))return nullptr;auto*owner=key.board->mPlants.DataArrayTryToGet(key.fullUid);
 if(!owner)return nullptr;auto*p=CreateNativeAuxiliary269Continuation41(key,owner->mRow,BoardX(key.board,-10.f),BoardY(key.board,6.f));if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::FlyingDragon979_41;s->instanceToken=key.board->mProjectiles.DataArrayGetID(p);s->parent={owner->mNetId,key.instanceToken};s->flyingDragon979_41.ready=true;return p;
}

void NativeSourceFlyingDragon979Removing41(Projectile*p)
{
 if(!p||!p->mBoard)return;auto*c=GetNativeContext(p->mBoard);if(!c)return;
 const auto uid=p->mBoard->mProjectiles.DataArrayGetID(p);auto it=c->worldRemainder269Aux.find(uid);
 if(it!=c->worldRemainder269Aux.end()&&it->second.instanceToken==uid&&it->second.family==NativeWorldRemainder269Family::FlyingDragon979_41)c->worldRemainder269Aux.erase(it);
}
