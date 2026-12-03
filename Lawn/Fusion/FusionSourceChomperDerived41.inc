// Actual4.1 Chomper derivatives. The shared native Bite/ToChew/Swallow clock owns animation.
namespace {
bool DerivedChomper41(const Plant* p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceChomper41DerivedKind(d->kind);}
bool ChomperBoss41(uint16_t k)
{constexpr uint16_t a[]={43,44,46,212,218,219,220,221,222,223,224,228,229,230,231,234,235,243,244,249,259,260,261,339};return std::find(std::begin(a),std::end(a),k)!=std::end(a);}
float ChomperRange41(const Plant*p)
{const auto&d=*GetNativePlantData(p);switch(d.kind){case 1015:case 1486:return 1;case 951:case 1174:return 4;case 1462:return 3;case 1456:return 2.f+float(d.sourceAttributeCount41-1)*.5f;default:return 2;}}
bool ChomperCheck41(const Plant*p,Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mNetGhost)return false;
 const auto k=GetNativePlantData(p)->kind;const int s=GetNativeFusionZombieStatus(z);
 if(k==1486){if(s<0||z->mMindControlled||d->beforeDying||d->sourceCurse13)return false;return s!=1&&s!=7&&s!=12&&s!=21&&s!=22&&s!=23&&s!=24&&s!=44;}
 return SourceChomper41CanAcquire(s,k==1335?false:z->mMindControlled,d->beforeDying,d->sourceCurse13);
}
bool ChomperPolygon41(Zombie*z,float left,float top,float right,float bottom)
{std::array<MiasmaPoint41,8>a;uint8_t n=0;bool active=false,hit=false;return QueryNativeMiasmaRootCollider41(z,a,n,active)&&active&&FusionShulkBoxPolygon41(left,top,right,bottom,{a.data(),n},hit)&&hit;}
bool ChomperCircle41(Zombie*z,float x,float y,float radius)
{std::array<MiasmaPoint41,8>a;uint8_t n=0;bool active=false;if(!QueryNativeMiasmaRootCollider41(z,a,n,active)||!active)return false;for(unsigned i=0;i<n;++i){a[i].x=float((a[i].x-x)/kFusionBasePixelsX);a[i].y=float((a[i].y-y)/GetNativeFusionPixelsY(z->mBoard));}bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{a.data(),n},hit)&&hit;}
bool ChomperAssign41(Plant*p,float seconds)
{auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,seconds,next))return false;*c=next;return true;}
void ChomperDoom41(Plant*p)
{
 const int col=p->mPlantCol+1;if(col>=p->mBoard->GetColumnCount())return;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return;
 // Board.SetDoom uses zeroPosition: GridX-.3, LandY(adjustedX,row)+.5.
 const float x=float(p->mBoard->GetCellCenterX(col,p->mRow)-.3*kFusionBasePixelsX);
 const float y=float(p->mBoard->GetPosYBasedOnRow(x,p->mRow)+50-.2*GetNativeFusionPixelsY(p->mBoard));
 (void)ApplyNativeSourceDoom41(p->mBoard,x,y,col,p->mRow,true,false,raw,1192);
}
void ChomperIcePulse41(const NativePlant41Key& key,float x,float y,int raw)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return;std::vector<ZombieID> hits;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);const int s=GetNativeFusionZombieStatus(z);
  const bool land=s>=0&&(s>=3&&s<=13?(s==4||s==5||s==6||s==8||s==11):s>=16&&s<=24?(s==17||s==18||s==19||s==22):s!=44);
  if(d&&!z->mDead&&d->collisionLayer41==MiasmaSourceLayer41::Zombie&&std::abs(z->mRow-p->mRow)<2&&land&&ChomperCircle41(z,x,y,2))hits.push_back(key.board->ZombieGetID(z));}
 for(auto id:hits){if(!ResolveNativeAttributePlant41(key))return;z=key.board->ZombieTryToGet(id);if(!z||z->mDead)continue;
  ApplyNativeColdSlowFor41(z,1500);AddNativeColdLevel(z,51,0);z=key.board->ZombieTryToGet(id);if(z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,0,raw,key.kind,false);}
}
bool ChomperDerivedBite41(Plant*p,const FusionChomperTiming& timing)
{
 if(!DerivedChomper41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*z=key.board->ZombieTryToGet(p->mTargetZombieID);const auto*zd=GetNativeSourceZombieData(z);
 const auto kind=key.kind;float iceX=0,iceY=0;int raw=0;
 if(kind==1462&&(!GetNativeSourcePlantNodePoint(p,"Chomper_topjaw/Shoot",iceX,iceY)||!GetNativeSourceAttackDamage41(p,raw)))return true;
 bool eat=z&&zd&&!z->mDead&&!zd->beforeDying&&(GetNativeFusionZombieStatus(z)<1||GetNativeFusionZombieStatus(z)>3)&&(kind==1335||!z->mMindControlled);
 // IceChomper.BiteEvent calls base BiteEvent only while its locked victim has Freeze2.
 if(kind==1462&&(!z||z->mIceTrapCounter<=0))eat=false;
 if((kind==1174||kind==951))eat=z&&zd&&!z->mDead&&!z->mMindControlled;
 const bool bigEntered=(kind==1174||kind==951)&&z&&zd&&!z->mDead;
 const bool boss=zd&&ChomperBoss41(zd->kind),garg=zd&&SourceChomper41Gargantuar(zd->kind);
 const bool block=eat&&((kind==1174||kind==951)?boss:kind==1456?(boss||(garg&&GetNativePlantData(p)->sourceAttributeCount41<=2)):garg);
 const bool hypnoReward=eat&&!block&&kind==1335&&z->mMindControlled;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
 if(hypnoReward&&!CanCreateNativeDroppedCard269(key.board,8,0))return true;
 std::vector<ZombieID> victims;float total=0;
 if((kind==1174||kind==951)&&z&&zd&&!z->mDead){
  if(eat&&!block)total=float(GetNativeFusionZombieHealth(z))+float(z->mHelmHealth);
  Zombie*other=nullptr;while(key.board->IterateZombies(other)){
   const auto*s=GetNativeSourceZombieData(other);if(other==z||!s||other->mDead||other->mRow!=p->mRow||!ChomperCheck41(p,other)||ChomperBoss41(s->kind)||s->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
   // Actual Awake range2.5: right-facing length4, width2*2.5+2, origin(root.x,root.y+1).
   const float py=float(GetNativeFusionPixelsY(key.board));if(ChomperPolygon41(other,x,y-4.5f*py,x+4*float(kFusionBasePixelsX),y+2.5f*py))victims.push_back(key.board->ZombieGetID(other));}
 }
 if(block&&!CanApplyNativeSourceTypedDamage41(z,4,40,kind,false))return true;
 if(eat&&!block&&!CanRetireNativeSourceZombie313(z,2))return true;
 for(auto id:victims){auto*t=key.board->ZombieTryToGet(id);if(t&&!CanRetireNativeSourceZombie313(t,2))return true;}
 if(block){(void)ApplyNativeSourceTypedDamage41(z,4,40,kind,false);if(!(p=ResolveNativeAttributePlant41(key)))return true;eat=false;}
 // BigChomper still performs the secondary Chomp after rejecting a Boss primary.
 for(auto id:victims){auto*t=key.board->ZombieTryToGet(id);if(!t||t->mDead)continue;const float health=float(GetNativeFusionZombieHealth(t))+float(t->mHelmHealth);
  (void)RetireNativeSourceZombie313(t,2);total+=health;if(!(p=ResolveNativeAttributePlant41(key)))return true;}
 if(eat){z=key.board->ZombieTryToGet(p->mTargetZombieID);if(!z||z->mDead||!RetireNativeSourceZombie313(z,2))return true;if(!(p=ResolveNativeAttributePlant41(key)))return true;}
 const bool chomp=eat||bigEntered;p->mTargetZombieID=ZOMBIEID_NULL;
 LawnNet::NetPlaySourceSound284(p->mApp,49,.5f,1.f);
 if(chomp){
  float digest=GetNativePlantData(p)->sourceChomperDerived41.digestInterval;
  if((kind==1174||kind==951))digest=std::log((std::max)(1.f,total))*3.f+8.f;
  if(kind==1241){int light=0;if(QueryNativeSourceTerrainLight41(key.board,p->mPlantCol,p->mRow,light))digest=(std::max)(10.f,digest-float(light*10));}
  if(hypnoReward){(void)CreateNativeDroppedCard269(key.board,8,0,x,y-float(.5*GetNativeFusionPixelsY(key.board)));digest*=.25f;}
  if(!ChomperAssign41(p,digest))return true;if((kind==1174||kind==951))p->mTargetX=int(std::ceil(digest*100));p->mState=STATE_CHOMPER_BITING_GOT_ONE;p->mStateCountdown=timing.chew-timing.bite;p->mLaunchCounter=int(std::ceil(digest*100));
  if(kind==1192)ChomperDoom41(p);
  if(kind==1462&&ResolveNativeAttributePlant41(key))(void)ApplyNativeSourceGlobalFreeze41(key.board,iceX,iceY,100);
 }else {p->mState=STATE_CHOMPER_BITING_MISSED;p->mStateCountdown=timing.biteEnd-timing.bite;p->mLaunchCounter=0;}
 if(kind==1462&&ResolveNativeAttributePlant41(key))ChomperIcePulse41(key,iceX,iceY,raw);
 return true;
}
void ChomperLanternSwallow41(Plant*p)
{
 Zombie*z=nullptr;while(p->mBoard->IterateZombies(z))if(z->mRow==p->mRow&&ChomperCheck41(p,z))return;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;y-=float(.5*GetNativeFusionPixelsY(p->mBoard));
 while(p->mBoard->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(!d||std::abs(z->mRow-p->mRow)!=1||!ChomperCheck41(p,z)||SourceChomper41Gargantuar(d->kind)||z->mButteredCounter>0)continue;
  // IsDriveZombie13: mechanical vehicles keep their own row lifecycle.
  constexpr uint16_t drivers[]={14,16,18,31,112,200,201,216,222,223,237,310,311,312,313,314,321,322,323,333,334,335};if(std::find(std::begin(drivers),std::end(drivers),d->kind)!=std::end(drivers))continue;
  const bool water=p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow),other=p->mBoard->IsPoolSquare(p->mPlantCol,z->mRow);
  if(water!=other||!ChomperCircle41(z,x,y,3))continue;(void)MoveNativeSourceZombieToRow41(z,p->mRow);return;
 }
}
void ChomperDerivedTick41(Plant*p)
{
 if(!DerivedChomper41(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 auto&s=GetNativePlantData(p)->sourceChomperDerived41;
 if(s.mineWait>=0){s.mineWait-=.01f;if(s.mineWait<0){const auto provenance=*GetNativePlantData(p);NativePlantData incoming;incoming.kind=4;incoming.owner=provenance.owner;incoming.packetId=provenance.packetId;incoming.randomOrigin=provenance.randomOrigin;
   auto*child=TrySpawnNativeFusionPlant(key.board,p->mPlantCol+1,p->mRow,incoming);if(child)ChomperAssign41(child,0);if(!(p=ResolveNativeAttributePlant41(key)))return;}}
 auto&t=GetNativePlantData(p)->sourceChomperDerived41;
 if(t.lanternWait>=0){t.lanternWait-=.01f;if(t.lanternWait<0)ChomperLanternSwallow41(p);}
 if(t.growthWait>=0){t.growthWait-=.01f;if(t.growthWait<0)t.digestInterval=float((std::max)(5,(4-GetNativePlantData(p)->sourceAttributeCount41)*10));} // Actual delayed UpdateScale also changes the next digest interval.
}
void ChomperDerivedSwallow41(Plant*p)
{
 if(!DerivedChomper41(p))return;auto*d=GetNativePlantData(p);auto&s=d->sourceChomperDerived41;
 if(d->kind==1015)s.mineWait=.5f;
 if(d->kind==1241)s.lanternWait=float(1.6166667/(double(d->animationSpeed)*.8));
 if(d->kind==1456){d->sourceAttributeCount41=(std::min)(3,d->sourceAttributeCount41+1);s.growthWait=1;}
}
}
bool NativeSourceSeaChomper41Short(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1456&&FusionUsesSource41Plant(1456)&&(d->sourceAttributeCount41<=1||(d->sourceAttributeCount41==2&&d->sourceChomperDerived41.growthWait>=0));}
bool UpgradeNativeSourceChomper41(Plant*p,int level)
{if(!p||!HostPlant(p)||(!SourceChomper41(p)&&!IsNativeSourceFumeChomper1458_41(p)))return false;GetNativePlantData(p)->sourceChomperDerived41.digestInterval=float((std::max)(5,(4-level)*10));return true;}
void NativeSourceChomper41Removing(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1015||!FusionUsesSource41Plant(1015)||!p->mApp||p->mApp->NetIsClient()||p->mNetGhost||!FusionDeathReasonHasEffects(reason))return;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;(void)ApplyNativeSourcePotatoArea41(p->mBoard,x,y,p->mRow,1800,1015);
 SpawnNativeSourceEffect269(p->mBoard,8,x,y,p->mRenderOrder,true);p->mBoard->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(p->mApp,47,.5f,1.f);
}
