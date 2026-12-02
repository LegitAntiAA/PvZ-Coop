namespace {
bool ApplySourcePeaFumeAura41(Plant*p,SourcePeaFume41Growth mode)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 Projectile*q=nullptr;while(p->mBoard->IterateProjectiles(q)){
  auto*d=GetNativeProjectileData(q);if(q->mDead||!d||!d->sourceRevision41||q->mRow!=p->mRow||d->sourceMovingWay41!=0)continue;
  float bx=0,by=0;if(!GetNativeSourceProjectile269NodePoint(q,"",bx,by)||bx<=x)continue;
  int32_t delta=0;if(!TrySourcePeaFume41Growth(d->damage,mode,delta))return false;
  const float oldSpeed=d->sourceNormalSpeed41,newSpeed=oldSpeed+.2f;if(!std::isfinite(newSpeed))return false;
  const int base=d->sourcePeaFumeBoosts41?d->sourcePeaFumeBaseDamage41:d->damage;
  const int64_t total=int64_t(d->sourcePeaFumeBoosts41)+delta;if(total>(std::numeric_limits<int32_t>::max)())return false;
  auto next=*d;next.damage+=delta;next.sourcePeaFumeBaseDamage41=base;next.sourcePeaFumeBoosts41=uint32_t(total);next.sourceNormalSpeed41=newSpeed;
  if(!NativeProjectileMetadataValid(next,q->mProjectileType,q->mMotionType))return false;*d=std::move(next);
  // Existing native projectile velocities are the physical carrier. Scale by
  // the actual normalSpeed field ratio; no hit-count-derived speed survives.
  if(oldSpeed>0){const double ratio=double(newSpeed)/oldSpeed;q->mVelX=float(q->mVelX*ratio);q->mVelY=float(q->mVelY*ratio);}
  else {q->mVelX=float(std::cos(q->mRotation)*newSpeed*kFusionBasePixelsX*.01);q->mVelY=float(-std::sin(q->mRotation)*newSpeed*GetNativeFusionPixelsY(q->mBoard)*.01);}
 }
 return true;
}
}
