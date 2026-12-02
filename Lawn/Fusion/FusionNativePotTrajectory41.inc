// Included by the existing authoritative shooter module.
namespace {
bool SourceWay2Host41(const Projectile*p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&
 NativeSourcePlantDamage41WorldSupported(p->mBoard);}
}
bool SetNativeSourceThreePotReturned41(Projectile*p,int rowDelta)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||!d->sourceCapturedAttack41||!SourceWay2Host41(p)||p->mDead||
    (rowDelta!=-1&&rowDelta!=1)||d->sourcePeaFumeBoosts41||d->sourceUnmodifiedDamage369)return false;
 auto next=*d;
 // Lawnf.MultiplyPercent B168E0: float(I32)*50f*.01f, CVTT toI32,
 // then source max1. This is the returned Bullet's own captured damage.
 const float percent=(float(next.damage)*50.f)*.01f;
 next.damage=(std::max)(1,int(percent));next.specialType=0;next.sourceMovingWay41=2;
 const int row=std::clamp(p->mRow+rowDelta,0,GetNativeFusionRowCount(p->mBoard)-1);
 if(!NativeProjectileMetadataValid(next,p->mProjectileType,MOTION_THREEPEATER))return false;
 if(!ChangeNativeProjectileSourceMovingWay41(p,2))return false;
 // Keep the accepted canonical exist anchor written by the common setter.
 auto*current=GetNativeProjectileData(p);current->damage=next.damage;current->specialType=0;
 p->mMotionType=MOTION_THREEPEATER;p->mRow=row;return true;
}
bool MoveNativeSourceWay2_41(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->sourceMovingWay41!=2||
    !NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return false;
 if(!SourceWay2Host41(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 float age=0;bool expired=false;
 if(!SampleNativeProjectileSourceExist41(p,age)||!LawnFusionGenerated41::TrySourceBaseLifetime41(2,age,expired))return true;
 if(expired){p->Die();return true;}
 const float py=float(GetNativeFusionPixelsY(p->mBoard));
 const float land=p->mBoard->StageHasRoof()?GetNativeFusionRoofRowY350(p->mBoard,p->mPosX+20,p->mRow):float(p->mBoard->GridToPixelY(0,p->mRow));
 const float speed=d->sourceNormalSpeed41,oldY=p->mPosY+p->mPosZ+20;float dy=0;
 if(!TryGetFusionSource41ThreeStep(land+50-py,oldY,speed,dy)){p->Die();return true;}
 // Source MoveWay_right2 ShadowUpdate uses the old root-.7 before velocity integration.
 p->mShadowY=oldY+.7f*py;p->mVelX=speed*float(kFusionBasePixelsX)*.01f;p->mVelY=dy;
 p->mPosX+=p->mVelX;p->mPosY+=dy;p->mX=int(p->mPosX);p->mY=int(p->mPosY+p->mPosZ);return true;
}
