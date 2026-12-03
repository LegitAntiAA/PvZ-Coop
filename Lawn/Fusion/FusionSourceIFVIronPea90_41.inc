// Actual IFVWingman4BC720 fresh Bullet_ironPea90/way8, null fromPlant.
bool IsNativeSourceIFVIronPea90_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->kind==90&&d->sourceMovingWay41==8&&(d->sourceFromType41==-1||d->sourceFromType41==961)&&!d->sourceCapturedAttack41&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
Projectile* CreateNativeSourceIFVIronPea90_41(Board*b,int row,float x,float y,int raw)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||!FusionUsesSource41Plant(961)||!b->IsValidGridCell(0,row)||raw<0||!std::isfinite(x)||!std::isfinite(y)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData d;d.kind=90;d.damage=raw;
 if(!PrepareNativeProjectileSource41(d,-1,8)||!NativeProjectileMetadataValid(d,PROJECTILE_PEA,MOTION_LOBBED)||!EnsureNativeProjectileVisuals(b,90)||!EnsureNativeSourceEffect269(b,18))return nullptr;
 auto*p=b->mProjectiles.DataArrayAlloc();if(!p)return nullptr;
 p->ProjectileInitialize(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);p->mMotionType=MOTION_LOBBED;
 if(!AttachNativeProjectile(b,p,d)){p->Die();return nullptr;}
 p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mVelX=p->mVelY=p->mVelZ=p->mAccZ=0;p->mShadowY=y;p->mRotation=p->mRotationSpeed=0;p->mProjectileAge=p->mNumPierced=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return p;
}
bool MoveNativeSourceIFVIronPea90_41(Projectile*p)
{
 if(!IsNativeSourceIFVIronPea90_41(p))return false;
 if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 float elapsed=0;bool expired=false;if(!SampleNativeProjectileSourceExist41(p,elapsed)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,elapsed,expired))return true;
 const float sx=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f;
 if(expired||sx< -10||sx>1.35f*(p->mBoard->GetColumnCount()-1)-4.8f+3.35f){p->Die();return true;}
 if(p->mBoard->mMainCounter&1)return true;
 p->mShadowY=NativeSourceLobberShadowY41(p->mBoard,p->mPosX+20,p->mRow);
 if(p->mVelY>0&&p->mPosY+20>p->mShadowY-.5f*float(GetNativeFusionPixelsY(p->mBoard))){
  NativeSourceThrowLandEvent17Scope41 event17(p);(void)SourcePuffShooter41Impact(p,nullptr);return true;}
 // Fresh InitData has zero acceleration. Wingman writes velocity only, not SetSpeed.
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;p->mX=int(p->mPosX);p->mY=int(p->mPosY);return true;
}
namespace {
struct IFVIronPea90Key41 {
 LawnApp*app;Board*board;uint64_t lifetime;uint32_t epoch,uid;uint16_t net;
 explicit IFVIronPea90Key41(Projectile*p):app(p->mApp),board(p->mBoard),lifetime(GetNativeContextLifetimeSerial41(board)),epoch(GetNativeContext(board)->epoch),uid(board->mProjectiles.DataArrayGetID(p)),net(p->mNetId){}
 bool World()const{const auto*c=app&&app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==lifetime?GetNativeContext(board):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!World())return nullptr;auto*p=board->mProjectiles.DataArrayTryToGet(uid);return p&&!p->mDead&&p->mNetId==net&&IsNativeSourceIFVIronPea90_41(p)?p:nullptr;}
};
}
bool CollideNativeSourceIFVIronPea90_41(Projectile*p)
{
 if(!IsNativeSourceIFVIronPea90_41(p))return false;if(!Host(p)||p->mDead)return true;
 IFVIronPea90Key41 shot(p);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;
 for(auto uid:order){p=shot.P();if(!p)return true;auto*z=shot.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!SourcePuffShooter41Target(p,z)||!Shooter33Touches41(p,z))continue;
  if(NativeSourceCabbageFume1369HitBlocked41(p,z))continue;NativeSourceThrowHit1369Scope41 callback(p,z);(void)SourcePuffShooter41Impact(p,z);
 }return true;
}
