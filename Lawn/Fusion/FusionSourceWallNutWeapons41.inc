namespace {
Plant* NutWeaponOwner41(const NativePlant41Key&key)
{auto*p=WallNut41Allocated(key);return p&&!p->mDead?p:nullptr;}
bool NutWeaponActive41(const Plant*p)
{return !p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);}
void NutWeaponReplace41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->damageStage=d->kind==1256?SourcePumpkinCrack41(p->mPlantHealth,p->mPlantMaxHealth):
  SourceWallNut41Crack(p->mPlantHealth,p->mPlantMaxHealth,d->damageStage);
}
Zombie* NutWeaponTarget41(Plant*p)
{
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return nullptr;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*chosen=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float zx=0,zy=0;
  if(!z||!GetNativeSourceZombieData(z)||NativeSourceDeathIgnoresGarlic313(z)||z->mRow!=p->mRow||z->mMindControlled||
   !GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z))||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy))continue;
  const float distance=std::abs(zx-x);if(distance<closest){closest=distance;chosen=z;}
 }return chosen;
}
bool NutWeaponCircle41(Plant*p,Zombie*z,bool&hit)
{
 hit=false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::array<MiasmaPoint41,8> polygon;uint8_t n=0;bool enabled=false;
 if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return false;if(!enabled||n<3)return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));x+=.5f*px;y-=.5f*py;
 for(unsigned i=0;i<n;++i){polygon[i].x=(polygon[i].x-x)/px;polygon[i].y=(polygon[i].y-y)/py;}
 return TryMiasmaCirclePolygon41(0,0,1.5f,{polygon.data(),n},hit);
}
bool NutWeaponCactusFixed41(Plant*p)
{
 bool rise=false;std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 std::vector<NativePoisonRecipient41> touches;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!z||!d||!SourceCactusNut1256Balloon41(d->kind)||z->mMindControlled||z->mRow!=p->mRow||GetNativeFusionZombieStatus(z)!=10||NativeSourceDeathIgnoresGarlic313(z))continue;
  bool nearby=false;if(NutWeaponActive41(p)){if(!NutWeaponCircle41(p,z,nearby))return false;rise|=nearby;}
  if(WallNut41Touches(p,z)){NativePoisonRecipient41 key;if(CaptureNativePoisonRecipient41(z,key))touches.push_back(key);}
 }
 GetNativePlantData(p)->sourceAttack41.timeline.shootQueued=rise;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 for(const auto&key:touches){if(!(p=NutWeaponOwner41(owner)))return true;auto*z=ResolveNativePoisonRecipient41(key);
  if(z&&!z->mMindControlled&&z->mRow==p->mRow&&GetNativeFusionZombieStatus(z)==10&&!FallNativeSourceBalloon41(z))return false;}
 return true;
}
bool NutWeaponShield41(Plant*p,int value)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!AddNativeSourcePlantShield41(p,float(value)))return false;
 if(!NutWeaponOwner41(key))return true;
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::MelonNutTempShield41;a.remaining=.01f;
 a.initialNativeTick=key.board->mMainCounter;a.epoch=key.epoch;a.lifetimeSerial=key.lifetimeSerial;
 a.ownerFullUid=key.fullUid;a.ownerToken=key.instanceToken;a.ownerNetId=p->mNetId;a.capturedReport=key.kind;
 a.capturedDamage=a.ordinal=value;GetNativeContext(key.board)->sourceDelayedActions41.push_back(a);return true;
}
bool NutWeaponShoot41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*d=GetNativePlantData(p);const int bank=d->sourceAttributeCount41;
 const uint16_t bullet=key.kind==1261?59:52;float mx=0,my=0,sx=0,sy=0;
 if(!GetNativeSourcePlantNodePoint(p,"Shoot",mx,my)||!GetNativeSourcePlantNodePoint(p,"Shadow",sx,sy)||
  !LawnNet::NetSourceSound284Ready(key.app,3))return false;
 LawnNet::NetPlaySourceSound284(key.app,3,1.f,1.f); // Source requested gain5; existing native audio projection is unit gain.
 const float endX=float(key.board->GetCellCenterX(key.board->GetColumnCount()-1,p->mRow));
 FusionLobberPoint target{endX,double(key.board->GetPosYBasedOnRow(endX,p->mRow)+50)},velocity{};
 if(auto*z=NutWeaponTarget41(p)){float x=0,y=0,vx=0,vy=0;
  if(!QueryNativeSourceZombieColliderPosition41(z,x,y)||!QueryNativeSourceZombieKinematics41(z,vx,vy))return false;
  target={x,y};velocity={vx,vy};}
 FusionLobberLaunch launch;if(!TryMakeFusionLobberVelocityLaunch({mx,my},target,velocity,1,nullptr,launch,GetNativeFusionPixelsY(key.board)))return false;
 auto*q=EmitNativeSource41CapturedLobberChild(key.board,p->mRow,sy,launch,bullet,bank,key.kind,p);if(!q)return false;
 if((p=NutWeaponOwner41(key)))GetNativePlantData(p)->sourceAttributeCount41=0;
 return true; // Actual TravelAdvanced12017 CheckBullet is unbound in this ordinary world.
}
bool NutWeaponEvent41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(event==FusionSourceGraph313Event::PlantAnimShoot41)return NutWeaponShoot41(p);
 if(event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}
 return false;
}
}
bool IsNativeSourceWallNutWeapon41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&SourceWallNutWeapon41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool ReadNativeSourceWallNutWeapon41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{
 if(!IsNativeSourceWallNutWeapon41(p))return false;const auto*d=GetNativePlantData(p);const auto&s=d->sourceAttack41;
 input.speed=d->sourceTowerNutSpeed41;input.plantCactusRise41=d->kind==1256&&s.timeline.shootQueued;
 return true;
}
bool InitializeNativeSourceWallNutWeapon41(Plant*p)
{
 if(!IsNativeSourceWallNutWeapon41(p)||!Host(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 auto*d=GetNativePlantData(p);if(SourceMelonNut41Kind(d->kind)&&!PrepareNativeGeneratedLobber41(p->mBoard,d->kind==1261?59:52))return false;
 SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,0,0,0,s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(s);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f);
 d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;
 d->productionTicks=d->pendingProductionTicks=d->sourceAttributeCount41=0;d->sourceAttribute41={};
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceWallNutWeapon41(Plant*p)
{
 if(!IsNativeSourceWallNutWeapon41(p))return false;
 if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);
 if(!(p->mBoard->mMainCounter&1)){
  if(!WallNut41Fixed(p,false))return true;
  if(d->kind==1256){if(!NutWeaponCactusFixed41(p))return true;}
  else if(NutWeaponActive41(p)&&d->sourceAttributeCount41>1000&&d->batchMode==0&&NutWeaponTarget41(p)){
   const int bank=d->sourceAttributeCount41;d->sourceAttack41.timeline.shootQueued=true;d->batchMode=33;
   if(!NutWeaponShield41(p,bank))return true;
  }
  if(d->kind!=1256&&d->batchMode==0&&!WallNut41EatingStop41(p))return true;
 }
 if(!(p=NutWeaponOwner41(key)))return true;
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceWallNutWeapon41Profile(key.kind),.01f,false,NutWeaponEvent41);return true;
}
void SaveNativeSourceMelonNutDamage41(Plant*p,int damage)
{
 if(!IsNativeSourceWallNutWeapon41(p))return;auto*d=GetNativePlantData(p);if(!SourceMelonNut41Kind(d->kind))return;
 d->sourceAttributeCount41=SourceMelonNut41Bank(d->kind,d->sourceAttributeCount41,damage,p->mPlantMaxHealth);
}
bool TryNativeSourceWallNutWeaponDamage41(Plant*p,int damage,int sourceType)
{
 if(!IsNativeSourceWallNutWeapon41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 ApplyNativeSourcePlantBaseDamage41(p,damage,sourceType);if((p=WallNut41Allocated(key)))NutWeaponReplace41(p);return true;
}
bool GetNativeSourceWallNutWeaponPose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceWallNutWeapon41(p))return false;const auto*d=GetNativePlantData(p);const auto&g=*FindSourceWallNutWeapon41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourceWallNutWeapon41AttackValid(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 auto input=SourcePlantGraph41Input(g,t,d->animationSpeed);
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=g.graph->states[SourcePlantGraph41Index(g,phase)];state=clip.nativeTrack;
  // Source Speed2 remains its serialized1. The existing native sampler uses
  // its supplied origin Speed for unknown named parameters; compensate that
  // sampling boundary without allowing it to drive this canonical graph.
  const float rate=SourceMelonNut41Kind(d->kind)&&phase==SourceAttackPhase41::ShooterShoot?d->animationSpeed:
   FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));
  time=float((double(loops)*clip.duration+seconds)/rate);
 };out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void ResumeNativeSourceMelonNutShield41(Board*b,const SourceDelayedAction41&a)
{
 if(!b||a.kind!=SourceDelayedAction41Kind::MelonNutTempShield41||!SourceDelayedAction41Valid(a)||
  GetNativeContextLifetimeSerial41(b)!=a.lifetimeSerial)return;
 auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);NativePlant41Key key;
 if(!p||p->mDead||p->mNetId!=a.ownerNetId||!d||d->kind!=a.capturedReport||d->instanceToken!=a.ownerToken||
  !TryBindNativePlant41(p,key)||key.epoch!=a.epoch||key.lifetimeSerial!=a.lifetimeSerial)return;
 auto*edit=GetNativePlantData(p);const int step=a.capturedDamage/10;
 if(a.ordinal<=0||edit->sourceDamage41.shield<=0)return;
 edit->sourceDamage41.shield=(std::max)(0,edit->sourceDamage41.shield-step);
 auto next=a;next.ordinal-=step;if(next.ordinal<=0)return;next.index=1;next.remaining=.5f;next.initialNativeTick=b->mMainCounter;
 GetNativeContext(b)->sourceDelayedActions41.push_back(next);
}
