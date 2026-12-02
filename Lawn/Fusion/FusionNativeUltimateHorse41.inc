namespace {
NativeNextZombie343State* UltimateHorseState41(Zombie*z)
{return FleetState41(z);}
bool UltimateHorsePlantAllowed41(Plant*p)
{uint32_t tags=0;bool flying=false,pumpkin=false,pot=false,lily=false;return p&&TryGetNativeSourcePlantTags41(p,tags)&&
 GetNativeRemaining269PlantTags(p,flying,pumpkin,pot,lily)&&!(tags&((1u<<0)|(1u<<14)))&&!lily;}
bool UltimateHorseCurse41(Zombie*z,float value,int column=-1,int row=-1,int radius=0)
{
 SmallDirect41Lifetime owner(z);std::vector<NativePlant41Key>targets;
 if(column<0){if(!CaptureNativeSourcePlantListOrder41(owner.b,targets))return false;}
 else for(int c=column-radius;c<=column+radius;++c)for(int r=row-radius;r<=row+radius;++r){
  if(c<0||c>=owner.b->GetColumnCount()||r<0||r>=GetNativeFusionRowCount(owner.b))continue;
  std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,c,r,cell))return false;targets.insert(targets.end(),cell.begin(),cell.end());}
 for(const auto&key:targets){if(!owner.Same())return true;if(auto*p=FleetPlant41(key);p&&UltimateHorsePlantAllowed41(p))if(!SetNativeSourcePlantCurse41(p,value,false))return false;}
 return true;
}
bool UltimateHorseReviveBudget22941(Zombie*z)
{const uint16_t kinds[]={230};if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,kinds))return false;
 float x=0,y=0;return NativeSourcePoint313(z,Kind(z)==231?UltimateHorseChild23141:UltimateHorseChild22941,x,y);}
