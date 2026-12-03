// Bullet_smallSun.HitZombie/HitLand. Shared by genuine motion adapters;
// producer identity, targeting and physical contact stay with their callers.
bool SourceSmallSun8Impact41(Projectile*p,Zombie*z)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=8||d->isZombieBullet||d->sourceShootByZombie41||d->fireState||
  (d->sourceBulletStatus41!=0&&d->sourceBulletStatus41!=3))return false;
 if(!Host(p)||p->mDead)return true;Shooter33ProjectileKey41 owner(p);const auto shot=*d;
 std::optional<Shooter33ZombieKey41> victim;if(z)victim.emplace(z);
 if(z&&!CanApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
 if(shot.sourceBulletStatus41==3&&!NativeSourceSetCoinSunNull41(owner.board)){
  if(owner.board->mCoins.mSize>=owner.board->mCoins.mMaxSize)return true;
  // Both virtual hits create LittleSun13 BEFORE damage/particles. This is
  // the real native Coin with value5 and the existing shared collection path.
  auto*coin=owner.board->AddCoin(int(p->mPosX+20),int(p->mPosY+20),COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,5);
  if(!coin||!AttachNativeCoinValue(owner.board,coin,5))return true;
  auto*c=GetNativeContext(owner.board);const auto at=c->coinValues.find(owner.board->mCoins.DataArrayGetID(coin));if(at==c->coinValues.end())return true;
  at->second.sourceSunItem41=13;NativeSourceProducerSunBorn41(coin);
 }
 if(!(p=owner.P()))return true;
 if(victim){z=victim->Z(false);if(z)(void)ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false);}
 // Actual HitZombie has no PlaySound call. HitLand alone draws0..2.
 if(!owner.World())return true;if(!victim)LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if((p=owner.P()))p->Die();return true; // Actual pure CreateParticle96 tail remains deferred, no substitute.
}
