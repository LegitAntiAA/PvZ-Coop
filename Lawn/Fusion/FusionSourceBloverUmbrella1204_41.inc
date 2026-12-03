// Source BloverUmbrella5128C0/5127F0. Included by existing Umbrella TU.
namespace SourceBloverUmbrella1204Native41 {
bool HostPlant(const Plant*p)
{return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&
 !p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
void Trigger(Plant*p)
{auto*d=GetNativePlantData(p);if(d->batchMode==0){d->sourceAttack41.timeline.shootQueued=true;d->batchMode=19;}}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantDefaultStatus41)return false;GetNativePlantData(p)->batchMode=0;return true;}
}
bool IsNativeSourceBloverUmbrella1204_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1204&&FusionUsesSource41Plant(1204);}
bool InitializeNativeSourceBloverUmbrella1204_41(Plant*p)
{
 using namespace SourceBloverUmbrella1204Native41;
 if(!IsNativeSourceBloverUmbrella1204_41(p)||!HostPlant(p))return false;
 const auto*def=FusionFindPlant(1204);if(!def||!def->hasStats)return false;
 for(uint16_t sound:{0,1,2,106})if(!LawnNet::NetSourceSound284Ready(p->mApp,sound))return false;
 SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,attack))return false;
 attack.timeline.ready=true;attack.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 auto*d=GetNativePlantData(p);d->sourceAttack41=std::move(attack);d->animationSpeed=RandRangeFloat(.9f,1.1f);
 (void)RandRangeFloat(.9f,1.1f); // Actual independent factory348 draw; Plant.FixedUpdate restores origin372.
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;
 d->productionTicks=d->pendingProductionTicks=d->sourceAttributeCount41=0;d->sourceAttribute41={};
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceBloverUmbrella1204_41(Plant*p)
{
 using namespace SourceBloverUmbrella1204Native41;
 if(!IsNativeSourceBloverUmbrella1204_41(p))return false;
 if(!HostPlant(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);d->idleSeconds+=.01f;
 if(!NativePlantDisabled363(p)&&d->animationSpeed>0)
  (void)AdvanceNativeSourcePlantGraph41(key,SourceBloverUmbrella1204Profile41(),.01f*d->animationSpeed,false,Event);
 return true;
}
bool GetNativeSourceBloverUmbrella1204Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceBloverUmbrella1204_41(p)||!d->sourceAttack41.timeline.ready||d->animationSpeed<=0||
  !SourceBloverUmbrella1204AttackValid41(d->sourceAttack41,d->batchShotCount))return false;
 const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceBloverUmbrella1204Profile41();
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;time=float((double(loops)*s.duration+seconds)/d->animationSpeed);};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
bool NativeSourceBloverUmbrella1204Shot41(const Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);return p&&d&&d->sourceRevision41&&d->sourceMovingWay41==8&&d->kind!=101&&d->kind!=143&&
  d->isZombieBullet&&!d->hitLatched&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
bool CanBlockNativeSourceBloverUmbrella1204_41(const Projectile*p,const Plant*attacked,const Plant*umbrella)
{
 using namespace SourceBloverUmbrella1204Native41;
 return NativeSourceBloverUmbrella1204Shot41(p)&&IsNativeSourceBloverUmbrella1204_41(umbrella)&&HostPlant(umbrella)&&attacked&&
  !attacked->mDead&&attacked->mIsOnBoard&&GetNativePlantData(attacked)&&GetNativePlantData(attacked)->kind!=254&&
  attacked->mBoard==p->mBoard&&umbrella->mBoard==p->mBoard&&p->mRow==attacked->mRow&&
  umbrella->mRow==attacked->mRow&&umbrella->mPlantCol==attacked->mPlantCol;
}
bool BlockNativeSourceBloverUmbrella1204_41(Plant*umbrella,Projectile*bullet)
{
 using namespace SourceBloverUmbrella1204Native41;
 if(!CanBlockNativeSourceBloverUmbrella1204_41(bullet,umbrella,umbrella))return false;
 NativePlant41Key owner;if(!TryBindNativePlant41(umbrella,owner))return false;
 auto*b=bullet->mBoard;auto*app=bullet->mApp;const auto lifetime=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto uid=b->mProjectiles.DataArrayGetID(bullet);const auto net=bullet->mNetId;const int kind=GetNativeProjectileData(bullet)->kind;
 const auto retained=[&]()->Projectile*{if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime)return nullptr;const auto*c=GetNativeContext(b);if(!c||c->epoch!=epoch)return nullptr;
  auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&p->mNetId==net&&d&&d->kind==kind?p:nullptr;};
 // Actual hitCount236=maxHitCount240. Existing canonical harmless latch owns
 // this complete exhausted-hit condition; class/report/MoveWay stay intact.
 auto*d=GetNativeProjectileData(bullet);bullet->mNumPierced=d->sourcePierceMaxHits41?d->sourcePierceMaxHits41:1;d->hitLatched=true;
 auto&blocked=GetNativeContext(b)->umbrellaBlocks[uid];blocked={uid,owner.fullUid,b->mMainCounter,true,false};
 Trigger(umbrella);
 if(kind==233)(void)SetNativeSourcePlantCurse41(umbrella,10.f);
 if(kind==3||kind==233){ApplyNativeSourcePlantDamage(umbrella,100,0);if(auto*p=ResolveNativeAttributePlant41(owner))p->mEatenFlashCountdown=20;}
 bullet=retained();if(!bullet)return true;
 bullet->mVelY=-bullet->mVelY;bullet->mVelX*=2.f;
 // Source tail still executes after lethal self damage, on this same Board.
 LawnNet::NetPlaySourceSound284(app,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;
}
bool BlockBungiNativeSourceBloverUmbrella1204_41(Plant*p,Zombie*z)
{
 using namespace SourceBloverUmbrella1204Native41;
 if(!IsNativeSourceBloverUmbrella1204_41(p)||!HostPlant(p)||!z||z->mBoard!=p->mBoard)return false;
 auto*s=EditNativeHeavyZombie313B(z);const auto*d=GetNativeSourceZombieData(z);
 if(!s||!d||!FusionBungeeShared41Kind(d->kind)||p->mPlantCol!=s->bungee.targetColumn||p->mRow!=s->bungee.targetRow)return false;
 LawnNet::NetPlaySourceSound284(p->mApp,106,.5f,1.f);Trigger(p);return true;
}
