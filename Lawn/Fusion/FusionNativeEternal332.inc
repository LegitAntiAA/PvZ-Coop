namespace {
Plant* Eternal332Plant41(const SmallDirect41Lifetime&owner,const NativeEternal41Contact&ref)
{
 if(!owner.Same())return nullptr;auto*p=owner.b->mPlants.DataArrayTryToGet(ref.uid);const auto*d=GetNativePlantData(p);
 return p&&!p->mDead&&p->mIsOnBoard&&p->mNetId==ref.net&&d&&d->kind==ref.kind&&d->instanceToken==ref.token?p:nullptr;
}
bool Eternal332PlantPoint41(Zombie*z,Plant*p,float&x,float&y)
{
 float px=0,py=0,gx=0,gy=0;return GetNativeSourcePlantNodePoint(p,"Shadow",px,py)&&NativeSourceGroundAnchor313(z,gx,gy)&&
  NativeBoardPointToSource313(z->mBoard,z->mRow,gy,px,py,x,y);
}
bool Eternal332Search41(Zombie*z)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;auto&state=GetNativeContext(z->mBoard)->nextZombies343.at(GetNativeSourceZombieData(z)->instanceToken);
 state.eternalQueue41.clear();
 for(int column=int((x+5.6f)/1.35f);column>=0&&state.eternalQueue41.size()<4;--column){
  Plant*p=nullptr;while(z->mBoard->IteratePlants(p)){
   const auto*d=GetNativePlantData(p);if(!d||p->mPlantCol!=column||p->mRow!=z->mRow||!Eternal41PlantAllowed(p,z->mRow))continue;
   state.eternalQueue41.push_back({z->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,0,false});break; // Exactly one per column.
  }
 }
 return true;
}
bool Eternal332Next41(Zombie*z)
{
 SmallDirect41Lifetime owner(z);auto&v=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);
 Plant*p=v.eternalQueue41.empty()?nullptr:Eternal332Plant41(owner,v.eternalQueue41.front());
 if(p&&v.eternalRemaining41>0){float x=0,y=0;if(!Eternal332PlantPoint41(z,p,x,y))return false;
  v.eternalStartX41=x+.5f;v.eternalTargetX41=x-.5f;
  v.eternalStartY41=y+(v.eternalAlternate41?1.f:0.f);v.eternalTargetY41=y+(v.eternalAlternate41?0.f:1.f);
  --v.eternalRemaining41;v.eternalAlternate41=!v.eternalAlternate41;
  return SetNativeSourceAxis313(z,v.eternalStartX41,v.eternalStartY41);
 }
 // A missing Unity front target terminates the queued route; no target skip.
 if(!NativeSourcePoint313(z,"Shadow",v.eternalStartX41,v.eternalStartY41))return false;
 v.eternalTargetX41=v.eternalStartX41-2.f;
 if(!NativeSourceRowLandY313(owner.b,v.eternalTargetX41,z->mRow,v.eternalTargetY41))return false;
 v.eternalBetween41=false;return true;
}
bool Eternal332Enter41(Zombie*z)
{
 SmallDirect41Lifetime owner(z);if(!LawnNet::NetPlaySourceSound284(owner.app,42,.3f,1.6f))return false;z=owner.Get();if(!z)return true;
 auto*s=EditNativeExtendedZombie313(z);auto&v=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);
 s->sourceStatus=33;v.eternalBetween41=true;v.eternalRemaining41=int((std::min)(size_t(4),v.eternalQueue41.size()));v.eternalTimer41=0;v.eternalAlternate41=true;
 return Eternal332Next41(z);
}
bool Eternal332Move41(Zombie*z,NativeExtendedZombie313State&s)
{
 if(s.sourceStatus!=33){s.isThrow=false;return true;}SmallDirect41Lifetime owner(z);auto&v=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);
 v.eternalMoveTick41=owner.b->mMainCounter;
 if(!v.eternalBetween41){float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
  const float dx=v.eternalTargetX41-x,dy=v.eternalTargetY41-y,distance=float(std::sqrt(double(dx*dx+dy*dy)));
  if(distance<.1f){s.sourceStatus=0;s.isThrow=false;float px=0,py=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",px,py))return false;
   // Actual ParticleManager catalogue11, not old CreateParticle resource11.
   return SpawnNativeNpc41Effect(owner.b,11,px,py-.7f*float(GetNativeFusionPixelsY(owner.b)),z->mRenderOrder,true)!=nullptr;}
  const float step=10.f*.01f; // Actual readonly speed720=0x41200000, independent of status speed factors.
  const float nextX=distance<=step?v.eternalTargetX41:x+dx/distance*step,nextY=distance<=step?v.eternalTargetY41:y+dy/distance*step;
  if(!SetNativeSourceAxis313(z,nextX,nextY))return false;s.isThrow=true;return true;
 }
 v.eternalTimer41+=.01f;const float t=(std::clamp)(v.eternalTimer41/.2f,0.f,1.f); // readonly moveDuration712=0x3E4CCCCD.
 const float x=v.eternalStartX41+(v.eternalTargetX41-v.eternalStartX41)*t,y=v.eternalStartY41+(v.eternalTargetY41-v.eternalStartY41)*t;
 if(!SetNativeSourceAxis313(z,x,y))return false;
 if(t>=1){
  if(!v.eternalQueue41.empty()){
   const auto target=v.eternalQueue41.front();v.eternalQueue41.erase(v.eternalQueue41.begin());
   if(auto*p=Eternal332Plant41(owner,target))ApplyNativeSourcePlantDamage(p,GetNativeSourceZombieBiteDamage(z,1000),0);
   z=owner.Get();if(!z)return true;if(auto*p=Eternal332Plant41(owner,target))p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);
   const int sound=RandRangeInt(129,130);if(!LawnNet::NetPlaySourceSound284(owner.app,uint16_t(sound),.5f,1.f))return false;z=owner.Get();if(!z)return true;
  }
  // Damage can replace other actors/maps. Re-acquire host storage and owner.
  auto&next=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);next.eternalStartX41=next.eternalTargetX41;next.eternalStartY41=next.eternalTargetY41;next.eternalTimer41=0;
  if(!Eternal332Next41(z))return false;z=owner.Get();if(!z)return true;auto&after=GetNativeContext(owner.b)->nextZombies343.at(owner.uid);
  if(!after.eternalBetween41){
   if(!NativeSourcePoint313(z,"Shadow",after.eternalTargetX41,after.eternalTargetY41)||!NativeSourceRowLandY313(owner.b,after.eternalTargetX41,z->mRow,after.eternalTargetY41))return false;
   // After the final real hit source overrides the fallback to vertical landing.
  }
 }
 if((z=owner.Get()))EditNativeExtendedZombie313(z)->isThrow=true;return true;
}
bool UpdateEternal33241(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 SmallDirect41Lifetime owner(z);
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0&&!s.beforeDying&&s.sourceStatus!=1&&!z->mMindControlled){float x=0,y=0;if(!NativeSourcePoint313(z,"Shadow",x,y))return false;
   if(int((x+5.6f)/1.35f)>4){h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::QuickMove);
    s.attributeCountdown=h.randomFloat(owner.b,4.4f,7.54f);if(!Eternal332Search41(z))return false;}}
 }
 return Eternal332Move41(z,s);
}
}
bool NativeEternal332OwnsRootMove41(const Zombie*z)
{
 if(!z||Kind(z)!=332)return false;const auto*s=GetNativeExtendedZombie313(z);const auto*c=GetNativeContext(z->mBoard);const auto*d=GetNativeSourceZombieData(z);
 if(!s||!c||!d)return false;const auto it=c->nextZombies343.find(d->instanceToken);
 return s->sourceStatus==33||(it!=c->nextZombies343.end()&&it->second.eternalMoveTick41==z->mBoard->mMainCounter);
}