bool UltimateHorseShoot41(Zombie*z)
{
 if(!PreflightNativeUltimateHorseShot41(z))return false;auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 if(Kind(z)==230&&s->sourceStatus!=0)return true;float x=0,y=0,gx=0,gy=0,bx=0,by=0;
 const char*path=Kind(z)==229?UltimateHorseMuzzle22941:UltimateHorseMuzzle23041;
 if(!NativeSourcePoint313(z,path,x,y)||!NativeSourceGroundAnchor313(z,gx,gy))return false;
 if(Kind(z)==229)y-=.1f;else x+=s->rootFlip?.4f:-.4f;
 if(!NativeSourcePointToBoard313(z->mBoard,z->mRow,gy,x,y,bx,by))return false;
 const int raw=Kind(z)==229?80:GetNativeSourceZombieBiteDamage(z,500)/5;SmallDirect41Lifetime owner(z);
 if(!CreateNativeSourceCursePea22941(owner.b,z->mRow,bx,by,raw,s->rootFlip?0:6,!z->mMindControlled,Kind(z)==230))return false;
 if(!owner.Same())return true;return LawnNet::NetPlaySourceSound284(owner.app,uint16_t(Sexy::Rand(2)+3),.5f,1.f);
}
bool UltimateHorseStart22941(Zombie*z)
{
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;const auto&h=GetNativeExtendedZombie313Hooks();auto*g=EditNativeSourceGraph313(z);if(!g)return false;
 if(!PlayNativeSourceGraph313(z,*g,0,"tohorse",0,h.graph))return false;
 if(FleetColumn41(z)<z->mBoard->GetColumnCount()-1)return true;SmallDirect41Lifetime owner(z);
 for(int column=owner.b->GetColumnCount()-1;column>=0;--column){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,column,z->mRow,cell))return false;
  if(cell.empty())continue;auto*p=FleetPlant41(cell.front());if(!p)continue;
  float x=0,y=0;if(!p->GetShadowCenter(x,y))return false;x+=p->mShakeOffsetX;y+=p->mShakeOffsetY;float gx=0,gy=0,sx=0,sy=0;
  if(!NativeSourceGroundAnchor313(z,gx,gy)||!NativeBoardPointToSource313(owner.b,z->mRow,gy,x,y,sx,sy))return false;
  const float boardMaxX=float(owner.b->GetColumnCount()-1)*1.35f-4.8f+2.35f;
  sx=(std::max)(sx+1.5f,boardMaxX-7.f);float land=0;if(!NativeSourceRowLandY313(owner.b,sx,z->mRow,land))return false;
  return SetNativeSourceAxis313(z,sx,land);
 }
 return true; // Actual CreateParticle9 is a deferred cosmetic, not movement.
}
bool UltimateHorseRevive22941(Zombie*z)
{
 if(!UltimateHorseReviveBudget22941(z))return false;SmallDirect41Lifetime owner(z);const int row=z->mRow,maximum=z->mBodyMaxHealth;
 float x=0,y=0,land=0;if(!NativeSourcePoint313(z,Kind(z)==231?UltimateHorseChild23141:UltimateHorseChild22941,x,y))return false;
 if(Kind(z)==231)x=(std::max)(x,2.f*1.35f-4.8f);if(!NativeSourceRowLandY313(owner.b,x,row,land))return false;
 if(!LawnNet::NetPlaySourceSound284(owner.app,40,.5f,1.f))return false;
 if(Kind(z)!=231||!z->mMindControlled){auto*child=SpawnNativeExtendedZombieAtAxis313(owner.b,230,row,x,land,false);if(!child)return false;
 child->mBodyMaxHealth=maximum/2;GetNativeSourceZombieData(child)->health=float(maximum/2);child->mBodyHealth=NativeSourceZombieLivenessHealth(float(maximum/2));}
 if(!owner.Same())return true;z=owner.Get();if(!z)return true;
 std::vector<NativePlant41Key>plants;if(Kind(z)==229&&!CaptureNativeSourcePlantListOrder41(owner.b,plants))return false;
 for(const auto&key:plants){if(!owner.Same())return true;if(auto*p=FleetPlant41(key);p&&HasNativeSourcePlantCurse41(p))if(!ExplodeNativeSourcePlantCurse41(p))return false;}
 z=owner.Get();if(!z)return true;EditNativeExtendedZombie313(z)->sourceStatus=0;
 UltimateHorseState41(z)->ultimateHorseBaseDie41=true;return RetireNativeSourceZombie313(z,2);
}
bool UltimateHorseContacts22941(Zombie*z)
{
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;const bool running=s->sourceStatus==36;
 if(!running&&s->sourceStatus==1)return true;std::vector<NativeEternal41Contact>contacts;
 if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;SmallDirect41Lifetime owner(z);
 for(const auto&ref:contacts){z=owner.Get();if(!z)return true;int column=-1,row=-1;
  if(!ref.zombie){auto*p=owner.b->mPlants.DataArrayTryToGet(ref.uid);const auto*d=GetNativePlantData(p);if(p&&d&&p->mNetId==ref.net&&d->instanceToken==ref.token){column=p->mPlantCol;row=p->mRow;}}
  bool returned=false;if(!ApplyNativeSourceBaseCrashContact41(z,ref,1.f,returned))return false;z=owner.Get();if(!z)return true;
  if(!running||!returned||column<0)continue;
  if(auto*p=owner.b->mPlants.DataArrayTryToGet(ref.uid);p&&!p->mDead){column=p->mPlantCol;row=p->mRow;}
  if(!UltimateHorseCurse41(z,10.f,column,row,2))return false;z=owner.Get();if(!z)return true;
  auto*n=UltimateHorseState41(z);auto*now=EditNativeExtendedZombie313(z);if(!n||!now)return false;
  if(!FleetTrigger41(z,FusionSourceGraph313Param::Crash))return false;now->sourceStatus=37;n->ultimateHorseRun22941=10.f;n->ultimateHorseShootable22941=false;
  if(!LawnNet::NetPlaySourceSound284(owner.app,141,.5f,1.f))return false;
 }
 return true;
}
bool UpdateUltimateHorsePair41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*n=UltimateHorseState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 if(!n->ultimateHorseStarted41){if(z->mBoard->mMainCounter<=s.bornFrame)return true;n->ultimateHorseStarted41=true;
  if(Kind(z)==229){if(!UltimateHorseStart22941(z))return false;}
  else{auto*g=EditNativeSourceGraph313(z);if(!g||!PlayNativeSourceGraph313(z,*g,0,"walk2",0,h.graph))return false;}
  z=owner.Get();if(!z)return true;n=UltimateHorseState41(z);if(!n)return false;
 }
 if(Kind(z)==229&&s.sourceStatus==0&&n->ultimateHorseRun22941>0){n->ultimateHorseRun22941=(std::max)(0.f,n->ultimateHorseRun22941-.01f);
  if(n->ultimateHorseRun22941==0){if(!FleetTrigger41(z,FusionSourceGraph313Param::HorseRun41))return false;s.sourceStatus=36;}}
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0){NativeExtendedZombie313Input i;if(!h.input(z,i))return false;
   // Pinned PE CB24=.1, CC3C=.8, CB2C=.2. This depends on the real
   // current theSpeed, including cold/freeze/butter, not attackDamage.
   const float interval=.1f/((std::clamp)(i.sourceSpeed,0.f,1.f)*.8f+.2f);
   if(Kind(z)==229){if(n->ultimateHorseShootable22941&&!FleetTrigger41(z,FusionSourceGraph313Param::Shoot))return false;s.attributeCountdown=interval;
    auto*d=GetNativeSourceZombieData(z);if(d->health<z->mBodyMaxHealth){d->health=(std::min)(d->health+200.f,float(z->mBodyMaxHealth));z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);}
    if(h.randomInt(owner.b,0,3)==0&&!UltimateHorseCurse41(z,.2f))return false;
   }else if(!NativeSourceDeathIgnoresGarlic313(z)){s.attributeCountdown=interval;if(!FleetTrigger41(z,FusionSourceGraph313Param::Shoot))return false;}
  }}
 if(Kind(z)==229&&!(owner.b->mMainCounter&1)){if(!UltimateHorseContacts22941(z))return false;z=owner.Get();if(!z)return true;}
 if(Kind(z)==230){float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
  const float max=float(owner.b->GetColumnCount()-1)*1.35f-4.8f+2.35f;
  if(x>max+3.f||x< -10.f)return RetireNativeSourceZombie313(z,2);
 }
 if(Kind(z)==229&&GetNativeSourceZombieData(z)->health<=0)return RetireNativeSourceZombie313(z,0);
 return true;
}
bool UltimateHorseEventPair41(Zombie*z,FusionSourceGraph313Event event)
{
 if(event==FusionSourceGraph313Event::Shoot)return UltimateHorseShoot41(z);
 if(Kind(z)==229&&event==FusionSourceGraph313Event::HorseEndAction41){auto*n=UltimateHorseState41(z);if(!n)return false;n->ultimateHorseShootable22941=true;return true;}
 if(Kind(z)==229&&event==FusionSourceGraph313Event::HorseDefault41){auto*s=EditNativeExtendedZombie313(z);auto*n=UltimateHorseState41(z);if(!s||!n)return false;s->sourceStatus=0;n->ultimateHorseShootable22941=true;return true;}
 if(Kind(z)==229&&event==FusionSourceGraph313Event::HorseRevive41)return UltimateHorseRevive22941(z);
 if(Kind(z)==229&&event==FusionSourceGraph313Event::HorseMountGone41)return true; // Source method emits only actual PM11.
 return false;
}
}
bool PreflightNativeUltimateHorseShot41(Zombie*z)
{
 if(!Host(z)||(Kind(z)!=229&&Kind(z)!=230))return false;const auto*s=GetNativeExtendedZombie313(z);if(!s)return false;
 if(Kind(z)==230&&s->sourceStatus!=0)return true;
 float x=0,y=0;if(!NativeSourcePoint313(z,Kind(z)==229?UltimateHorseMuzzle22941:UltimateHorseMuzzle23041,x,y))return false;
 return CanCreateNativeSourceCursePea22941(z->mBoard,z->mRow,Kind(z)==229?80:GetNativeSourceZombieBiteDamage(z,500)/5,s->rootFlip?0:6,!z->mMindControlled,Kind(z)==230);
}
bool NativeUltimateHorseDefersBase41(const Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);const auto*s=GetNativeExtendedZombie313(z);const auto*n=FleetState41(z);
 return d&&(d->kind==229||d->kind==231)&&FusionUsesSource41Zombie(d->kind)&&s&&n&&s->sourceStatus==1&&!n->ultimateHorseBaseDie41;
}
bool ApplyNativeUltimateHorseDie41(Zombie*z,int&,bool&consumed)
{
 consumed=false;if(!Host(z)||(Kind(z)!=229&&Kind(z)!=231)||!FusionUsesSource41Zombie(Kind(z)))return true;auto*n=UltimateHorseState41(z);auto*s=EditNativeExtendedZombie313(z);if(!n||!s)return false;
 if(n->ultimateHorseBaseDie41)return true;consumed=true;if(s->sourceStatus==1)return true;
 if(!UltimateHorseReviveBudget22941(z)||!EnsureNativeExtended347Resources(z->mBoard,230))return false;
 s->sourceStatus=1;return FleetTrigger41(z,FusionSourceGraph313Param::Die); // No BaseDie/debuff/points/loot yet.
}
bool ApplyNativeUltimateHorseBody41(Zombie*z,int raw)
{
 if(!Host(z)||(Kind(z)!=229&&Kind(z)!=231&&Kind(z)!=228)||raw<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 const double hp=double(d->health)-raw;if(hp<INT_MIN)return false;d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 s->bodyStage=GargCrack41(int64_t(d->health),z->mBodyMaxHealth);return true;
}
