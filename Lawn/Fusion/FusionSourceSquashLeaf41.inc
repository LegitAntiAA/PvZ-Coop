// Included in the existing Source Squash native controller namespace.
bool SourceStarSquashFour41(const NativePlant41Key& key,float rootX,float rootY,int row,int raw,bool apply)
{
 if(!SourceSquashBoardCurrent41(key))return false;
 const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(key.board);
 // Actual1441 first calls base Squash.AttackZombie (central Type11 box),
 // then FOUR OverlapCircleAll radius1 loops. There are no star projectiles.
 const float centerY=rootY+float(double(-.9f)*-py);
 if(apply)Particle(key.board,rootX,centerY,PARTICLE_STARBURST); // PS160 cosmetic native presentation.
 constexpr float dx[]={1.5f,1.5f,-1.5f,-1.5f},dy[]={.5f,-.5f,.5f,-.5f};
 for(unsigned circle=0;circle<4;++circle){
  if(!SourceSquashBoardCurrent41(key))return false;
  const float x=rootX+float(dx[circle]*px),y=centerY-float(dy[circle]*py);
  struct Ref{uint32_t uid,token;uint16_t id;};std::vector<Ref> targets;Zombie*z=nullptr;
  while(key.board->IterateZombies(z)){
   const auto*d=GetNativeSourceZombieData(z);
   // Source only tests layer/component and |rowDelta|<=1: MC and status are
   // deliberately not replaced by the primary squash target predicate.
   if(!d||z->mDead||z->mNetGhost||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||std::abs(z->mRow-row)>1)continue;
   std::array<MiasmaPoint41,8> polygon{};uint8_t n=0;bool active=false,hit=false;
   if(!QueryNativeMiasmaRootCollider41(z,polygon,n,active))return false;if(!active)continue;
   for(unsigned i=0;i<n;++i){polygon[i].x=float((polygon[i].x-x)/px);polygon[i].y=float((polygon[i].y-y)/py);}
   if(!TryMiasmaCirclePolygon41(0,0,1,{polygon.data(),n},hit))return false;if(!hit)continue;
   if(!CanApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))return false;
   targets.push_back({key.board->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId});
  }
  if(!apply)continue;
  for(const auto& ref:targets){
   if(!SourceSquashBoardCurrent41(key))return true;
   z=key.board->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);
   if(!z||z->mDead||z->mNetId!=ref.id||!d||d->instanceToken!=ref.token)continue;
   if(!ApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))return false;
  }
  // Every next circle queries again after actual callbacks; overlap across
  // circles is intentionally not deduplicated. Caller may already be Die8.
 }
 return true;
}
bool SourceSunSquashDie41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);
 if(!d||d->kind!=1351||!FusionUsesSource41Plant(1351))return false;
 // Plant.Die suppresses virtual DieEvent for9/10/13;255 is native rollback.
 if(reason<0||reason==9||reason==10||reason==13||reason==255||!p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;
 NativePlant41Key key;float x=0,y=0;
 if(!TryBindNativePlant41(p,key)||!SourceSquashBoardCurrent41(key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
 const int row=p->mRow;const int64_t next=int64_t(d->sourceAttributeCount41)+1,cost=next*25;
 // Source derives the column from the death transform, not the original
 // planting cell. No packet acquisition cost or parent's runtime state is copied.
 if(reason!=7&&next>0&&next<=2147483647&&cost<=2147483647&&key.board->mSunMoney>=cost){
  const int col=key.board->PixelToGridX(int(x),int(y));NativePlantData child;child.kind=1351;child.owner=LawnNet::NET_SHARED_OWNER;
  Plant*made=TrySpawnNativeFusionPlant(key.board,col,row,child);
  if(!SourceSquashBoardCurrent41(key))return true;
  NativePlant41Key born;
  if(made&&TryBindNativePlant41(made,born)&&!made->mDead){
   made=ResolveNativeAttributePlant41(born);if(!made)return true;
   GetNativePlantData(made)->sourceAttributeCount41=int32_t(next);
   (void)key.board->TakeSunMoney(int(cost));return true;
  }
 }
 // Actual fallback is two SetCoin(sourceItem0) calls at the same root point.
 // Reuse native Coin/typed value/birth callback, never direct sun-money credit.
 for(unsigned i=0;i<2;++i){
  if(!SourceSquashBoardCurrent41(key))return true;
  auto*coin=key.board->AddCoin(int(x-20),int(y-20),COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,25);
  if(!SourceSquashBoardCurrent41(key))return true;
  if(coin&&AttachNativeCoinValue(key.board,coin,25)){
   auto*context=GetNativeContext(key.board);auto at=context->coinValues.find(key.board->mCoins.DataArrayGetID(coin));
   if(at!=context->coinValues.end())at->second.sourceSunItem41=0;
   NativeSourceProducerSunBorn41(coin);
  }
 }
 return true;
}
