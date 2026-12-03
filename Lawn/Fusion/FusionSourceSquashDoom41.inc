// Genuine Bullet_squash_doom / _ulti AttackZombie and big HitZombie prefix.
// Every class retains inherited Squash.InitData, Hit/way15 and JumpLand.
bool SquashDoomCircle41(Projectile*p,std::vector<NativePoisonRecipient41>&out)
{
 const float x=p->mPosX+20,y=p->mPosY+20,px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i)poly[i]={(poly[i].x-x)/px,(poly[i].y-y)/py};
  if(!TryMiasmaCirclePolygon41(0,0,1.f,{poly.data(),n},hit))return false;
  NativePoisonRecipient41 key;if(hit&&CaptureNativePoisonRecipient41(z,key))out.push_back(key);
 }return true;
}
bool SquashDoomUltimateAction41(const Shooter33ProjectileKey41&owner,const NativePoisonRecipient41&victim)
{
 auto*p=owner.P(false);auto*z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
 const int report=GetNativeProjectileData(p)->sourceFromType41;int raw=GetNativeProjectileData(p)->damage;
 // Exact static Bullet_doom_ulti.ActionOnZombie B08EE0, including retained
 // callback tails. Effect0=Cold,1=Jala,2=Freeze,4=Poison are distinct effects.
 (void)SetNativeSourceEmberedAllocated41(victim,report==972);
 if(!owner.World())return true;z=ResolveNativePoisonRecipient41(victim);if(!z)return true;
 if(report!=972){
  if(z->mChilledCounter>0){if(z->mIceTrapCounter<=0)(void)ApplyNativeColdFreezeAllocated41(victim,100);raw=std::bit_cast<int32_t>(uint32_t(raw)*4u);}
  if(!owner.World())return true;z=ResolveNativePoisonRecipient41(victim);p=owner.P(false);if(!z||!p)return true;
  if(const auto*a=GetNativeZombieActionData(z);a&&a->jalaedOnDeath)(void)ApplyNativeSourceJalaedExplosion41(victim,GetNativeProjectileData(p)->damage,true);
  if(!owner.World())return true;z=ResolveNativePoisonRecipient41(victim);p=owner.P(false);if(!z||!p)return true;
  if(const auto*a=GetNativeZombieActionData(z);a&&a->poisonSource41&&a->poisonRemaining41>0)(void)DamageNativeSourcePoisonAllocated41(victim,float(GetNativeProjectileData(p)->damage/40));
 }
 if(!owner.World())return true;z=ResolveNativePoisonRecipient41(victim);p=owner.P(false);
 if(z&&p)(void)ApplyNativeSourceTypedDamage41(z,10,raw,GetNativeProjectileData(p)->sourceFromType41,false);return true;
}
bool SquashDoomJumpLand41(Projectile*p)
{
 Shooter33ProjectileKey41 owner(p);
 // Actual Particle27 at sorting row11 is explicitly cosmetic; no native FX alias.
 LawnNet::NetPlaySourceSound284(owner.app,70,.5f,1.f);
 std::vector<NativePoisonRecipient41>targets;if(!SquashDoomCircle41(p,targets))return true;
 for(const auto&key:targets){p=owner.P(false);auto*z=ResolveNativePoisonRecipient41(key);if(!p)return true;
  if(!z||z->mRow!=p->mRow||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))continue;
  if(SourceSquashDoomUltimate41(owner.kind)){if(!SquashDoomUltimateAction41(owner,key))return false;}
  else{const auto*d=GetNativeProjectileData(p);(void)ApplyNativeSourceTypedDamage41(z,1,d->damage,d->sourceFromType41,false);}
 }return true; // JumpLand does not retire the bouncing Squash.
}
bool SquashDoomBigPrefix41(Projectile*p,Zombie*z)
{
 Shooter33ProjectileKey41 owner(p);float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
 const int row=z->mRow,col=(std::clamp)(owner.board->PixelToGridX(int(x),int(y)),0,owner.board->GetColumnCount()-1);
 const auto*d=GetNativeProjectileData(p);
 // Actual SetDoom: victim grid cell, raw current Damage, null maker/report-1,
 // setPit=false / iceDoom=false. Literal25 is its optional presentation id.
 return ApplyNativeSourceDoom41(owner.board,float(owner.board->GetCellCenterX(col,row)),float(owner.board->GridToPixelY(col,row)+50),col,row,false,false,d->damage,-1);
}
