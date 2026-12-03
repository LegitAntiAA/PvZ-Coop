// Actual Cactus parent and Lantern/Magnet leaves. Source41 only.
namespace {
bool CactusSuperBindings41(Plant*);
bool CactusSuperFixed41(Plant*);
Projectile*CactusSuperShoot41(Plant*,bool);
bool Cactus4Bindings41(Plant*);
bool Cactus4Plant41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceCactus4Kind41(d->kind);}
const char*Cactus4Muzzle41(uint16_t kind,bool second)
{return kind==1079?"towards/Cactus_lips":second?"Shoot2":"Shoot";}
bool Cactus4Bindings41(Plant*p)
{
 if(!Cactus4Plant41(p)||!Host(p)||p->mDead||!p->mIsOnBoard||!NativeSourcePlantDamage41WorldSupported(p->mBoard)||!NativeSourcePlantShootEvent5Bindings41(p->mBoard))return false;
 const auto kind=GetNativePlantData(p)->kind;float x=0,y=0;
 if(!GetNativeSourcePlantNodePoint(p,"",x,y)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||
    !GetNativeSourcePlantNodePoint(p,Cactus4Muzzle41(kind,false),x,y)||!GetNativeSourcePlantNodePoint(p,Cactus4Muzzle41(kind,true),x,y))return false;
 if(kind==1079&&(!GetNativeSourcePlantNodePoint(p,"LanternShine",x,y)||!EnsureNativeProjectileVisuals(p->mBoard,106)))return false;
 for(uint16_t sound:{3,4,80})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 return CactusSuperBindings41(p)&&EnsureNativeProjectileVisuals(p->mBoard,kind==933?100:kind==1191?102:kind==1103?47:kind==1079?38:37);
}
Zombie*Cactus4Search41(Plant*p)
{
 float px=0,py=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",px,py))return nullptr;
 // Source Plant.vision is the right board boundary. Native board coordinates
 // provide the same current lawn boundary without a second vision field.
 const double vision=p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;Zombie*first=nullptr;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);float zx=0,zy=0;
  if(!z||z->mDead||!d||z->mRow!=p->mRow||z->mMindControlled||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<=px||zx>=vision||
     !SourceCactus4SearchStatus41(GetNativeFusionZombieStatus(z)))continue;
  if(GetNativeFusionZombieStatus(z)==10)return z;if(!first)first=z;
 }
 if(first)return first;
 // Actual Plant.SearchBoss is consulted only after virtual SearchZombie.
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(z&&!z->mDead&&d&&(d->kind==44||d->kind==46)&&GetNativeFusionZombieStatus(z)!=21)return z;}
 return nullptr;
}
#include "FusionSourceCactusSuper41.inc"
bool Cactus4Laser41(Plant*p,bool air,float x,float y,int light)
{
 Shooter33Owner41 owner(p);int raw=0;float px=0,py=0;
 if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"Shadow",px,py))return false;
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 std::vector<NativePoisonRecipient41> hits;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);float zx=0,zy=0;
  if(!z||z->mDead||!GetNativeSourceZombieData(z)||z->mRow!=p->mRow||!GetNativeSourceZombie269NodePoint(z,"Shadow",zx,zy)||zx<px||z->mMindControlled||
     (air?GetNativeFusionZombieStatus(z)!=10:!SourceGloomStatus41(GetNativeFusionZombieStatus(z),false,true)))continue;
  NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;hits.push_back(key);
 }
 const int multiplier=air?(light>2?6:3):(light>2?2:1);
 const uint32_t bits=uint32_t(raw)*uint32_t(multiplier);
 raw=bits&0x80000000u?int(int64_t(bits)-0x100000000LL):int(bits);
 for(const auto&key:hits)if(auto*z=ResolveNativePoisonRecipient41(key);z&&!CanApplyNativeSourceTypedDamage41(z,1,raw,owner.key.kind,false))return false;
 // LaserBullet is a LineRenderer, not a numbered Bullet prefab. Its native
 // ribbon carries the actual .3s lifetime/.3 width/gradient independently.
 NativeWorld269BeamState beam;beam.ownerId=p->mNetId;beam.ownerToken=GetNativePlantData(p)->instanceToken;
 beam.sortingRow=p->mRow;beam.startX=x-.5f*float(kFusionBasePixelsX);beam.startY=beam.endY=y;
 beam.endX=beam.startX+20.f*float(kFusionBasePixelsX);beam.width=.3f;beam.sourceLaserStyle41=1;
 double nearest=20.f*float(kFusionBasePixelsX)+1;Plant*lens=nullptr;
 while(p->mBoard->IteratePlants(lens)){const auto*d=GetNativePlantData(lens);if(!d||lens->mDead||lens->mRow!=p->mRow)continue;
  const int type=d->kind==1338?1:d->kind==1341?2:d->kind==1379?3:0;if(!type)continue;double at=0;
  if(LaserLens41(lens,beam.startX,y,20.f,at)&&at<nearest){nearest=at;beam.sourceLaserStyle41=type==3?1:uint8_t(type+1);beam.sourceLaserFraction41=type==3?1:float(at/(20.f*kFusionBasePixelsX));}}
 // Source callback walks its captured plant zombie-list in reverse, before
 // creating the line and applying shared lens effects. No ray hit approximation.
 for(auto at=hits.rbegin();at!=hits.rend();++at){if(!owner.World())return true;if(auto*z=ResolveNativePoisonRecipient41(*at))
   if(!ApplyNativeSourceTypedDamage41(z,1,raw,owner.key.kind,false))return false;}
 if(!owner.World())return true;LawnNet::NetPlaySourceSound284(owner.key.app,80,1.f,1.f);
 if(!CreateNativeWorld269BeamCarrier(owner.key.board,beam))return false;
 if((p=owner.P()))return ApplyNativeSourceLaserModifiers41(p,p->mRow,beam.startX,y,20.f);return true;
}
Projectile*Cactus4Shoot41(Plant*p,bool secondary)
{
 if(!Cactus4Bindings41(p))return nullptr;if(SourceUltimateCactus4Kind41(GetNativePlantData(p)->kind))return CactusSuperShoot41(p,secondary);
 Shooter33Owner41 owner(p);const auto kind=GetNativePlantData(p)->kind;
 int raw=0,light=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,Cactus4Muzzle41(kind,secondary),x,y))return nullptr;
 if(kind==1079){if(!GetNativeSourcePlantLight31641(p,light))return nullptr;if(light>=2){(void)Cactus4Laser41(p,secondary,x,y,light);return nullptr;}}
 auto*q=CreateNativeSourceCactus4Projectile41(p,kind==1103?47:kind==1079?(light==1?38:106):37,raw,x,y,secondary?4:0,kind==1079&&light==1?3:1);
 if(q&&owner.World())LawnNet::NetPlaySourceSound284(owner.key.app,uint16_t(RandRangeInt(3,4)),.5f,1.f);return kind==1079&&!secondary?nullptr:q;
}
bool Cactus4AnimShoot41(Plant*p,Projectile*&returned,bool secondary=false)
{
 returned=nullptr;if(!Cactus4Bindings41(p))return false;
 // Shooter.AnimShoot2 is virtual Shoot2 directly; only primary AnimShoot
 // executes OnShoot and emits the actual Event5.
 if(secondary){returned=Cactus4Shoot41(p,true);return true;}
 Shooter33Owner41 owner(p);auto*d=GetNativePlantData(p);auto next=d->sourceAttack41.parent;SourceShooterParent41Plan plan;
 if(!TrySourceShooterParent41(next,false,false,false,true,plan))return false;d->sourceAttack41.parent=next;
 if(plan.event5&&!DispatchNativeSourcePlantShootEvent5_41(p))return false;
 if((p=owner.P()))returned=Cactus4Shoot41(p,false);return true;
}
bool Cactus4Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(SourceUltimateCactus4Kind41(GetNativePlantData(p)->kind)){
  if(event==FusionSourceGraph313Event::PlantStartShooting41){GetNativePlantData(p)->batchMode=13;return true;}
  if(event==FusionSourceGraph313Event::PlantEndShooting41){GetNativePlantData(p)->batchMode=0;return true;}}
 Projectile*q=nullptr;if(event==FusionSourceGraph313Event::PlantAnimShoot41)return Cactus4AnimShoot41(p,q);
 if(event==FusionSourceGraph313Event::PlantAnimShoot2_41)return Cactus4AnimShoot41(p,q,true);return false;
}
bool InitializeCactus4_41(Plant*p)
{
 if(!Cactus4Bindings41(p))return false;auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);if(!def||!def->hasStats)return false;
 const float origin=RandRangeFloat(.9f,1.1f);if(SourceUltimateCactus4Kind41(d->kind))d->sourceShootingLevel41=200;
 (void)RandRangeFloat(.9f,1.1f); // Awake372, independent factory348.
 const float countdown=def->attackIntervalSeconds!=0?def->attackIntervalSeconds*RandRangeFloat(.2f,.8f):0;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::Shooter,countdown))return false;d=GetNativePlantData(p);
 d->sourceCactus4_41={};d->animationSpeed=origin;d->sourceAttack41.timeline.ready=true;
 d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;
 d->idleSeconds=0;d->shootSeconds=-1;d->productionTicks=d->pendingProductionTicks=0;d->sourceAttributeCount41=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;
 // Actual933 OnCreate queues super;1191 override is RET. No marker fires
 // before the next native Animator step. Glove moves never reinitialize.
 if(d->kind==933)d->sourceCactus4_41.superQueued=true;
 return d->kind!=1079||InitializeNativeSourcePlantLight31641(p);
}
bool UpdateCactus4_41(Plant*p)
{
 if(!Cactus4Plant41(p))return false;if(!Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);
 if(d->kind==1079){int light=0;if(GetNativeSourcePlantLight31641(p,light))d->sourceCactus4_41.lanternGlow=light>1;}
 if(d->sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter)return true;
 const bool active=Cactus4Bindings41(p)&&!p->mIsAsleep&&!p->mSquished&&!NativePlantDisabled363(p);
 if(!StepNativeSourceAttack41(p,.01f,1.f,false)||!active)return true;Shooter33Owner41 owner(p);
 if(!(p->mBoard->mMainCounter&1)&&SourceUltimateCactus4Kind41(d->kind)){
  if(!CactusSuperFixed41(p))return true;p=owner.P();if(!p)return true;d=GetNativePlantData(p);
 }else if(!(p->mBoard->mMainCounter&1)){auto parent=d->sourceAttack41.parent;bool direct=false;
  if(!TryBeginSourceShooterFixed41(parent,.02f,true,direct))return true;d->sourceAttack41.parent=parent;
  if(direct){Projectile*q=nullptr;if(!Cactus4AnimShoot41(p,q))return true;}p=owner.P();if(!p)return true;d=GetNativePlantData(p);
  if(!TryFinishSourceShooterFixed41(d->sourceAttack41.parent,.02f,true))return true;}
 auto&s=d->sourceAttack41;s.countdown-=.01f*GetNativeSourceAttackSpeedFactor41(p);
 if(s.countdown<0){s.countdown=s.interval*RandRangeFloat(.95f,1.05f);auto*z=Cactus4Search41(p);
  d->sourceCactus4_41.rise=z&&GetNativeFusionZombieStatus(z)==10;
  if(z){if(d->sourceCactus4_41.rise)s.timeline.shoot2Queued=true;else s.timeline.shootQueued=true;}}
 d->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(owner.key,*FindSourceCactus4_41Profile(d->kind),.01f,true,Cactus4Event41);return true;
}
}
bool ReadNativeSourceCactus4Graph41(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!SourceCactus4Kind41(d->kind))return false;input.plantCactusRise41=d->sourceCactus4_41.rise;
 if(d->sourceCactus4_41.superQueued)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSuper41);return true;}
