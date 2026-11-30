namespace {
float SourceHypnoBlover41Factor(uint16_t k)
{
 constexpr uint16_t air[]={25,26,29,53,119,205,206,236,245,250,327,328,329};
 constexpr uint16_t driver[]={14,16,18,31,112,200,201,216,222,223,237,310,311,312,313,314,321,322,323,333,334,335};
 for(auto id:air)if(k==id)return .2f;
 for(auto id:driver)if(k==id)return .3f;
 // TypeMgr.IsGargantuar8DCE80 is the Boss0 OR Gargantuar15 union.
 if(SourceChomper41Gargantuar(k))return k==212||k==43?.1f:.4f;
 return 1;
}
bool SourceHypnoBlover41Drag(Plant*p,bool initial)
{
 SourceBloverPulseCall41 key(p);const float minimum=float(key.board->GetCellCenterX(0,0));
 std::vector<std::pair<uint32_t,uint32_t>> victims;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);float x=0,y=0;
  if(z->mDead||!d||!z->mMindControlled||d->sourceLoveEffect41||!GetNativeSourceZombie269NodePoint(z,"",x,y)||x<=minimum)continue;
  victims.emplace_back(key.board->mZombies.DataArrayGetID(z),d->instanceToken);
 }
 for(auto[uid,token]:victims){
  if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||z->mDead||!d||d->instanceToken!=token)continue;
  if(initial){const int64_t total=int64_t(d->health)+int64_t(z->mHelmHealth);const float amount=float(total)*.1f;
   if(!std::isfinite(amount)||amount<0||amount>float((std::numeric_limits<int>::max)()))continue;
   (void)ApplyNativeSourceTypedDamage41(z,4,int(amount),-1,true);
   if(!(p=key.P()))return true;z=key.board->mZombies.DataArrayTryToGet(uid);d=GetNativeSourceZombieData(z);
   if(!z||z->mDead||!d||d->instanceToken!=token)continue;
  }
  // Source539D00 transforms left at dragSpeed2*Time.deltaTime; not an attack/AI speed modifier.
  z->mPosX-=2.f*.01f*SourceHypnoBlover41Factor(d->kind)*float(PX);z->mX=int(z->mPosX);
 }
 return true;
}
}
bool SetNativeSourceLoveEffect41(Zombie*z,bool active)
{
 if(!z||!Host(z)||z->mDead||!NativeSourceDamage41WorldSupported(z->mBoard))return false;
 auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return false;
 // LoveEffect3F0E20 has no update or expiration; effect membership is independent of MC.
 d->sourceLoveEffect41=active;return true;
}
