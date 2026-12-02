bool SourceIceStarEmit41(Plant*p,size_t index)
{
 auto*b=p->mBoard;float x=0,y=0;int raw=0;
 if(index>=5||!NativeSourceDamage41WorldSupported(b)||!GetNativeSourceAttackDamage41(p,raw)||
    !GetNativeSourcePlantNodePoint(p,"Starfruit_body",x,y)||!EnsureNativeProjectileVisuals(b,243)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return false;
 for(uint16_t sound:{3,4})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 auto*q=b->AddProjectile(int(x-20),int(y-20),p->mRenderOrder-1,p->mRow,PROJECTILE_STAR);if(!q)return false;
 const float angle=float(index*72)*float(3.14159265358979323846/180);
 q->mMotionType=MOTION_STAR;q->mPosX=x-20;q->mPosY=y-20;q->mPosZ=0;q->mShadowY=y;q->mRotation=angle;q->mRotationSpeed=0;
 // Actual Shoot1 doubles Bullet.normalSpeed6 to12 before starting BulletUpdate.
 q->mVelX=float(12*std::cos(angle)*kFusionBasePixelsX*.01);q->mVelY=float(-12*std::sin(angle)*GetNativeFusionPixelsY(b)*.01);
 q->mVelZ=q->mAccZ=0;q->mX=int(q->mPosX);q->mY=int(q->mPosY);q->mDamageRangeFlags=p->GetDamageRangeFlags(WEAPON_PRIMARY);
 NativeProjectileData shot;shot.kind=243;shot.damage=raw;shot.specialType=2;
 if(!PrepareNativeProjectileSource41(shot,1457,5,q->mProjectileAge)||!AttachNativeTravelProjectile369(p,q,shot)){q->Die();return false;}return true;
}
bool SourceIceStarSpiral41(Projectile*p,NativeStar269ProjectileState&s)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=243||!s.sourceIceSpiral41)return false;
 if(d->sourceMovingWay41!=5){s.sourceIceSpiral41=false;return false;}
 // Actual5E3C10 retains startPosition, radiusSpeed2 and rotateSpeed360. The
 // continuation is linked to Board lifetime, never the emitting plant's life.
 constexpr float tau=float(2*3.14159265358979323846);s.elapsed+=delta;s.angle=std::fmod(s.angle+tau*delta,tau);
 const float radius=s.elapsed*2;const FusionStar269Point point{s.targetX+std::cos(s.angle)*radius,s.targetY+std::sin(s.angle)*radius,0};
 Position(p,point);p->mRotation=s.angle+tau*.25f;
 p->mVelX=float(12*std::cos(p->mRotation)*kFusionBasePixelsX*delta);p->mVelY=float(-12*std::sin(p->mRotation)*GetNativeFusionPixelsY(p->mBoard)*delta);
 const float maximum=float(1.35*(p->mBoard->GetColumnCount()-1)-4.8+3.85),minimum=float(2.3-(GetNativeFusionRowCount(p->mBoard)-1)*(GetNativeFusionRowCount(p->mBoard)==6?1.45:1.67)-.6);
 if(point.x< -12||point.x>maximum||point.y<minimum||point.y>6.5f)p->Die();return true;
}