bool ConsumeNativeSourceCactus4Graph41(Plant*p,FusionSourceGraph313TriggerMask mask)
{if(!Cactus4Plant41(p))return false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantSuper41))GetNativePlantData(p)->sourceCactus4_41.superQueued=false;return true;}
bool IsNativeSourceCactus4_41Plant(const Plant*p){return Cactus4Plant41(p);}
bool RestoreNativeSourceCactus4_41Clock(Plant*p)
{if(!Cactus4Plant41(p)||!Host(p)||p->mDead)return false;auto&s=GetNativePlantData(p)->sourceAttack41;s.countdown=s.interval;return true;}
bool GetNativeSourceCactus4_41Pose(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!Cactus4Plant41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=*FindSourceCactus4_41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=clip.nativeTrack;
  const float rate=FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input));time=rate>0?float((double(loops)*clip.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}

bool InvokeNativeSourceCactus4AnimShoot2_41(Plant*p,Projectile*&q){return Cactus4AnimShoot41(p,q,true);}

bool NativeSourceUltimateCactusStopped41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceUltimateCactus4Kind41(d->kind)&&NativePlantDisabled363(p);}
bool NativeSourceUltimateCactusKilled41(Plant*p,Zombie*)
{
 auto*d=GetNativePlantData(p);if(!p||!d||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||
  !FusionUsesSource41Plant(d->kind)||!SourceUltimateCactus4Kind41(d->kind)||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 const auto uid=p->mBoard->mPlants.DataArrayGetID(p);if(!uid||p->mBoard->mPlants.DataArrayTryToGet(uid)!=p)return false;
 const uint32_t bits=uint32_t(d->sourceCactus4_41.killCount)+1u;
 d->sourceCactus4_41.killCount=bits&0x80000000u?int32_t(int64_t(bits)-0x100000000LL):int32_t(bits);
 // Exact [board+0x253] is BoardTag.rogueShooting. Current admitted ordinary
 // world has it false; no Plant.starUp or report-derived substitute. The
 // periodic modulo(sourceShootingLevel41) trigger belongs to that future mode.
 return true; // Actual virtual OnAfterInitText is display-only.
}
