// Genuine CreateBullet.SetBullet defaults for OnThrowHit1369. No parent/reference
// or ordinary964 status1/way9 payload is inherited from the retired original.
namespace {
Projectile* CreateSourceDefaultHeavyWay8_41(Board*b,int row,float x,float y,int raw,uint16_t kind)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||
  row<0||row>=GetNativeFusionRowCount(b)||!std::isfinite(x)||!std::isfinite(y)||raw<0||
  !b->mProjectiles.mBlock||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 const auto type=kind==187?PROJECTILE_COBBIG:PROJECTILE_PEA;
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
 // the real SetSpeed(.5), which writes velocity/14.715 acceleration and target.
 return p;
}
bool MoveSourceDefault187Way8_41(Projectile*p)
{
 if(!IsNativeSourceDefault187Way8_41(p))return false;
 if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mBoard->mTimeStopCounter||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 auto*b=p->mBoard;float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(8,age,expired))return true;
 const float px=float(kFusionBasePixelsX),sx=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f,lastX=1.35f*(b->GetColumnCount()-1)-4.8f;
 if(expired||sx< -10.f||sx>lastX+3.35f){p->Die();return true;}
 if(b->mMainCounter&1)return true;
 p->mVelY+=p->mAccZ*2;p->mPosX+=p->mVelX*2;p->mPosY+=p->mVelY*2;
 p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 // Actual Bullet_cannon.InitData disables its Collider2D and Shadow. Actual
 // HitLandUpdate returns immediately for way8. No NPC hit, land explosion,
 // CannonEffect/SubMelon, status1 transition or1second cannon phase is invented.
 return true;
}
}
Projectile* CreateNativeSourceDefault187Way8_41(Board*b,int row,float x,float y,int raw)
{return CreateSourceDefaultHeavyWay8_41(b,row,x,y,raw,187);}
Projectile* CreateNativeSourceDefault224Way8_41(Board*b,int row,float x,float y,int raw)
{return CreateSourceDefaultHeavyWay8_41(b,row,x,y,raw,224);}
bool IsNativeSourceDefault187Way8_41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return p&&d&&d->kind==187&&NativeCabbageFume1369Copy41(*d)&&p->mProjectileType==PROJECTILE_COBBIG&&p->mMotionType==MOTION_LOBBED&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);}
