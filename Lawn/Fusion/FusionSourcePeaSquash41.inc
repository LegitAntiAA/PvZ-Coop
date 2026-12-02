// Included by the common Source Squash controller, after its world guard.
struct SourcePeaSquashBirth41 {
 NativeProjectileData shot;
 float x=0,y=0;int row=0,order=0;
};
bool CaptureSourcePeaSquashBirth41(Plant*p,const NativePlant41Key&key,float x,float y,int raw,SourcePeaSquashBirth41&birth)
{
 if(key.kind!=1366||!SourceSquashBoardCurrent41(key)||raw<0||
    key.board->mProjectiles.mMaxSize-key.board->mProjectiles.mSize<108||!EnsureNativeProjectileVisuals(key.board,0))return false;
 birth.shot.kind=0;birth.shot.damage=raw/90;
 if(!PrepareNativeProjectileSource41(birth.shot,1366,5)||!MarkNativeSourceCapturedAttack41(birth.shot,p))return false;
 birth.x=x;birth.y=y+float(.7f*GetNativeFusionPixelsY(key.board));birth.row=p->mRow;birth.order=p->mRenderOrder-1;
 return NativeProjectileMetadataValid(birth.shot,PROJECTILE_PEA,MOTION_STAR);
}
bool EmitSourcePeaSquash41(const NativePlant41Key&key,const SourcePeaSquashBirth41&birth)
{
 // Actual override calls base first. A pool landing has retired the caller
 // with Die8, so birth operands were captured while its generation was live.
 for(int degrees=0;degrees<360;degrees+=10)for(int tier=0;tier<3;++tier){
  if(!SourceSquashBoardCurrent41(key))return false;
  const float angle=float(degrees-90)*.017453292f,speed=6.f+float(tier);
  auto*q=key.board->AddProjectile(int(birth.x-20),int(birth.y-20),birth.order,birth.row,PROJECTILE_PEA);if(!q)return false;
  if(!SourceSquashBoardCurrent41(key))return false;
  q->mMotionType=MOTION_STAR;q->mPosX=birth.x-20;q->mPosY=birth.y-20;q->mPosZ=0;q->mShadowY=birth.y;
  // Bullet.FreeUpdate: normalized Lawnf.GetVectorFromQuaternion(rotation)
  // times normalSpeed. The source rotation is AngleAxis(degrees-90).
  q->mVelX=float(speed*std::cos(angle)*kFusionBasePixelsX*.01);
  q->mVelY=float(-speed*std::sin(angle)*GetNativeFusionPixelsY(key.board)*.01);
  q->mVelZ=q->mAccZ=0;q->mRotation=angle;q->mRotationSpeed=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);
  // Existing Source way5 lifetime/collider/Type0 impact, not a star alias.
  // This ordinary source continuation does not dereference a dead parent.
  auto shot=birth.shot;shot.sourceNormalSpeed41=speed;
  if(!AttachNativeProjectile(key.board,q,shot)){q->Die();return false;}
 }
 return true;
}
