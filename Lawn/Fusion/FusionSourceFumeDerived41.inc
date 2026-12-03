namespace {
bool DerivedFume41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceDerivedFume41Kind(d->kind);}
const FusionShooterTimingProfile* BaseTiming(const Plant*p)
{const auto*d=GetNativePlantData(p);return !d?nullptr:DerivedFume41(p)?FindSourceDerivedFume41Timing(d->kind,d->kind==1393&&d->batchMode==25):FindFusionBaseTimingProfile(d->kind);}
bool FumeAttribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*d=GetNativePlantData(p);d->batchMode=key.kind==1362?25:0;return true;}
bool FumeTarget41(Plant*p,Zombie*z,bool acquire)
{
 const auto*d=GetNativePlantData(p);if(!z||z->mDead||z->mNetGhost||z->mMindControlled||z->mRow!=p->mRow||!GetNativeSourceZombieData(z))return false;
 float x=0,y=0,zx=0,zy=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;
 const float range=(d->kind==1291&&d->batchMode==25?14.f:7.f)*float(kFusionBasePixelsX),dx=zx-x;
 const int status=GetNativeFusionZombieStatus(z);
 if(d->kind==1492){const auto*s=GetNativeSourceZombieData(z);return dx>0&&dx<range&&(acquire?(status==10||FusionPlantSearchUniqueZombieAllowed(status,false,s->beforeDying)):(status==10&&!s->beforeDying&&s->health>0));}
 if(d->kind==1395)return GeneratedKernel41GroundStatus(status)&&(acquire?(dx>0&&dx<range):(dx>=0&&dx<=range));
 if(d->kind==1393){if(acquire?(dx<=0||dx>=range):(dx<0||dx>range))return false;return d->batchMode==25?status==10:status==10||FusionFumeOrdinaryTarget41(status,true,false,dx,range,acquire);}
 return FusionFumeOrdinaryTarget41(status,true,false,dx,range,acquire);
}
bool FumeAttack41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 std::vector<uint32_t> victims;if(!GetNativeSourceZombieBirthOrder313(key.board,victims))return false;
 if(key.kind==1193)std::reverse(victims.begin(),victims.end());
 bool attacked=false;for(auto uid:victims){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!FumeTarget41(p,z,false))continue;
  NativePoisonRecipient41 seaTarget;if(key.kind==1291&&!CaptureNativePoisonRecipient41(z,seaTarget))return false;
  const auto net=z->mNetId;auto*d=GetNativePlantData(p);int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
  if(key.kind==1362&&d->batchMode==25){float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)||int64_t(raw)*10>(std::numeric_limits<int>::max)())return false;
   y-=float(.5*GetNativeFusionPixelsY(key.board));if(!CanApplyNativeSourcePotatoArea41(key.board,x,y,z->mRow,raw*10,key.kind))return false;
   LawnNet::NetPlaySourceSound284(key.app,47,.5f,1);ApplyNativeSourcePotatoArea41(key.board,x,y,z->mRow,raw*10,key.kind);attacked=true;continue;
  }
  if(key.kind==1393&&d->batchMode==25){if(int64_t(raw)*4>(std::numeric_limits<int>::max)())return false;raw*=4;}
  const uint16_t kelpPhase=d->batchBagCount;
  if(key.kind==1395){SetNativeSourceKelped41(z,10,false);p=ResolveNativeAttributePlant41(key);if(!p)return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mNetId!=net)continue;}
  if(!ApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))continue;attacked=true;
  p=ResolveNativeAttributePlant41(key);if(!p)return true;z=key.kind==1291?ResolveNativePoisonRecipient41(seaTarget):key.board->mZombies.DataArrayTryToGet(uid);
  if(!z||z->mNetId!=net||(z->mDead&&key.kind!=1291))continue;
  if(key.kind==1395){
   if(kelpPhase==0)SetNativeSourceKelped41(z,10,false);
   else if(kelpPhase==1){const auto*zd=GetNativeSourceZombieData(z);if(zd&&int64_t(zd->sourceKelpTimes41)*5<=(std::numeric_limits<int>::max)())ApplyNativeSourceTypedDamage41(z,1,zd->sourceKelpTimes41*5,-1,false);}
   else if(kelpPhase==2)ApplyNativeSourceCaltropKnockBack41(z,.1f);
  }
  if(key.kind==1193)NativeWarmAfterDamage(z);
  if(key.kind==1291)if(const auto*a=GetNativeZombieActionData(z);a&&a->sourceSeaMarkRemaining41>0){
   if(!CanApplyNativeSourceKnockBackAllocated41(seaTarget,3))return false;(void)ApplyNativeSourceKnockBackAllocated41(seaTarget,1.f,3);}
 }
 if(attacked&&key.kind!=1193&&ResolveNativeAttributePlant41(key))LawnNet::NetPlaySourceSound284(key.app,uint16_t(Sexy::Rand(3)),.5f,1);return attacked;
}
void InitializeDerivedFume41(Plant*p)
{
 if(!DerivedFume41(p))return;auto*d=GetNativePlantData(p);d->batchMode=0;d->batchBagCount=d->batchRageTicks=0;d->batchShotCount=0;d->sourceFumeRain41.clear();
 if(d->kind==1362||d->kind==1291){d->sourceAttribute41={true,d->kind==1362?15.f:0.f,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};}
}
void UpdateDerivedFume41(Plant*p)
{
 UpdateSourceFloatingRain41(p);
 if(!DerivedFume41(p)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||p->mIsAsleep||NativePlantDisabled363(p))return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;const auto*d=GetNativePlantData(p);
 if(d->kind==1362||d->kind==1291){AdvanceNativeAttributeClock41(p,.01f,FumeAttribute41);if(!(p=ResolveNativeAttributePlant41(key)))return;}
 if(key.kind==1193&&GetNativePlantData(p)->batchMode==16&&!(p->mBoard->mMainCounter&1))FumeAttack41(p);
}
bool FireDerivedFume41(Plant*p)
{
 if(!DerivedFume41(p))return false;auto*d=GetNativePlantData(p);NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!DispatchNativeSourcePlantOnShoot41(p,false))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 if(key.kind==1395){if(!d->batchBagCount)LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(3,4)),.5f,1);FumeAttack41(p);if((p=ResolveNativeAttributePlant41(key))){d=GetNativePlantData(p);d->batchBagCount=uint16_t((d->batchBagCount+1)%3);}return true;}
 if(key.kind==1193){d->batchMode=16;LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(59,60)),.5f,1);return true;}
 // Source1498 PS169 Fume_squash + generic Particle(maxTimer1) is a pinned cosmetic defer; never a legacy169 alias.
 LawnNet::NetPlaySourceSound284(key.app,58,.5f,1);FumeAttack41(p);p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 if(key.kind==1428)TurnCherryFumeShots41(p);
 if(key.kind==1492)StartSourceFloatingRain41(p);
 if(key.kind==1362&&d->batchMode==25){d->batchMode=0;SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(d->sourceAttribute41,15,next))d->sourceAttribute41=next;}
 return true;
}
}
bool DispatchNativeDerivedFume41Events(Plant*p)
{
 if(!DerivedFume41(p))return false;if(!HostPlant(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;auto*d=GetNativePlantData(p);const auto*t=BaseTiming(p);if(!t||d->shootSeconds<0)return true;
 int initial=0;if(TryGetFusionShooterShotCounter(*t,d->animationSpeed,initial)&&p->mShootingCounter>0)d->shootSeconds=float(initial-p->mShootingCounter)*.01f;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;for(size_t event=0;event<t->eventClipSeconds.size();++event){if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);bool due=false;if(TryGetFusionShooterEventAtCounter(*t,d->animationSpeed,p->mShootingCounter,event,due)&&due)FireDerivedFume41(p);}return true;
}
bool TryActivateNativeDerivedFume41(Plant*p)
{
 if(!DerivedFume41(p)||GetNativePlantData(p)->kind!=1393)return false;
 if(!HostPlant(p)||p->mDead||p->mIsAsleep)return true;auto*d=GetNativePlantData(p);d->batchMode=d->batchMode==25?0:25;d->shootSeconds=-1;p->mShootingCounter=0;return true;
}
bool FeedNativeSourceSeaFume41(Plant*p)
{
 if(!DerivedFume41(p)||GetNativePlantData(p)->kind!=1291||!HostPlant(p)||p->mDead)return false;auto*d=GetNativePlantData(p);
 SourceAttributeClock41 next;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,10,next))return false;d->sourceAttribute41=next;d->batchMode=25;return true;
}
bool MarkNativeSourceSeaTimer41(Zombie*z,float seconds)
{
 if(!z||z->mDead||!GetNativeSourceZombieData(z)||!FusionUsesSource41Zombie(GetNativeFusionZombieKind(z))||!NativeSourceDamage41WorldSupported(z->mBoard)||z->mNetGhost||z->mApp->NetIsClient()||!std::isfinite(seconds)||seconds<0)return false;
 if(auto*a=GetOrCreateNativeZombieActionData(z)){a->sourceSeaMarkRemaining41=seconds;return true;}return false;
}
