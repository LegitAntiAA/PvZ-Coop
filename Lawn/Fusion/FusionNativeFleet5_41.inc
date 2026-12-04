// Actual Legion226/243, LegionSniper246, VoodooDoll247 and BlackTrain255.
// Host state follows native full generations; the body/armor/graph remain the
// actual source actor. No projectile stand-in for the sniper's direct hit.
namespace {
NativeNextZombie343State* FleetState41(const Zombie*z)
{auto*c=z?GetNativeContext(z->mBoard):nullptr;if(!c)return nullptr;auto i=c->nextZombies343.find(z->mBoard->mZombies.DataArrayGetID(const_cast<Zombie*>(z)));return i==c->nextZombies343.end()?nullptr:&i->second;}
bool FleetAuthority41(const Zombie*z)
{return Host(z)&&FusionUsesSource41Zombie(Kind(z))&&SourceFleet5Kind41(Kind(z));}
NativeEternal41Contact FleetRef41(Zombie*z)
{const auto*d=GetNativeSourceZombieData(z);return {z->mBoard->mZombies.DataArrayGetID(z),d->instanceToken,z->mNetId,d->kind,0,true};}
Zombie* FleetResolve41(Board*b,const NativeEternal41Contact&r)
{auto*z=b->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&z->mNetId==r.net&&d&&d->kind==r.kind&&d->instanceToken==r.token?z:nullptr;}
bool FleetTrigger41(Zombie*z,FusionSourceGraph313Param p)
{auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->parameters.triggers|=FusionSourceGraph313Trigger(p);return true;}
int FleetColumn41(Zombie*z)
{float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return -1;return int((x+5.6f)/1.35f); // Zombie.get_Column712CB0 -> Lawnf.GetColumnFromX: truncation, no grid clamp.
}
Plant* FleetPlant41(const NativePlant41Key&r)
{NativePlant41Facts f;if(!TryReadNativePlant41(r,f)||f.dead)return nullptr;auto*p=r.board->mPlants.DataArrayTryToGet(r.fullUid);return p&&p->mIsOnBoard?p:nullptr;}
bool FleetPumpkin41(Plant*p,NativePlant41Key&out)
{
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 out={};for(const auto&r:cell)if(auto*q=FleetPlant41(r)){uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(q,tags))return false;if(tags&(1u<<4)){out=r;break;}}
 return true;
}
bool FleetRowPlants41(Zombie*z,std::vector<NativePlant41Key>&out,bool orderFlying)
{
 out.clear();for(int column=0;column<z->mBoard->GetColumnCount();++column){std::vector<NativePlant41Key>cell;
  if(!CaptureNativeSourcePlantGridCellOrder41(z->mBoard,column,z->mRow,cell))return false;
  out.insert(out.end(),cell.begin(),cell.end());}
 if(orderFlying){bool valid=true;std::stable_sort(out.begin(),out.end(),[&](const auto&a,const auto&b){auto*pa=FleetPlant41(a);auto*pb=FleetPlant41(b);uint32_t ta=0,tb=0;
   if(pa&&!TryGetNativeSourcePlantTags41(pa,ta))valid=false;if(pb&&!TryGetNativeSourcePlantTags41(pb,tb))valid=false;return bool(ta&1)<bool(tb&1);});if(!valid)return false;}
 return true;
}
bool SniperCandidate24641(Zombie*z,Plant*p,bool&candidate)
{uint32_t tags=0;bool flying=false,pumpkin=false,pot=false,lily=false;
 candidate=false;if(!p)return true;if(!TryGetNativeSourcePlantTags41(p,tags)||!GetNativeRemaining269PlantTags(p,flying,pumpkin,pot,lily))return false;
 candidate=!(tags&(1u<<14))&&!lily&&p->mPlantCol<FleetColumn41(z);return true;}
