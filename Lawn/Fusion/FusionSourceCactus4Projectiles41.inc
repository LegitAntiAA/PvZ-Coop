// Included in Water268 after SourceTrackKey41. Actual Bullet_cactus roots;
// the two Lantern prefabs keep their own IDs, collider offsets and hit caps.
bool Cactus4Projectile41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&SourceCactus4ProjectileOrigin41(d->sourceFromType41,d->kind)&&
 (d->sourceMovingWay41==0||d->sourceMovingWay41==4||SourceUltimateCactus4Kind41(uint16_t(d->sourceFromType41))&&d->sourceMovingWay41==5);}
bool Cactus4ProjectileHit41(Projectile*p,Zombie*z)
{
 if(CactusSuperHit41(p,z))return true;
 if(!Cactus4Projectile41(p))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto shot=*GetNativeProjectileData(p);SourceTrackKey41 key(p);
 if(!z){LawnNet::NetPlaySourceSound284(key.app,uint16_t(Sexy::Rand(3)),.5f,1.f);if((p=key.P()))p->Die();return true;}
 if(!SourceTrackCanHit41(p,z)||p->mNumPierced>=shot.sourcePierceMaxHits41)return true;
 const uint32_t zuid=key.board->mZombies.DataArrayGetID(z),ztoken=GetNativeSourceZombieData(z)->instanceToken;const uint16_t zid=z->mNetId;
 auto*c=GetNativeContext(key.board);if(!c||!RememberFusionRollingHit(c->rollingHits,key.uid,zuid))return true;
 if(shot.kind==47){const auto k=GetNativeSourceZombieData(z)->kind;
  if((k==26||k>=327&&k<=329)&&!ApplyNativeSourceAirCrash41(z,1.f))return true;}
 if(!key.Same()||!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(zuid);auto*zd=GetNativeSourceZombieData(z);
 if(!z||!zd||zd->instanceToken!=ztoken||z->mNetId!=zid)return true;
 int raw=shot.damage;
 if(shot.kind==47){FusionSource41ArmorFacts facts;if(!QueryNativeSource41ArmorFacts(z,facts))return true;uint32_t value=uint32_t(raw);
  switch(facts.firstType){case 2:case 4:case 7:case 8:value*=2u;break;case 10:value*=10u;break;
   default:if(facts.secondType==1||facts.secondType==3||facts.secondType==6)value*=2u;break;}
  raw=value&0x80000000u?int(int64_t(value)-0x100000000LL):int(value);if(facts.firstType==10)raw=(std::max)(raw,500);}
 if(!CanApplyNativeSourceProjectileDamage41(p,z,0,raw,shot.sourceFromType41,false)||
    !ApplyNativeSourceProjectileDamage41(p,z,0,raw,shot.sourceFromType41,false))return true;
 if(!key.Same()||!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(zuid);zd=GetNativeSourceZombieData(z);
 FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sounds;
 if(z&&zd&&zd->instanceToken==ztoken&&z->mNetId==zid&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(zd->kind,facts,sounds))
  for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);
 if((p=key.P())){++p->mNumPierced;if(shot.kind==47||p->mNumPierced>=shot.sourcePierceMaxHits41)p->Die();}
 return true;
}
