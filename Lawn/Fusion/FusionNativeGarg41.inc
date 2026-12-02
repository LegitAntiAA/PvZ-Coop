// Actual Drown/Armed/UltiWater/Gold Gargantuar4.1. Host gameplay uses the
// existing owner generation, source graph clocks, typed damage and obstacle.
#include "FusionSourceGarg41Bindings.inc"
namespace {
bool GargAuthority41(const Zombie*z)
{return Host(z)&&FusionSourceGargFamily41Kind(Kind(z))&&FusionUsesSource41Zombie(Kind(z));}
NativeNextZombie343State* GargState41(Zombie*z)
{auto*c=z?GetNativeContext(z->mBoard):nullptr;if(!c)return nullptr;auto i=c->nextZombies343.find(z->mBoard->mZombies.DataArrayGetID(z));return i==c->nextZombies343.end()?nullptr:&i->second;}
bool GargTrigger41(Zombie*z,FusionSourceGraph313Param p)
{auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(p);return true;}
uint8_t GargCrack41(int64_t hp,int maximum)
{const float h=float(hp),m=float(maximum),third=m/3.f;return h>(m+m)/3.f?0:h>third&&h<=(m+m)/3.f?1:2;}
Plant* GargPlant41(const NativePlant41Key&key)
{NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||f.dead)return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&!(d->crushFlags366&2)?p:nullptr;}
Zombie* GargChild41(const SmallDirect41Lifetime&owner,const NativeEternal41Contact&ref)
{auto*q=owner.Same()?owner.b->mZombies.DataArrayTryToGet(ref.uid):nullptr;const auto*d=GetNativeSourceZombieData(q);return q&&d&&d->kind==ref.kind&&d->instanceToken==ref.token&&q->mNetId==ref.net?q:nullptr;}
bool GargCrashable41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d)return false;
 bool nut=false,big=false,cal=false,umbrella=false,rock=false;int level=0;
 if(!GetNativeExtendedZombie313Hooks().plantTraits(p,nut,big,level,cal,umbrella,rock))return false;
 return !NativeSourceShield43Guarding41(p)&&!GargUncrashableCategory41(d->kind)&&!(d->sourceDamage41.jigsawMask&(1u<<7))&&
  !NativeSource41PotBlocksCrush(p)&&!NativeBatchPlantInvincible(p)&&
  !(nut&&level>=3)&&d->kind!=931&&d->kind!=976&&d->kind!=1095;
}
bool GargProtect41(Zombie*z,Plant*p,bool&protectedPlant)
{
 protectedPlant=!p||p->mDead;if(protectedPlant)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 const auto kind=key.kind;
 if(kind==938){protectedPlant=true;return ApplyNativeSourcePlantCrashed366(p,z,0);} // Actual GoldHypnoDoom.Crashed(false,0,z).
 // 5007 inherits GoldHypnoDoom but is not an admitted ordinary plant factory.
 if(kind==5007)return false;
 if(!GargCaltropProtectLineage41(kind))return true;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(z->mBoard,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&cover:cell){auto*q=GargPlant41(cover);if(!q||cover.kind!=1464||q->mPlantHealth<=0)continue;
  protectedPlant=true;return NativeSourcePumpkinCrashed41(q);}
 return true;
}
bool GargCrashPlant41(Zombie*z,const NativePlant41Key&key,bool crash)
{
 SmallDirect41Lifetime owner(z);auto*p=GargPlant41(key);bool protect=false;
 if(!GargProtect41(z,p,protect))return false;if(protect)return true;
 z=owner.Get();p=GargPlant41(key);if(!z||!p)return true;
 if(!crash){
  p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
  const auto*d=GetNativeSourceZombieData(z);const auto*s=GetNativeExtendedZombie313(z);
  const int attack=Kind(z)==241&&s?s->attackDamage:500;
  const int64_t wide=int64_t(attack)*d->sourceLevel41;
  if(wide<0||wide>(std::numeric_limits<int>::max)())return false;
  const int hits=Kind(z)==233&&d->sourceArmedEye23341==1?5:1;
  for(int n=0;n<hits;++n){z=owner.Get();p=GargPlant41(key);if(!z||!p)return true;ApplyNativeSourcePlantDamage(p,int(wide),20);}
  return true;
 }
 const auto&h=GetNativeExtendedZombie313Hooks();
 // Drown's WaterSplat is cosmetic. Its real independent sound75 precedes the
 // same virtual Crashed(true,Random.Range(8,10),damageMaker).
 if(Kind(z)==76||Kind(z)==240)h.sound(z,75,.5f);
 const int sound=h.randomInt(z->mBoard,8,10);if(sound<8||sound>=10)return false;
 return ApplyNativeSourcePlantCrashed366(p,z,sound);
}
// Physics overlap uses the actual imported plant/root colliders, including
// every collider identity. sharedCols is the real source32-element buffer.
bool GargContacts41(Zombie*z,std::vector<NativeEternal41Contact>&out)
{
 float sx=0,sy=0,gx=0,gy=0,x=0,y=0;
 if(!NativeSourcePoint313(z,"axis",sx,sy)||!NativeSourceGroundAnchor313(z,gx,gy)||
  !NativeSourcePointToBoard313(z->mBoard,z->mRow,gy,sx+(z->mMindControlled?1.f:-1.f),sy+1.f,x,y))return false;
 const double wx=.65*kFusionBasePixelsX,wy=GetNativeFusionPixelsY(z->mBoard);
 const std::array<MiasmaPoint41,4>box{{{x-wx,y-wy},{x+wx,y-wy},{x+wx,y+wy},{x-wx,y+wy}}};
 std::vector<NativeEternal41Contact>hits;
 if(!z->mMindControlled){Plant*p=nullptr;while(z->mBoard->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||(d->crushFlags366&2))continue;
  std::vector<FusionAnimationBoxCollider303>cols;if(!GetNativeSourcePlantRootBoxes41(p,cols))return false;
  for(const auto&col:cols){if(!col.enabled||!col.nodeActive)continue;std::array<MiasmaPoint41,4>q;
   for(size_t n=0;n<4;++n)q[n]={col.corners[n][0],col.corners[n][1]};
   if(SourceMine41PolygonsTouch(box,q))hits.push_back({z->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,col.fileId,false});
   if(hits.size()==32){out=std::move(hits);return true;}}
 }}
 Zombie*q=nullptr;while(z->mBoard->IterateZombies(q)){
  const auto*d=GetNativeSourceZombieData(q);if(q==z||q->mDead||!d||q->mMindControlled==z->mMindControlled)continue;
  std::array<MiasmaPoint41,8>polygon;uint8_t n=0;bool active=false;
  if(!QueryNativeMiasmaRootCollider41(q,polygon,n,active))return false;
  if(active&&SourceMine41PolygonsTouch(box,{polygon.data(),n}))hits.push_back({z->mBoard->mZombies.DataArrayGetID(q),d->instanceToken,q->mNetId,d->kind,0,true});
  if(hits.size()==32)break;
 }
 out=std::move(hits);return true;
}
bool GargProbe41(Zombie*z)
{
 z->mIsEating=false;NativeExtendedZombie313Input i;const auto&h=GetNativeExtendedZombie313Hooks();
 if(!h.input(z,i))return false;
 if(!z->mMindControlled&&i.sourceAxisX>=i.sourceRightBoundary)return true;
 SmallDirect41Lifetime owner(z);std::vector<NativeEternal41Contact>hits;if(!GargContacts41(z,hits))return false;
 for(const auto&ref:hits){if(ref.zombie){auto*q=GargChild41(owner,ref);if(q&&q->mRow==z->mRow){const int status=GetNativeFusionZombieStatus(q);if(status!=10&&status!=12){z->mIsEating=true;break;}}}
  else{auto*p=HorsePlant41(owner,ref);if(!p||p->mRow!=z->mRow||LevitationPickaxeStar41(ref.kind))continue;
   uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(!(tags&1u)){z->mIsEating=true;break;}}}
 return true;
}
bool GargHammer41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!d||!s)return false;
 if(d->beforeDying||s->sourceStatus==1)return true;
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 h.sound(z,74,.5f);h.shake(z->mBoard,.05f);
 std::vector<NativeEternal41Contact>hits;if(!GargContacts41(z,hits))return false;std::vector<int>columns;
 for(const auto&ref:hits){z=owner.Get();if(!z)return true;
  if(ref.zombie){auto*q=GargChild41(owner,ref);if(!q||q->mDead||q->mRow!=z->mRow||q->mMindControlled==z->mMindControlled)continue;
   const int status=GetNativeFusionZombieStatus(q);if(status==10||status==12)continue;
   const int raw=NativeExtended347AttackDamage(z,FindFusionExtendedZombie347Profile(Kind(z))->biteDamage);
   if(raw<0||!ApplyNativeSourceTypedDamage41(q,4,raw,268,false))return false;
  }else if(!z->mMindControlled){auto*p=HorsePlant41(owner,ref);if(!p||p->mRow!=z->mRow||LevitationPickaxeStar41(ref.kind)||FusionSourcePlantIsBigNut313(ref.kind))continue;
   if(std::find(columns.begin(),columns.end(),p->mPlantCol)==columns.end())columns.push_back(p->mPlantCol);
   if(GargPlantwalker41(ref.kind)){NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!GargCrashPlant41(z,key,GargCrashable41(p)))return false;}}
 }
 for(int column:columns){z=owner.Get();if(!z)return true;std::vector<NativePlant41Key>cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,column,z->mRow,cell))return false;
  bool uncrashable=false;for(const auto&key:cell)if(auto*p=GargPlant41(key);p&&!GargCrashable41(p)){uncrashable=true;break;}
  for(const auto&key:cell){z=owner.Get();if(!z)return true;auto*p=GargPlant41(key);if(!p||uncrashable&&GargLily41(key.kind))continue;
   if(!GargCrashPlant41(z,key,GargCrashable41(p)))return false;}
 }
 return true;
}
bool GargThrow41(Zombie*z)
{
 if(z->mMindControlled)return true;SmallDirect41Lifetime owner(z);const auto kind=Kind(z);
 if(!CanNativeGarg41Event(z,FusionSourceGraph313Event::Throw))return false;
 GetNativeSourceZombieData(z)->sourceDrownGargWeapons41=0;
 const auto&h=GetNativeDrownWeapon313Hooks();const int count=kind==76?4:7;
 for(int n=0;n<count;++n){z=owner.Get();if(!z)return true;float x=0,y=0;
  if(!GetNativeSourceZombie269NodePoint(z,kind==76?GargMuzzle76_41:GargWeapons240_41[n],x,y))return false;
  if(kind==76){x+=h.randomFloat(owner.b,-.5f,.5f)*float(kFusionBasePixelsX);y-=h.randomFloat(owner.b,-.3f,.3f)*float(GetNativeFusionPixelsY(owner.b));}
  FusionSourceObstacle313Spawn q;q.row=z->mRow;q.variant=1;q.drownSource41=true;q.ownerId=z->mNetId;q.ownerToken=GetNativeSourceZombieData(z)->instanceToken;
  q.centerX=x;q.centerY=y;q.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z->mRow,0);float gx=0;
  if(!NativeSourceGroundAnchor313(z,gx,q.groundY)||!h.spawn(owner.b,q))return false;
 }
 if(kind==240)if((z=owner.Get()))if(auto*s=EditNativeExtendedZombie313(z))s->attributeCountdown=1.f;
 return true;
}
bool GoldParticle11_41(Zombie*z)
{float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 return SpawnNativeNpc41Effect(z->mBoard,11,x,y-float(.5*GetNativeFusionPixelsY(z->mBoard)),z->mRenderOrder,true)!=nullptr;}
bool GoldRise41(Zombie*z)
{
 if(!CanNativeGarg41Event(z,FusionSourceGraph313Event::GargRise41))return false;
 SmallDirect41Lifetime owner(z);float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 const int hp=z->mBodyMaxHealth/3,armor=z->mHelmMaxHealth/3;
 for(int row=0;row<GetNativeFusionRowCount(owner.b);++row){if(owner.b->mPlantRow[row]==PLANTROW_POOL)continue;
  z=owner.Get();if(!z)return true;NativeSourceZombieSpawnRequest request;request.kind=233;request.row=row;request.positioned=true;request.shadowX=x;
  auto*child=SpawnNativeSourceZombie(owner.b,request);if(!child)return false;
  auto*d=GetNativeSourceZombieData(child);if(!d)return false;d->health=float(hp);child->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);child->mBodyMaxHealth=hp;
  child->mHelmHealth=child->mHelmMaxHealth=armor; // Source writes both directly, even when its armor reference is null.
  z=owner.Get();if(!z)return true;auto*next=GargState41(z);if(!next)return false;
  next->goldChildren241_41.push_back({owner.b->mZombies.DataArrayGetID(child),d->instanceToken,child->mNetId,233,0,true});
  if(!GoldParticle11_41(child))return false;
 }
 z=owner.Get();if(!z)return true;auto*next=GargState41(z);if(!next)return false;
 // StartCoroutine runs its first RemoveAll synchronously, then waits1s.
 next->goldCheckSeconds241_41=1;next->goldCheckSteps241_41=15;
 std::erase_if(next->goldChildren241_41,[&](const auto&ref){auto*q=GargChild41(owner,ref);const auto*d=GetNativeSourceZombieData(q);return !q||!d||d->health<=0;});
 return true;
}
bool GoldGrowOnce41(Zombie*z)
{
 const float scale=z->mScaleZombie+.002f/GargRootScale241_41;if(!std::isfinite(scale)||scale<=0||scale>8)return false;
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
 z->mScaleZombie=scale;if(auto*a=GetNativeZombieActionData(z))a->scale=scale;
 return SetNativeSourceAxis313(z,x,y); // Actual AdjustPosition keeps the old Shadow.
}
bool GoldEndBigger41(Zombie*z)
{
 auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);auto*next=GargState41(z);if(!d||!s||!next)return false;
 const double health=double(d->health)*2,maximum=double(z->mBodyMaxHealth)*2;
 if(!std::isfinite(health)||health<(std::numeric_limits<int>::min)()||health>=(double((std::numeric_limits<int>::max)())+1)||maximum<0||maximum>(std::numeric_limits<int>::max)())return false;
 next->goldGrowing241_41=false;d->health=float(health);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);z->mBodyMaxHealth=int(maximum);
 s->attackDamage=std::bit_cast<int32_t>(std::bit_cast<uint32_t>(s->attackDamage)*2u);
 d->sourceGoldGarg241Flags&=~SourceGoldGargWudi241;return true;
}
bool GoldBigCrash41(Zombie*z)
{
 auto*d=GetNativeSourceZombieData(z);auto*s=GetNativeExtendedZombie313(z);auto*next=GargState41(z);if(!d||!s||!next)return false;
 if(!(d->sourceGoldGarg241Flags&SourceGoldGargBigCrash241))return true;
 d->sourceGoldGarg241Flags&=~SourceGoldGargBigCrash241;
 // Actual unchecked attributeCount*theAttackDamage, converted to F32, *0.2.
 const int32_t product=std::bit_cast<int32_t>(uint32_t(next->goldAttributeCount241_41)*std::bit_cast<uint32_t>(s->attackDamage));
 const float f=float(product)*.2f;if(!std::isfinite(f)||f<0||f>=2147483648.f)return false;const int raw=int(f);
 SmallDirect41Lifetime owner(z);std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(owner.b,plants))return false;
 for(const auto&key:plants){z=owner.Get();if(!z)return true;if(auto*p=GargPlant41(key)){ApplyNativeSourcePlantDamage(p,raw,0);if((p=GargPlant41(key)))p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);}}
 z=owner.Get();if(z){const auto&h=GetNativeExtendedZombie313Hooks();h.shake(owner.b,.15f);h.sound(z,41,.5f);}return true;
}
bool GargEvent41(Zombie*z,FusionSourceGraph313Event event)
{
 const auto&h=GetNativeExtendedZombie313Hooks();
 switch(event){
 case FusionSourceGraph313Event::Throw:return GargThrow41(z);
 case FusionSourceGraph313Event::Crash:
 case FusionSourceGraph313Event::GargCrash2_41:{SmallDirect41Lifetime owner(z);if(!GargHammer41(z))return false;z=owner.Get();if(!z)return true;
  const auto*d=GetNativeSourceZombieData(z);
  if(event==FusionSourceGraph313Event::Crash&&Kind(z)==233){
   if(d->sourceArmedEye23341==2){auto*sd=GetNativeSourceZombieData(z);sd->health=(std::min)(float(z->mBodyMaxHealth),sd->health+float(int(float(z->mBodyMaxHealth)*.2f)));z->mBodyHealth=NativeSourceZombieLivenessHealth(sd->health);
    if(sd->sourceFirstArmorPresent41){z->mHelmHealth=(std::min)(z->mHelmMaxHealth,z->mHelmHealth-int(float(z->mHelmMaxHealth)*-.2f));}}
   if(d->sourceArmedEye23341==3&&!GargTrigger41(z,FusionSourceGraph313Param::Jump))return false;
  }
  return Kind(z)!=241||GoldBigCrash41(z);}
 case FusionSourceGraph313Event::GargRise41:return GoldRise41(z);
 case FusionSourceGraph313Event::GargStartBigger41:{auto*d=GetNativeSourceZombieData(z);auto*next=GargState41(z);if(!d||!next)return false;
  d->sourceGoldGarg241Flags|=SourceGoldGargWudi241;next->goldGrowing241_41=true;if(!GoldGrowOnce41(z))return false;d->sourceGoldGarg241Flags|=SourceGoldGargBigCrash241;return true;}
 case FusionSourceGraph313Event::GargEndBigger41:return GoldEndBigger41(z);
 case FusionSourceGraph313Event::DieSound:h.sound(z,112,.5f);return true;
 case FusionSourceGraph313Event::FallSound:h.sound(z,74,.5f);h.shake(z->mBoard,.05f);return true;
 case FusionSourceGraph313Event::GargInWater41:return true; // Actual sorting/mask/WaterSplat is an explicit cosmetic adapter.
 case FusionSourceGraph313Event::Destroy:z->DieNoLoot();return true;
 default:return false;
 }
}
bool UpdateGarg41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*next=GargState41(z);if(!next)return false;const auto&h=GetNativeExtendedZombie313Hooks();auto*d=GetNativeSourceZombieData(z);
 if(!next->gargStarted41){if(z->mBoard->mMainCounter<=s.bornFrame)return true;
  next->gargStarted41=true;s.sourceStatus=15;
  if(Kind(z)==233){if(d->sourceArmedEye23341==1)d->originSpeed*=2.f;if(d->sourceArmedEye23341==0&&!SetNativeSourceArmor41(z,d->sourceArmor41+200.f))return false;}}
 if(Kind(z)==240){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0){s.attributeCountdown=1.f;if(s.sourceStatus==0&&d->sourceDrownGargWeapons41<7){++d->sourceDrownGargWeapons41;if(d->sourceDrownGargWeapons41==7)s.sourceStatus=15;}}}
 if(Kind(z)==241){SmallDirect41Lifetime owner(z);
  if(next->goldGrowing241_41&&!(z->mBoard->mMainCounter&1)&&!GoldGrowOnce41(z))return false;
  if(next->goldCheckSteps241_41>0){next->goldCheckSeconds241_41-=.01f;
   if(next->goldCheckSeconds241_41<=0){
    if(--next->goldCheckSteps241_41>0){next->goldCheckSeconds241_41=1.f;
     std::erase_if(next->goldChildren241_41,[&](const auto&ref){auto*q=GargChild41(owner,ref);const auto*d=GetNativeSourceZombieData(q);return !q||!d||d->health<=0;});
    }else{const auto children=next->goldChildren241_41;int count=0;
     for(const auto&ref:children){z=owner.Get();if(!z)return true;auto*q=GargChild41(owner,ref);const auto*qd=GetNativeSourceZombieData(q);if(!q||!qd||qd->health<=0||q->mMindControlled)continue;
      if(!GoldParticle11_41(q)||!RetireNativeSourceZombie313(q,2))return false;++count;}
     z=owner.Get();if(!z)return true;next=GargState41(z);if(!next)return false;
     if(count>0){next->goldAttributeCount241_41=count;if(!GargTrigger41(z,FusionSourceGraph313Param::GargSkill41))return false;}next->goldChildren241_41.clear();
    }
   }
  }
 }
 return (z->mBoard->mMainCounter&1)||GargProbe41(z); // Actual OnFixedUpdate is50Hz.
}
}
bool NativeGarg41ControlAllowed(const Zombie*z,FusionControlOperation41 operation)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind))return true;
 if(d->kind==241&&(d->sourceGoldGarg241Flags&SourceGoldGargPurified241)&&operation!=FusionControlOperation41::EatGarlic&&operation!=FusionControlOperation41::Garliced&&operation!=FusionControlOperation41::SetMindControl)return false;
 if(d->kind==233){const auto eye=d->sourceArmedEye23341;
  if(eye==1&&(operation==FusionControlOperation41::SetCold||operation==FusionControlOperation41::SetFreeze))return false;
  if(eye==2&&(operation==FusionControlOperation41::SetPoison||operation==FusionControlOperation41::AddPoisonLevel))return false;
  if(eye==3&&operation==FusionControlOperation41::Buttered)return false;}
 return true;
}
bool NativeGarg41JalaAllowed(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return !d||!FusionUsesSource41Zombie(d->kind)||!(d->kind==233&&d->sourceArmedEye23341==0||d->kind==241&&(d->sourceGoldGarg241Flags&SourceGoldGargPurified241));}
bool NativeGarg41EmberAllowed(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return !d||!FusionUsesSource41Zombie(d->kind)||d->kind!=241||!(d->sourceGoldGarg241Flags&SourceGoldGargPurified241);}
bool NativeGarg41KnockBackNoop(const Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return d&&FusionUsesSource41Zombie(d->kind)&&(d->kind==241||d->kind==233&&d->sourceArmedEye23341==1);}
bool NativeGarg41RawDamage(Zombie*z,int raw,bool fix,int&transformed,bool&immune)
{
 if(!GargAuthority41(z)||raw<0)return false;transformed=raw;immune=false;
 if(Kind(z)==241){const auto*d=GetNativeSourceZombieData(z);auto*next=GargState41(z);if(!next)return false;immune=(d->sourceGoldGarg241Flags&SourceGoldGargWudi241)||!next->goldChildren241_41.empty();return true;}
 if(Kind(z)!=240)return true;
 float value=float(raw);if(!fix){Zombie*q=nullptr;while(z->mBoard->mZombies.IterateNext(q)){
  if(q->mDead||NativeSourceDeathIgnoresGarlic313(q))continue; // Actual Board.zombies membership after BaseDie.
  const auto*d=GetNativeSourceZombieData(q);if(!d)return false;
  if(GargCategory41(d->kind))value*=.9f;}}
 value=(std::max)(1.f,value);
 if(!std::isfinite(value)||value>=2147483648.f)return false;transformed=int(value);return true;
}
bool ApplyNativeGarg41Body(Zombie*z,int damage)
{
 if(!GargAuthority41(z)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 const double health=double(d->health)-damage;if(health<(std::numeric_limits<int>::min)())return false;
 d->health=float(health);const auto kind=Kind(z);
 if(kind==241){
  if(health<z->mBodyMaxHealth/2&&!(d->sourceGoldGarg241Flags&SourceGoldGargPurified241)){
   d->sourceGoldGarg241Flags|=SourceGoldGargPurified241;int count=0;auto*a=GetNativeZombieActionData(z);
   if(a&&a->jalaedOnDeath){a->jalaedOnDeath=false;++count;}
   if(z->mChilledCounter>0){z->SetColdCounters(0,z->mIceTrapCounter);if(auto*c=GetNativeZombieColdData(z))c->chilledTicks=0;++count;}
   if(z->mIceTrapCounter>0){z->SetColdCounters(z->mChilledCounter,0);if(auto*c=GetNativeZombieColdData(z)){c->frozenTicks=0;c->level=0;}++count;}
   // RemoveBuff10 is absent in the admitted ordinary source domain: no writer
   // exists in the pinned call scan. Board.sourceIceDoomFreezeTime41 is distinct.
   if(a&&a->sourceEmberActive41){a->sourceEmberActive41=false;a->sourceEmberRemaining41=0;++count;}
   if(a&&a->poisonRemaining41>0){WarmNativePoison41(z);++count;}
   if(z->mButteredCounter>0){z->RemoveButter();if(auto*b=GetNativeZombieButterData(z)){b->ticks=0;b->visible=false;}++count;}
   if(d->sourceKelpTimes41>0){d->sourceKelpTimes41=0;++count;}
   d->health+=float(int64_t(count)*z->mBodyMaxHealth/10); // Source intentionally permits overheal.
   if(!z->mMindControlled&&!GargTrigger41(z,FusionSourceGraph313Param::Rise))return false;
  }
  if(float(d->health)<float(z->mBodyMaxHealth)*.01f&&!(d->sourceGoldGarg241Flags&SourceGoldGargPardoded241)){
   d->sourceGoldGarg241Flags|=SourceGoldGargPardoded241;d->health=float(int(float(z->mBodyMaxHealth)*.1f));}
 }
 z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 s->bodyStage=GargCrack41(int64_t(d->health),z->mBodyMaxHealth);
 if((kind==76||kind==240)&&s->sourceStatus==15&&!z->mMindControlled){
  const int threshold=kind==240?z->mBodyMaxHealth:z->mBodyMaxHealth/2+z->mBodyMaxHealth%2;
  if(d->health<threshold){s->sourceStatus=0;if(!GargTrigger41(z,FusionSourceGraph313Param::Throw))return false;}}
 return true;
}
bool ApplyNativeGarg41FirstArmor(Zombie*z,int damage,int&overflow)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind)||(d->kind!=233&&d->kind!=241))return false;
 overflow=0;if(!GargAuthority41(z)||damage<0)return true;auto*s=EditNativeExtendedZombie313(z);if(!s)return true;
 const int hp=z->mHelmHealth;if(hp>0&&damage>=hp&&!PlayNativeSourceZombieArmor284(z,true))return true;
 z->mHelmHealth=(std::max)(0,hp-damage);overflow=(std::max)(0,damage-hp);
 if(!z->mHelmHealth){z->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);}
 else s->firstArmorStage=GargCrack41(z->mHelmHealth,z->mHelmMaxHealth);
 return true;
}
bool CanNativeGarg41Event(Zombie*z,FusionSourceGraph313Event event,std::string*error)
{
 if(!GargAuthority41(z))return false;const auto kind=Kind(z);auto*b=z->mBoard;
 if(event==FusionSourceGraph313Event::Throw&&(kind==76||kind==240)){
  if(z->mMindControlled)return true;const unsigned count=kind==76?4:7;
  if(!b->mProjectiles.mBlock||uint64_t(b->mProjectiles.mSize)+count>b->mProjectiles.mMaxSize)return false;
  const auto&h=GetNativeDrownWeapon313Hooks();FusionSourceObstacle313Spawn q;q.variant=1;q.drownSource41=true;q.row=z->mRow;q.ownerId=z->mNetId;q.ownerToken=GetNativeSourceZombieData(z)->instanceToken;
  float gx=0;if(!NativeSourceGroundAnchor313(z,gx,q.groundY))return false;
  for(unsigned n=0;n<count;++n){if(!GetNativeSourceZombie269NodePoint(z,kind==76?GargMuzzle76_41:GargWeapons240_41[n],q.centerX,q.centerY)||!h.prepare(b,q,error))return false;}
 }
 if(event==FusionSourceGraph313Event::GargRise41&&kind==241){
  std::vector<uint16_t>children;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  for(int row=0;row<GetNativeFusionRowCount(b);++row)if(b->mPlantRow[row]!=PLANTROW_POOL){
   NativeSourceZombieSpawnRequest r;r.kind=233;r.row=row;r.positioned=true;r.shadowX=x;if(!CanSpawnNativeSourceZombie(b,r))return false;children.push_back(233);}
  if(!CanAllocateNativeSourceZombieBatch280(b,children,error))return false;
 }
 return true;
}
