// Included after the genuine Tower geometry/current-damage helpers.
bool TowerNut41Kind(uint16_t kind){return kind==353||kind==367;}
void TowerNut41ReplaceSprite(Plant*p)
{
 const int maximum=p->mPlantMaxHealth,health=p->mPlantHealth;
 // Source uses strict comparisons. Equality at either third retains the
 // last written child visibility; recovery/Upgrade do not invoke this method.
 const int third=maximum/3,twoThirds=SourcePlantDamage41Subtract(maximum,-maximum)/3;
 auto*d=GetNativePlantData(p);
 if(health>twoThirds)d->damageStage=0;
 else if(health>third&&health<twoThirds)d->damageStage=1;
 else if(health<third)d->damageStage=2;
}
bool TowerNut41Contact(Plant*p,Zombie*z)
{
 std::vector<FusionAnimationBoxCollider303> boxes;
 std::array<MiasmaPoint41,8> polygon;uint8_t count=0;bool enabled=false;
 if(!GetNativeSourcePlantRootBoxes41(p,boxes)||!QueryNativeSourceRawRootCollider41(z,polygon,count,enabled)||!enabled)return false;
 for(const auto&box:boxes)if(box.enabled&&box.nodeActive){
  std::array<MiasmaPoint41,4> plant;
  for(unsigned i=0;i<4;++i)plant[i]={box.corners[i][0],box.corners[i][1]};
  if(SourceMine41PolygonsTouch(plant,{polygon.data(),count}))return true;
 }return false;
}
bool TowerNut41CrashTarget(Plant*p,Zombie*z,float x,float y)
{
 const auto*d=GetNativeSourceZombieData(z);
 return z&&d&&!z->mMindControlled&&z->mRow==p->mRow&&ShooterGroup41Land(GetNativeFusionZombieStatus(z))&&Tower41Circle(z,x,y,1);
}
bool TowerNut41Crash(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||key.kind!=367)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 std::vector<NativePoisonRecipient41> targets;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!TowerNut41CrashTarget(p,z,x,y))continue;
  NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;targets.push_back(victim);}
 // AnimCrash first re-enables all colliders. The common graph committed its
 // second marker before this callback, so the public collider gate is on now.
 const auto upgrade=GetNativePlantData(p)->sourceTower41.upgradeType;
 const float multiplier=upgrade==3?1.f+.5f*float(targets.size()):1.f;
 for(const auto&victim:targets){
  if(!(p=Tower41Allocated(key)))return true;int raw=0;if(!Tower41Damage(p,raw))return false;
  if(upgrade==3){const float scaled=float(raw)*multiplier;
   if(!std::isfinite(scaled)||double(scaled)>=2147483648.)return false;raw=int(scaled);}
  // Captured membership survives callbacks. Do not select/filter a second list.
  if(auto*z=ResolveNativePoisonRecipient41(victim))(void)ApplyNativeSourceTypedDamage41(z,11,raw,367,false);
 }
 if(upgrade==2){if(!(p=Tower41Allocated(key)))return true;int raw=0;if(!Tower41Damage(p,raw))return false;
  (void)RecoverNativeSourcePlantAllocated41(key,raw/2);}
 if(Tower41Allocated(key))LawnNet::NetPlaySourceSound284(key.app,74,.3f,1.f);
 return true;
}
bool UpdateTowerNut41Fixed(Plant*p,bool active)
{
 auto*d=GetNativePlantData(p);if(!TowerNut41Kind(d->kind)||(p->mBoard->mMainCounter&1))return true;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 if(d->kind==353){
  d->sourceTowerNutSpeed41=d->animationSpeed; // Actual FixedUpdate reset, including inactive plants.
  for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);
   if(!z||!GetNativeSourceZombieData(z)||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)==1)continue;
   // Ordinary PvZ eating targets use FindPlantTarget, not mTargetPlantID
   // (the latter belongs to special native actors such as Bungee).
   if(z->FindPlantTarget(ATTACKTYPE_CHEW)==p&&TowerNut41Contact(p,z)){d->sourceTowerNutSpeed41=0;break;}}
 }else if(active&&!d->batchMode){
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
  for(auto uid:order)if(TowerNut41CrashTarget(p,p->mBoard->mZombies.DataArrayTryToGet(uid),x,y)){
   d->batchMode=32;d->sourceAttack41.timeline.shootQueued=true;break;}
 }return true;
}
