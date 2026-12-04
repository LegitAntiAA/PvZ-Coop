// Actual73/135/234/235/260/261: full native actors, source controllers and
// callback generations. All private job state is keyed by the native full UID.
namespace {
bool FootballStart26041(Zombie*);
bool FootballJump26041(Zombie*);
bool FootballFlags26041(Zombie*);
bool FootballPoolBudget26041(Board*,size_t);
bool UpdateFootball26041(Zombie*,NativeExtendedZombie313State&);
bool BossContacts6_41(Zombie*);
bool Remaining6Authority41(const Zombie*z)
{return Host(z)&&FusionUsesSource41Zombie(Kind(z))&&SourceRemaining6Kind41(Kind(z));}
NativeEternal41Contact RemainingPlantRef6_41(Plant*p)
{const auto*d=GetNativePlantData(p);return {p->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,0,false};}
Plant* RemainingPlant6_41(Board*b,const NativeEternal41Contact&r)
{auto*p=b->mPlants.DataArrayTryToGet(r.uid);const auto*d=GetNativePlantData(p);return p&&!p->mDead&&p->mNetId==r.net&&d&&d->kind==r.kind&&d->instanceToken==r.token?p:nullptr;}
bool ChomperBite13541(Zombie*z)
{
 if(!Remaining6Authority41(z)||Kind(z)!=135)return false;if(!z->mHasHead)return true;
 SmallDirect41Lifetime owner(z);const auto*data=GetNativeSourceZombieData(z);const auto*state=GetNativeExtendedZombie313(z);if(!state)return false;
 const int damage=GetNativeSourceZombieBiteDamage(z,50)*20;
 float axisX=0,axisY=0,gx=0,gy=0,x=0,y=0;
 if(!NativeSourcePoint313(z,"axis",axisX,axisY)||!NativeSourceGroundAnchor313(z,gx,gy)||
  !NativeSourcePointToBoard313(owner.b,z->mRow,gy,axisX+(state->rootFlip?.5f:-.5f),axisY,x,y))return false;
 const float hx=.5f*kFusionBasePixelsX,hy=1.5f*GetNativeFusionPixelsY(owner.b);
 const std::array<MiasmaPoint41,4>box={MiasmaPoint41{x-hx,y-hy},{x+hx,y-hy},{x+hx,y+hy},{x-hx,y+hy}};
 std::vector<NativeEternal41Contact>targets;
 // Source OverlapBoxAll excludes the Bullet layer, then TryGetComponent on
 // that actual collider GameObject. Plant root colliders retain multiplicity.
 std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantListOrder41(owner.b,plants))return false;
 if(!z->mMindControlled)for(const auto&key:plants){auto*p=FleetPlant41(key);if(!p||p->mRow!=z->mRow||!NativeSourcePlantColliderEnabled(p))continue;
  if(data->targetEntity==NativeZombieTargetEntity::Plant&&data->targetGeneration==key.fullUid&&data->targetId==p->mNetId)continue;
  std::vector<FusionAnimationBoxCollider303>colliders;if(!GetNativeSourcePlantRootBoxes41(p,colliders))return false;
  for(const auto&c:colliders){if(!c.enabled||!c.nodeActive||!c.contactCaptureKnown||!c.contactCaptureLayers)continue;
   std::array<MiasmaPoint41,4>shape;for(unsigned i=0;i<4;++i)shape[i]={c.corners[i][0],c.corners[i][1]};
   if(SourceMine41PolygonsTouch(box,shape))targets.push_back(RemainingPlantRef6_41(p));}
 }
 std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(owner.b,births))return false;
 for(auto uid:births){auto*q=owner.b->mZombies.DataArrayTryToGet(uid);if(!q||q->mDead||q==z||q->mRow!=z->mRow||q->mMindControlled==z->mMindControlled)continue;
  if(data->targetEntity==NativeZombieTargetEntity::Zombie&&data->targetGeneration==uid&&data->targetId==q->mNetId)continue;
  std::array<MiasmaPoint41,8>shape;uint8_t count=0;bool enabled=false;
  if(!QueryNativeMiasmaRootCollider41(q,shape,count,enabled))return false;
  if(enabled&&SourceMine41PolygonsTouch(box,std::span<const MiasmaPoint41>(shape.data(),count)))targets.push_back(FleetRef41(q));
 }
 for(const auto&r:targets)if(r.zombie)if(auto*q=FleetResolve41(owner.b,r))if(!CanApplyNativeSourceTypedDamage41(q,1,damage,903,false))return false;
 for(const auto&r:targets){z=owner.Get();if(!z)return true;
  if(r.zombie){if(auto*q=FleetResolve41(owner.b,r))if(!ApplyNativeSourceTypedDamage41(q,1,damage,903,false))return false;}
  else if(auto*p=RemainingPlant6_41(owner.b,r)){ApplyNativeSourcePlantDamage(p,damage,1);if(owner.Same())if((p=RemainingPlant6_41(owner.b,r)))p->mEatenFlashCountdown=20;}
 }
 z=owner.Get();if(!z)return true;Plant*p=nullptr;Zombie*q=nullptr;
 // The locked target is tested AFTER the broad hits. This helper does not
 // acquire a replacement if another callback already removed the old target.
 if(!GetNativeLockedTarget6_41(z,p,q))return false;
 if(p)ApplyNativeSourcePlantDamage(p,damage,1);
 else if(q&&!ApplyNativeSourceTypedDamage41(q,1,damage,903,false))return false;
 z=owner.Get();if(!z)return true;auto*n=FleetState41(z);if(!n)return false;const int attack=GetNativeSourceZombieBiteDamage(z,50);
 if(n->chomperBites13541<132){if(z->mBodyMaxHealth>INT_MAX-attack)return false;z->mBodyMaxHealth+=attack;++n->chomperBites13541;}
 if(!RecoverNativeSourceZombie41(z,float(attack*10)))return false;
 if(owner.Same())return LawnNet::NetPlaySourceSound284(owner.app,49,.5f,1.f);return true;
}
bool ChomperShoot13541(Zombie*z)
{
 if(!z->mHasHead)return true;float x=0,y=0,gx=0,gy=0,bx=0,by=0;
 if(!NativeSourcePoint313(z,ChomperShoot13541Path,x,y)||!NativeSourceGroundAnchor313(z,gx,gy)||
  !NativeSourcePointToBoard313(z->mBoard,z->mRow,gy,x,y,bx,by))return false;
 const auto*s=GetNativeExtendedZombie313(z);if(!s)return false;SmallDirect41Lifetime owner(z);
 if(!CreateNativeSourceChomperCherry13541(z,bx,by,GetNativeSourceZombieBiteDamage(z,50)*6,s->rootFlip?0:6))return false;
 if(!owner.Same())return true;const int sound=GetNativeExtendedZombie313Hooks().randomInt(owner.b,3,5);
 return sound>=3&&sound<5&&LawnNet::NetPlaySourceSound284(owner.app,uint16_t(sound),.5f,1.f);
}
bool ImpKingStart23441(Zombie*z)
{
 SmallDirect41Lifetime owner(z);std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(owner.b,births))return false;
 for(auto uid:births){auto*q=owner.b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(q);
  if(q&&!q->mDead&&d&&!q->mMindControlled&&!std::isfinite(d->originSpeed*1.2f))return false;}
 for(auto uid:births){auto*q=owner.b->mZombies.DataArrayTryToGet(uid);auto*d=GetNativeSourceZombieData(q);
  if(q&&!q->mDead&&d&&!q->mMindControlled)d->originSpeed*=1.2f;}
 if(owner.b->mPlantRow[z->mRow]!=PLANTROW_POOL)return PlayNativeSourceGraph313(z,*EditNativeSourceGraph313(z),0,"landwalk",0,GetNativeExtendedZombie313Hooks().graph);
 return true;
}
bool ImpKingPop23441(Zombie*z)
{
 if(z->mMindControlled)return RetireNativeSourceZombie313(z,2);
 const uint16_t kinds[]={235};if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,kinds))return false;
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 float shootX=0,shootY=0;if(!NativeSourcePoint313(z,ImpKingShoot23441,shootX,shootY))return false;
 bool fallback=false;const auto rows=BoatRows71_41(z,&fallback);const int pick=fallback?0:h.randomInt(owner.b,0,int(rows.size()));if(pick<0||pick>=int(rows.size()))return false;
 const int row=rows[size_t(pick)],origin=z->mRow;float land=0;if(!NativeSourceRowLandY313(owner.b,9.9f,row,land))return false;
 // Source SetZombie has ignoreTerrain=false. This source row choice can
 // produce null235 in water; AnimPop then aborts at its first dereference.
 // Retain the RNG attempt and continue the Animator without inventing a
 // water child or a successful throw. The later Destroy marker still runs.
 if(owner.b->mPlantRow[row]==PLANTROW_POOL){LawnNet::NetTrace("Source234 AnimPop aborted: actual SetZombie235 returns null on water row=%d",row);return true;}
 auto*child=SpawnNativeExtendedZombieAtAxis313(owner.b,235,row,9.9f,land,false);if(!child)return false;const auto ref=FleetRef41(child);
 float rx=0,ry=0;if(!NativeSourcePoint313(child,"",rx,ry)||!h.placeRoot(child,shootX-1.5f,ry))return false;
 z=owner.Get();child=FleetResolve41(owner.b,ref);if(!z||!child)return true;
 float cx=0,cy=0,px=0,py=0;if(!NativeSourcePoint313(child,"axis",cx,cy)||!NativeSourcePoint313(z,"axis",px,py)||!h.alignShadow(child,cx,py-1.f))return false;
 child=FleetResolve41(owner.b,ref);if(!child)return true;auto*s=EditNativeExtendedZombie313(child);
 if(!s||!ThrowNativeExtendedImp313(child,*s,h)||!SetNativeImpOriginalRow41(child,origin))return false;
 z=owner.Get();if(!z)return true;const int sound=h.randomInt(owner.b,110,112);
 return sound>=110&&sound<112&&LawnNet::NetPlaySourceSound284(owner.app,uint16_t(sound),.5f,1.f);
}
bool ImpKingEdge23541(Zombie*z)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;
 const float maximum=1.35f*(z->mBoard->GetColumnCount()-1)-4.8f+4.f;
 if(x>maximum){std::vector<int>rows;for(int row=0;row<GetNativeFusionRowCount(z->mBoard);++row)if(z->mBoard->mPlantRow[row]==PLANTROW_POOL)rows.push_back(row);
  if(!rows.empty()){const uint16_t kinds[]={234};if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,kinds))return false;
   const auto&h=GetNativeExtendedZombie313Hooks();const int pick=h.randomInt(z->mBoard,0,int(rows.size()));if(pick<0||pick>=int(rows.size()))return false;
   SmallDirect41Lifetime owner(z);float land=0;if(!NativeSourceRowLandY313(owner.b,9.9f,rows[size_t(pick)],land)||!SpawnNativeExtendedZombieAtAxis313(owner.b,234,rows[size_t(pick)],9.9f,land,false))return false;
   z=owner.Get();if(!z)return true;
  }
  return RetireNativeSourceZombie313(z,2);
 }
 if(x< -10.f)return RetireNativeSourceZombie313(z,2);return true;
}
bool EndoStart73_41(Zombie*z)
{
 if(!Remaining6Authority41(z)||Kind(z)!=73)return false;
 SmallDirect41Lifetime owner(z);auto*b=owner.b;
 std::vector<std::pair<int,int>>cells,empty;
 for(int column=b->GetColumnCount()-5;column<b->GetColumnCount();++column)
  for(int row=0;row<GetNativeFusionRowCount(b);++row){
   if(column<0||b->mPlantRow[row]==PLANTROW_POOL)continue;
   std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantGridCellOrder41(b,column,row,plants))return false;
   cells.emplace_back(column,row);if(plants.empty())empty.emplace_back(column,row);
  }
 // Source calls virtual Die2 before either RNG draw or SetPlant. Capacity and
 // source resource closure are checked first; no normal CheckMix is invoked.
 if(!CanCreateNativeSourceFreeSet41(b,228,cells.empty()?0:1))return false;
 if(empty.empty())for(const auto&[column,row]:cells){std::vector<NativePlant41Key>plants;
  if(!CaptureNativeSourcePlantGridCellOrder41(b,column,row,plants)||!CanCreateNativeSourceFreeSet41(b,228,plants.size()))return false;}
 if(!RetireNativeSourceZombie313(z,2))return false;if(!owner.Same())return true;
 // Die2 can run real Jala/garlicDoom/other death callbacks. Source chooses
 // cells AFTER that mutation; the earlier enumeration was preflight only.
 cells.clear();empty.clear();
 for(int column=b->GetColumnCount()-5;column<b->GetColumnCount();++column)
  for(int row=0;row<GetNativeFusionRowCount(b);++row){
   if(column<0||b->mPlantRow[row]==PLANTROW_POOL)continue;
   std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantGridCellOrder41(b,column,row,plants))return false;
   cells.emplace_back(column,row);if(plants.empty())empty.emplace_back(column,row);
  }
 const auto&choices=empty.empty()?cells:empty;if(choices.empty())return true;
 const auto&h=GetNativeExtendedZombie313Hooks();const int pick=h.randomInt(b,0,int(choices.size()));if(pick<0||pick>=int(choices.size()))return false;
 const auto[column,row]=choices[size_t(pick)];
 if(!empty.empty())return TryCreateNativeSourceFreeSet41(b,column,row,228)!=nullptr;
 std::vector<NativePlant41Key>plants;if(!CaptureNativeSourcePlantGridCellOrder41(b,column,row,plants))return false;
 for(const auto&key:plants){if(!owner.Same())return true;
  if(auto*p=FleetPlant41(key))p->Die(7);
  if(!owner.Same())return true;
  if(!TryCreateNativeSourceFreeSet41(b,column,row,228))return false;
 }
 return true;
}
bool UpdateRemaining6_41(Zombie*z,NativeExtendedZombie313State&s)
{
 auto*n=FleetState41(z);if(!n)return false;
 if(!n->remainingStarted6_41){if(z->mBoard->mMainCounter<=s.bornFrame)return true;
  n->remainingStarted6_41=true;if(Kind(z)==73)return EndoStart73_41(z);
  if(Kind(z)==234&&!ImpKingStart23441(z))return false;
  if(Kind(z)==260&&!FootballStart26041(z))return false;
  if(Kind(z)==261&&!LawnNet::NetPlaySourceSound284(z->mApp,69,.5f,1.f))return false;
 }
 if(Kind(z)==73)return true;
 if(Kind(z)==234&&n->impKingDieFrame23441>=0&&z->mBoard->mMainCounter>n->impKingDieFrame23441){n->impKingDieFrame23441=-1;
  if(z->mBoard->mPlantRow[z->mRow]!=PLANTROW_POOL)return PlayNativeSourceGraph313(z,*EditNativeSourceGraph313(z),0,"landdie",0,GetNativeExtendedZombie313Hooks().graph);}
 if(Kind(z)==234||Kind(z)==235)z->mIsEating=false;
 if(Kind(z)==260)return UpdateFootball26041(z,s);
 if(Kind(z)==261){
  if(s.sourceStatus!=1){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
   if(s.attributeCountdown==0){s.attributeCountdown=5.f;if(!BeginNativeSourceGarliced41(z,false))return false;}}
  if(!(z->mBoard->mMainCounter&1)){const int column=FleetColumn41(z);if(column<=5){if(!SetNativeSourceFacing41(z,true))return false;}
   else if(column>=10&&!SetNativeSourceFacing41(z,false))return false;}
  z->mIsEating=false;
  if(!(z->mBoard->mMainCounter&1))return BossContacts6_41(z);
 }
 return true;
}
bool Remaining6Event41(Zombie*z,FusionSourceGraph313Event event)
{
 if(!Remaining6Authority41(z))return false;
 if(Kind(z)==135){
  if(event==FusionSourceGraph313Event::ChomperBite13541)return ChomperBite13541(z);
  if(event==FusionSourceGraph313Event::Shoot)return ChomperShoot13541(z);
  if(event==FusionSourceGraph313Event::Bite)return GetNativeExtendedZombie313Hooks().baseBite(z);
  if(event==FusionSourceGraph313Event::FallSound){const int sound=GetNativeExtendedZombie313Hooks().randomInt(z->mBoard,5,7);return sound>=5&&sound<7&&LawnNet::NetPlaySourceSound284(z->mApp,uint16_t(sound),.5f,1.f);}
  if(event==FusionSourceGraph313Event::Destroy)return RetireNativeSourceZombie313(z,2);
 }
 if(Kind(z)==234){
  if(event==FusionSourceGraph313Event::Pop)return ImpKingPop23441(z);
  if(event==FusionSourceGraph313Event::Destroy){GetNativeExtendedZombie313Hooks().sound(z,43,.5f);return RetireNativeSourceZombie313(z,2);} // Actual particles34 pure VFX deferred.
 }
 if(Kind(z)==235){auto*s=EditNativeExtendedZombie313(z);if(!s)return false;const auto&h=GetNativeExtendedZombie313Hooks();
  if(event==FusionSourceGraph313Event::StartLand){s->sourceStatus=17;s->adjustingImp=true;return h.setVelocity(z,-1.5f,0);}
  if(event==FusionSourceGraph313Event::Land){s->sourceStatus=0;if(!h.setVelocity(z,0,0)||!SetNativeSourceFacing41(z,true))return false;GetNativeSourceZombieData(z)->originSpeed*=3.f;return true;}
  if(event==FusionSourceGraph313Event::Destroy)return RetireNativeSourceZombie313(z,2);
  if(event==FusionSourceGraph313Event::Bite)return h.baseBite(z);
 }
 if(Kind(z)==261){
  if(event==FusionSourceGraph313Event::JacksonTurn363){auto*n=FleetState41(z);auto*g=EditNativeSourceGraph313(z);if(!n||!g)return false;
   auto*d=GetNativeSourceZombieData(z);d->sourceJacksonHeadFlip26141=!d->sourceJacksonHeadFlip26141;
   n->jacksonTurns26141=std::bit_cast<int32_t>(uint32_t(n->jacksonTurns26141)+1u);
   if(n->jacksonTurns26141%9==0)g->layerParameters361[1].triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::JacksonPoint363);return true;}
  if(event==FusionSourceGraph313Event::JacksonSummon363)return NativeUltimateJacksonTurnSummon41(z);
 }
 if(Kind(z)==260){
  if(event==FusionSourceGraph313Event::FootballFlag26041)return FootballFlags26041(z);
  if(event==FusionSourceGraph313Event::FootballJump26041)return FootballJump26041(z);
  if(event==FusionSourceGraph313Event::FootballCloud26041)return true; // Actual PM11 pure VFX deferred.
  if(event==FusionSourceGraph313Event::RemainingDefault6_41){EditNativeExtendedZombie313(z)->sourceStatus=0;return true;}
  if(event==FusionSourceGraph313Event::Destroy)return RetireNativeSourceZombie313(z,2);
  if(event==FusionSourceGraph313Event::FallSound){GetNativeExtendedZombie313Hooks().sound(z,74,.5f);GetNativeExtendedZombie313Hooks().shake(z->mBoard,.05f);return true;}
 }
 return false;
}
}
bool NativeRemaining6OwnLayerParameters41(Zombie*z,uint8_t layer)
{return Remaining6Authority41(z)&&(Kind(z)==135||Kind(z)==261)&&layer==1;}
bool NativeRemaining6LayerActive41(Zombie*z,uint8_t layer)
{return Kind(z)!=135||layer!=1||z->mHasHead;}
bool NativeRemaining6Parameters41(Zombie*z,uint8_t layer,FusionSourceGraph313Parameters&out)
{
 if(!NativeRemaining6OwnLayerParameters41(z,layer))return false;
 NativeExtendedZombie313Input input;if(!GetNativeExtendedZombie313Hooks().input(z,input))return false;
 out.speed=Kind(z)==261?1.f:input.sourceSpeed;
 if(Kind(z)==135){const auto bit=FusionSourceGraph313Trigger(FusionSourceGraph313Param::ChomperBite13541);
  if(z->mHasHead&&z->mIsEating)out.triggers|=bit;
  else{auto*g=EditNativeSourceGraph313(z);if(!g)return false;g->layerParameters361[1].triggers&=~bit;}}
 return true;
}
bool NativeRemaining6EventReady41(Zombie*z,FusionSourceGraph313Event event)
{
 if(!Remaining6Authority41(z))return false;
 if(Kind(z)==135&&event==FusionSourceGraph313Event::Shoot)return !z->mHasHead||CanCreateNativeSourceChomperCherry13541(z);
 if(Kind(z)==261&&event==FusionSourceGraph313Event::JacksonSummon363)return CanNativeUltimateJacksonTurnSummon41(z);
 if(Kind(z)==260&&event==FusionSourceGraph313Event::FootballFlag26041){
  const int count=(z->mRow>0?1:0)+1+(z->mRow+1<GetNativeFusionRowCount(z->mBoard)?1:0);
  return z->mBoard->mProjectiles.mSize+count<=z->mBoard->mProjectiles.mMaxSize&&FootballPoolBudget26041(z->mBoard,size_t(count));}
 if(Kind(z)==234&&event==FusionSourceGraph313Event::Pop&&!z->mMindControlled){const uint16_t kinds[]={235};if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,kinds))return false;
  for(int row:BoatRows71_41(z)){if(z->mBoard->mPlantRow[row]==PLANTROW_POOL)continue;NativeSourceZombieSpawnRequest r;r.kind=235;r.row=row;if(!CanSpawnNativeSourceZombie(z->mBoard,r))return false;}return true;}
 return true;
}
bool ApplyNativeRemaining6Body41(Zombie*z,int damage)
{
 if(!Remaining6Authority41(z)||damage<0)return false;auto*d=GetNativeSourceZombieData(z);auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 const double hp=double(d->health)-damage;if(hp<INT_MIN)return false;
 d->health=float(hp);z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 if(Kind(z)!=135)s->bodyStage=GargCrack41(int64_t(d->health),z->mBodyMaxHealth);return true;
}
bool NativeRemaining6Death41(Zombie*z,int reason)
{
 if(!Remaining6Authority41(z))return false;
 if(Kind(z)==135)z->mHasHead=false; // Actual FindAndDestoryZombieHead in DieEvent6CDA10.
 if(Kind(z)==234){auto*n=FleetState41(z);if(!n)return false;if(!n->remainingDeath6_41){n->remainingDeath6_41=true;n->impKingDieFrame23441=z->mBoard->mMainCounter;}}
 if(Kind(z)==261){auto*n=FleetState41(z);if(!n)return false;if(!n->remainingDeath6_41){n->remainingDeath6_41=true;
   if(!LawnNet::NetPlaySourceSound284(z->mApp,43,.5f,1.f))return false;}} // Actual ParticleManager36 pure VFX deferred.
 return true;
}
bool NativeRemaining6RawDamage41(Zombie*z,int raw,int&resolved)
{
 if(!Remaining6Authority41(z)||raw<0)return false;resolved=raw;if(Kind(z)!=235)return true;
 static constexpr uint16_t leaders[]={212,218,219,220,221,222,223,224,228,229,230,234,243,244,249,259};
 std::vector<uint32_t>births;if(!GetNativeSourceZombieBirthOrder313(z->mBoard,births))return false;
 for(auto kind:leaders){bool exists=false;for(auto uid:births){auto*q=z->mBoard->mZombies.DataArrayTryToGet(uid);
   if(q&&!q->mDead&&!q->mMindControlled&&Kind(q)==kind&&!NativeSourceDeathIgnoresGarlic313(q)){exists=true;break;}}
  if(exists){const float reduced=float(resolved)*.8f;if(!std::isfinite(reduced)||double(reduced)>INT_MAX)return false;resolved=int(reduced);}
 }
 resolved=(std::max)(1,resolved);return true;
}
bool NativeRemaining6OverRange41(Zombie*z)
{
 if(!Remaining6Authority41(z)||Kind(z)!=235)return false;
 if(!ImpKingEdge23541(z))if(auto*s=EditNativeExtendedZombie313(z))s->failed=true;return true;
}
namespace {
bool Remaining261RawEffect41(Zombie*z,int effect,int&raw)
{
 if(!Remaining6Authority41(z)||Kind(z)!=261||effect<0||effect>3)return false;
 const auto*d=GetNativeSourceZombieData(z);const float value=effect==3?float(z->mBodyMaxHealth):float(int64_t(d->health));
 // Core.Lawnf.MultiplyPercent(value, percent) performs TWO float products,
 // then truncates to I64. The caller passes.01 or.04, and the helper applies
 // its own.01; replacing this with an assumed1%/4% changes actual damage.
 const float scaled=(value*(effect==1?.04f:.01f))*.01f;
 if(!std::isfinite(scaled)||scaled<0||double(scaled)>INT_MAX)return false;
 raw=int(scaled);return true;
}
}
bool CanNativeRemaining6Effect41(Zombie*z,int effect)
{int raw=0;return Remaining261RawEffect41(z,effect,raw)&&CanApplyNativeSourceTypedDamage41(z,0,raw,-1,false);}
bool NativeRemaining6Effect41(Zombie*z,int effect)
{int raw=0;return Remaining261RawEffect41(z,effect,raw)&&ApplyNativeSourceTypedDamage41(z,0,raw,-1,false);}
bool NativeRemaining6Caltrop41(Zombie*z)
{return NativeRemaining6Effect41(z,3);}

