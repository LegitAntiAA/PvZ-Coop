namespace {
bool Eternal331Contacts41(Zombie*z,std::vector<NativeEternal41Contact>&out)
{
 std::array<MiasmaPoint41,8>self;uint8_t n=0;bool active=false;
 if(!QueryNativeMiasmaRootCollider41(z,self,n,active))return false;if(!active){out.clear();return true;}
 const std::span<const MiasmaPoint41>root{self.data(),n};std::vector<NativeEternal41Contact>current;Plant*p=nullptr;
 while(z->mBoard->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||!p->mIsOnBoard||!NativeSourcePlantListed41(p))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
  for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>poly;
   for(unsigned i=0;i<4;++i)poly[i]={box.corners[i][0],box.corners[i][1]};
   if(SourceMine41PolygonsTouch(root,poly))current.push_back({z->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,p->mNetId,d->kind,box.fileId,false});}
 }
 Zombie*q=nullptr;while(z->mBoard->IterateZombies(q)){
  const auto*d=GetNativeSourceZombieData(q);if(q==z||q->mDead||!d)continue;std::array<MiasmaPoint41,8>poly;uint8_t count=0;bool present=false;
  if(!QueryNativeMiasmaRootCollider41(q,poly,count,present))return false;
  // Every admitted NPC root query identifies its actual single source collider
  // (box or polygon). Full actor generation disambiguates that unique root.
  if(present&&SourceMine41PolygonsTouch(root,{poly.data(),count}))current.push_back({z->mBoard->mZombies.DataArrayGetID(q),d->instanceToken,q->mNetId,d->kind,0,true});
 }
 out.swap(current);return true;
}
bool Eternal331QuickDamage41(Zombie*z,const NativeEternal41Contact&ref)
{
 SmallDirect41Lifetime owner(z);const int damage=GetNativeSourceZombieBiteDamage(z,500);
 if(ref.zombie){auto*q=owner.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(q);
  if(!q||q->mDead||!d||d->kind!=ref.kind||d->instanceToken!=ref.token||q->mNetId!=ref.net||q->mRow!=z->mRow||q->mMindControlled==z->mMindControlled||
    !GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(q)))return true; // Exact pinned InLandStatus888D80.
  return ApplyNativeSourceTypedDamage313(q,4,damage,false);}
 if(z->mMindControlled)return true;auto*p=owner.b->mPlants.DataArrayTryToGet(ref.uid);const auto*d=GetNativePlantData(p);
 if(!p||!d||d->kind!=ref.kind||d->instanceToken!=ref.token||p->mNetId!=ref.net||p->mRow!=z->mRow||!Eternal41PlantAllowed(p,z->mRow))return true;
 p->mEatenFlashCountdown=(std::max)(p->mEatenFlashCountdown,20);ApplyNativeSourcePlantDamage(p,damage,0);return true;
}
bool UpdateEternal33141(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 SmallDirect41Lifetime owner(z);const auto key=owner.uid;
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0&&!s.beforeDying&&s.sourceStatus!=1){
   h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::QuickMove);
   s.attributeCountdown=h.randomFloat(owner.b,4.4f,7.54f);}}
 if(owner.b->mMainCounter&1)return true;std::vector<NativeEternal41Contact>current;
 if(!Eternal331Contacts41(z,current))return false;auto&state=GetNativeContext(owner.b)->nextZombies343.at(key);std::vector<NativeEternal41Contact>edges;
 for(const auto&ref:current)if(std::find(state.eternalContacts41.begin(),state.eternalContacts41.end(),ref)==state.eternalContacts41.end())edges.push_back(ref);
 for(const auto&ref:state.eternalContacts41)if(std::find(current.begin(),current.end(),ref)==current.end())edges.push_back(ref);
 state.eternalContacts41=std::move(current);
 // Both source OnTriggerEnter2D and OnTriggerExit2D call base first, then
 // QuickDamage when quickmove&&!beforeDying; there is no status1 guard here.
 if(!s.isThrow||s.beforeDying)return true;
 for(const auto&ref:edges){z=owner.Get();if(!z)return true;const auto*now=GetNativeExtendedZombie313(z);if(!now||!now->isThrow||now->beforeDying)return true;
  if(!Eternal331QuickDamage41(z,ref))return false;}
 return true;
}
bool Eternal331Event41(Zombie*z,FusionSourceGraph313Event event)
{
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;
 if(event==FusionSourceGraph313Event::StartQuickMove){SmallDirect41Lifetime owner(z);
  if(!LawnNet::NetPlaySourceSound284(owner.app,42,.3f,1.6f))return false;z=owner.Get();if(!z)return true;EditNativeExtendedZombie313(z)->isThrow=true;return true;}
 if(event==FusionSourceGraph313Event::QuickMoveOver){s->isThrow=false;return true;}return false;
 // The actual source child ParticleSystem emission follows this flag; its
 // retained own resource is explicitly cosmetic-deferred in the companion.
}
}