bool SniperShoot24641(Zombie*z)
{
 if(!FleetAuthority41(z)||Kind(z)!=246)return false;if(z->mMindControlled||NativeSourceDeathIgnoresGarlic313(z))return true;
 std::vector<NativePlant41Key>plants;if(!FleetRowPlants41(z,plants,true))return false;SmallDirect41Lifetime owner(z);
 if(!LawnNet::NetPlaySourceSound284(owner.app,43,.3f,1.f))return false;
 for(const auto&r:plants){z=owner.Get();if(!z)return true;auto*p=FleetPlant41(r);bool candidate=false;if(!SniperCandidate24641(z,p,candidate))return false;if(!candidate)continue;
  NativePlant41Key cover;if(!FleetPumpkin41(p,cover))return false;const auto target=cover.fullUid?cover:r;
  auto*hit=FleetPlant41(target);if(!hit)return true;auto*n=FleetState41(z);if(!n)return false;
  n->sniperShots24641=std::bit_cast<int32_t>(uint32_t(n->sniperShots24641)+1u);
  const bool sixth=n->sniperShots24641==6;if(sixth)n->sniperShots24641=0;
  // Source sets HP=0 BEFORE the virtual Plant.TakeDamage on every sixth hit.
  // Ordinary hits use the real typed14 wrapper. The retained PM18 beam is
  // explicit cosmetic deferral, never a projectile or a damage substitute.
  if(sixth)hit->mPlantHealth=0;
  ApplyNativeSourcePlantDamage(hit,sixth?1000000:GetNativeSourceZombieBiteDamage(z,500),sixth?0:14);
  if(!owner.Same())return true;if(auto*q=FleetPlant41(target))q->mEatenFlashCountdown=(std::max)(q->mEatenFlashCountdown,20);
  return true;
 }
 return true;
}
bool VoodooTargets24741(Zombie*z,std::vector<NativeEternal41Contact>&out,int raw,int&amount)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d)return false;out.clear();amount=0;if(d->sourceVoodooType24741==247)return true;
 std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,births))return false;
 for(uint32_t uid:births){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);const auto*t=GetNativeSourceZombieData(q);
  if(q&&!q->mDead&&!NativeSourceDeathIgnoresGarlic313(q)&&!q->mMindControlled&&t&&int(t->kind)==d->sourceVoodooType24741)out.push_back(FleetRef41(q));}
 if(out.empty())return true;
 // The own prefab starts rate1; DeathMine applies actual leader rate.5.
 // Preserve the two F32 operations and
 // cvttss2si domain; do not replace them with integer division or clamping.
 const float scaled=float(raw)*d->sourceVoodooRate24741;const float divided=scaled/float(out.size());
 if(!std::isfinite(divided)||double(divided)>INT_MAX||double(divided)<INT_MIN)return false;amount=int(divided);return true;
}
bool TrainBudget25541(Zombie*z,std::string*error)
{
 if(!FleetAuthority41(z)||Kind(z)!=255)return false;const uint16_t kinds[]={225,225,225,225};
 const uint16_t dependency[]={225};if(!EnsureNativeSourceZombieClosure280(z->mBoard,dependency,error)||!CanAllocateNativeSourceZombieBatch280(z->mBoard,kinds,error))return false;
 for(const char*path:TrainPositions25541){float x=0,y=0;if(!NativeSourcePoint313(z,path,x,y))return false;float land=0;if(!NativeSourceRowLandY313(z->mBoard,x,z->mRow,land))return false;}
 return true;
}
bool TrainDeath25541(Zombie*z)
{
 if(!TrainBudget25541(z,nullptr))return false;SmallDirect41Lifetime owner(z);const int row=z->mRow;const bool friendly=z->mMindControlled;
 float positions[4]{};for(unsigned i=0;i<4;++i){float y=0;if(!NativeSourcePoint313(z,TrainPositions25541[i],positions[i],y))return false;}
 if(!LawnNet::NetPlaySourceSound284(owner.app,43,.5f,1.f))return false;
 for(float x:positions){if(!owner.Same())return true;float land=0;if(!NativeSourceRowLandY313(owner.b,x,row,land))return false;
  if(!SpawnNativeExtendedZombieAtAxis313(owner.b,225,row,x,land,friendly))return false;}
 // SetHealthInTravel has no ordinary-world mutation. PM54 is deferred art.
 return true;
}
bool LegionAllFall41(Zombie*z,bool&all)
{
 auto*n=FleetState41(z);if(!n)return false;
 if(auto*pair=FleetResolve41(z->mBoard,n->legionPair41)){all=GetNativeFusionZombieStatus(pair)==27;return true;}
 // Base.Start groups one representative per ZombieType and inserts every
 // later instance immediately after that representative. Keep the actual
 // linked generations instead of dropping friendly nodes during traversal.
 std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,births))return false;Zombie*head=nullptr;
 for(auto uid:births){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);auto*next=FleetState41(q);if(q&&Kind(q)==Kind(z)&&next&&next->fleetStarted41&&!next->legionRetired41){head=q;break;}}
 if(!head||head->mMindControlled){all=true;return true;}
 std::vector<uint32_t>visited;for(auto*q=head;q;){const uint32_t uid=q->mBoard->mZombies.DataArrayGetID(q);
  if(std::find(visited.begin(),visited.end(),uid)!=visited.end())return false;visited.push_back(uid);
  const int status=GetNativeFusionZombieStatus(q);if(q!=z&&status!=1&&status!=27){all=false;return true;}
  auto*node=FleetState41(q);if(!node)return false;q=FleetResolve41(z->mBoard,node->legionNext41);}
 all=true;return true;
}
bool LegionAttach41(Zombie*z)
{
 std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,births))return false;
 auto*self=FleetState41(z);if(!self)return false;
 for(auto uid:births){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);auto*n=FleetState41(q);if(q&&q!=z&&Kind(q)==Kind(z)&&n&&n->fleetStarted41&&!n->legionRetired41){self->legionNext41=n->legionNext41;n->legionNext41=FleetRef41(z);break;}}
 return true;
}
bool LegionStart41(Zombie*z)
{
 auto*n=FleetState41(z);auto*s=EditNativeExtendedZombie313(z);if(!n||!s)return false;if(!LegionAttach41(z))return false;
 if(n->legionSuppressStart41)return true;SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 const bool leader=Kind(z)==243;const int rows=GetNativeFusionRowCount(owner.b),count=leader?rows*5:1;
 std::vector<uint16_t>kinds(size_t(count),Kind(z));if(!CanAllocateNativeSourceZombieBatch280(owner.b,kinds))return false;
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;if(leader)s->sourceStatus=29;
 for(int i=0;i<count;++i){z=owner.Get();if(!z)return true;const int row=leader?i/5:z->mRow;const float offset=h.randomFloat(owner.b,-1.f,1.f);
  if(!std::isfinite(offset)||offset< -1.f||offset>1.f)return false;float land=0;if(!NativeSourceRowLandY313(owner.b,x+offset,row,land))return false;
  auto*child=SpawnNativeExtendedZombieAtAxis313(owner.b,Kind(z),row,x+offset,land,false);if(!child)return false;
  auto*c=FleetState41(child);auto*v=EditNativeExtendedZombie313(child);if(!c||!v)return false;c->legionSuppressStart41=true;v->sourceStatus=0;
  if(!leader){const auto ref=FleetRef41(child);c->legionPair41=FleetRef41(z);z=owner.Get();if(!z)return true;FleetState41(z)->legionPair41=ref;}
 }
 z=owner.Get();if(z)EditNativeExtendedZombie313(z)->sourceStatus=0; // Exact Start tail209.
 return true;
}
void LegionKillDebuff41(Zombie*z)
{
 WarmNativePoison41(z);if(auto*a=GetNativeZombieActionData(z)){a->sourceEmberActive41=false;a->sourceEmberRemaining41=0;a->jalaedOnDeath=false;}
 z->SetColdCounters(0,0);if(auto*c=GetNativeZombieColdData(z)){c->chilledTicks=0;c->frozenTicks=0;c->level=0;}
 if(z->mButteredCounter>0)z->RemoveButter();if(auto*b=GetNativeZombieButterData(z)){b->ticks=0;b->visible=false;}
 // KillDebuff clears takeDamageTimes/lastTakeDamageDuring then removes actual
 // buffs4,3,1,2,0,10. Ordinary Source10 has no writer; the Board freeze clock
 // is a different field. The trailing virtual UnButtered is RemoveButter.
}
bool LegionAttribute41(Zombie*z)
{
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;s->attributeCountdown=3.f;if(s->sourceStatus!=27)return true;
 bool all=false;if(!LegionAllFall41(z,all))return false;if(all)return RetireNativeSourceZombie313(z,3);
 s->sourceStatus=0;if(!FleetTrigger41(z,FusionSourceGraph313Param::Rise))return false;
 auto*d=GetNativeSourceZombieData(z);d->health=float(z->mBodyMaxHealth);z->mBodyHealth=z->mBodyMaxHealth;
 LegionKillDebuff41(z);return ApplyNativeFleetBody41(z,0); // Following virtual KillByCaltrop is genuine base RET.
}
bool LegionQuickOver41(Zombie*z)
{
 auto*n=FleetState41(z);if(!n)return false;n->legionEndColumn41=FleetColumn41(z);const int lo=(std::min)(n->legionStartColumn41,n->legionEndColumn41),hi=(std::max)(n->legionStartColumn41,n->legionEndColumn41);
 SmallDirect41Lifetime owner(z);
 for(int column=lo;column<=hi;++column){std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,column,z->mRow,cell))return false;
  for(const auto&r:cell){z=owner.Get();if(!z)return true;auto*p=FleetPlant41(r);if(!p)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&1)continue;
   NativePlant41Key cover;if(!(tags&(1u<<4))){if(!FleetPumpkin41(p,cover))return false;if(cover.fullUid)continue;}
   ApplyNativeSourcePlantDamage(p,GetNativeSourceZombieBiteDamage(z,500),0);if(!owner.Same())return true;
   if(auto*q=FleetPlant41(r))q->mEatenFlashCountdown=(std::max)(q->mEatenFlashCountdown,20);
  }}return true;
}
bool LegionExplosionJob41(Zombie*z,NativeLegionExplosionJob41&job,bool&complete)
{
 complete=false;auto*n=FleetState41(z);if(!n)return false;
 if(job.seconds>0){job.seconds-=.01f;if(job.seconds>0)return true;}
 const int minimum=(std::min)(n->legionStartColumn41,n->legionEndColumn41);SmallDirect41Lifetime owner(z);
 while(job.column>=minimum){std::vector<NativePlant41Key>cell;
  if(job.index==-2)job.row=z->mRow;
  if(!CaptureNativeSourcePlantGridCellOrder41(owner.b,job.column,job.row,cell))return false;
  if(job.index==-2)job.index=int(cell.size())-1;
  if(job.index<0){--job.column;job.index=-2;continue;}
  const int index=job.index--;
  // Source retains this live cell list. A disappearing out-of-range index
  // terminates its coroutine through List.get_Item; never replay an index.
  if(index>=int(cell.size())){complete=true;return true;}
  if(auto*p=FleetPlant41(cell[size_t(index)])){uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
   if(!(tags&1)){float bx=0,by=0,gx=0,gy=0,x=0,y=0;
    if(!GetNativeSourcePlantNodePoint(p,"Shadow",bx,by)){
     NativePlant41Facts facts;if(!TryReadNativePlant41(cell[size_t(index)],facts)||!facts.rootBoardPointAvailable||!p->GetShadowCenter(bx,by))return false;
     bx+=p->mShakeOffsetX;by+=p->mShakeOffsetY; // Existing native-art calibrated Shadow anchor.
    }
    if(!NativeSourceGroundAnchor313(z,gx,gy)||!NativeBoardPointToSource313(owner.b,z->mRow,gy,bx,by,x,y))return false;
    NativeJackbox300Explosion e;if(!Explosion(z,z->mRow,x,y+.5f,e)||!CanEmitNativeSourceZombieExplosion343(owner.b,e,nullptr,16))return false;
    if(!EmitNativeSourceZombieExplosion343(owner.b,e,16))return false;
   }}
  job.seconds=.1f;return true; // Actual yield occurs even for a missing/flying plant.
 }
 complete=true;return true;
}
bool LegionExplosions41(Zombie*z,uint32_t only=0)
{
 auto*n=FleetState41(z);if(!n)return false;std::vector<uint32_t>ids;
 for(const auto&job:n->legionExplosions41)if(!only||job.id==only)ids.push_back(job.id);
 SmallDirect41Lifetime owner(z);
 for(uint32_t id:ids){z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;
  auto it=std::find_if(n->legionExplosions41.begin(),n->legionExplosions41.end(),[&](const auto&q){return q.id==id;});if(it==n->legionExplosions41.end())continue;
  auto job=*it;bool complete=false;if(!LegionExplosionJob41(z,job,complete))return false;
  z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;
  it=std::find_if(n->legionExplosions41.begin(),n->legionExplosions41.end(),[&](const auto&q){return q.id==id;});if(it==n->legionExplosions41.end())continue;
  if(complete)n->legionExplosions41.erase(it);else *it=job;
 }
 return true;
}
bool UpdateFleet5_41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*n=FleetState41(z);if(!n)return false;SmallDirect41Lifetime owner(z);
 if(!n->fleetStarted41){if(z->mBoard->mMainCounter<=s.bornFrame)return true;n->fleetStarted41=true;
  if(SourceLegionKind41(Kind(z))&&!LegionStart41(z))return false;z=owner.Get();if(!z)return true;n=FleetState41(z);if(!n)return false;}
 if(Kind(z)==247){n->voodooSeconds24741-=.01f;if(n->voodooSeconds24741<=0&&!n->voodooExpired24741){if(!CanRetireNativeSourceZombie313(z,0))return false;n->voodooExpired24741=true;return RetireNativeSourceZombie313(z,0);}return true;}
 if(Kind(z)==246){if(z->mBoard->mMainCounter&1)return true;float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
  const int row=z->mRow;if(n->sniperRow24641!=row){n->sniperRow24641=row;n->sniperShooting24641=false;n->sniperShots24641=0;}
  float right=0;const float last=float(z->mBoard->GetColumnCount()-1)*1.35f-4.8f;right=last+2.35f-2.f; // Pinned PE CB68=2.
  n->sniperShooting24641=false;if(x>=right||z->mMindControlled||NativeSourceDeathIgnoresGarlic313(z)){n->sniperShots24641=0;return true;}
  std::vector<NativePlant41Key>plants;if(!FleetRowPlants41(z,plants,false))return false;
  for(const auto&r:plants){bool candidate=false;if(!SniperCandidate24641(z,FleetPlant41(r),candidate))return false;if(candidate){n->sniperShooting24641=true;break;}}return true;}
 if(SourceLegionKind41(Kind(z))&&!LegionExplosions41(z))return false;z=owner.Get();if(!z)return true;
 if(SourceLegionKind41(Kind(z))&&!(z->mBoard->mMainCounter&1)){
  bool attacking=false;if(s.sourceStatus==0&&!GetNativeExtendedZombie313Hooks().baseContact(z,attacking))return false;
  z=owner.Get();if(!z)return true;z->mIsEating=attacking;
 }
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0){
   if(SourceLegionKind41(Kind(z)))return LegionAttribute41(z);
   if(Kind(z)==255){if(!CanRetireNativeSourceZombie313(z,0))return false;s.attributeCountdown=.1f;const int amount=int(float(z->mBodyMaxHealth)*1.f*.01f);
    if(!ApplyNativeFleetBody41(z,amount))return false;if(s.uniqueSpeed>1.f)s.uniqueSpeed-=.05f;
    if(FleetColumn41(z)<=4){GetNativeSourceZombieData(z)->health=0;z->mBodyHealth=1;}
    if(GetNativeSourceZombieData(z)->health<=0)return RetireNativeSourceZombie313(z,0);return true;}}}
 return true;
}
bool FleetEvent41(Zombie*z,FusionSourceGraph313Event event)
{
 if(Kind(z)==246&&event==FusionSourceGraph313Event::Shoot)return SniperShoot24641(z);
 if(SourceLegionKind41(Kind(z))){if(event==FusionSourceGraph313Event::StartQuickMove){auto*n=FleetState41(z);if(!n)return false;n->legionStartColumn41=FleetColumn41(z);return LawnNet::NetPlaySourceSound284(z->mApp,42,.3f,1.6f);}
  if(event==FusionSourceGraph313Event::QuickMoveOver)return LegionQuickOver41(z);
  if(event==FusionSourceGraph313Event::LegionExplode41){auto*n=FleetState41(z);if(!n)return false;const uint32_t id=++n->legionExplosionNext41;if(!id)return false;n->legionExplosions41.push_back({id,(std::max)(n->legionStartColumn41,n->legionEndColumn41),-2,z->mRow,0});return LegionExplosions41(z,id);}}
 return false;
}
}
bool NativeLegionFake41(const Zombie*z)
{const auto*s=GetNativeExtendedZombie313(z);return z&&FusionUsesSource41Zombie(Kind(z))&&SourceLegionKind41(Kind(z))&&s&&s->sourceStatus==27;}
bool NativeSniperShooting24641(const Zombie*z)
{const auto*n=FleetState41(z);return FleetAuthority41(z)&&Kind(z)==246&&n&&n->sniperShooting24641;}
bool SetNativeVoodooType24741(Zombie*z,int32_t kind)
{if(!FleetAuthority41(z)||Kind(z)!=247||!SourceVoodooZombieType24741Valid(kind))return false;GetNativeSourceZombieData(z)->sourceVoodooType24741=kind;return true;}
bool CanApplyNativeVoodoo24741(Zombie*z,int type,int raw,int report,bool fix)
{
 if(!FleetAuthority41(z)||Kind(z)!=247||raw<0)return false;std::vector<NativeEternal41Contact>targets;int amount=0;
 if(!VoodooTargets24741(z,targets,raw,amount))return false;if(targets.empty())return CanRetireNativeSourceZombie313(z,0);
 for(const auto&r:targets)if(auto*q=FleetResolve41(z->mBoard,r);q&&!CanApplyNativeSourceTypedDamage41(q,type==14?14:0,amount,report,fix))return false;return true;
}
bool ApplyNativeVoodoo24741(Zombie*z,int type,int raw,int report,bool fix)
{
 if(!CanApplyNativeVoodoo24741(z,type,raw,report,fix))return false;SmallDirect41Lifetime owner(z);std::vector<NativeEternal41Contact>targets;int amount=0;
 if(!VoodooTargets24741(z,targets,raw,amount))return false;if(targets.empty())return RetireNativeSourceZombie313(z,0);
 for(const auto&r:targets){if(!owner.Same())return true;if(auto*q=FleetResolve41(owner.b,r))if(!ApplyNativeSourceTypedDamage41(q,type==14?14:0,amount,report,fix))return false;}
 if(auto*q=owner.Get())q->mJustGotShotCounter=20;return true;
}
bool ApplyNativeFleetBody41(Zombie*z,int damage)
{
 if(!FleetAuthority41(z)||(!SourceLegionKind41(Kind(z))&&Kind(z)!=255)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 const double hp=double(d->health)-damage;if(hp<INT_MIN)return false;d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 if(SourceLegionKind41(Kind(z))){const int64_t h=int64_t(d->health),m=z->mBodyMaxHealth,third=m/3,upper=(m+m)/3;
  if(h>upper)s->bodyStage=0;else if(h>third&&h<=upper)s->bodyStage=1;else if(float(h)<float(m)/3.f)s->bodyStage=2;
 }else s->bodyStage=GargCrack41(int64_t(d->health),z->mBodyMaxHealth);return true;
}
bool ApplyNativeLegionArmor41(Zombie*z,int damage,int&overflow)
{
 if(!FleetAuthority41(z)||!SourceLegionKind41(Kind(z))||damage<0)return false;overflow=0;auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 const int hp=z->mShieldHealth;if(hp<=0){overflow=damage;return true;}
 if(damage>=hp){z->mShieldHealth=0;z->mShieldType=SHIELDTYPE_NONE;z->mHasObject=false;
  if(!CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::SecondRemoved))return false;overflow=damage-hp;
 }else{z->mShieldHealth=hp-damage;const int h=z->mShieldHealth,m=z->mShieldMaxHealth,third=m/3,upper=int(int64_t(m)*2/3);
  s->secondArmorStage343=h>third&&h<=upper?1:h<third?2:0;}
 return true;
}
bool CanRetireNativeFleet41(Zombie*z,int reason)
{
 if(!FleetAuthority41(z))return false;if(Kind(z)==255)return TrainBudget25541(z,nullptr);
 if(SourceLegionKind41(Kind(z))&&reason!=3){auto*n=FleetState41(z);if(!n)return false;if(auto*q=FleetResolve41(z->mBoard,n->legionPair41))return CanRetireNativeSourceZombie313(q,3);}
 return true;
}
bool PlanNativeTrain25541Death(Zombie*z,FusionSourceDeathBudget319&out,std::string*error)
{
 if(!TrainBudget25541(z,error))return false;const auto*s=GetNativeExtendedZombie313(z);if(!s)return false;
 if(s->deathConsumed){out={};return true;}const uint16_t kinds[]={225,225,225,225};return GetNativeSourceZombieBirthBudget319(z->mBoard,kinds,out,error);
}
bool BeforeNativeLegionDeath41(Zombie*z,int&reason,bool&proceed)
{
 proceed=true;if(!FleetAuthority41(z)||!SourceLegionKind41(Kind(z)))return false;
 auto*s=EditNativeExtendedZombie313(z);auto*n=FleetState41(z);if(!s||!n)return false;bool all=false;if(!LegionAllFall41(z,all))return false;
 if(!all&&reason==0&&n->legionRevives41<2){proceed=false;if(s->sourceStatus==0){n->legionRevives41=std::bit_cast<int32_t>(uint32_t(n->legionRevives41)+1u);s->sourceStatus=27;
   if(!FleetTrigger41(z,FusionSourceGraph313Param::FakeDie41))return false;GetNativeSourceZombieData(z)->health=1;z->mBodyHealth=1;s->attributeCountdown=10.f;}return true;}
 SmallDirect41Lifetime owner(z);if(reason==3)reason=0;else if(auto*q=FleetResolve41(owner.b,n->legionPair41)){if(!RetireNativeSourceZombie313(q,3))return false;z=owner.Get();if(!z){proceed=false;return true;}}
 // Remove from the exact per-kind linked list before native BaseDie retires
 // the object. Pair references remain generation checked until destruction.
 n=FleetState41(z);if(!n)return false;std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(owner.b,births))return false;
 const auto self=FleetRef41(z);for(auto uid:births){auto*q=owner.b->mZombies.DataArrayTryToGet(uid);auto*node=FleetState41(q);if(node&&node->legionNext41==self)node->legionNext41=n->legionNext41;}
 n->legionRetired41=true;n->legionBodyRemoved41=true;return true;
}
bool NativeFleetGraphExit41(Zombie*z)
{if(!FleetAuthority41(z)||!SourceLegionKind41(Kind(z)))return false;auto*s=EditNativeExtendedZombie313(z);if(!s)return false;s->sourceStatus=0;return true;}
