// Bullet_helmetPea_black -> actual Bullet_ironPea continuation. Included after
// SourcePuffShooter41Call and the common Bullet.PlaySound projection.
bool SourceHelmetPea204_41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);
 return d&&d->sourceRevision41&&((d->kind==204&&d->sourceFromType41==985)||((d->kind==108||d->kind==205)&&d->lastTorchId&&d->lastTorchToken))&&
  !d->fireState&&!d->isZombieBullet&&(d->kind!=204||!d->sourceShootByZombie41)&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool SourceHelmetPea204Target41(const Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(d&&NativeSourceProjectilePhysicalMode41(*d))return NativeSourceCurrentMovementCanHit41(p,z);const auto*s=GetNativeSourceZombieData(z);
 return z&&s&&!z->mDead&&z->mBoard==p->mBoard&&!z->mMindControlled&&
  (d->sourceMovingWay41==16||z->mRow==p->mRow)&&s->collisionLayer41==MiasmaSourceLayer41::Zombie&&
  GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));
}
bool SourceHelmetPea204Hit41(Projectile*p,Zombie*z)
{
 if(!SourceHelmetPea204_41(p))return false;
 if(!Host(p)||p->mDead||!GetNativeContext(p->mBoard)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 if(z&&!SourceHelmetPea204Target41(p,z))return true;SourcePuffShooter41Call call(p,z);const bool hadTarget=z!=nullptr;
 const uint8_t way=GetNativeProjectileData(p)->sourceMovingWay41;NativePoisonRecipient41 victim;
 if(!EnsureNativeSourceEffect269(call.b,18))return true;
 for(uint16_t sound:{0,1,2,12,13,14,15})if(!LawnNet::NetSourceSound284Ready(call.app,sound))return true;
 if(z){
  if(!CaptureNativePoisonRecipient41(z,victim)||!CanApplyNativeSourceKnockBackAllocated41(victim))return true;
  const int raw=std::bit_cast<int32_t>(uint32_t(call.raw)+(z->mShieldHealth!=0?uint32_t(z->mShieldHealth):0u));
  if(!CanApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false))return true;
  // This real nonvirtual Scared(2) prefix precedes the complete IronPea hit.
  if(call.kind!=108&&(victim.kind==9||victim.kind==66||victim.kind==91||victim.kind==109)){
   if(!SetNativeSourceScared41(z,2.f))return true;z=ResolveNativePoisonRecipient41(victim);if(!z)return true;
  }
  (void)ApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false);
  // Both virtual dispatch and MC sign are read after the lethal callback tail.
  if((z=ResolveNativePoisonRecipient41(victim)))
   (void)ApplyNativeSourceKnockBackAllocated41(victim,z->mMindControlled?-.2f:.2f);
 }
 p=call.P();z=hadTarget?ResolveNativePoisonRecipient41(victim):nullptr;
 if(!p)return true;if(hadTarget&&!z){Retire(p);return true;}
 const int row=z?z->mRow:p->mRow;
 (void)SpawnNativeSourceEffect269(call.b,18,p->mPosX+20,p->mPosY+p->mPosZ+20,
  Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,1),true);
 if(!call.Same())return true;z=hadTarget?ResolveNativePoisonRecipient41(victim):nullptr;
 FusionSource41ImpactSoundPlan sounds;
 if(hadTarget){if(!SourcePlainPeaSound41(z,way,sounds)){if(auto*q=call.P())Retire(q);return true;}}
 else {sounds.groups=1;sounds.first[0]=0;sounds.count[0]=3;}
 for(uint8_t i=0;i<sounds.groups;++i)
  LawnNet::NetPlaySourceSound284(call.app,uint16_t(sounds.first[i]+RandRangeInt(0,sounds.count[i]-1)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
