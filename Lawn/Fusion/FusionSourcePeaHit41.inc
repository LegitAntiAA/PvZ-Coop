// Bullet_pea.HitZombie422EA0 / HitLand422BF0. Included inside the existing
// ShooterBatch namespace, after its full-allocation SourcePuffShooter41Call.
bool SourcePlainPeaSound41(Zombie*z,uint8_t way,FusionSource41ImpactSoundPlan& sounds)
{
 const auto*source=GetNativeSourceZombieData(z);FusionSource41ArmorFacts facts;
 if(!source||!QueryNativeSource41ArmorFacts(z,facts))return false;
 // Shared Bullet.PlaySound skips secondArmor material for actual MoveWay8.
 if(way==8)facts.secondType=0;
 return TryPlanGarlic177ImpactSound41(source->kind,facts,sounds);
}
bool SourcePlainPeaHit41(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);
 if(!d||!d->sourceRevision41||d->kind!=0||d->fireState||d->isZombieBullet||d->sourceShootByZombie41||
    !NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType))return false;
 if(!Host(p)||p->mDead||!GetNativeContext(p->mBoard)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 SourcePuffShooter41Call call(p,z);const bool hadTarget=z!=nullptr;const uint8_t way=d->sourceMovingWay41;const int type=way==7?4:0;
 if(!EnsureNativeSourceEffect269(call.b,0))return true;
 for(uint16_t sound:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(call.app,sound))return true;
 if(z){
  FusionSource41ImpactSoundPlan sounds;
  if(!SourcePlainPeaSound41(z,way,sounds)||
     !CanApplyNativeSourceProjectileDamage41(p,z,type,call.raw,call.report,false))return true;
  (void)ApplyNativeSourceProjectileDamage41(p,z,type,call.raw,call.report,false);
 }
 // Both source reads occur after TakeDamage's complete callback/event tail.
 // The victim may already be retired, moved or have lost its material armor.
 p=call.P();z=call.Z(true);if(!p)return true;if(hadTarget&&!z){Retire(p);return true;}
 const int row=z?z->mRow:p->mRow;
 (void)SpawnNativeSourceEffect269(call.b,0,p->mPosX+20,p->mPosY+p->mPosZ+20,
  Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1),true);
 if(!call.Same())return true;z=call.Z(true);
 FusionSource41ImpactSoundPlan sounds;
 if(hadTarget){
  if(!SourcePlainPeaSound41(z,way,sounds)){if(auto*q=call.P())Retire(q);return true;}
 }else {sounds.groups=1;sounds.first[0]=0;sounds.count[0]=3;}
 // Exact common Bullet.PlaySoundAEB4E0 reads current second/first armor.
 for(uint8_t i=0;i<sounds.groups;++i)
  LawnNet::NetPlaySourceSound284(call.app,uint16_t(sounds.first[i]+RandRangeInt(0,sounds.count[i]-1)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
