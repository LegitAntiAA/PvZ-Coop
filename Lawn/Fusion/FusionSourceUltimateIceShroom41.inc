// UltimateIceShroom992: actual direct freeze/area attack; spark is presentation.
namespace {
struct UltimateIceVictim41 {uint32_t uid,token;uint16_t net;};
Zombie* UltimateIceVictimGet41(const World&w,UltimateIceVictim41 ref,bool retired=false)
{
 if(!w.Same())return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);
 return z&&(retired||!z->mDead)&&z->mNetId==ref.net&&d&&d->instanceToken==ref.token?z:nullptr;
}
Plant* UltimateIceAllocated41(const NativePlant41Key&key)
{
 NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;
}
Zombie* UltimateIceTarget41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!d->waterTargetId||!d->waterTargetToken)return nullptr;
 auto*z=p->mBoard->mZombies.DataArrayTryToGet(uint32_t(p->mTargetZombieID));const auto*source=GetNativeSourceZombieData(z);
 return z&&!z->mDead&&z->mNetId==d->waterTargetId&&source&&source->instanceToken==d->waterTargetToken?z:nullptr;
}
bool UltimateIceAttribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0;if(!RootPoint(p,x,y))return false;
 const float py=float(GetNativeFusionPixelsY(key.board));Zombie*best=nullptr,*z=nullptr;float closest=0;
 const float radius=HasNativeTravelAdvanced369(key.board,39)?14.f:7.f;
 while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||!ContactMine41LandStatus(GetNativeFusionZombieStatus(z)))continue;
  if(!GetNativeSourceZombie269NodePoint(z,"",zx,zy))return false;
  // Zombie.get_BoxType7150D0 is the board tile type, not team/collider shape.
  if(key.board->IsPoolSquare(key.board->PixelToGridXKeepOnBoard(int(zx),int(zy)),z->mRow))continue;
  bool hit=false;if(!CircleHit(z,x,y,radius,hit))return false;if(!hit)continue;
  const float dx=(zx-x)/float(kFusionBasePixelsX),dy=(zy-y)/py,dist=std::sqrt(dx*dx+dy*dy);
  if(!best||dist<closest){best=z;closest=dist;}
 }
 auto*d=GetNativePlantData(p);
 // Native phases3/4 avoid the pre-existing1/2 water-capture projection:
 // this is a target reference and never captures/stops the selected zombie.
 if(best){const auto*source=GetNativeSourceZombieData(best);p->mTargetZombieID=key.board->ZombieGetID(best);d->waterTargetId=best->mNetId;d->waterTargetToken=source->instanceToken;d->batchMode=3;d->shootSeconds=0;}
 const int n=d->sourceAttributeCount41+(HasNativeTravelAdvanced369(key.board,38)?100:0);
 // The property assignment occurs even when the query returned no target.
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,1.f/(1.f+.01f*float(n)),next))return false;*c=next;return true;
}
void UltimateIceShroomPoint41(Board*b,int col,int row,float&x,float&y)
{x=float(b->GetCellCenterX(col,row)-.3*kFusionBasePixelsX);y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));}
bool UltimateIceShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;World world(key.board);auto*z=UltimateIceTarget41(p);if(!z)return true;
 const auto*targetData=GetNativeSourceZombieData(z);const UltimateIceVictim41 selected{key.board->mZombies.DataArrayGetID(z),targetData->instanceToken,z->mNetId};
 for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(key.app,sound))return false;
 auto*d=GetNativePlantData(p);const int n=d->sourceAttributeCount41+(HasNativeTravelAdvanced369(key.board,38)?100:0),order=p->mRenderOrder;int attack=0;
 if(!GetNativeSourceAttackDamage41(p,attack))return false;
 const float a=(std::min)(3.f,1.f+.01f*float(n)),damageFactor=1.f+.03f*float(n);
 const int raw=PlantDamageSourceInt32(float(attack)*damageFactor),level=PlantDamageSourceInt32(a*50.f);
 if(raw<0||!GetNativeColdPolicy(z).freezeImplemented)return false;
 LawnNet::NetPlaySourceSound284(key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 d->sourceIceShroomAttackSpeed41=a; // Actual Animator parameter is written inside AnimShoot.
 // Native cold uses100Hz integer counters. These exact .01 tier increments
 // are projected to their nearest native tick; the source float is10*a sec.
 (void)ApplyNativeColdFreeze(z,int(std::lround(1000.f*a)),0);if(!world.Same())return true;
 z=UltimateIceVictimGet41(world,selected,true);float x=0,y=0;if(!z||!GetNativeSourceZombie269NodePoint(z,"",x,y))return true;
 y-=.5f*float(GetNativeFusionPixelsY(key.board));std::vector<UltimateIceVictim41> targets;
 Zombie*q=nullptr;while(key.board->IterateZombies(q)){
  const auto*source=GetNativeSourceZombieData(q);
  if(q->mDead||!source||source->collisionLayer41!=MiasmaSourceLayer41::Zombie||!ContactMine41LandStatus(GetNativeFusionZombieStatus(q)))continue;
  bool hit=false;if(!CircleHit(q,x,y,1.5f*a,hit))return true;if(!hit)continue;
  const auto policy=GetNativeColdPolicy(q);if(!policy.coldImplemented||!policy.freezeImplemented||!CanApplyNativeSourceTypedDamage41(q,5,raw,992,false))return true;
  targets.push_back({key.board->mZombies.DataArrayGetID(q),source->instanceToken,q->mNetId});
 }
 // Source PS85 and the spark/TMP child are cosmetic, without a fake AUX actor.
 (void)SpawnNativeSourceEffect269(key.board,85,x,y,order,true);
 for(auto ref:targets){
  q=UltimateIceVictimGet41(world,ref);if(!q)continue;
  (void)ApplyNativeSourceTypedDamage41(q,5,raw,992,false);if(!world.Same())return true;
  if((q=UltimateIceVictimGet41(world,ref,true)))(void)AddNativeColdLevel(q,level,0,true);if(!world.Same())return true;
 }
 p=UltimateIceAllocated41(key);if(!p)return true;d=GetNativePlantData(p);
 if(++d->batchShotCount==60){
  d->batchShotCount=0;if(d->batchBagCount){--d->batchBagCount;++d->sourceAttributeCount41;}
  z=UltimateIceVictimGet41(world,selected,true);float zx=0,zy=0;
  if(z&&GetNativeSourceZombie269NodePoint(z,"",zx,zy)&&int64_t(raw)*6<=(std::numeric_limits<int>::max)()){
   const int col=key.board->PixelToGridXKeepOnBoard(int(zx),int(zy)),row=z->mRow;float dx=0,dy=0;UltimateIceShroomPoint41(key.board,col,row,dx,dy);
   (void)ApplyNativeSourceDoom41(key.board,dx,dy,col,row,false,true,raw*6,992);
  }
 }
 if(!world.Same())return true;p=UltimateIceAllocated41(key);if(!p)return true;
 d=GetNativePlantData(p);d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;return true;
}
bool InitializeUltimateIce41(Plant*p)
{
 auto*d=GetNativePlantData(p);SourceAttributeClock41 c;c.ready=true;
 if(!TryAssignSourceAttributeCountdown41(c,1.f,d->sourceAttribute41))return false;
 d->sourceAttributeCount41=0;d->batchShotCount=0;d->batchBagCount=50;d->batchRageTicks=d->batchMode=0;d->sourceFurnace41={};
 d->sourceIceShroomAttackSpeed41=1;d->idleSeconds=0;d->shootSeconds=-1;d->waterTargetId=0;d->waterTargetToken=0;d->productionTicks=d->pendingProductionTicks=0;
 p->mTargetZombieID=ZOMBIEID_NULL;p->mShootingCounter=p->mLaunchCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_NOTREADY;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateUltimateIce41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);if(d->waterTargetId&&!UltimateIceTarget41(p)){d->waterTargetId=0;d->waterTargetToken=0;p->mTargetZombieID=ZOMBIEID_NULL;}
 (void)AdvanceNativeAttributeClock41(p,.01f,UltimateIceAttribute41);if(!(p=ResolveNativeAttributePlant41(key)))return true;
 d=GetNativePlantData(p);if(!d->batchMode)return true;d->shootSeconds+=.01f*d->sourceIceShroomAttackSpeed41;
 if(d->batchMode==3&&d->shootSeconds>=.16666667f){d->batchMode=4;(void)UltimateIceShoot41(p);if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);}
 if(d->shootSeconds>=.9166667f){d->batchMode=0;d->shootSeconds=-1;}return true;
}
void UltimateIceDeath41(Plant*p,int reason)
{
 if(reason==2||reason==3)return;const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(!d||!TryBindNativePlant41(p,key)||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly||int64_t(d->sourceAttack41.damage)*6>(std::numeric_limits<int>::max)())return;
 float x=0,y=0;UltimateIceShroomPoint41(key.board,p->mPlantCol,p->mRow,x,y);
 (void)ApplyNativeSourceDoom41(key.board,x,y,p->mPlantCol,p->mRow,true,true,d->sourceAttack41.damage*6,992);
}
}
void CaptureNativeSourceUltimateIceTarget41(const Plant*p,NativePlantData&out)
{
 if(!p||out.kind!=992||!FusionUsesSource41Plant(992))return;
 const auto*z=p->mBoard->mZombies.DataArrayTryToGet(uint32_t(p->mTargetZombieID));const auto*d=GetNativeSourceZombieData(z);
 // Read-only DTO normalization of Unity-null target references. No actor,
 // clock or random source is changed during snapshot capture.
 if(!z||z->mDead||!d||z->mNetId!=out.waterTargetId||d->instanceToken!=out.waterTargetToken){out.waterTargetId=0;out.waterTargetToken=0;}
}
