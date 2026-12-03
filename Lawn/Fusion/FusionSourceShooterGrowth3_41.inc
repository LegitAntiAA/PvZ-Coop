// Actual CattailGirl252 / UltimateFireSeaShroom996 / SeaCactus1076.
namespace {
bool ShooterGrowth3Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceShooterGrowth3_41Kind(d->kind);}
const char*ShooterGrowth3Muzzle41(uint16_t kind,bool second=false)
{return kind==252?(second?"Shoot2":"Shoot1"):kind==996?"SeaShroom_body/SeaShroom_lips":second?"Shoot2":"Shoot";}
bool ShooterGrowth3Bindings41(Plant*p)
{
 if(!ShooterGrowth3Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourcePlantNodePoint(p,ShooterGrowth3Muzzle41(kind),x,y))return false;
 if(kind!=996&&!GetNativeSourcePlantNodePoint(p,ShooterGrowth3Muzzle41(kind,true),x,y))return false;
 return kind==1076?EnsureNativeProjectileVisuals(p->mBoard,9)&&EnsureNativeProjectileVisuals(p->mBoard,37):EnsureNativeProjectileVisuals(p->mBoard,kind==252?20:180);
}
Zombie*ShooterGrowth3Search41(Plant*p)
{
 const auto kind=GetNativePlantData(p)->kind;float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",px,py))return nullptr;
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;Zombie*first=nullptr;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*zd=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!zd||!z->GetShadowCenter(zx,zy)||zx>=vision)continue;
  const bool unique=kind==996?FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false):SourceShooterGrowth3SearchStatus41(kind,GetNativeFusionZombieStatus(z),z->mMindControlled);
  if(!unique||kind!=252&&(z->mRow!=p->mRow||zx<=px))continue;
  if(kind==252)return z;if(kind==1076&&SourceShooterAirCategory41(zd->kind))return z;if(!first)first=z;
 }
 if(first)return first;
 // The source PlantShootUpdate calls SearchBoss only after SearchZombie.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return z;}
 return nullptr;
}
bool ShooterGrowth3Charge996_41(Plant*p,int count)
{
 if(!ShooterGrowth3Plant41(p)||GetNativePlantData(p)->kind!=996||!Host(p)||count<0)return false;
 auto*d=GetNativePlantData(p);const int64_t current=int64_t(d->sourceCurrentCount996_41)+count;
 if(current>(std::numeric_limits<int>::max)())return false;d->sourceCurrentCount996_41=int(current);
 if(current>=480){
  if(d->sourceRestCount996_41>0){
   // Source scale += .002 precedes AdjustPosition. That function performs
   // only Transform reads/writes; the same synchronous commit preserves its
   // fixed Shadow via the shared visual/collider scale projection.
   ++d->sourceThisCount996_41;--d->sourceRestCount996_41;
   const uint32_t bits=uint32_t(d->sourceAttributeCount41)+1u;
   d->sourceAttributeCount41=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
  }
  d->sourceCurrentCount996_41=0;
 }
 return true; // Actual virtual UpdateText is a display-only tail.
}
bool ShooterGrowth3AnimShoot41(Plant*,Projectile*&,bool=false);
Projectile*ShooterGrowth3Shoot41(Plant*p,bool secondary)
{
 if(!ShooterGrowth3Bindings41(p))return nullptr;Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);const auto kind=d->kind;
 if(kind==996&&!ShooterGrowth3Charge996_41(p,1))return nullptr;
 int raw=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw))return nullptr;
 if(kind==996){d=GetNativePlantData(p);const float value=(1.f+.004f*float(d->sourceAttributeCount41))*float(raw)*(1.f+.08f*float(d->sourceThisCount996_41));
  if(!std::isfinite(value)||value<0||double(value)>=2147483648.)return nullptr;raw=int(value);}
 if(!GetNativeSourcePlantNodePoint(p,ShooterGrowth3Muzzle41(kind,secondary),x,y))return nullptr;
 const uint16_t payload=kind==252?20:kind==996?180:secondary?37:9;
 auto*q=CreateShooterGrowth3Projectile41(p,payload,raw,x,y);
 Shooter33ProjectileKey41 result(q);
 if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,payload==9?57:uint16_t(RandRangeInt(3,4)),.5f,1.f);
 if(kind==1076&&secondary){p=owner.P();if(p){Projectile*primary=nullptr;(void)ShooterGrowth3AnimShoot41(p,primary);}}
 return result.P(false); // Same allocated cactus generation after nested AnimShoot9.
}
bool ShooterGrowth3AnimShoot41(Plant*p,Projectile*&returned,bool secondary)
{
 returned=nullptr;if(!ShooterGrowth3Bindings41(p))return false;if(secondary){returned=ShooterGrowth3Shoot41(p,true);return true;}Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);auto parent=d->sourceAttack41.parent;
 SourceShooterParent41Plan plan;if(!TrySourceShooterParent41(parent,false,false,false,true,plan))return false;d->sourceAttack41.parent=parent;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if((p=owner.P()))returned=ShooterGrowth3Shoot41(p,secondary);return true;
}
bool ShooterGrowth3Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 Projectile*q=nullptr;
 if(event==FusionSourceGraph313Event::PlantAnimShoot41)return ShooterGrowth3AnimShoot41(p,q);
 if(event==FusionSourceGraph313Event::PlantAnimShoot2_41)return ShooterGrowth3AnimShoot41(p,q,true);
 return false;
}
bool ShooterGrowth3Grow1076_41(Plant*p)
{
 if(!ShooterGrowth3Plant41(p)||GetNativePlantData(p)->kind!=1076||!Host(p))return false;auto*d=GetNativePlantData(p);
 const uint32_t bits=uint32_t(d->sourceShooterGrowLevel1076_41)+1u;
 d->sourceShooterGrowLevel1076_41=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 d->sourceShooterGrowQueued1076_41=true;LawnNet::NetPlaySourceSound284(p->mApp,56,.5f,1.f);return true;
}
bool ShooterGrowth3Attribute1076_41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);return p&&key.kind==1076&&(GetNativePlantData(p)->sourceShooterGrowLevel1076_41!=0||ShooterGrowth3Grow1076_41(p));}
bool InitializeShooterGrowth3_41(Plant*p)
{
 if(!ShooterGrowth3Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def)return false;
 const float speed=RandRangeFloat(.9f,1.1f),countdown=def->attackIntervalSeconds*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->animationSpeed=speed;d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->sourceAttributeCount41=0;
 if(d->kind==1076){auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 clock;
  if(!c||c->ready)return false;clock=*c;clock.ready=true;if(!TryAssignSourceAttributeCountdown41(clock,30.f,*c))return false;}
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;return true;
}
bool UpdateShooterGrowth3_41(Plant*p)
{
 if(!ShooterGrowth3Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=ShooterGrowth3Bindings41(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!ShooterGrowth3AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);auto*z=ShooterGrowth3Search41(p);
  if(z){const auto*zd=GetNativeSourceZombieData(z);if(d->kind==1076&&zd&&SourceShooterAirCategory41(zd->kind))s.timeline.shoot2Queued=true;else s.timeline.shootQueued=true;}
  else if(d->kind!=1076&&NativeGoldMagnet269CanTrigger(p))s.timeline.shootQueued=true;
 }
 if(d->kind==1076){(void)AdvanceNativeAttributeClock41(p,.01f,ShooterGrowth3Attribute1076_41);p=owner.P();if(!p)return true;d=GetNativePlantData(p);}
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceShooterGrowth3_41Profile(d->kind),.01f,d->kind==1076,ShooterGrowth3Event41);return true;
}
}
bool IsNativeSourceShooterGrowth3_41Plant(const Plant*p){return ShooterGrowth3Plant41(p);}
bool RestoreNativeSourceShooterGrowth3_41Clock(Plant*p)
{if(!ShooterGrowth3Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool ReadNativeSourceSeaCactus1076Graph41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||d->kind!=1076)return false;if(d->sourceShooterGrowQueued1076_41)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantGrow41);return true;}
bool ConsumeNativeSourceSeaCactus1076Graph41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{auto*d=GetNativePlantData(p);if(!d||d->kind!=1076)return false;if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantGrow41))d->sourceShooterGrowQueued1076_41=false;return true;}
bool GrowNativeSourceSeaCactus1076_41(Plant*p){return ShooterGrowth3Grow1076_41(p);}
bool ChargeNativeSourceFireSea996_41(Plant*p,int count){return ShooterGrowth3Charge996_41(p,count);}
void NativeSourceCattailGirl252DieEvent41(Plant*p,int reason){const auto*d=GetNativePlantData(p);if(d&&d->kind==252)NativeSourceCattailGirlParentDie41(p,reason);}
void NativeSourceCattailGirlParentDie41(Plant*p,int reason)
{
 if(!p||reason!=0&&reason!=7)return;const auto*d=GetNativePlantData(p);if(!d||(d->kind!=252&&d->kind!=993)||!FusionUsesSource41Plant(d->kind))return;
 Shooter33Owner41 owner(p);if(!owner.World()||p->mApp->NetIsClient())return;const int col=p->mPlantCol,row=p->mRow;const auto player=d->owner;
 std::vector<NativePlant41Key> listed;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,listed))return;
 for(auto key:listed){auto*other=ResolveNativeAttributePlant41(key);if(!other||other->mRow!=row||other->mPlantCol!=col||!SourceShooterPumpkinCategory41(key.kind))continue;
  NativePlantData fresh;fresh.kind=12;fresh.owner=player;(void)TrySpawnNativeFusionPlant(owner.key.board,col,row,fresh);return;}
}
bool GetNativeSourceShooterGrowth3_41Pose(const Plant*p,SourceAttackTimelinePose41&out,bool&additive,float&weight)
{
 if(!ShooterGrowth3Plant41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceShooterGrowth3_41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,d->kind==1076))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nullMotion?nullptr:clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=state&&rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);additive=false;weight=1;
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
