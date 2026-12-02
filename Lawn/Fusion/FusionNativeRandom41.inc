// Included in FusionNativeRandom360.cpp's existing anonymous namespace.
bool Source41Random(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return d&&FusionRandomZombie360Kind(d->kind)&&FusionUsesSource41Zombie(d->kind);}
bool World41(Board* board)
{return World(board)&&NativeSourceDamage41WorldSupported(board);}
SourceRandom41Actor* Actor41(Zombie* z)
{
 auto* c=z?GetNativeContext(z->mBoard):nullptr;const auto*d=GetNativeSourceZombieData(z);
 if(!c||!d||!Source41Random(z)||!Authority(z))return nullptr;
 const uint32_t uid=z->mBoard->mZombies.DataArrayGetID(z);if(!uid||uid!=d->instanceToken)return nullptr;
 auto& state=c->sourceRandom41[uid];if(state.token!=d->instanceToken)state={d->instanceToken,false,false};return &state;
}
struct Plan41 {
 std::vector<uint16_t> pool;SourceRandom41Config config;bool water=false,leader=false;
 float shadowX=0,shadowY=0;uint16_t parent=0;
};
bool Scale41(Zombie* child,uint16_t parent,float factor)
{
 auto* state=GetNativeSourceZombieData(child);if(!state)return false;
 if(!std::isfinite(state->health)||std::trunc(state->health)!=state->health)return false;
 SourceZombieHealthScale41 next;
 if(!TrySourceRandom41Scale(parent,{int64_t(state->health),child->mBodyMaxHealth,
  child->mHelmHealth,child->mHelmMaxHealth,child->mShieldHealth,child->mShieldMaxHealth},factor,next))return false;
 state->health=float(next.health);child->mBodyHealth=NativeSourceZombieLivenessHealth(state->health);child->mBodyMaxHealth=int(next.maximum);
 child->mHelmHealth=next.first;child->mHelmMaxHealth=next.firstMaximum;
 child->mShieldHealth=next.second;child->mShieldMaxHealth=next.secondMaximum;return true;
}
bool Prepare41(Zombie* z,const NativeRandom360Hooks& h,Plan41& output,std::string* error)
{
 if(!Playing(z)||!Source41Random(z)||!World41(z->mBoard))return Reject(error,"Source4.1 Random requires the ordinary default host world");
 auto* actor=Actor41(z);const auto*d=GetNativeSourceZombieData(z);const auto*c=GetNativeContext(z->mBoard);
 if(!actor||!d||!c||z->mRow<0||z->mRow>=GetNativeFusionRowCount(z->mBoard))return false;
 Plan41 p;p.parent=d->kind;p.water=z->mBoard->mPlantRow[z->mRow]==PLANTROW_POOL;p.leader=actor->leader;p.config=c->sourceRandomConfig41;
 if(!EnsureNativeRandom360Resources(z->mBoard,p.parent,error)||
    !GetNativeSourceZombie269NodePoint(z,"Shadow",p.shadowX,p.shadowY)||
    !BuildSourceRandom41Closure(p.parent,z->mMindControlled,p.water?1:0,p.config,p.leader,p.pool,error))return false;
 // No random draws occur in this upper closure, including optional Leader
 // candidates. Never remove an unavailable outcome from the actual source pool.
 const uint16_t zero[]={0};const std::span<const uint16_t> roots=p.pool.empty()?std::span<const uint16_t>(zero):std::span<const uint16_t>(p.pool);
 if(!EnsureNativeSourceZombieClosure280(z->mBoard,roots,error))return false;
 FusionSourceDeathBudget319 peak;
 for(uint16_t selected:roots)
 {
  uint16_t emitted=selected;
  if(!z->mMindControlled&&!ResolveFusionSourceRandom41DirectKind(selected,p.water,emitted))continue;
  if(!FusionUsesSource41Zombie(emitted))return Reject(error,"Source4.1 Random includes an unadmitted actual outcome; pool remains unchanged");
  if(h.prepareOutcome&&!h.prepareOutcome(z->mBoard,emitted,z->mRow,z->mMindControlled,error))return false;
  const uint16_t one[]={emitted};FusionSourceDeathBudget319 birth;
  if(!GetNativeSourceZombieBirthBudget319(z->mBoard,one,birth,error))return false;MaxPeak(peak,birth);
  const auto* profile=FindFusionZombieProfile(emitted);SourceZombieHealthScale41 scaled;
  if(!profile||!TrySourceRandom41Scale(p.parent,{profile->maxHealth,profile->maxHealth,
      profile->firstArmor,profile->firstArmor,profile->secondArmor,profile->secondArmor},p.parent==110?1.f:1.2f,scaled))
      return Reject(error,"Source4.1 Random child health envelope is unavailable");
 }
 const uint32_t uid=z->mBoard->mZombies.DataArrayGetID(z);const uint32_t ids[]={uid};
 if(!CanRetireNativeSourceZombieBatch313(z->mBoard,ids,2,peak,error))return false;
 output=std::move(p);if(error)error->clear();return true;
}
bool Fall41(Zombie* z,const NativeRandom360Hooks& h,std::string* error)
{
 if(!Authority(z)||!World41(z->mBoard))return false;
 if(z->mDead||GetNativeFusionZombieStatus(z)==1||NativeRandom360FallInProgress(z))return true;
 auto* actor=Actor41(z);if(!actor)return false;if(actor->summoned)return true;
 Plan41 p;if(!Prepare41(z,h,p,error))return false;
 const Ref owner=Identity(z);if(!owner.uid)return false;Scope scope(owner);
 std::vector<uint16_t> pool;
 // 6B6FE0: boardTag.isSuperRandom is false in this bound ordinary world.
 // Consequently neither the 1/50 travel draw nor its closure is executed.
 if(!BuildSourceRandom41Pool(p.parent,z->mMindControlled,p.water?1:0,p.config,p.leader,false,
    []{return RandRangeInt(0,2);},pool,error))return false;
 const uint16_t selected=pool.empty()?uint16_t(0):pool[size_t(RandRangeInt(0,int(pool.size())-1))];
 uint16_t emitted=selected;Zombie* child=nullptr;uint32_t childId=0;
 const bool legal=z->mMindControlled||ResolveFusionSourceRandom41DirectKind(selected,p.water,emitted);
 if(legal)
 {
  if(h.spawnOutcome)child=h.spawnOutcome(z,emitted,p.shadowX);
  else
  {
   NativeSourceZombieSpawnRequest request;request.kind=emitted;request.row=z->mRow;
   request.fromWave=z->mBoard->mCurrentWave;request.positioned=true;request.shadowX=p.shadowX;
   request.friendly=z->mMindControlled;request.withEffect=false;child=SpawnNativeSourceZombie(z->mBoard,request);
  }
 }
 z=Resolve(owner);if(!z)return true;
 if(legal&&!child)return Reject(error,"Source4.1 Random prepared nonnull native factory failed; no retry or replacement");
 if(child)
 {
  const auto* actual=GetNativeSourceZombieData(child);
  if(child->mBoard!=owner.board||child->mApp!=owner.app||!actual||actual->kind!=emitted)
      return Reject(error,"Source4.1 Random factory returned a different actor identity");
  const Ref born=Identity(child);if(!born.uid)return Reject(error,"Source4.1 Random actual child identity is unavailable");
  childId=born.id;
  if(!child->mMindControlled)child->mFromWave=z->mBoard->mCurrentWave; // Actual AddWaveZombie precedes RandomEvent.
  if(p.parent!=110)
  {
   const int draw=p.parent==105?RandRangeInt(1,6):RandRangeInt(4,6);float factor=1;
   child=Resolve(born);
   if(child&&(!FusionRandom360ScaleFromDraw(p.parent,draw,factor)||!Scale41(child,p.parent,factor)))
       return Reject(error,"Source4.1 Random child scaling cannot preserve the actual integer fields");
  }
 }
 z=Resolve(owner);if(!z)return true;actor=Actor41(z);if(!actor)return false;
 actor->summoned=true;
 // SetParticle11 is purely cosmetic; exact source11 assets use the common
 // Source4.1 resource dispatcher. Own Shadow+(0,1), never legacy rootX.
 SpawnNativeNpc41Effect(z->mBoard,11,p.shadowX,p.shadowY-float(GetNativeFusionPixelsY(z->mBoard)),z->mRenderOrder+1,true);
 z=Resolve(owner);if(!z)return true;
 LawnNet::NetTrace("Fusion Random4.1 replacement kind=%u parent=%u selected=%u emitted=%u child=%u attempts=1",p.parent,z->mNetId,selected,emitted,childId);
 return RetireNativeSourceZombie313(z,2);
}
