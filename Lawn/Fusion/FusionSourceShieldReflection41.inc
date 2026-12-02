// Bullet.CheckPlant AE8670: actual Shieldshroom lineage and SwordShield.
// Included beside full-allocation ShotKey/PlantKey. Throw8 returns earlier.
bool TryReflectNativeSourceShieldProjectile41(Projectile*p,Plant*target)
{
 const auto*d=GetNativeProjectileData(p);const auto*td=GetNativePlantData(target);
 if(!d||!td||!d->sourceRevision41||!d->isZombieBullet||d->sourceMovingWay41==8||
  !SourceShieldReflectionOwner41(td->kind)||!FusionUsesSource41Plant(td->kind)||target->mDead||
  target->mBoard!=p->mBoard||(target->mRow!=p->mRow&&d->sourceMovingWay41!=5)||
  !td->animationSpeed||NativePlantDisabled363(target))return false;
 if(!ShotHost(p)||!NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return true;
 const ShotKey key(p);const PlantKey victim(target);auto next=*d;
 next.sourceMovingWay41=0;next.specialType=0;next.isZombieBullet=false;next.hitLatched=false;
 if(SourceShieldReflectionForce1000_41(next.kind))next.damage=1000;
 if(!NativeProjectileMetadataValid(next,p->mProjectileType,MOTION_STRAIGHT))return true;
 if(!ChangeNativeProjectileSourceMovingWay41(p,0))return true;
 // RebaseSourceExist was committed by the actual OnMoveWayChanged receiver.
 // Do not overwrite that anchor with the pre-call descriptor.
 auto*state=GetNativeProjectileData(p);state->specialType=0;state->isZombieBullet=false;state->hitLatched=false;state->damage=next.damage;
 p->mMotionType=MOTION_STRAIGHT;p->mNumPierced=0;
 p->mVelX=state->sourceNormalSpeed41*float(kFusionBasePixelsX)*.01f;p->mVelY=p->mVelZ=p->mAccZ=0;
 // No Zombie damage maker: passing an emitter here would falsely counter its
 // RedSignal. Source passes the retained Bullet, report -1 and damageType0.
 ApplyNativeSourcePlantDamage(target,SourceShieldReflectionDebit41(key.data.kind,key.data.damage),0);
 if((target=victim.Get()))target->mEatenFlashCountdown=20;
 return true;
}
