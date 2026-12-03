// Actual Bullet_ultimateCactus100 / Bullet_doomCactus102, sharing only their
// genuine Bullet_pierce movement/lifetime. No iceDoom/base-Hit substitution.
bool CactusSuperProjectile41(const Projectile*p)
{const auto*d=GetNativeProjectileData(p);return d&&d->sourceRevision41&&
 ((d->kind==100&&d->sourceFromType41==933)||(d->kind==102&&d->sourceFromType41==1191));}
Plant*CactusSuperFromPlant41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);auto*c=GetNativeContext(p?p->mBoard:nullptr);
 if(!d||!c||!d->sourceCactusFromPlant41||!d->sourceParentId41||!d->sourceParentToken41)return nullptr;
 for(const auto&[uid,v]:c->plants){if(v.instanceToken!=d->sourceParentToken41||v.kind!=d->sourceFromType41)continue;
  auto*owner=p->mBoard->mPlants.DataArrayTryToGet(uid);
  if(owner&&owner->mNetId==d->sourceParentId41&&GetNativePlantData(owner)==&v)return owner;}
 return nullptr; // Actual missing/deallocated Unity reference; never relink by report.
}
bool CactusSuperAlive41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);return d&&!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1&&d->health>0;
}
void CactusSuperParticle41(const SourceTrackKey41&key,uint16_t kind,float x,float y,int row)
{
 // Only exact source41 global bindings may render these pure PS27/28 tails.
 // Missing bindings are deferred; legacy effect numbers are not aliases.
 if(key.Same()&&FindNativeGlobalParticleSource41(kind))
  (void)SpawnNativeSourceEffect269(key.board,kind,x,y,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
}
bool CactusSuperSmallDoom41(const SourceTrackKey41&key,const NativePoisonRecipient41&victim,float fallbackX,float fallbackY,int raw,int report,int row)
{
 if(!key.Same())return true;float x=fallbackX,y=fallbackY;
 if(auto*z=ResolveNativePoisonRecipient41(victim)){float sx=0,sy=0;if(GetNativeSourceZombie269NodePoint(z,"Shadow",sx,sy)){x=sx;y=sy;}row=z->mRow;}
 const uint32_t bits=uint32_t(raw)*3u;const int damage=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 std::vector<NativePoisonRecipient41> hits;Zombie*z=nullptr;const float py=float(GetNativeFusionPixelsY(key.board));
 while(key.board->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=row||z->mMindControlled)continue;
  std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false,hit=false;
  if(!QueryNativeSourceRawRootCollider41(z,points,count,enabled))return false;if(!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i)points[i]={(points[i].x-x)/float(kFusionBasePixelsX),(points[i].y-y)/py};
  if(!TryMiasmaCirclePolygon41(0,0,1,{points.data(),count},hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanApplyNativeSourceTypedDamage41(z,10,damage,report,false))return false;hits.push_back(ref);
 }
 for(const auto&ref:hits){if(!key.Same())return true;if(auto*q=ResolveNativePoisonRecipient41(ref);q&&!q->mDead)
  if(!ApplyNativeSourceTypedDamage41(q,10,damage,report,false))return false;}
 CactusSuperParticle41(key,27,x,y,row);return true;
}
bool CactusSuperHit41(Projectile*p,Zombie*z)
{
 if(!CactusSuperProjectile41(p))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const auto shot=*GetNativeProjectileData(p);SourceTrackKey41 key(p);
 if(!z){CactusSuperParticle41(key,shot.kind==100?28:27,p->mPosX+20,p->mPosY+20,p->mRow);
  if(key.Same())LawnNet::NetPlaySourceSound284(key.app,shot.kind==100?70:uint16_t(Sexy::Rand(3)),.5f,1.f);
  if((p=key.P()))p->Die();return true;}
 if(!SourceTrackCanHit41(p,z)||p->mNumPierced>=shot.sourcePierceMaxHits41)return true;
 NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return true;
 if(shot.kind==100){const uint16_t child=227;
  if(!EnsureNativeSourceZombieClosure280(key.board,{&child,1})||!CanAllocateNativeSourceZombieBatch280(key.board,{&child,1}))return true;}
 auto*c=GetNativeContext(key.board);if(!c||!RememberFusionRollingHit(c->rollingHits,key.uid,victim.localUID))return true;
 const float x=p->mPosX+20,y=p->mPosY+20;const int row=z->mRow;
 if(shot.kind==102){
  CactusSuperParticle41(key,27,x,y,row);
  if(!ApplyNativeSourceProjectileDamage41(p,z,0,shot.damage,shot.sourceFromType41,false))return true;
  if(!key.Same()||!(p=key.P()))return true;z=ResolveNativePoisonRecipient41(victim);
  FusionSource41ArmorFacts facts;FusionSource41ImpactSoundPlan sounds;
  if(z&&QueryNativeSource41ArmorFacts(z,facts)&&TryPlanGarlic177ImpactSound41(victim.kind,facts,sounds))
   for(uint8_t i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(key.app,uint16_t(sounds.first[i]+Sexy::Rand(sounds.count[i])),.5f,1.f);
  (void)SetNativeSourceEmberedAllocated41(victim,false);
 }else{
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))return true;
  const bool aliveBefore=CactusSuperAlive41(z);
  const float denominator=float(int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth);
  if(denominator<=0)return true;
  float ratio=float(double(GetNativeFusionZombieHealth(z))+z->mHelmHealth)/denominator;
  ratio=ratio>.4f?1.f:ratio/.4f;
  const float probability=(std::max)(.75f,std::sqrt(ratio));
  const float roll=RandRangeFloat(0.f,1.f);
  if(roll<probability){
   const uint32_t bits=uint32_t(shot.damage)*(z->mIceTrapCounter>0?4u:1u);
   const int raw=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
   if(!ApplyNativeSourceProjectileDamage41(p,z,3,raw,shot.sourceFromType41,false))return true;
   if((z=ResolveNativePoisonRecipient41(victim))) (void)AddNativeColdLevel(z,20,0,true);
  }else{
   if(!ApplyNativeSourceCharred315(z,0,-1,false))return true;
   if(!CactusSuperSmallDoom41(key,victim,zx,zy,shot.damage,shot.sourceFromType41,row))return true;
   if(key.Same())LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);
   z=ResolveNativePoisonRecipient41(victim);
   if(z&&z->mMindControlled){
    // Zombie.get_BoxType is native board terrain (1=water), not body size.
    float gx=zx,gy=zy;(void)GetNativeSourceZombie269NodePoint(z,"",gx,gy);
    const int column=key.board->PixelToGridXKeepOnBoard(int(gx),int(gy));
    if(!key.board->IsPoolSquare(column,z->mRow)){
    float sx=zx,sy=zy;(void)GetNativeSourceZombie269NodePoint(z,"Shadow",sx,sy);
    NativeSourceZombieSpawnRequest request;request.kind=227;request.row=z->mRow;request.positioned=true;request.shadowX=sx;request.friendly=true;request.withEffect=false;
    if(!CanSpawnNativeSourceZombie(key.board,request))return true;
    (void)SpawnNativeSourceZombie(key.board,request);if(!key.Same())return true;
    if((z=ResolveNativePoisonRecipient41(victim));z&&!z->mDead)(void)RetireNativeSourceZombie313(z,2);
    }
   }
  }
  if(!key.Same()||!(p=key.P()))return true;z=ResolveNativePoisonRecipient41(victim);
  // This is the actual100 callback, after TrySetMindControl returns. Never
  // infer it from raw damage, report type or a global native health event.
  if(z&&(z->mMindControlled||CactusSuperAlive41(z)!=aliveBefore))
   if(auto*owner=CactusSuperFromPlant41(p))(void)NativeSourceUltimateCactusKilled41(owner,z);
  CactusSuperParticle41(key,28,x,y,row);if(key.Same())LawnNet::NetPlaySourceSound284(key.app,70,.5f,1.f);
 }
 if((p=key.P()))if(++p->mNumPierced>=shot.sourcePierceMaxHits41)p->Die();return true;
}