namespace {
bool RemainingMoveCell6_41(Zombie*z,int row,float x)
{
 if(row<0||row>=GetNativeFusionRowCount(z->mBoard))return false;
 // Mouse.MoveZombie/AdjustPosition is an immediate source placement. It does
 // not acquire a Garlic coroutine or require the old/new terrain to match.
 const float old=z->mPosY;float next=0;
 if(z->mBoard->StageHasRoof()){if(!GetNativeFusionRoofZombieRowY350(z,z->mPosX,row,next))return false;}
 else next=z->mBoard->GetPosYBasedOnRow(z->mPosX+40,row)-30.f;
 z->mRow=row;z->mPosY=next;z->mAltitude+=next-old;z->mY=int(next);z->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,row,0);
 float land=0;return NativeSourceRowLandY313(z->mBoard,x,row,land)&&SetNativeSourceAxis313(z,x,land);
}
bool FootballStart26041(Zombie*z)
{
 auto*s=EditNativeExtendedZombie313(z);auto*g=EditNativeSourceGraph313(z);if(!s||!g)return false;
 int row=z->mRow;const int rows=GetNativeFusionRowCount(z->mBoard);if(row==0)row=1;if(row==rows-1)row=rows-2;
 s->sourceStatus=43;
 return RemainingMoveCell6_41(z,row,1.35f*(z->mBoard->GetColumnCount()-4)-4.8f)&&
  PlayNativeSourceGraph313(z,*g,0,"enter",0,GetNativeExtendedZombie313Hooks().graph);
}
bool FootballJump26041(Zombie*z)
{
 std::vector<int>rows;for(int row=0;row<GetNativeFusionRowCount(z->mBoard);++row)if(z->mBoard->mPlantRow[row]!=PLANTROW_POOL)rows.push_back(row);
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 const int col=h.randomInt(owner.b,owner.b->GetColumnCount()-4,owner.b->GetColumnCount());if(col<owner.b->GetColumnCount()-4||col>=owner.b->GetColumnCount())return false;
 int row=z->mRow;if(!rows.empty()){const int pick=h.randomInt(owner.b,0,int(rows.size()));if(pick<0||pick>=int(rows.size()))return false;row=rows[size_t(pick)];}
 if(!RemainingMoveCell6_41(z,row,1.35f*col-4.8f))return false;
 const int mode=h.randomInt(owner.b,0,2);if(mode<0||mode>=2)return false;auto*g=EditNativeSourceGraph313(z);auto*s=EditNativeExtendedZombie313(z);if(!g||!s)return false;
 if(!PlayNativeSourceGraph313(z,*g,0,mode?"enter2":"enter",0,h.graph))return false;
 if(mode){s->attributeCountdown=h.randomFloat(owner.b,10.f,20.f);if(!std::isfinite(s->attributeCountdown)||s->attributeCountdown<10||s->attributeCountdown>20)return false;}
 return true;
}
bool FootballPoolBudget26041(Board*b,size_t count)
{
 if(!count)return true;FusionSourceDeathBudget319 maximum{};
 for(uint16_t kind:FootballPool26041){FusionSourceDeathBudget319 budget;const uint16_t one[]={kind};
  if(!GetNativeSourceZombieBirthBudget319(b,one,budget))return false;
  for(auto member:{&FusionSourceDeathBudget319::zombies,&FusionSourceDeathBudget319::projectiles,&FusionSourceDeathBudget319::reanimations,&FusionSourceDeathBudget319::attachments,
   &FusionSourceDeathBudget319::coins,&FusionSourceDeathBudget319::droppedCards,&FusionSourceDeathBudget319::particleSystems,&FusionSourceDeathBudget319::emitters})maximum.*member=(std::max)(maximum.*member,budget.*member);
 }
 for(auto member:{&FusionSourceDeathBudget319::zombies,&FusionSourceDeathBudget319::projectiles,&FusionSourceDeathBudget319::reanimations,&FusionSourceDeathBudget319::attachments,
  &FusionSourceDeathBudget319::coins,&FusionSourceDeathBudget319::droppedCards,&FusionSourceDeathBudget319::particleSystems,&FusionSourceDeathBudget319::emitters})maximum.*member*=count;
 return CanAllocateNativeSourceBudget319(b,maximum);
}
bool FootballFlagPulse26041(Zombie*z,Projectile*p)
{
 if(!z||!p||!FootballPoolBudget26041(z->mBoard,1))return false;
 float x=0,y=0;if(!NativeBoardPointToSource313(z->mBoard,p->mRow,p->mShadowY,p->mPosX+20,p->mPosY+20,x,y))return false;
 const auto&h=GetNativeExtendedZombie313Hooks();const int pick=h.randomInt(z->mBoard,0,int(std::size(FootballPool26041)));if(pick<0||pick>=int(std::size(FootballPool26041)))return false;
 // All nine exact authored candidates have WaterForm=Nothing, and none is
 // WaterZombie/AirZombie. CreateZombie.SetZombie129-165 returns a genuine
 // source null on this terrain, ignored by FlagUpdate; keep the RNG draw.
 if(z->mBoard->mPlantRow[p->mRow]==PLANTROW_POOL)return true;
 float land=0;if(!NativeSourceRowLandY313(z->mBoard,x,p->mRow,land))return false;
 return SpawnNativeExtendedZombieAtAxis313(z->mBoard,FootballPool26041[size_t(pick)],p->mRow,x,land,false)!=nullptr; // Actual PM11 at flag+.5 is pure VFX deferred.
}
bool FootballFlags26041(Zombie*z)
{
 auto*b=z->mBoard;const auto*s=GetNativeExtendedZombie313(z);if(!s)return false;size_t count=0;
 for(int i=0;i<3;++i)if(z->mRow+i-1>=0&&z->mRow+i-1<GetNativeFusionRowCount(b))++count;
 if(b->mProjectiles.mSize+count>b->mProjectiles.mMaxSize||!FootballPoolBudget26041(b,count))return false;
 SmallDirect41Lifetime owner(z);
 for(int i=0;i<3;++i){z=owner.Get();if(!z)return true;const int row=z->mRow+i-1;if(row<0||row>=GetNativeFusionRowCount(b))continue;
  std::array<float,6>matrix;if(!GetNativeSourceZombieMatrix313(z,FootballFlagPaths26041[i],matrix))return false;
  const bool flip=GetNativeExtendedZombie313(z)->rootFlip;
  FusionSourceObstacle313Spawn r;r.kind=FusionSourceObstacle313Kind::FootballFlag260;r.ownerId=z->mNetId;r.ownerToken=GetNativeSourceZombieData(z)->instanceToken;
  r.variant=uint8_t(i|(flip?4:0));r.row=row;r.centerX=matrix[4];r.centerY=matrix[5];float gx=0;if(!NativeSourceGroundAnchor313(z,gx,r.groundY))return false;
  r.groundY+=b->GridToPixelY(0,row)-b->GridToPixelY(0,z->mRow);r.renderOrder=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,row,0);
  auto*p=SpawnNativeSourceObstacle313(b,r);if(!p)return false;
  p->mRotation=std::atan2(-matrix[1],flip?-matrix[0]:matrix[0]);
  if(!FootballFlagPulse26041(z,p))return false;
 }
 return true;
}
bool BossContacts6_41(Zombie*z)
{
 auto*s=GetNativeExtendedZombie313(z);if(!s)return false;if(Kind(z)==260&&s->sourceStatus!=0)return true;
 if(NativeSourceDeathIgnoresGarlic313(z))return true;
 std::vector<NativeEternal41Contact>contacts;if(!CaptureNativeSourceCrashContacts41(z,contacts))return false;
 SmallDirect41Lifetime owner(z);const auto&h=GetNativeExtendedZombie313Hooks();
 for(const auto&r:contacts){z=owner.Get();if(!z)return true;
  if(r.zombie){auto*q=FleetResolve41(owner.b,r);if(!q||!q->mMindControlled||q->mRow!=z->mRow||GetNativeFusionZombieStatus(q)==10)continue;
   if(Kind(z)==260){if(!LawnNet::NetPlaySourceSound284(owner.app,8,.5f,1.f)||!LawnNet::NetPlaySourceSound284(owner.app,9,.5f,1.f))return false;}
   q=FleetResolve41(owner.b,r);if(q&&!RetireNativeSourceZombie313(q,0))return false;continue;
  }
  auto*p=RemainingPlant6_41(owner.b,r);if(!p||p->mRow!=z->mRow)continue;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;if(tags&1)continue;
  if(Kind(z)==261){
   if(GetNativePlantData(p)->kind==1048){auto*cover=owner.b->GetPumpkinAt(p->mPlantCol,p->mRow);const auto*d=GetNativePlantData(cover);
    if(d&&d->kind==1464){if(!ApplyNativeSourcePlantCrashed366(cover,z,0))return false;z=owner.Get();if(z&&!h.translateRoot(z,GetNativeExtendedZombie313(z)->rootFlip?-1.f:1.f,0))return false;continue;}}
   if(!ApplyNativeSourcePlantCrashed366(p,z,0))return false;continue;
  }
  const uint16_t kind=GetNativeExtendedZombie313(z)->attributeCountdown>0?220:305;const uint16_t child[]={kind};if(!CanAllocateNativeSourceZombieBatch280(owner.b,child))return false;
  float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
  float gx=0,gy=0,sx=0,sy=0;if(!NativeSourceGroundAnchor313(z,gx,gy)||!NativeBoardPointToSource313(owner.b,p->mRow,gy,x,y,sx,sy))return false;
  const int row=p->mRow;p->Die(0);if(!owner.Same())return true;
  if(!LawnNet::NetPlaySourceSound284(owner.app,8,.5f,1.f)||!LawnNet::NetPlaySourceSound284(owner.app,9,.5f,1.f))return false;
  if(owner.b->mPlantRow[row]!=PLANTROW_POOL){float land=0;if(!NativeSourceRowLandY313(owner.b,sx,row,land)||!SpawnNativeExtendedZombieAtAxis313(owner.b,kind,row,sx,land,false))return false;}
 }
 return true;
}
bool UpdateFootball26041(Zombie*z,NativeExtendedZombie313State&s)
{
 const auto&h=GetNativeExtendedZombie313Hooks();
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0){if(!SetNativeSourceFacing41(z,false))return false;s.sourceStatus=0;}}
 if(z->mBoard->mMainCounter&1)return true;const int column=FleetColumn41(z);SmallDirect41Lifetime owner(z);
 if(s.attributeCountdown<=0){
  if(column<=1&&s.sourceStatus==0&&GetNativeSourceZombieData(z)->health>0&&!GetNativeSourceZombieData(z)->beforeDying){s.sourceStatus=43;if(!FleetTrigger41(z,FusionSourceGraph313Param::Jump))return false;}
 }else if(column>=10||column<=1){const bool right=column<=1;
  if(s.rootFlip!=right&&!BeginNativeSourceGarliced41(z,false))return false;z=owner.Get();if(!z)return true;
  if(!SetNativeSourceFacing41(z,right))return false;
 }
 z=owner.Get();return !z||BossContacts6_41(z);
}
}
bool UpdateNativeFootballFlag26041(Projectile*p)
{
 auto*d=EditNativeSourceObstacle313(p);if(!d||d->kind!=FusionSourceObstacle313Kind::FootballFlag260)return false;
 auto*z=p->mBoard->mZombies.DataArrayTryToGet(d->ownerToken);const auto*owner=GetNativeSourceZombieData(z);
 if(!z||z->mDead||z->mNetId!=d->ownerId||!owner||owner->kind!=260||owner->instanceToken!=d->ownerToken){p->Die();return true;}
 if(p->mProjectileAge<d->footballFlagNextAge26041)return true;
 if(!FootballFlagPulse26041(z,p))return false;
 d=EditNativeSourceObstacle313(p);if(!d)return true;
 d->footballFlagNextAge26041+=500;if(--d->footballFlagPulses26041==0)p->Die();return true;
}
