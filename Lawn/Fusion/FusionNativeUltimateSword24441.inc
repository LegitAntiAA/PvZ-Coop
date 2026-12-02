namespace {
Plant* SwordPlant24441(Board*b,const NativeEternal41Contact&r)
{auto*p=b->mPlants.DataArrayTryToGet(r.uid);const auto*d=GetNativePlantData(p);return p&&!p->mDead&&p->mNetId==r.net&&d&&d->kind==r.kind&&d->instanceToken==r.token?p:nullptr;}
NativeEternal41Contact SwordPlantRef24441(Plant*p)
{const auto*d=GetNativePlantData(p);return {p->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,0,false};}
bool SwordHit24441(Zombie*z,Plant*p,int damage,int type)
{
 if(!p)return true;SmallDirect41Lifetime owner(z);auto ref=SwordPlantRef24441(p);if(auto*cover=owner.b->GetPumpkinAt(p->mPlantCol,p->mRow))p=cover;
 ref=SwordPlantRef24441(p);ApplyNativeSourcePlantDamage(p,damage,type);if(owner.Same())if((p=SwordPlant24441(owner.b,ref)))p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);return true;
}
bool SwordHammer24441(Zombie*z)
{
 SmallDirect41Lifetime owner(z);if(!LawnNet::NetPlaySourceSound284(owner.app,74,.5f,1.f))return false;
 const auto&h=GetNativeExtendedZombie313Hooks();h.shake(owner.b,.05f);std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(owner.b,plants))return false;
 for(const auto&key:plants){z=owner.Get();if(!z)return true;if(auto*p=FleetPlant41(key))if(!SwordHit24441(z,p,100,0))return false;}return true;
}
bool SwordExplodePulse24441(Zombie*z)
{
 const auto&h=GetNativeExtendedZombie313Hooks();float x=0,y=0;if(!NativeSourcePoint313(z,UltimateSwordCenter24441,x,y))return false;
 y+=h.randomFloat(z->mBoard,0,2);x+=h.randomFloat(z->mBoard,-.2f,.2f);NativeJackbox300Explosion e;
 if(!Explosion(z,z->mRow,x,y,e)||!CanEmitNativeSourceZombieExplosion343(z->mBoard,e,nullptr,16))return false;
 return EmitNativeSourceZombieExplosion343(z->mBoard,e,16);
}
bool SwordExplode24441(Zombie*z)
{
 auto*n=FleetState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);if(!SwordExplodePulse24441(z))return false;
 z=owner.Get();if(z){n=FleetState41(z);if(!n)return false;n->swordExplosions24441.push_back({7,.2f});}return true;
}
bool SwordUseHammer24441(Zombie*z)
{
 SmallDirect41Lifetime owner(z);auto*n=FleetState41(z);if(!n)return false;
 for(int row=0;row<GetNativeFusionRowCount(owner.b);++row){NativePlant41Key chosen{};bool found=false;int maximum=INT_MIN;
  for(int col=0;col<owner.b->GetColumnCount();++col){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,col,row,cell))return false;
   for(const auto&key:cell){auto*p=FleetPlant41(key);if(!p||!UltimateHorsePlantAllowed41(p))continue;if(!found||p->mPlantCol>maximum){maximum=p->mPlantCol;chosen=key;found=true;}}}
  if(found)if(auto*p=FleetPlant41(chosen))n->swordTools24441.push_back({SwordPlantRef24441(p),GetNativeSourceZombieBiteDamage(z,1000),false,.5f});
 }
 return true;
}
bool SwordUseShovel24441(Zombie*z)
{
 auto*n=FleetState41(z);if(!n)return false;std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(z->mBoard,plants))return false;
 Plant*chosen=nullptr;int least=INT_MAX;
 for(const auto&key:plants){auto*p=FleetPlant41(key);const auto*stats=FusionFindPlant(key.kind);if(p&&stats&&UltimateHorsePlantAllowed41(p)&&(!chosen||stats->sunCost<least)){chosen=p;least=stats->sunCost;}}
 if(chosen)n->swordTools24441.push_back({SwordPlantRef24441(chosen),0,true,.5f});return true;
}
bool SwordUseGlove24441(Zombie*z)
{
 SmallDirect41Lifetime owner(z);std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(owner.b,births))return false;
 for(int row=0;row<GetNativeFusionRowCount(owner.b);++row){Zombie*chosen=nullptr;float furthest=0;
  for(auto uid:births){auto*q=owner.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(q);if(!q||q->mDead||!d||q->mMindControlled||q->mRow!=row||NativeSourceDeathIgnoresGarlic313(q)||SwordGloveExcluded24441(d->kind))continue;
   float x=0,y=0;if(!NativeSourcePoint313(q,"axis",x,y))return false;if(!chosen||x>furthest){chosen=q;furthest=x;}}
  if(!chosen)continue;const auto ref=FleetRef41(chosen);const float x=furthest-2.5f;
  // Mouse.MoveZombie rejects out-of-grid destinations unless force=true.
  if(x>=-5.6f&&x<float(owner.b->GetColumnCount())*1.35f-5.6f){float land=0;if(!NativeSourceRowLandY313(owner.b,x,row,land)||!SetNativeSourceAxis313(chosen,x,land))return false;}
  if(!LawnNet::NetPlaySourceSound284(owner.app,23,.5f,1.f))return false;if(!owner.Same())return true;z=owner.Get();if(!z)return true;
  (void)ref; // The instantiated glove is a source cosmetic; movement is immediate.
 }
 return true;
}
bool SwordDefault24441(Zombie*z)
{
 auto*s=EditNativeExtendedZombie313(z);auto*n=FleetState41(z);if(!s||!n)return false;
 const int previous=s->sourceStatus;uint8_t mask=GetNativeSourceSwordTools24441(z->mBoard);
 if(previous==45){s->sourceStatus=46;mask&=~SourceGlove24441;}
 else if(previous==46){s->sourceStatus=47;mask&=~SourceShovel24441;}
 else if(previous==47){s->sourceStatus=48;mask=0;}
 if(!SetNativeSourceSwordTools24441(z->mBoard,mask))return false;n->swordInvulnerable24441=false;
 // Exact Recover(maxHealth), then RemoveBuff(1,2,10,0,4). Effect10 has
 // no ordinary writer; never debit Board.iceDoomFreezeTime for it.
 if(!RecoverNativeSourceZombie41(z,float(z->mBodyMaxHealth)))return false;
 if(auto*cold=GetNativeZombieColdData(z)){if(z->mIceTrapCounter>0)cold->level=0;cold->frozenTicks=0;cold->chilledTicks=0;}z->mChilledCounter=0;
 if(z->mIceTrapCounter>0)z->RemoveIceTrap();z->mButteredCounter=0;z->RemoveButter();if(auto*b=GetNativeZombieButterData(z)){b->ticks=0;b->visible=false;}
 if(auto*a=GetNativeZombieActionData(z)){a->poisonLevel=0;a->poisonTicks=0;a->poisonDamageTicks=0;a->poisonRemaining41=0;a->poisonPulseRemaining41=0;}
 s->attributeCountdown=5;return true;
}
bool UpdateSword24441(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*n=FleetState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 if(!n->ultimateHorseStarted41){if(owner.b->mMainCounter<=s.bornFrame)return true;n->ultimateHorseStarted41=true;
  auto*g=EditNativeSourceGraph313(z);if(!g||!PlayNativeSourceGraph313(z,*g,0,"enter",0,h.graph)||!SetNativeSourceSwordTools24441(owner.b,GetNativeSourceSwordTools24441(owner.b)&~SourceHammer24441))return false;
  if(!HorseBossPosition23141(z,owner.b->GetColumnCount()-3,z->mRow))return false;
 }
 auto jobs=std::move(n->swordTools24441);n->swordTools24441.clear();
 for(auto job:jobs){job.seconds-=.01f;if(job.seconds>0){n->swordTools24441.push_back(job);continue;}
  auto*p=SwordPlant24441(owner.b,job.target);if(!p)continue;
  if(job.shovel){const uint16_t kind=GetNativePlantData(p)->kind;p->Die(7);z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;n->swordShovelled24441.push_back(kind);if(!LawnNet::NetPlaySourceSound284(owner.app,23,.5f,1.f))return false;}
  else{if(!SwordHit24441(z,p,job.damage,0)||!LawnNet::NetPlaySourceSound284(owner.app,64,.5f,1.f))return false;z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;}
 }
 auto pulses=std::move(n->swordExplosions24441);n->swordExplosions24441.clear();
 for(auto pulse:pulses){pulse.second-=.01f;if(pulse.second<=0){if(!SwordExplodePulse24441(z))return false;z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;--pulse.first;pulse.second=.2f;}if(pulse.first>0)n->swordExplosions24441.push_back(pulse);}
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0){
  if(s.sourceStatus==45){s.attributeCountdown=3;if(!SwordUseHammer24441(z))return false;}
  else if(s.sourceStatus==46){s.attributeCountdown=4;if(!SwordUseGlove24441(z))return false;}
  else if(s.sourceStatus==47){s.attributeCountdown=5;if(!SwordUseShovel24441(z))return false;}
  else if(s.sourceStatus==48){s.attributeCountdown=5;if(!SwordUseShovel24441(z)||!SwordUseHammer24441(z)||!SwordUseGlove24441(z))return false;}
  if(s.sourceStatus>=45&&s.sourceStatus<=48&&!FleetTrigger41(z,FusionSourceGraph313Param::SwordSkill41))return false;
  // Actual AttributeEvent divides by the attached ColdEffect.speed.
  if(z->mChilledCounter>0)s.attributeCountdown/=.5f;
 }}
 if(!(owner.b->mMainCounter&1)){std::vector<NativeEternal41Contact>contacts;if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;
  std::vector<NativeEternal41Contact>current;for(const auto&r:contacts)if(r.zombie){current.push_back(r);if(std::find(n->swordEnter24441.begin(),n->swordEnter24441.end(),r)!=n->swordEnter24441.end())continue;
   auto*q=FleetResolve41(owner.b,r);if(q&&q->mMindControlled&&q->mRow==z->mRow&&GetNativeFusionZombieStatus(q)!=10)if(!RetireNativeSourceZombie313(q,0))return false;z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;}
  n->swordEnter24441=std::move(current);
 }
 return true;
}
}
uint8_t GetNativeSourceSwordTools24441(const Board*b)
{if(!b||!IsNativeSourceWorld313(b))return 7;const auto*c=GetNativeContext(b);return c?c->sourceSwordTools24441:7;}
bool SetNativeSourceSwordTools24441(Board*b,uint8_t mask)
{if(mask>7||!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!IsNativeSourceWorld313(b))return false;auto*c=GetNativeContext(b);if(!c)return false;c->sourceSwordTools24441=mask;return true;}
bool NativeSourceSwordTool24441Allowed(const Board*b,uint8_t tool)
{return (tool==1||tool==2||tool==4)&&(GetNativeSourceSwordTools24441(b)&tool)!=0;}
bool NativeSword244DamageInput41(const Zombie*z,int&type,bool&fix,bool&immune)
{immune=false;const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=244||!FusionUsesSource41Zombie(244))return true;const auto*n=FleetState41(z);if(!n)return false;immune=n->swordInvulnerable24441;if(type==11)type=1;fix=false;return true;}
bool ApplyNativeSword244Body41(Zombie*z,int raw)
{auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!Host(z)||!d||d->kind!=244||!s||raw<0)return false;const double hp=double(d->health)-raw;if(hp<INT_MIN)return false;d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);if(s->sourceStatus>=45&&s->sourceStatus<=47)s->bodyStage=uint8_t(s->sourceStatus-45);return true;}
bool PrepareNativeSword244BeforeHealth41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=244||!FusionUsesSource41Zombie(244)||!Host(z)||z->mBoard->mPaused||d->health>0)return true;
 auto*s=EditNativeExtendedZombie313(z);auto*n=FleetState41(z);if(!s||!n)return false;
 if(s->sourceStatus<45||s->sourceStatus>47){n->swordInvulnerable24441=false;return true;}
 GetNativeSourceZombieData(z)->health=1;z->mBodyHealth=1;n->swordInvulnerable24441=true;s->attributeCountdown=15;s->bodyStage=2;
 const auto trigger=s->sourceStatus==45?FusionSourceGraph313Param::SwordTo2_41:s->sourceStatus==46?FusionSourceGraph313Param::SwordTo3_41:FusionSourceGraph313Param::SwordDragon41;
 return FleetTrigger41(z,trigger)&&SwordExplode24441(z);
}
bool NativeSword244DieEvent41(Zombie*z)
{
 auto*n=FleetState41(z);if(!n)return false;if(n->swordDied24441)return true;SmallDirect41Lifetime owner(z);
 for(uint16_t kind:n->swordShovelled24441)if(!CanCreateNativeDroppedCard269(owner.b,kind,0))return false;
 if(owner.b->mCoins.mSize+n->swordShovelled24441.size()>owner.b->mCoins.mMaxSize)return false;
 n->swordDied24441=true;if(!SwordExplode24441(z))return false;z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;
 float x=0,y=0,gx=0,gy=0,bx=0,by=0;if(!NativeSourcePoint313(z,"axis",x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourcePointToBoard313(owner.b,z->mRow,gy,x,y,bx,by))return false;
 for(uint16_t kind:n->swordShovelled24441)if(!CreateNativeDroppedCard269(owner.b,kind,0,bx,by,true))return false;
 return SetNativeSourceSwordTools24441(owner.b,7);
}
