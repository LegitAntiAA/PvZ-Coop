namespace HypnoCattail228Native41 {
bool Owned(const Projectile*p){const auto*d=GetNativeProjectileData(p);return d&&NativeSourceHypnoCattail228Tuple41(*d);}
bool HitTarget(const Projectile*p,Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&d&&!z->mMindControlled&&d->health>0&&p->mBoard->ZombieTryToGet(p->mTargetZombieID)==z&&((GetNativeFusionZombieStatus(z)<=48&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))||GetNativeFusionZombieStatus(z)==10);}
bool Touch(Projectile*p,Zombie*z)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 std::array<MiasmaPoint41,4>a;for(unsigned i=0;i<4;++i)a[i]={float(p->mPosX+20+box.corners[i][0]*kFusionBasePixelsX),float(p->mPosY+20-box.corners[i][1]*GetNativeFusionPixelsY(p->mBoard))};
 std::array<MiasmaPoint41,8>b;uint8_t count=0;bool enabled=false;return QueryNativeSourceRawRootCollider41(z,b,count,enabled)&&enabled&&count>=3&&SourceMine41PolygonsTouch({a.data(),a.size()},{b.data(),count});
}
bool Impact(Projectile*p,Zombie*z)
{
 SourceTrackKey41 key(p);const auto data=*GetNativeProjectileData(p);if(data.hitLatched)return true;
 if(z){NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim)||!CanApplyNativeSourceTypedDamage41(z,0,data.damage,data.sourceFromType41,false)||!LawnNet::NetSourceSound284Ready(key.app,80))return true;
  GetNativeProjectileData(p)->hitLatched=true;(void)ApplyNativeSourceTypedDamage41(z,0,data.damage,data.sourceFromType41,false);if(!key.Same())return true;LawnNet::NetPlaySourceSound284(key.app,80,.5f,1);if(auto*same=key.P())same->Die();return true;}
 for(uint16_t s:{0,1,2})if(!LawnNet::NetSourceSound284Ready(key.app,s))return true;GetNativeProjectileData(p)->hitLatched=true;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1);if(auto*same=key.P())same->Die();return true;
}
}
bool IsNativeSourceHypnoCattail228_41(const Projectile*p){return HypnoCattail228Native41::Owned(p);}
Projectile* CreateNativeSourceHypnoCattail228_41(Plant*p,float x,float y,int raw)
{
 NativePlant41Key key;if(!IsNativeSourceHypnoCattail993_41(p)||!TryBindNativePlant41(p,key)||!HypnoCattail993Native41::Playing(p)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize||!EnsureNativeProjectileVisuals(key.board,228))return nullptr;
 NativeProjectileData data;data.kind=228;data.damage=raw;data.specialType=6;if(!PrepareNativeProjectileSource41(data,key.kind,3)||!NativeProjectileMetadataValid(data,PROJECTILE_SPIKE,MOTION_HOMING))return nullptr;
 auto*q=key.board->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,p->mRow,0),p->mRow,PROJECTILE_SPIKE);if(!q)return nullptr;q->mMotionType=MOTION_HOMING;if(!AttachNativeTravelProjectile369(p,q,data)){q->Die();return nullptr;}
 q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=q->mVelZ=q->mAccZ=q->mRotation=q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mTargetZombieID=ZOMBIEID_NULL;q->mVelX=5.f*float(kFusionBasePixelsX)*.01f;q->mVelY=0;q->mShadowY=y+.7f*float(GetNativeFusionPixelsY(key.board));return q;
}
bool ImpactNativeSourceHypnoCattail228_41(Projectile*p,Zombie*z)
{
 if(!HypnoCattail228Native41::Owned(p))return false;if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 if(z){if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;NativeSourceThrowHit1369Scope41 scope(p,z);return HypnoCattail228Native41::Impact(p,z);}return HypnoCattail228Native41::Impact(p,nullptr);
}
bool MoveNativeSourceHypnoCattail228_41(Projectile*p)
{
 using namespace HypnoCattail228Native41;if(!Owned(p))return false;if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!CanApplyNativeFusionGameplay(p->mBoard))return true;float exist=0;bool expired=false;const auto*d=GetNativeProjectileData(p);
 if(!SampleNativeProjectileSourceExist41(p,exist)||!LawnFusionGenerated41::TrySourceBaseLifetime41(d->sourceMovingWay41,exist,expired))return true;
 const float py=float(GetNativeFusionPixelsY(p->mBoard));const double x=(p->mPosX+20-p->mBoard->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8,y=2.3-(p->mPosY+20-p->mBoard->GridToPixelY(0,0)-50)/py,pitch=p->mBoard->StageHasRoof()||GetNativeFusionRowCount(p->mBoard)==6?85.:100.;
 if(expired||x< -12||x>1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85||y<2.3-pitch/py*(GetNativeFusionRowCount(p->mBoard)-1)-.6||y>6.5){p->Die();return true;}
 if(!MoveNativeSourceTrack3Velocity41(p))return true;p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=p->mPosY+20+.7f*py;
 SourceTrackKey41 key(p);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return true;for(auto uid:order){p=key.P();if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(HitTarget(p,z)&&Touch(p,z)){(void)ImpactNativeSourceHypnoCattail228_41(p,z);if(!key.P())return true;}}
 // Own41D7B0 only counter-rotates trails; their exact PS data is retained as
 // an explicit cosmetic tail. The visible primary SpriteRenderer is native.
 return true;
}
