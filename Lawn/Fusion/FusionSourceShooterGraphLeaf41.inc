namespace {
bool ShooterGraphLeaf41Plant(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&FindSourceShooterGraphLeaf41Profile(d->kind);}
const char*const kEndoGirl242Shoots41[]={"Weapon/right1","Weapon/right2","Weapon/right3","Weapon/right4","Weapon/left1","Weapon/left2","Weapon/left3","Weapon/left4"};
bool ShooterGraphLeaf41Bindings(Plant*p)
{
 if(!ShooterGraphLeaf41Plant(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto*d=GetNativePlantData(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 if(d->kind==242){for(auto path:kEndoGirl242Shoots41)if(!GetNativeSourcePlantNodePoint(p,path,x,y))return false;return EnsureNativeProjectileVisuals(p->mBoard,8);}
 if(d->kind==301)return GetNativeSourcePlantNodePoint(p,"Shoot/Shoot",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,3);
 return GetNativeSourcePlantNodePoint(p,"hole_1",x,y)&&GetNativeSourcePlantNodePoint(p,"hole",x,y)&&EnsureNativeProjectileVisuals(p->mBoard,207);
}
bool ShooterGraphLeaf41Search(Plant*p,bool gold)
{
 const auto*d=GetNativePlantData(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);if(!z||z->mDead||!zd)continue;
  if((zd->kind==44||zd->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return true;
  if(!FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false))continue;
  if(d->kind==242)return true; // Actual242 SearchZombie has no row/position/vision filter.
  float zx=0,zy=0;if(z->mRow==p->mRow&&z->GetShadowCenter(zx,zy)&&zx>x&&zx<vision)return true;
 }return gold&&NativeGoldMagnet269CanTrigger(p);
}
bool ShooterGraphLeaf301Assign41(Plant*p,float value)
{
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;
 if(!c||!TryAssignSourceAttributeCountdown41(*c,value,next))return false;*c=next;return true;
}
bool ShooterGraphLeaf301Attribute41(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);return p&&key.kind==301&&ShooterGraphLeaf301Assign41(p,1.f);
 // Ordinary shootingLevel0: damageMultiplier += shootingLevel*.1 retains1.
}
Projectile*ShooterGraphLeaf41Shoot1(Plant*p)
{
 if(!ShooterGraphLeaf41Bindings(p))return nullptr;Shooter33Owner41 owner(p);const auto kind=GetNativePlantData(p)->kind;int raw=0;float x=0,y=0;
 if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 if(kind==301){
  if(!GetNativeSourcePlantNodePoint(p,"Shoot/Shoot",x,y))return nullptr;auto*q=CreateGraphLeafProjectile41(p,3,raw,x,y);
  if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return q;
 }
 if(kind==242){
  std::vector<NativePlant41Key> listed;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,listed))return nullptr;std::vector<uint16_t> kinds;
  for(auto key:listed)if(SourceIsUltiPlant41(key.kind)&&std::find(kinds.begin(),kinds.end(),key.kind)==kinds.end())kinds.push_back(key.kind);
  const float value=(float(kinds.size())*.5f+1.f)*float(raw);if(!std::isfinite(value)||double(value)>=2147483648.)return nullptr;raw=int(value);
  Projectile*last=nullptr;for(auto path:kEndoGirl242Shoots41){p=owner.P();if(!p)break;
   if(GetNativeSourcePlantNodePoint(p,path,x,y))last=CreateGraphLeafProjectile41(p,8,raw,x,y);}
  if(owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return last;
 }
 Projectile*last=nullptr;const char*paths[]={"hole_1","hole"};for(auto path:paths){p=owner.P();if(!p)break;
  if(GetNativeSourceAttackDamage41(p,raw)&&GetNativeSourcePlantNodePoint(p,path,x,y))last=CreateGraphLeafProjectile41(p,207,raw,x,y);
  if(last&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);
 }return last; // Actual ordinary306 (BoardTag.rogueShooting=false) has exactly2 muzzles.
}
bool ShooterGraphLeaf41AnimShoot(Plant*p,Projectile*&returned)
{
 returned=nullptr;if(!ShooterGraphLeaf41Bindings(p))return false;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);auto parent=d->sourceAttack41.parent;
 SourceShooterParent41Plan plan;if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;d->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if((p=owner.P()))returned=ShooterGraphLeaf41Shoot1(p);return true;
}
bool ShooterGraphLeaf306Attack41(Plant*p)
{
 Shooter33Owner41 owner(p);float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"",px,py))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto at=order.rbegin();at!=order.rend();++at){p=owner.P();if(!p)return true;auto*z=owner.key.board->mZombies.DataArrayTryToGet(*at);
  const auto*zd=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!zd||z->mRow!=p->mRow||z->mMindControlled||!ShooterGroup41Land(GetNativeFusionZombieStatus(z))||
     !GetNativeSourceZombie269NodePoint(z,"",zx,zy)||zx<=px)continue;
  NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))continue;(void)SetNativePoison41(z,10.f);
  if(!(p=owner.P())||!(z=ResolveNativePoisonRecipient41(victim)))continue;
  const int64_t total=int64_t(z->mBodyMaxHealth)+z->mHelmMaxHealth,current=int64_t(GetNativeFusionZombieHealth(z))+z->mHelmHealth;
  if(float(current)<float(total)*.5f){const float damage=float(total)*.03f;
   if(std::isfinite(damage)&&damage>=0&&double(damage)<2147483648.)
    (void)ApplyNativeSourceTypedDamage41(z,4,int(damage),306,false);}
 }
 if((p=owner.P())){auto*d=GetNativePlantData(p);const uint32_t bits=uint32_t(d->sourceAttributeCount41)+1u;
  d->sourceAttributeCount41=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
  (void)ShooterGraphLeaf41Shoot1(p);}return true; // Direct virtual Shoot1, not AnimShoot/OnShoot/Event5.
}
bool ShooterGraphLeaf41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(!ShooterGraphLeaf41Bindings(p))return false;const auto*d=GetNativePlantData(p);
 if(event==FusionSourceGraph313Event::PlantAnimShoot41){Projectile*q=nullptr;return ShooterGraphLeaf41AnimShoot(p,q);}
 if(d->kind!=306)return false;
 switch(event){
 case FusionSourceGraph313Event::PlantEnableParticle41:return true; // Pure actual PS.play presentation tail.
 case FusionSourceGraph313Event::PlantDisableParticle41:GetNativePlantData(p)->sourceAttributeCount41=0;return true;
 case FusionSourceGraph313Event::PlantAttackZombie41:return ShooterGraphLeaf306Attack41(p);
 case FusionSourceGraph313Event::PlantAttack2_41:return d->sourceAttributeCount41<=15||ShooterGraphLeaf306Attack41(p);
 case FusionSourceGraph313Event::PlantAttack3_41:return d->sourceAttributeCount41<=45||ShooterGraphLeaf306Attack41(p);
 default:return false;
 }
}
bool InitializeShooterGraphLeaf41(Plant*p)
{
 if(!ShooterGraphLeaf41Bindings(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->sourceAttributeCount41=0;
 if(d->kind==301){if(d->sourceAttribute41.ready)return false;d->sourceAttribute41.ready=true;}
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateShooterGraphLeaf41(Plant*p)
{
 if(!ShooterGraphLeaf41Plant(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=ShooterGraphLeaf41Bindings(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!ShooterGraphLeaf41AnimShoot(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){const auto kind=d->kind;s.countdown=s.interval*(kind==306?1.f:RandRangeFloat(.95f,1.05f));
  const bool found=ShooterGraphLeaf41Search(p,kind!=306);
  if(kind==242){if(found){s.timeline.shootQueued=true;LawnNet::NetPlaySourceSound284(p->mApp,16,.5f,1.f);}}
  else{s.timeline.shootQueued=found;
   if(kind==301&&(!found||d->sourceAttribute41.remaining==0))if(!ShooterGraphLeaf301Assign41(p,1.f))return true;}
 }
 if(d->kind==301){(void)AdvanceNativeAttributeClock41(p,.01f,ShooterGraphLeaf301Attribute41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceShooterGraphLeaf41Profile(d->kind),.01f,false,ShooterGraphLeaf41Event);return true;
}
}
bool IsNativeSourceShooterGraphLeaf41Plant(const Plant*p){return ShooterGraphLeaf41Plant(p);}
bool RestoreNativeSourceShooterGraphLeaf41Clock(Plant*p)
{if(!ShooterGraphLeaf41Plant(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceShooterGraphLeaf41Pose(const Plant*p,SourceAttackTimelinePose41&out,bool&additive,float&weight)
{
 if(!ShooterGraphLeaf41Plant(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceShooterGraphLeaf41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;const auto input=SourcePlantGraph41Input(profile,t,d->animationSpeed);
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=state&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;
 };
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);additive=profile.additive;weight=1;
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
