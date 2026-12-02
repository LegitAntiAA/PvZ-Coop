// Included in the existing source Reactive translation unit.
namespace {
bool BombAfterReady41(Zombie*,void*){return true;}
struct BombCount41{NativePlant41Key plant;};
void BombCountHit41(Zombie*,void* opaque){
 auto&k=static_cast<BombCount41*>(opaque)->plant;
 if(auto*p=ResolveNativeAttributePlant41(k))++GetNativePlantData(p)->sourceAttributeCount41;
}
void BombSunHit41(Zombie*z,void* opaque){
 auto&w=*static_cast<World*>(opaque);if(!w.Same()||!z)return;
 float x=0,y=0;if(!z->GetShadowCenter(x,y))return;y-=float(.3*GetNativeFusionPixelsY(w.b));
 auto*c=w.b->AddCoin(int(x-20),int(y-20),COIN_SUN,COIN_MOTION_FROM_PLANT,SEED_NONE,25);
 if(c&&AttachNativeCoinValue(w.b,c,25)){auto*ctx=GetNativeContext(w.b);auto i=ctx->coinValues.find(w.b->mCoins.DataArrayGetID(c));if(i!=ctx->coinValues.end())i->second.sourceSunItem41=0;NativeSourceProducerSunBorn41(c);}
}
bool ApplyBombExtra41(Plant*p){
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*b=key.board;World world(b);auto*d=GetNativePlantData(p);
 int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const int row=p->mRow,col=p->mPlantCol;
 if(key.kind==1002){
  float x=0,y=0;if(!RootPoint(p,x,y))return false;y-=.5f*float(GetNativeFusionPixelsY(b));
  if(!CanApplyNativeSourceCherry269ExplosionAt(b,x,y,row,1,key.kind,raw))return false;
  (void)ApplyNativeSourceCherry269ExplosionAt(b,x,y,row,1,key.kind,raw);
  if((p=ResolveNativeAttributePlant41(key)))p->Die(0);return true;
 }
 if(key.kind==5007)return ApplyNativeSourceGoldHypno41(p);
 if(key.kind==5006)return ApplySourceSuperHypno41(p,key,raw);
 if(SourceInstantBomb41Kind(key.kind))return ApplySourceInstantBomb41(p,key,raw);
 if(key.kind==1308){
  std::vector<NativePlant41Key> plants;Plant*q=nullptr;while(b->IteratePlants(q))if(!q->mDead&&q->mRow==row){NativePlant41Key r;if(TryBindNativePlant41(q,r))plants.push_back(r);}
  const int64_t boosted=int64_t(raw)+int64_t(plants.size())*500;if(boosted>(std::numeric_limits<int>::max)())return false;
  const NativeSourceBlastAfter41 after{BombAfterReady41,BombSunHit41,&world};
  if(!CanApplyNativeSourceJala41(b,row,int(boosted),key.kind,&after))return false;
  p->Die(0);if(!world.Same())return true;ApplyNativeSourceJala41(b,row,int(boosted),key.kind,&after);
  for(auto ref:plants){if(!world.Same())return true;if((q=ResolveNativeAttributePlant41(ref))){
   ApplyNativeSourcePlantDamage(q,raw,0);q=ResolveNativeAttributePlant41(ref);if(!q)continue;q->mEatenFlashCountdown=25;
   if(Sexy::Rand(3)==0&&q->mPlantHealth<0){q->mPlantHealth=1;NativePlantHealthChanged(q);}
   EmitNativeSourceSun(q,1,false);
  }}return true;
 }
 const float x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX),y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));
 if(key.kind==1332){const int64_t scaled=int64_t(raw)+int64_t(d->sourceAttributeCount41)*raw/3;if(scaled>(std::numeric_limits<int>::max)())return false;raw=int(scaled);}
 if(!CanApplyNativeSourceDoom41(b,x,y,col,row,key.kind!=1252,false,raw,key.kind))return false;
 if(key.kind!=1252)p->Die(0);if(!world.Same())return true;
 ApplyNativeSourceDoom41(b,x,y,col,row,key.kind!=1252,false,raw,key.kind);return true;
}
bool InitializeBombExtra41(Plant*p){
 auto*d=GetNativePlantData(p);d->idleSeconds=0;d->shootSeconds=-1;d->sourceAttributeCount41=0;d->sourceAttribute41={};d->sourceSkillRemaining41=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;p->mState=STATE_NOTREADY;
 if(d->kind==5007)d->sourceAttribute41={true,1.5f,-1.f,0.f,false,0}; // GoldHypnoDoom.Awake writes backing field directly.
 if(d->kind==959){SourceAttributeClock41 initial;initial.ready=true;SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(initial,1.5f,next))return false;d->sourceAttribute41=next;}
 if(d->kind==1002||d->kind==1308||d->kind==5006)LawnNet::NetPlaySourceSound284(p->mApp,39,.5f,1);
 if(d->kind==1332){
  d->sourceAttribute41={true,1.5f,-1.f,0,false,0};NativePlant41Key key;float x=0,y=0;if(!TryBindNativePlant41(p,key)||!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
  BombCount41 counter{key};const NativeSourceBlastAfter41 after{BombAfterReady41,BombCountHit41,&counter};
  ApplyNativeSourceCherry269ExplosionAt(p->mBoard,x,y,p->mRow,0,1332,1800,false,&after);
 }
 return true;
}
bool BombAttribute41(const NativePlant41Key&key){if(auto*p=ResolveNativeAttributePlant41(key))return ApplyBombExtra41(p);return true;}
bool UpdateBombExtra41(Plant*p){
 auto*d=GetNativePlantData(p);if(d->sourceSkillRemaining41>0)d->sourceSkillRemaining41=(std::max)(0.f,d->sourceSkillRemaining41-.01f);
 if(d->kind==1002){if(d->idleSeconds>=1.f)ApplyBombExtra41(p);}
 else if(d->kind==1332||d->kind==959||d->kind==5007)AdvanceNativeAttributeClock41(p,.01f,BombAttribute41);
 else if(d->kind==1214&&d->idleSeconds>=.25f/.7f)ApplyBombExtra41(p);
 else if(d->kind==5006&&d->idleSeconds>=.6666667f/.7f)ApplyBombExtra41(p);
 else if(d->kind==1317&&d->idleSeconds/d->animationSpeed>=.6666667f/.8f)ApplyBombExtra41(p);
 else if(d->kind==1308&&d->idleSeconds/d->animationSpeed>=.6666667f/.8f)ApplyBombExtra41(p);
 return true;
}
}
bool TryActivateNativeSourceBombSkill41(Plant*p){
 if(!p||p->mDead||p->mApp->NetIsClient())return false;auto*d=GetNativePlantData(p);
 if(!d||!FusionUsesSource41Plant(d->kind)||d->kind!=1252||d->sourceSkillRemaining41>0)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!ApplyBombExtra41(p))return false;
 if((p=ResolveNativeAttributePlant41(key))){GetNativePlantData(p)->sourceSkillRemaining41=30;RecoverNativeSourcePlant41(p,p->mPlantMaxHealth);}return true;
}
