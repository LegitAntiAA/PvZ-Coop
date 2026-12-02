namespace {
bool SourceGatlingRage41Projectile(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&((d->sourceFromType41==1165||d->sourceFromType41==1168||d->sourceFromType41==1271||d->sourceFromType41==1407||d->sourceFromType41==1445||d->sourceFromType41==1471)&&(d->kind==0||d->kind==15||d->kind==97)||d->sourceFromType41==1292&&d->kind==153||d->sourceFromType41==1331&&(d->kind==178||d->kind==179))&&(d->sourceMovingWay41==0||d->sourceMovingWay41==2||d->sourceMovingWay41==16);}
bool SourceGatlingRage41Target(const Projectile*p,Zombie*z)
{const auto*d=GetNativeProjectileData(p);const auto*s=GetNativeSourceZombieData(z);return s&&z->mBoard==p->mBoard&&!z->mDead&&!z->mMindControlled&&(d->sourceMovingWay41==16||z->mRow==p->mRow)&&s->collisionLayer41==MiasmaSourceLayer41::Zombie&&GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z));}
bool SourceGatlingRage41Impact(Projectile*p,Zombie*z)
{
 if(!SourceGatlingRage41Projectile(p))return false;if(!Host(p)||p->mDead)return true;
 if(z&&!SourceGatlingRage41Target(p,z))return true;
 if((GetNativeProjectileData(p)->sourceFromType41==1271||GetNativeProjectileData(p)->sourceFromType41==1407||GetNativeProjectileData(p)->sourceFromType41==1445||GetNativeProjectileData(p)->sourceFromType41==1471)&&GetNativeProjectileData(p)->kind==0&&!GetNativeProjectileData(p)->fireState)return SourcePlainPeaHit41(p,z);
 if(GetNativeProjectileData(p)->kind==153)return ApplyNativeHypno269ProjectileImpact(p,z);
 if(GetNativeProjectileData(p)->kind==178||GetNativeProjectileData(p)->kind==179)return SourceCherryGatling41Impact(p,z);
 SourcePuffShooter41Call call(p,z);const auto shot=*GetNativeProjectileData(p);
 if(z){
  if(shot.fireState){(void)ApplyNativeSourceFireZombieDamage41(p,z,true);}
  else if(shot.kind==15||shot.kind==97){
   int raw=call.raw;FusionColdDamageContext cold;FusionSource41ArmorFacts armor;if(!QueryNativeSource41ArmorFacts(z,armor))return true;const bool shield=armor.secondPresent;
   if(!PrepareNativeColdHit(p,z,raw,cold)||!CanApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false))return true;
   (void)ApplyNativeSourceProjectileDamage41(p,z,0,raw,call.report,false);
   if(auto*q=call.Z())NativeColdDamageAfterShield(q,cold,!shield);
  }else{if(!CanApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false))return true;(void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false);}
 }
 if(!call.Same())return true;
 const auto effect=shot.fireState?PARTICLE_FIREBALL_DEATH:shot.kind==0?PARTICLE_PEA_SPLAT:PARTICLE_SNOWPEA_SPLAT;
 call.app->AddTodParticle(call.x,call.y,call.order,effect);LawnNet::NetBroadcastParticle(call.app,call.x,call.y,call.order,effect);
 if((z=call.Z(true))){FusionSource41ArmorFacts armor;FusionSource41ImpactSoundPlan sound;
  if(QueryNativeSource41ArmorFacts(z,armor)&&TryPlanGarlic177ImpactSound41(GetNativeFusionZombieKind(z),armor,sound))for(uint8_t i=0;i<sound.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sound.first[i]+RandRangeInt(0,sound.count[i]-1)),.5f,1.f);
 }else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
}
