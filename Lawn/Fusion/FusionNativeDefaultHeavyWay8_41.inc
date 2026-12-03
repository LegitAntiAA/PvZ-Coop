// Genuine CreateBullet.SetBullet defaults for OnThrowHit1369. No parent/reference
// or ordinary964 status1/way9 payload is inherited from the retired original.
namespace {
Projectile* CreateSourceDefaultHeavyWay8_41(Board*b,int row,float x,float y,int raw,uint16_t kind)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||
  row<0||row>=GetNativeFusionRowCount(b)||!std::isfinite(x)||!std::isfinite(y)||raw<0||
  !b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 const auto type=(kind==166||kind==187)?PROJECTILE_COBBIG:PROJECTILE_PEA;
 NativeProjectileData d;d.kind=kind;d.damage=raw;
 if(!PrepareNativeProjectileSource41(d,-1,8))return nullptr;
 d.sourceCapturedAttack41=true; // Actual newBullet.SetDamage(oldBullet.Damage), not a catalog damage alias.
 if(!NativeProjectileMetadataValid(d,type,MOTION_LOBBED)||!EnsureNativeProjectileVisuals(b,kind))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,type);
 p->mMotionType=MOTION_LOBBED;if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=0;
 p->mProjectileAge=p->mNumPierced=0;p->mRotation=p->mRotationSpeed=0;p->mShadowY=y;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 // Source InitData zeroes velocity/acceleration. The caller subsequently calls
 // the caller's real SetSpeed, which writes velocity/14.715 acceleration only.
 // Source cannonPos remains the actual fresh prefab(0,0); SetSpeed does not write it.
 return p;
}
struct SourceDefaultCannonKey41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch,uid;uint16_t net;
 explicit SourceDefaultCannonKey41(Projectile*p):b(p->mBoard),app(p->mApp),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool Same()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial?GetNativeContext(b):nullptr;return c&&!c->adventureTeardown&&c->epoch==epoch;}
 Projectile* P(bool dead=false)const{if(!Same())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);return p&&(dead||!p->mDead)&&p->mNetId==net&&(IsNativeSourceDefault187Way8_41(p)||IsNativeSourceDefault166Way8_41(p))?p:nullptr;}
};
void SourceDefaultCannonHitLand41(const SourceDefaultCannonKey41&key)
{
 auto*p=key.P();if(!p)return;if(GetNativeProjectileData(p)->kind==166){(void)ApplyNativeSourceUltimateExplode166Impact41(p);return;}const int raw=GetNativeProjectileData(p)->damage,row=p->mRow;
 auto*b=key.b;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 // Actual Bullet.cannonPos is serialized(0,0), not the moving Transform or the
 // SetSpeed destination. Default187 does not enter Cannon's typed73/83/84/166 arms.
 const float x=b->GetCellCenterX(0,0)+4.8f*px,y=b->GridToPixelY(0,0)+50+2.3f*py;
 b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(key.app,41,.5f,1.f);
 if(!key.P())return;
 std::vector<uint32_t>items;GridItem*g=nullptr;
 while(b->IterateGridItems(g)){
  if(g->mDead||std::abs(g->mGridY-row)>1)continue;bool hit=false;
  if(g->mGridItemType==GRIDITEM_FUSION_FREEZED){if(!NativeSourceFrozenPlant41CircleHit(g,x,y,2,hit))return;}
  else if(g->mGridItemType==GRIDITEM_LADDER){
   const float cx=b->GetCellCenterX(g->mGridX,g->mGridY)+.3f*px,cy=b->GridToPixelY(g->mGridX,g->mGridY)+50-.6f*py;
   const float dx=(std::max)(0.f,std::abs((cx-x)/px)-.343f),dy=(std::max)(0.f,std::abs((cy-y)/py)-.7315f);hit=dx*dx+dy*dy<=4;
  }
  if(hit)items.push_back(b->mGridItems.DataArrayGetID(g));
 }
 for(auto uid:items){if(!(p=key.P()))return;g=b->mGridItems.DataArrayTryToGet(uid);if(!g||g->mDead)continue;
  if(g->mGridItemType==GRIDITEM_LADDER)g->GridItemDie();
  else if(g->mGridItemType==GRIDITEM_FUSION_FREEZED)(void)DamageNativeFrozenPlant41(g,raw,false);
 }
 if((p=key.P()))p->Die();
}
bool MoveSourceDefaultCannonWay8_41(Projectile*p)
{
 if(!IsNativeSourceDefault187Way8_41(p)&&!IsNativeSourceDefault166Way8_41(p))return false;
 if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*b=p->mBoard;float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,age,expired))return true;
 const float px=float(kFusionBasePixelsX),sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f,lastX=1.35f*(b->GetColumnCount()-1)-4.8f;
 if(expired||sx< -10.f||sx>lastX+3.35f){p->Die();return true;}
 if(b->mMainCounter&1)return true;
 const float py=float(GetNativeFusionPixelsY(b));
 p->mShadowY=b->StageHasRoof()?GetNativeFusionRoofRowY350(b,p->mPosX+20,p->mRow)+50.f:float(b->GridToPixelY(0,p->mRow)+50);
 // MoveWay_throw.PositionUpdate runs before Rigidbody integration, despite the
 // independent Bullet.HitLandUpdate way8 early return. Descending strictly only.
 if(p->mVelY>0&&p->mPosY+20>p->mShadowY-.5f*py){
  const SourceDefaultCannonKey41 key(p);SourceDefaultCannonHitLand41(key);
  if((p=key.P(true)))DispatchNativeSourceThrowLandEvent17_41(p);return true;
 }
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 // Actual Cannon.InitData disables root Collider2D/Shadow: no NPC touch here.
 return true;
}
}
Projectile* CreateNativeSourceDefault187Way8_41(Board*b,int row,float x,float y,int raw)
{return CreateSourceDefaultHeavyWay8_41(b,row,x,y,raw,187);}
Projectile* CreateNativeSourceDefault224Way8_41(Board*b,int row,float x,float y,int raw)
{return CreateSourceDefaultHeavyWay8_41(b,row,x,y,raw,224);}
bool IsNativeSourceDefault187Way8_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==187&&NativeCabbageFume1369Copy41(*d)&&p->mProjectileType==PROJECTILE_COBBIG&&p->mMotionType==MOTION_LOBBED&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}

Projectile* CreateNativeSourceDefault166Way8_41(Board*b,int row,float x,float y,int raw)
{return CreateSourceDefaultHeavyWay8_41(b,row,x,y,raw,166);}
bool IsNativeSourceDefault166Way8_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==166&&NativeCabbageFume1369Copy41(*d)&&p->mProjectileType==PROJECTILE_COBBIG&&p->mMotionType==MOTION_LOBBED&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
