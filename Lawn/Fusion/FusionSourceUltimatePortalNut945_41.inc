namespace PortalNut945Native41 {
struct World {LawnApp*app;Board*b;uint32_t epoch;uint64_t serial;explicit World(Board*board):app(board->mApp),b(board),epoch(GetNativeContext(board)->epoch),serial(GetNativeContextLifetimeSerial41(board)){}bool Same()const{if(!app||app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return false;const auto*c=GetNativeContext(b);return c&&c->epoch==epoch&&!c->adventureTeardown;}};
Plant* Allocated(const NativePlant41Key&key){return WallNut41Allocated(key);}
Projectile* Hole(const World&w,SourcePortalNut945Ref41 ref){if(!w.Same()||!ref.id||!ref.token)return nullptr;auto*p=w.b->mProjectiles.DataArrayTryToGet(ref.token);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==ref.id&&s&&s->instanceToken==ref.token&&s->family==NativeWorldRemainder269Family::PortalCornBlackHole41&&s->type==1&&s->portalCornHole41.report==945?p:nullptr;}
bool Backtrack(const NativePlant41Key&key){
 auto*p=Allocated(key);if(!p)return true;auto&records=GetNativePlantData(p)->sourcePortalNut945_41.records;if(records.empty())return false;
 const auto value=records.front();records.erase(records.begin());p->mPlantHealth=value.health;GetNativePlantData(p)->sourceDamage41.shield=value.shield;
 if(!AddNativeSourcePlantShield41(p,float(p->mPlantMaxHealth)))return false;p=Allocated(key);if(!p)return true;
 if(!RecoverNativeSourcePlantAllocated41(key,p->mPlantMaxHealth/2))return false;p=Allocated(key);if(!p)return true;
 SourceAttributeClock41 c;if(!TryAssignSourceAttributeCountdown41(GetNativePlantData(p)->sourceAttribute41,10,c))return false;GetNativePlantData(p)->sourceAttribute41=c;return true;
}
bool Begin(const NativePlant41Key&key){
 auto*p=Allocated(key);if(!p)return true;auto&own=GetNativePlantData(p)->sourcePortalNut945_41;
 if(own.blackHoleCD!=0||!own.holeVision)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::PortalCornBlackHole41,1))return false;
 if(key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return false;
 const int maximum=p->mPlantMaxHealth;
 if(!AddNativeSourcePlantShield41(p,float(maximum)))return false;p=Allocated(key);if(!p)return true;
 auto*d=GetNativePlantData(p);d->sourcePortalNut945_41.holeVision=false;d->sourcePortalNut945_41.blackHoleCD=16;d->batchMode=25;
 y-=.5f*float(GetNativeFusionPixelsY(key.board));d->sourcePortalNut945_41.centerX=x;d->sourcePortalNut945_41.centerY=y;
 auto*q=CreateNativeAuxiliary269Carrier(key.board,p->mRow,x,y);if(!q)return false;auto*s=EditNativeWorldRemainder269AuxState(q,true);if(!s){q->Die();return false;}
 *s={};s->family=NativeWorldRemainder269Family::PortalCornBlackHole41;s->type=1;s->instanceToken=key.board->mProjectiles.DataArrayGetID(q);s->parent={p->mNetId,key.instanceToken};
 s->portalCornHole41={true,false,false,0,945};s->goldBlackHole141_41.sourceNutOwnerMax945_41=maximum;
 // Awake95 runs during the actual Instantiate; main/nut/fromType/row are the
 // source post-Instantiate writers, followed by its true parent callback.
 LawnNet::NetPlaySourceSound284(key.app,95,.5f,1.f);
 p=Allocated(key);if(!p){q->Die();return true;}GetNativePlantData(p)->sourcePortalNut945_41.hole={q->mNetId,s->instanceToken};return true;
}
bool End(const NativePlant41Key&key){
 auto*p=Allocated(key);if(!p)return true;const auto own=GetNativePlantData(p)->sourcePortalNut945_41;
 auto*d=GetNativePlantData(p);d->sourcePortalNut945_41.hole={};d->sourcePortalNut945_41.centerX=d->sourcePortalNut945_41.centerY=0;d->batchMode=0;
 const int amount=d->sourceDamage41.shield/3;d->sourceDamage41.shield=std::bit_cast<int32_t>(uint32_t(d->sourceDamage41.shield)-uint32_t(amount));
 const World world(key.board);auto*c=GetNativeContext(key.board);if(!c||!c->zombieVisuals)return false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
 std::vector<NativePoisonRecipient41> targets;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||!zd||zd->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t count=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,shape,count,enabled))return false;if(!enabled||count<3)continue;
  for(unsigned i=0;i<count;++i)shape[i]={(shape[i].x-own.centerX)/px,(shape[i].y-own.centerY)/py};bool hit=false;
  if(!TryMiasmaCirclePolygon41(0,0,3,{shape.data(),count},hit))return false;NativePoisonRecipient41 ref;if(hit&&CaptureNativePoisonRecipient41(z,ref))targets.push_back(ref);
 }
 for(const auto&ref:targets){if(!world.Same())return true;auto*z=ResolveNativePoisonRecipient41(ref);p=Allocated(key);if(!p)return true;if(!z)continue;
  const bool eating=key.board->mPlants.DataArrayTryToGet(uint32_t(z->mTargetPlantID))==p;const int raw=std::bit_cast<int32_t>(uint32_t(amount)*(eating?10u:3u));
  if(!ApplyNativeSourceCharred315(z,raw,945,false))return false;
 }return true;
}
bool Fixed(const NativePlant41Key&key){
 auto*p=Allocated(key);if(!p)return true;auto&s=GetNativePlantData(p)->sourcePortalNut945_41;
 // Exact Queue: Count>150 removes one BEFORE adding, so the stable count151
 // is intentional. Every source OnFixedUpdate records HP and shield.
 if(s.records.size()>150)s.records.erase(s.records.begin());s.records.push_back({p->mPlantHealth,GetNativePlantData(p)->sourceDamage41.shield});
 if(s.blackHoleCD>0){s.blackHoleCD-=.02f;if(s.blackHoleCD<=0){s.blackHoleCD=0;s.holeVision=true;if(s.autoMode)return Begin(key);}}return true;
}
}
bool IsNativeSourcePortalNut945_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==945&&FusionUsesSource41Plant(945);}
bool InitializeNativeSourcePortalNut945_41(Plant*p){
 if(!IsNativeSourcePortalNut945_41(p)||!Host(p)||!InitializeNativeSourceWallNut41(p)||!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::PortalCornBlackHole41,1))return false;
 auto*d=GetNativePlantData(p);d->sourcePortalNut945_41={};d->sourcePortalNut945_41.ready=true;d->sourceAttribute41={true,0,-1,0,false,0};return true;
}
bool CanActivateNativeSourcePortalNut945_41(const Plant*p){return IsNativeSourcePortalNut945_41(p)&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p)->sourcePortalNut945_41.ready;}
bool ActivateNativeSourcePortalNut945_41(Plant*p){
 NativePlant41Key key;if(!CanActivateNativeSourcePortalNut945_41(p)||!Host(p)||!TryBindNativePlant41(p,key)||p->mBoard->mPaused)return false;auto&s=GetNativePlantData(p)->sourcePortalNut945_41;
 if(s.blackHoleCD==0&&s.holeVision)return PortalNut945Native41::Begin(key);s.autoMode=!s.autoMode;return true;
}
bool TryNativeSourcePortalNut945Die41(Plant*p,int reason){
 if(reason!=0||!IsNativeSourcePortalNut945_41(p)||!Host(p)||GetNativePlantData(p)->sourceAttribute41.remaining!=0)return false;NativePlant41Key key;
 if(TryBindNativePlant41(p,key))(void)PortalNut945Native41::Backtrack(key);return true; // Empty source Queue throws; never fabricate a restore or call base Die.
}
bool NativeSourcePortalNut945ShieldDecreased41(Plant*p,int value){
 if(!IsNativeSourcePortalNut945_41(p))return true;if(GetNativePlantData(p)->sourceAttribute41.remaining!=0)return true;auto&s=GetNativePlantData(p)->sourcePortalNut945_41;
 s.loseShield=std::bit_cast<int32_t>(uint32_t(s.loseShield)+uint32_t(value));if(s.loseShield<p->mPlantMaxHealth/2)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!PortalNut945Native41::Backtrack(key))return false;
 p=PortalNut945Native41::Allocated(key);if(p)GetNativePlantData(p)->sourcePortalNut945_41.loseShield=0;return true;
}
int NativeSourcePortalNut945DamageInput41(const Plant*p,int raw){
 if(!IsNativeSourcePortalNut945_41(p))return raw;const auto*d=GetNativePlantData(p);
 if(d->batchMode==25)raw=(std::max)(1,PlantDamageSourceInt32(float(raw)*.8f));
 if(d->sourceAttribute41.remaining>0)raw=(std::max)(1,PlantDamageSourceInt32(float(raw)*.67f));return raw;
}
bool OnNativeSourcePortalNut945Bullet41(Projectile*hole,Projectile*bullet){
 const auto*hs=GetNativeWorldRemainder269AuxState(hole);const auto*bd=GetNativeProjectileData(bullet);if(!hs||hs->portalCornHole41.report!=945||!bd)return false;
 const PortalNut945Native41::World world(hole->mBoard);const auto parent=hs->parent;int maximum=hs->goldBlackHole141_41.sourceNutOwnerMax945_41;
 Plant*owner=nullptr;while(world.b->mPlants.IterateNext(owner)){const auto*d=GetNativePlantData(owner);if(owner->mNetId==parent.id&&d&&d->instanceToken==parent.token){maximum=owner->mPlantMaxHealth;break;}}
 if(auto*s=EditNativeWorldRemainder269AuxState(hole))s->goldBlackHole141_41.sourceNutOwnerMax945_41=maximum;
 std::vector<NativePlant41Key> plants;if(!CaptureNativeSourcePlantListOrder41(world.b,plants))return false;
 plants.erase(std::remove_if(plants.begin(),plants.end(),[](const auto&key){auto*p=PortalNut945Native41::Allocated(key);return key.kind!=945||!p||GetNativePlantData(p)->batchMode!=25;}),plants.end());
 const int total=(std::min)(PlantDamageSourceInt32(float(bd->damage)*12.f*.01f),maximum);const int amount=(std::max)(1,total/(std::max)(1,int(plants.size())));
 for(const auto&key:plants){if(!world.Same())return true;auto*p=PortalNut945Native41::Allocated(key);if(p&&!AddNativeSourcePlantShield41(p,float(amount)))return false;}
 if(!world.Same())return true;Projectile*q=nullptr;while(world.b->IterateProjectiles(q)){auto*s=EditNativeWorldRemainder269AuxState(q);if(!q->mDead&&s&&s->family==NativeWorldRemainder269Family::PortalCornBlackHole41&&s->type==1&&s->portalCornHole41.report==945)s->goldBlackHole141_41.timer=0;}
 return true;
}
void RetainNativeSourcePortalNut945Owner41(Plant*p){
 if(!IsNativeSourcePortalNut945_41(p)||!Host(p))return;const auto token=GetNativePlantData(p)->instanceToken;Projectile*q=nullptr;
 while(p->mBoard->IterateProjectiles(q)){auto*s=EditNativeWorldRemainder269AuxState(q);if(s&&s->portalCornHole41.report==945&&s->parent.id==p->mNetId&&s->parent.token==token)s->goldBlackHole141_41.sourceNutOwnerMax945_41=p->mPlantMaxHealth;}
}
bool UpdateNativeSourcePortalNut945_41(Plant*p){
 if(!IsNativeSourcePortalNut945_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 const auto ref=GetNativePlantData(p)->sourcePortalNut945_41.hole;if(ref.id&&!PortalNut945Native41::Hole(PortalNut945Native41::World(key.board),ref)){if(!PortalNut945Native41::End(key))return true;p=PortalNut945Native41::Allocated(key);if(!p)return true;}
 if(!NativeSourcePlantAnimatorStopped36341(p)){if(AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key&){return true;})==NativeAttributeStep41Result::Refused)return true;p=PortalNut945Native41::Allocated(key);if(!p)return true;}
 if(!(key.board->mMainCounter&1)&&!NativeSourcePlantAnimatorStopped36341(p)){if(!PortalNut945Native41::Fixed(key))return true;p=PortalNut945Native41::Allocated(key);if(!p)return true;}
 if(!StepNativeSourceWallNutFixed41(p))return true;ReplaceNativeSourceWallNutSprite41(p);auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->sourceTowerNutSpeed41;
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceWallNut41Profile(945),.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});return true;
}
