// Genuine direct-Zombie levitation family. No53/controller substitution.
namespace {
struct LevitationPlant41Ref {
 uint32_t uid,token;uint16_t net,kind;
 explicit LevitationPlant41Ref(Plant*p):uid(p->mBoard->mPlants.DataArrayGetID(p)),token(GetNativePlantData(p)->instanceToken),net(p->mNetId),kind(GetNativePlantData(p)->kind){}
 Plant* Get(const SmallDirect41Lifetime&owner)const {if(!owner.Same())return nullptr;auto*p=owner.b->mPlants.DataArrayTryToGet(uid);const auto*d=GetNativePlantData(p);
  return p&&!p->mDead&&p->mIsOnBoard&&p->mNetId==net&&d&&d->kind==kind&&d->instanceToken==token?p:nullptr;}
};
bool LevitationPlantCircle41(Plant*p,float x,float y,float radius)
{
 if(!p||p->mDead||!p->mIsOnBoard||!GetNativePlantData(p)||!NativeSourcePlantListed41(p))return false;
 std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>poly;
  for(unsigned i=0;i<4;++i)poly[i]={(box.corners[i][0]-x)/px,(y-box.corners[i][1])/py};
  bool touch=false;if(!TryMiasmaCirclePolygon41(0,0,radius,poly,touch))return false;if(touch)return true;}
 return false;
}
bool LevitationZombieCircle41(Zombie*z,float x,float y,float radius)
{
 std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool active=false,touch=false;
 if(!QueryNativeMiasmaRootCollider41(z,poly,n,active)||!active)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(z->mBoard));
 for(unsigned i=0;i<n;++i)poly[i]={(poly[i].x-x)/px,(y-poly[i].y)/py};
 return TryMiasmaCirclePolygon41(0,0,radius,{poly.data(),n},touch)&&touch;
}
bool Levitation245Armor41(Zombie*z)
{
 SmallDirect41Lifetime owner(z);float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 struct Ref{uint32_t uid,token;uint16_t net,kind;};std::vector<Ref>targets;Zombie*q=nullptr;
 while(owner.b->IterateZombies(q)){const auto*d=GetNativeSourceZombieData(q);
  // Entity.zombieLayer is the actual single Zombie layer; controlled roots
  // retain their explicit canonical layer rather than being inferred here.
  if(q->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||q->mRow!=z->mRow||q->mMindControlled!=z->mMindControlled||
   !SourceSquash41SearchStatus(GetNativeFusionZombieStatus(q))||!LevitationZombieCircle41(q,x,y,2))continue;
  targets.push_back({owner.b->mZombies.DataArrayGetID(q),d->instanceToken,q->mNetId,d->kind});}
 for(const auto&ref:targets){z=owner.Get();if(!z)return true;q=owner.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(q);
  if(!q||q->mDead||q->mNetId!=ref.net||!d||d->kind!=ref.kind||d->instanceToken!=ref.token)continue;
  if(!ModifyNativeSourceZombieArmor41(q,2,100.f,false,0))return false;}
 return true;
}
bool Levitation245PlantTimer41(Zombie*z)
{
 if(z->mMindControlled)return true;SmallDirect41Lifetime owner(z);float x=0,y=0;
 if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 std::vector<LevitationPlant41Ref>targets;Plant*p=nullptr;
 while(owner.b->IteratePlants(p))if(!p->mDead&&p->mRow==z->mRow&&LevitationPlantCircle41(p,x,y,2)){
  if(!CanSetNativeSourcePlantTimer41(p,7))return false;targets.emplace_back(p);}
 for(const auto&ref:targets){if(!owner.Get())return true;if((p=ref.Get(owner)))if(!SetNativeSourcePlantTimer41(p,7,1.f))return false;}
 return true;
}
bool UpdateLevitation245(Zombie*z,NativeExtendedZombie313State&s)
{
 NativeClockOnlyZombieClear309(z);SmallDirect41Lifetime owner(z);
 // Source Zombie.Update owns AttributeCountdown; this subclass resets to1
 // after a real ArmorBonus2 pulse, including an empty qualifying overlap.
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);
  if(s.attributeCountdown==0){if(!Levitation245Armor41(z))return false;z=owner.Get();if(!z)return true;EditNativeExtendedZombie313(z)->attributeCountdown=1.f;}}
 return (owner.b->mMainCounter&1)||Levitation245PlantTimer41(z);
}
}
bool DestroyNativeLevitation41(Zombie*z)
{
 if(!Host(z)||!FusionLevitationActive41Kind(Kind(z)))return false;auto*s=EditNativeExtendedZombie313(z);
 if(!s||!s->initialized||s->failed)return false;if(s->levitationDestroyed41)return true;
 SmallDirect41Lifetime owner(z);float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||!EnsureNativeSourceEffect269(owner.b,34))return false;
 s->levitationDestroyed41=true;const int order=z->mRenderOrder; // consume before callbacks.
 if(!LawnNet::NetPlaySourceSound284(owner.app,43,.5f))return false;if(!owner.Get())return true;
 return SpawnNativeSourceEffect269(owner.b,34,x,y-float(.5*GetNativeFusionPixelsY(owner.b)),order,true);
}
