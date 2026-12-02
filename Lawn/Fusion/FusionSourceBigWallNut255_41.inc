namespace {
bool SourceBigWallNut255_41(const Plant*p)
{const auto*d=GetNativePlantData(p);const auto*s=GetNativeRollingActor269State(p);return d&&d->kind==255&&FusionUsesSource41Plant(255)&&(!s||s->factoryKind==255);}
bool SourceBigWallNut255Ready41(Board*b)
{
 return b&&NativeSourcePlantDamage41WorldSupported(b)&&EnsureNativePlantVisuals(b,255)&&
  LawnNet::NetSourceSound284Ready(b->mApp,53)&&LawnNet::NetSourceSound284Ready(b->mApp,54)&&LawnNet::NetSourceSound284Ready(b->mApp,55);
}
bool SourceBigWallNut255Attribute41(const NativePlant41Key&){return true;} // Actual own AttributeEvent RET.
bool InitializeSourceBigWallNut255_41(Plant*p)
{
 if(!SourceBigWallNut255Ready41(p->mBoard)||!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;
 (void)RandRangeFloat(.9f,1.1f); // Actual Plant.Awake originSpeed draw; this own Update never copies it into Animator.Speed.
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;
 d->animationSpeed=1;d->idleSeconds=0;d->shootSeconds=-1;
 LawnNet::NetPlaySourceSound284(p->mApp,53,.5f,1.f);return true;
}
struct SourceBigNutVictim41 {
 uint32_t uid=0,token=0;uint16_t net=0,kind=0;
 explicit SourceBigNutVictim41(Zombie*z):uid(z->mBoard->mZombies.DataArrayGetID(z)),token(GetNativeSourceZombieData(z)->instanceToken),net(z->mNetId),kind(GetNativeSourceZombieData(z)->kind){}
 Zombie*Resolve(const NativePlant41Key&owner)const{
  NativePlant41Facts facts;if(!TryReadNativePlant41(owner,facts))return nullptr;
  auto*z=owner.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  return z&&d&&z->mNetId==net&&d->kind==kind&&d->instanceToken==token?z:nullptr;
 }
};
bool SourceBigNutEligible41(const Plant*p,const Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||p->mRow!=z->mRow||z->mMindControlled)return false;
 const int status=GetNativeFusionZombieStatus(z),kind=d->kind;
 if(status==10||status==12||(status>=20&&status<=24)||status==44||kind==44||kind==46||kind==231||kind==260||kind==261||kind==339)return false;
 // Read the genuine boss field through the ordinary-world constructor binding;
 // shooting-mode boss writers remain outside that binding.
 bool boss=false;if(kind==228&&(!TryGetNativeSourceSnowBoss22841(z,boss)||boss))return false;
 return true;
}
bool SourceBigNutTouches41(const Plant*p,const Zombie*z,bool&hit)
{
 hit=false;std::vector<FusionAnimationBoxCollider303> boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
 const auto*c=GetNativeContext(p->mBoard);std::array<MiasmaPoint41,8> polygon;uint8_t count=0;bool active=false;
 if(!c||!c->zombieVisuals||!c->zombieVisuals->MiasmaRootCore41(z,polygon,count,active,true,true))return false;
 if(!active)return true;
 for(const auto&box:boxes)if(box.enabled&&box.nodeActive){std::array<MiasmaPoint41,4> corners;
  for(unsigned i=0;i<4;++i)corners[i]={box.corners[i][0],box.corners[i][1]};
  if(SourceMine41PolygonsTouch(corners,{polygon.data(),count})){hit=true;break;}}
 return true;
}
bool UpdateSourceBigWallNut255_41(Plant*p,NativeRollingActor269State&state)
{
 if(!SourceBigWallNut255_41(p))return false;
 if(!Playing(p)||p->mDead||!p->mIsOnBoard||!SourceBigWallNut255Ready41(p->mBoard))return true;
 const int now=p->mBoard->mMainCounter;if(now<state.bornTick||state.lastTick==now)return true;state.lastTick=now;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;
 // Own Update calls only UpdateAttributeCountdown, regardless Plant.Active.
 if(AdvanceNativeAttributeClock41(p,.01f,SourceBigWallNut255Attribute41)==NativeAttributeStep41Result::Refused)return true;
 if(!(p=ResolveNativeAttributePlant41(owner)))return true;
 auto*s=EditNativeRollingActor269State(p);if(!s)return true;
 const int age=now-s->bornTick;
 // Exact Round root-position curve: (0,0,0)->(8,0,0), duration2, slopeX4,
 // loop, Animator.Speed default1; rootScale.5 affects the collider, not this delta.
 p->mX=int(std::lround(s->originX+float(4*kFusionBasePixelsX*.01)*age));p->mY=int(std::lround(s->originY));
 p->mRenderOrder=p->CalcRenderOrder();p->mAnimCounter=age;GetNativePlantData(p)->idleSeconds=age*.01f;
 if(now&1)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return true;
 const double edge=owner.board->GetCellCenterX(owner.board->GetColumnCount()-1,p->mRow)+2.85*kFusionBasePixelsX;
 if(x>edge){p->Die(0);return true;} // Actual virtual35 -> inherited Plant.Die, not old269 direct Destroy.
 // Capture physical contacts before callbacks. No HP/MC/status filter changes
 // Unity's enter/exit history; gameplay eligibility is tested inside each event.
 std::vector<uint32_t> current;std::vector<SourceBigNutVictim41> contacts;Zombie*z=nullptr;
 while(owner.board->mZombies.IterateNext(z)){
  if(!GetNativeSourceZombieData(z))continue;bool hit=false;if(!SourceBigNutTouches41(p,z,hit))continue;
  if(hit){current.push_back(owner.board->mZombies.DataArrayGetID(z));contacts.emplace_back(z);}
 }
 const auto previous=s->touching;s->touching=current;
 for(const auto&v:contacts){
  if(!(p=ResolveNativeAttributePlant41(owner)))return true;z=v.Resolve(owner);if(!z||!SourceBigNutEligible41(p,z))continue;
  bool hit=false;if(!SourceBigNutTouches41(p,z,hit)||!hit)continue;
  const bool enter=std::find(previous.begin(),previous.end(),v.uid)==previous.end();
  if(enter){LawnNet::NetPlaySourceSound284(owner.app,uint16_t(RandRangeInt(54,55)),.5f,1.f);owner.board->ShakeBoard(1,1);continue;}
  int raw=0;if(!GetNativeSourceAttackDamage41(p,raw)||!CanApplyNativeSourceTypedDamage41(z,4,raw,255,false))continue;
  // ulti/jala remain false. Actual309 may install its static onCrash delegate;
  //1423 assigns only damageAdder and keeps this optional field null.
  (void)ApplyNativeSourceTypedDamage41(z,4,raw,255,false);
  if(!(p=ResolveNativeAttributePlant41(owner)))return true;z=v.Resolve(owner);if(!z)continue;
  if(!ApplyNativeSourceBigNutFixedKnockBack41(p,z))return true;
  if(!(p=ResolveNativeAttributePlant41(owner)))return true;z=v.Resolve(owner);if(!z)continue;
  s=EditNativeRollingActor269State(p);if(!s)return true;
  auto i=std::find_if(s->damageHistory.begin(),s->damageHistory.end(),[&](const auto&h){return h.zombieGeneration==v.uid;});
  if(i==s->damageHistory.end())s->damageHistory.push_back({v.uid,raw});else i->damage=FusionRollingActor269DamageSum(i->damage,raw);
 }
 return true;
}
}
