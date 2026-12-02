// Actual Swordshroom overlap box and direct Shoot1/Shoot2 clip callbacks.
bool Sword42Query41(Plant*p,bool big,std::vector<NativePoisonRecipient41>&query)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=42&&d->kind!=1467&&d->kind!=1469)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const float range=d->sourceSwordAttackRange41+(big?1.f:0.f),length=range*1.35f;
 if(!std::isfinite(length))return false;
 if(length>0){const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
  std::array<MiasmaPoint41,4> box={MiasmaPoint41{x,y-1.5f*py},MiasmaPoint41{x+length*px,y-1.5f*py},MiasmaPoint41{x+length*px,y+1.5f*py},MiasmaPoint41{x,y+1.5f*py}};
  std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;const auto*c=GetNativeContext(p->mBoard);
  if(!c||!c->zombieVisuals)return false;
  for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);
   if(!z||z->mDead||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   std::array<MiasmaPoint41,8> points{};uint8_t count=0;bool enabled=false;
   if(!c->zombieVisuals->MiasmaRootCollider41(z,points,count,enabled,true))return false;
   if(!enabled||count<3||!SourceMine41PolygonsTouch({box.data(),box.size()},{points.data(),count}))continue;
   NativePoisonRecipient41 target;if(!CaptureNativePoisonRecipient41(z,target))return false;query.push_back(target);
  }
 }
 return true;
}
bool Sword42Strike41(Plant*p,bool big)
{
 if(!p||!Host(p)||p->mDead||!FusionUsesSource41Plant(GetNativePlantData(p)->kind))return false;
 Shooter33Owner41 owner(p);std::vector<NativePoisonRecipient41> query;if(!Sword42Query41(p,big,query))return false;bool hit=false;
 for(const auto&target:query){p=owner.P(false);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(target);
  if(!z||z->mDead||z->mRow!=p->mRow||!ShooterGroup41Land(GetNativeFusionZombieStatus(z)))continue;
  if(big&&NativeSourceSignalRecipient41(target.kind,false)&&!HasNativeSourceBreakdown41(z)){
   if(!CanApplyNativeSourceSignalBreakdown41(z,p->mPlantCol,p->mRow,false))return false;
   (void)ApplyNativeSourceSignalBreakdown41(z,p->mPlantCol,p->mRow,false);
   if(!owner.World())return true;z=ResolveNativePoisonRecipient41(target);p=owner.P(false);if(!p||!z)continue;
  }
  // Source AttackZombie reads currentAttack at each individual callback. The
  // retained full owner may already have executed Die during a prior hit.
  const auto*pd=GetNativePlantData(p);if(!pd||!NativePlantSourceAttack41Valid(*pd))return false;
  const uint32_t bits=uint32_t(pd->sourceAttack41.damage)*uint32_t(big?15:1);
  const int raw=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
  // The source armor assignment wraps the VIRTUAL AttackZombie call,
  // including real1467/1469 overrides; its DamageInfo callbacks see half armor.
  auto*zd=GetNativeSourceZombieData(z);const float armor=zd->sourceArmor41;
  if(armor>0)zd->sourceArmor41=armor*.5f;
  bool accepted=false;
  if(!big&&pd->kind==1467)accepted=TryNativeSourceSwordShieldHit1467_41(p,z);
  else if(pd->kind==1469)accepted=TryNativeSourceSwordHit1469_41(p,z,big);
  else if(CanApplyNativeSourceTypedDamage41(z,1,raw,pd->kind,false)){(void)ApplyNativeSourceTypedDamage41(z,1,raw,pd->kind,false);accepted=true;}
  if(!owner.World())return true;
  // Actual post-call assignment also applies to retired allocated recipients.
  if(armor>0)if((z=ResolveNativePoisonRecipient41(target)))GetNativeSourceZombieData(z)->sourceArmor41=armor;
  if(!accepted)return false;hit=true;
 }
 if(hit&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(!big)if((p=owner.P(false)))NativeSourceSwordAfterShoot1_1469_41(p);
 if(big)if((p=owner.P(false)))GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=false; // Actual ResetTrigger("shoot").
 return true;
}
bool Sword42Search41(Plant*p)
{
 std::vector<NativePoisonRecipient41> query;if(!Sword42Query41(p,false,query))return false;
 for(const auto&target:query){auto*z=ResolveNativePoisonRecipient41(target);
  if(z&&!z->mDead&&z->mRow==p->mRow&&ShooterGroup41Land(GetNativeFusionZombieStatus(z)))return true;}
 return false;
}
