// Actual PortalBalloonZombie250; fake and fakeTarget belong to the HOST actor.
namespace {
NativeNextZombie343State* PortalBalloon250State(const Zombie*z)
{
 if(!z||!z->mApp||z->mApp->mBoard!=z->mBoard||Kind(z)!=250)return nullptr;
 auto*c=GetNativeContext(z->mBoard);const auto*d=GetNativeSourceZombieData(z);if(!c||!d)return nullptr;
 const auto uid=z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z));if(uid!=d->instanceToken)return nullptr;
 const auto it=c->nextZombies343.find(uid);return it==c->nextZombies343.end()?nullptr:&it->second;
}
Zombie* PortalBalloon250Child(Zombie*z)
{
 auto*s=PortalBalloon250State(z);if(!s||!s->portalBalloonChild250||s->portalBalloonChild250==GetNativeSourceZombieData(z)->instanceToken)return nullptr;
 auto*q=z->mBoard->mZombies.DataArrayTryToGet(s->portalBalloonChild250);const auto*d=GetNativeSourceZombieData(q);
 return q&&!q->mDead&&q->mNetId==s->portalBalloonChildNet250&&d&&d->kind==250&&d->instanceToken==s->portalBalloonChildToken250?q:nullptr;
}
Plant* PortalBalloon250Plant(const NativePlant41Key&key)
{
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts)||facts.dead)return nullptr;
 return key.board->mPlants.DataArrayTryToGet(key.fullUid);
}
bool UpdatePortalBalloon250_41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*next=PortalBalloon250State(z);if(!next||!next->portalBalloonStarted250)return false;
 if(z->mBoard->mMainCounter&1)return true;const SmallDirect41Lifetime owner(z);
 float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;const int column=int((x+5.6f)/1.35f);
 if(next->portalBalloonFake250)return column>1||FallNativePortalBalloon250_41(z);
 if(s.sourceStatus!=10||z->mMindControlled)return true;
 // Actual Lawnf.Get3x3Plants: COLUMN outer, ROW inner, each real BoardGrid
 // component list in its insertion order. No flying/attacker-only filter.
 std::vector<NativePlant41Key>recipients;
 for(int col=column-1;col<=column+1;++col)for(int row=z->mRow-1;row<=z->mRow+1;++row){
  if(col<0||col>=z->mBoard->GetColumnCount()||row<0||row>=GetNativeFusionRowCount(z->mBoard))continue;
  std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(z->mBoard,col,row,cell))return false;
  recipients.insert(recipients.end(),cell.begin(),cell.end());
 }
 for(const auto&key:recipients)if(auto*p=PortalBalloon250Plant(key);p&&!HasNativeSourcePortalBalloon102_41(p)&&!CanSetNativeSourcePortalBalloon102_41(p))return false;
 for(const auto&key:recipients){if(!(z=owner.Get()))return true;if(auto*p=PortalBalloon250Plant(key);p&&!HasNativeSourcePortalBalloon102_41(p)&&!SetNativeSourcePortalBalloon102_41(p))return false;}
 return true;
}
}
bool IsNativeSourcePortalBalloon250Fake41(const Zombie*z)
{const auto*s=PortalBalloon250State(z);return s&&s->portalBalloonFake250;}
bool NativePortalBalloon250Started41(const Zombie*z)
{const auto*s=PortalBalloon250State(z);return s&&s->portalBalloonStarted250;}
bool StartNativePortalBalloon250_41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=250)return false;auto*next=PortalBalloon250State(z);auto*s=EditNativeExtendedZombie313(z);
 if(!next||!s)return false;if(next->portalBalloonStarted250)return true;const SmallDirect41Lifetime owner(z);
 if(!next->portalBalloonFake250){
  const uint16_t one[]={250};FusionSourceDeathBudget319 peak;
  if(!GetNativeSourceZombieBirthBudget319(z->mBoard,one,peak)||!CanAllocateNativeSourceBudget319(z->mBoard,peak))return false;
  // Source chooses uniformly from ALL actual rows before the ordinary hostile
  // factory; it does not inherit the original parent's allegiance or level.
  for(int row=0;row<GetNativeFusionRowCount(z->mBoard);++row){NativeSourceZombieSpawnRequest r;r.kind=250;r.row=row;if(!CanSpawnNativeSourceZombie(z->mBoard,r))return false;}
 }
 next->portalBalloonStarted250=true;s->sourceStatus=10;
 const auto&h=GetNativeExtendedZombie313Hooks();h.sound(z,86,.5f);if(next->portalBalloonFake250)return true;
 float x=0,y=0;if(!NativeSourcePoint313(z,"",x,y))return false;
 NativeSourceZombieSpawnRequest request;request.kind=250;request.row=h.randomInt(z->mBoard,0,GetNativeFusionRowCount(z->mBoard));
 request.positioned=true;request.shadowX=float(z->mBoard->GetCellCenterX(0,request.row)+(x+4.8f)*kFusionBasePixelsX);
 auto*child=SpawnNativeSourceZombie(z->mBoard,request);if(!owner.Same())return true;if(!child)return false;
 auto*copy=PortalBalloon250State(child);auto*d=GetNativeSourceZombieData(child);if(!copy||!d)return false;
 // Actual +2C8 fake and +14E/+153 isSplited/revived are assigned together
 // before this child's deferred Start. In ordinary world the latter two have
 // no extra branch beyond this same genuine clone identity.
 copy->portalBalloonFake250=true;d->originSpeed*=3.f;
 float cx=0,cy=0;if(!NativeSourcePoint313(child,"",cx,cy)||!SetNativeSourceAxis313(child,x,cy))return false;
 const auto childUid=owner.b->mZombies.DataArrayGetID(child),childToken=d->instanceToken;const auto childNet=child->mNetId;
 if(!(z=owner.Get()))return true;next=PortalBalloon250State(z);if(!next)return false;
 next->portalBalloonChild250=childUid;next->portalBalloonChildToken250=childToken;next->portalBalloonChildNet250=childNet;return true;
}
bool CanFallNativePortalBalloon250_41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=250)return false;const auto*s=GetNativeExtendedZombie313(z);const auto*next=PortalBalloon250State(z);if(!s||!next)return false;if(s->fallen)return true;
 if(!EnsureNativeNpc41Effect(z->mBoard,11)||!LawnNet::NetSourceSound284Ready(z->mApp,77))return false;
 float x=0,y=0;if(!NativeSourcePoint313(z,next->portalBalloonFake250?"Zombie_balloon_body1":"Shadow",x,y))return false;
 const int col=int((x+5.6f)/1.35f);const bool water=!next->portalBalloonFake250&&col>=0&&col<z->mBoard->GetColumnCount()&&z->mBoard->IsPoolSquare(col,z->mRow);
 if(next->portalBalloonFake250||water)return CanRetireNativeSourceZombie313(z,2);
 const auto*row=GetNativeZombieGarlicData(z);return !row||row->phase==GarlicActionPhase::Idle;
}
bool FallNativePortalBalloon250_41(Zombie*z)
{
 if(!CanFallNativePortalBalloon250_41(z))return false;auto*s=EditNativeExtendedZombie313(z);if(s->fallen)return true;
 const SmallDirect41Lifetime owner(z);const bool fake=IsNativeSourcePortalBalloon250Fake41(z);s->fallen=true;
 const auto&h=GetNativeExtendedZombie313Hooks();h.sound(z,77,.5f);float x=0,y=0;
 if(fake){
  if(!GetNativeSourceZombie269NodePoint(z,"Zombie_balloon_body1",x,y))return false;SpawnNativeNpc41Effect(owner.b,11,x,y,z->mRenderOrder+1,true);
  return !(z=owner.Get())||RetireNativeSourceZombie313(z,2);
 }
 s->sourceStatus=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;const int col=int((x+5.6f)/1.35f);
 if(col>=0&&col<z->mBoard->GetColumnCount()&&z->mBoard->IsPoolSquare(col,z->mRow))return RetireNativeSourceZombie313(z,2);
 z->mHelmMaxHealth=z->mHelmHealth=z->mHelmMaxHealth/3;z->mHelmType=HELMTYPE_BUCKET;
 if(!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::PortalBalloonLanded250))return false;
 auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Fall);
 if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;SpawnNativeNpc41Effect(owner.b,11,x,y-.7f*float(GetNativeFusionPixelsY(owner.b)),z->mRenderOrder+1,true);
 if(!(z=owner.Get()))return true;const int distances[]={0,-1,-2,1};const int draw=h.randomInt(owner.b,0,4);if(draw<0||draw>=4||!ApplyNativeSourceRealKnockBack41(z,float(distances[draw])))return false;
 if(!(z=owner.Get()))return true;const int move=h.randomInt(owner.b,0,3);if(move<0||move>=3)return false;
 if(move&&!MoveNativeSourceAdjacentRow41(z,false,true))return false;
 if(!(z=owner.Get()))return true;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 SpawnNativeNpc41Effect(owner.b,11,x,y-.7f*float(GetNativeFusionPixelsY(owner.b)),z->mRenderOrder+1,true);return true;
}
bool ApplyNativePortalBalloon250Armor41(Zombie*z,int damage,int&remaining)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->kind!=250||!FusionUsesSource41Zombie(250))return false;
 remaining=0;if(!Host(z)||damage<0)return true;auto*s=EditNativeExtendedZombie313(z);if(!s)return true;
 const int hp=z->mHelmHealth;
 if(s->sourceStatus==10){if(damage>=hp){if(!FallNativePortalBalloon250_41(z))s->failed=true;return true;}z->mHelmHealth=hp-damage;return true;}
 if(damage>=hp){z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;remaining=damage-hp;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);return true;}
 z->mHelmHealth=hp-damage;if(!RefreshNativeSourceFirstArmorBroken41(z))s->failed=true;return true;
}
bool PortalBalloon250Death41(Zombie*z)
{
 if(!Host(z)||Kind(z)!=250)return false;auto*child=PortalBalloon250Child(z);
 return !child||FallNativePortalBalloon250_41(child);
}
