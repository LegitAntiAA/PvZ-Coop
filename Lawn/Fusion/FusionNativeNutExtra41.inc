namespace {
bool NutExtra41Coin(Zombie*z,int value,bool commit)
{
 FusionSourceDeathBudget319 budget;budget.coins=NativeSourceSetCoinSunPeak41(z->mBoard,1);if(!CanAllocateNativeSourceBudget319(z->mBoard,budget))return false;
 if(!commit)return true;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 const int col=z->mBoard->PixelToGridX(int(x),int(y));
 auto*c=z->mBoard->AddCoin(z->mBoard->GetCellCenterX(col,z->mRow)-20,z->mBoard->GridToPixelY(col,z->mRow)-20,value==25?COIN_SUN:COIN_SMALLSUN,COIN_MOTION_FROM_PLANT,SEED_NONE,value);
 return NativeSourceSetCoinSunNull41(z->mBoard)||(c&&AttachNativeCoinValue(z->mBoard,c,value));
}
bool NutExtra41Sun(Zombie*z,int value,bool commit)
{if(z->mMindControlled)return NutExtra41Coin(z,value,commit);if(commit)z->mBoard->mSunMoney=(std::max)(0,z->mBoard->mSunMoney-value);return true;}
bool NutExtra41Mix(Zombie*z,uint16_t partner,uint16_t child)
{
 auto*b=z->mBoard;auto*app=z->mApp;
 const auto ownRect=z->GetZombieRect();const float centerX=ownRect.mX+ownRect.mWidth*.5f,centerY=ownRect.mY+ownRect.mHeight*.5f;
 Zombie*q=nullptr;while(b->IterateZombies(q)){
  const auto*d=GetNativeSourceZombieData(q);if(q==z||q->mDead||!d||d->kind!=partner||q->mMindControlled!=z->mMindControlled||q->mRow!=z->mRow)continue;
  const auto rect=q->GetZombieRect();const double dx=(std::clamp(centerX,float(rect.mX),float(rect.mX+rect.mWidth))-centerX)/kFusionBasePixelsX;
  const double dy=(std::clamp(centerY,float(rect.mY),float(rect.mY+rect.mHeight))-centerY)/GetNativeFusionPixelsY(b);if(dx*dx+dy*dy>1)continue;
  const uint16_t kinds[]={child};if(!CanAllocateNativeSourceZombieBatch280(b,kinds)||!CanRetireNativeSourceZombie313(z,2)||!CanRetireNativeSourceZombie313(q,2))return false;
  const bool mc=z->mMindControlled;const int row=z->mRow;const float bx=(centerX+rect.mX+rect.mWidth*.5f)*.5f;
  const uint32_t ownerUID=b->mZombies.DataArrayGetID(z),epoch=GetNativeContext(b)->epoch;const auto serial=GetNativeContextLifetimeSerial41(b);
  const auto same=[&](){return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;};
  if(!RetireNativeSourceZombie313(q,2))return false;if(!same())return true;
  z=b->mZombies.DataArrayTryToGet(ownerUID);if(z&&!z->mDead&&!RetireNativeSourceZombie313(z,2))return false;if(!same())return true;
  NativeSourceZombieSpawnRequest r;r.kind=child;r.row=row;r.friendly=mc;r.positioned=true;r.shadowX=bx;r.withEffect=false;
  auto*born=SpawnNativeSourceZombie(b,r);if(!born)return false;
  // Actual factory receives only midpoint X; row selects the new ground Y.
  return true;
 }
 return true;
}
bool UpdateNativeNutExtra41(Zombie*z)
{
 const auto kind=Kind(z);auto*c=GetNativeContext(z->mBoard);auto i=c->nextZombies343.find(GetNativeSourceZombieData(z)->instanceToken);if(i==c->nextZombies343.end())return false;
 auto&v=i->second;float factor=0;if(!Factor(z,factor))return false;
 if(kind==128){v.nutMixCountdown41-=.01f;if(v.nutMixCountdown41<=0){v.nutMixCountdown41=1;const auto uid=z->mBoard->mZombies.DataArrayGetID(z);auto*b=z->mBoard;auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);if(!NutExtra41Mix(z,103,129))return false;if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;z=b->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead)return true;}}
 if(kind==127)return true;
 auto*current=GetNativeContext(z->mBoard);auto&state=current->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];
 if(GetNativeSourceZombieData(z)->originSpeed*factor==0||state.attributeCountdown<=0)return true;
 state.attributeCountdown=(std::max)(0.f,state.attributeCountdown-.01f);if(state.attributeCountdown>0)return true;
 state.attributeCountdown=kind==126?1.f:15.f;
 if(kind==126){auto*d=GetNativeSourceZombieData(z);if(d->originSpeed<2.5f)d->originSpeed+=.1f;UpdateNativeDayZombie273Animation(z);if(!d->beforeDying&&GetNativeFusionZombieStatus(z)!=1)return NutExtra41Mix(z,111,127);return true;}
 return NutExtra41Sun(z,25,true);
}
}
bool NativeNutExtra41CharredNoPicture(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&(d->kind==127||d->kind==129)&&FusionUsesSource41Zombie(d->kind);}
bool ResolveNativeSourceNut129Damage41(Zombie*z,bool commit,int&out)
{if(!z||Kind(z)!=129||!Host(z)||!NativeSourceDamage41WorldSupported(z->mBoard))return false;if(!NutExtra41Sun(z,5,commit))return false;if(commit)++GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken].nutDamageCount41;out=20;return true;}
