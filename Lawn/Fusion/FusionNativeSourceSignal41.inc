// Real IGreenSign / IRedSignal shared default interface body. Reuses the
// existing Lichen reward projection, including the native per-owner card rule.
namespace {
int SourceSignalSunCount41(Board*b,int col,int row)
{
 Plant*p=nullptr;while(b->IteratePlants(p))if(const auto*d=GetNativePlantData(p);!p->mDead&&d&&d->kind==1467&&
   std::abs(p->mPlantCol-col)<=1&&std::abs(p->mRow-row)<=1)return 8;
 return 4;
}
bool SourceSignalOwner41(Zombie*z,bool red)
{
 const auto*d=GetNativeSourceZombieData(z);
 return z&&z->mApp&&z->mApp->mBoard==z->mBoard&&!z->mNetGhost&&!z->mApp->NetIsClient()&&
  NativeSourceDamage41WorldSupported(z->mBoard)&&d&&FusionUsesSource41Zombie(d->kind)&&NativeSourceSignalRecipient41(d->kind,red);
}
}
bool CanApplyNativeSourceSignalBreakdown41(Zombie*z,int col,int row,bool red)
{
 if(!SourceSignalOwner41(z,red))return false;const auto*c=GetNativeContext(z->mBoard);if(!c)return false;
 if(c->sourceSignalRewardTicks41[red?1:0]==z->mBoard->mMainCounter)return true;
 return z->mBoard->mCoins.mBlock&&z->mBoard->mCoins.mMaxSize-z->mBoard->mCoins.mSize>=SourceSignalSunCount41(z->mBoard,col,row);
}
bool ApplyNativeSourceSignalBreakdown41(Zombie*z,int col,int row,bool red)
{
 if(!CanApplyNativeSourceSignalBreakdown41(z,col,row,red))return false;
 const SmallDirect41Lifetime world(z);const unsigned signal=red?1:0;
 // Interface slot3 is called BEFORE the static once-per-Time.time reward gate,
 // even when the actor's own IsBroken/ground gate makes that call a no-op.
 if(!SetNativeSourceBreakdown41(z))return false;if(!world.Same())return true;
 auto*c=GetNativeContext(world.b);if(c->sourceSignalRewardTicks41[signal]==world.b->mMainCounter)return true;
 c->sourceSignalRewardTicks41[signal]=world.b->mMainCounter;
 if(auto*bank=world.b->mSeedBank){
  std::array<bool,256> owners{};
  for(int i=0;i<bank->mNumPackets;++i){auto&packet=bank->mSeedPackets[i];const auto*card=GetNativePacketData(&packet);
   if(!card||card->kind!=(red?43:42)||owners[card->owner])continue;owners[card->owner]=true;
   if(packet.mRefreshing)packet.mRefreshCounter=(std::max)(packet.mRefreshCounter,int(float(packet.mRefreshTime)*.95f));}
 }
 for(int i=0;;++i){
  if(!world.Same())return true;if(i>=SourceSignalSunCount41(world.b,col,row))return true;
  if(world.b->mCoins.mSize>=world.b->mCoins.mMaxSize)return false;
  const float x=float(world.b->GetCellCenterX(col,row)),y=float(world.b->GridToPixelY(col,row)+50);
  auto*coin=world.b->AddCoin(x-20,y-20,COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,25);
  if(!world.Same())return true;if(!coin||!AttachNativeCoinValue(world.b,coin,25))return false;
  NativeSourceProducerSunBorn41(coin);
 }
}
