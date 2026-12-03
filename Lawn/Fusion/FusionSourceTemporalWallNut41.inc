namespace {
bool TemporalNutHost41(const Plant*p)
{
 return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&
  !p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);
}
SourcePortalNutHistory41* PortalNutHistory1215_41(const NativePlant41Key&key)
{
 if(!WallNut41Allocated(key))return nullptr;auto*c=GetNativeContext(key.board);
 const auto it=c->sourcePortalNutHistory1215_41.find(key.fullUid);
 return it!=c->sourcePortalNutHistory1215_41.end()&&it->second.token==key.instanceToken&&
  it->second.epoch==key.epoch&&it->second.lifetime==key.lifetimeSerial?&it->second:nullptr;
}
void TemporalNutReplace41(Plant*p)
{auto*d=GetNativePlantData(p);d->damageStage=SourceWallNut41Crack(p->mPlantHealth,p->mPlantMaxHealth,d->damageStage);}
bool SquashNutCircle1250_41(Plant*p,Zombie*z,bool&hit)
{
 hit=false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 std::array<MiasmaPoint41,8> polygon;uint8_t n=0;bool enabled=false;
 if(!QueryNativeSourceRawRootCollider41(z,polygon,n,enabled))return false;if(!enabled||n<3)return true;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(unsigned i=0;i<n;++i){polygon[i].x=(polygon[i].x-x)/px;polygon[i].y=(polygon[i].y-y)/py;}
 return TryMiasmaCirclePolygon41(0,0,1,{polygon.data(),n},hit);
}
bool SquashNutContacts1250_41(Plant*p,std::vector<NativePoisonRecipient41>&contacts)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);
  if(!z||!GetNativeSourceZombieData(z)||z->mRow!=p->mRow||z->mMindControlled||
   !GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  bool hit=false;if(!SquashNutCircle1250_41(p,z,hit))return false;
  if(hit){NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;contacts.push_back(key);}
 }return true;
}
bool SquashNutCrash1250_41(Plant*p)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 std::vector<NativePoisonRecipient41> contacts;if(!SquashNutContacts1250_41(p,contacts)||!LawnNet::NetSourceSound284Ready(owner.app,74))return false;
 // The event cursor has already committed AnimCrash, so all cached source
 // colliders are enabled before its OverlapCircleAll/damage callbacks.
 for(const auto&key:contacts){p=WallNut41Allocated(owner);if(!p)return true;auto*z=ResolveNativePoisonRecipient41(key);
  if(!z||z->mMindControlled||z->mRow!=p->mRow||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  const int raw=GetNativePlantData(p)->sourceAttack41.damage;
  if(!CanApplyNativeSourceTypedDamage41(z,14,raw,1250)||!CanApplyNativeSourceLaunch41(z)||
   !ApplyNativeSourceTypedDamage41(z,14,raw,1250))return false;
  // Zombie.Launch follows typed14 even when that damage retired the victim.
  if((z=ResolveNativePoisonRecipient41(key))&&!ApplyNativeSourceLaunch41(z))return false;
 }
 if(WallNut41Allocated(owner))LawnNet::NetPlaySourceSound284(owner.app,74,.3f,1.f);return true;
}
bool TemporalNutEvent41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(GetNativePlantData(p)->kind!=1250)return false;
 if(event==FusionSourceGraph313Event::PlantStartJump41)return true; // Collider enable derives from this committed event cursor.
 if(event==FusionSourceGraph313Event::PlantAnimCrash41)return SquashNutCrash1250_41(p);
 if(event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}
 return false;
}
}
bool IsNativeSourceTemporalWallNut41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&SourceTemporalWallNut41Kind(d->kind);}
bool ReadNativeSourceTemporalWallNut41Parameters(const Plant*p,FusionSourceGraph313Parameters&input)
{if(!IsNativeSourceTemporalWallNut41(p))return false;input.speed=GetNativePlantData(p)->sourceTowerNutSpeed41;return true;}
bool InitializeNativeSourceTemporalWallNut41(Plant*p)
{
 if(!IsNativeSourceTemporalWallNut41(p)||!TemporalNutHost41(p))return false;
 auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);NativePlant41Key key;
 if(!def||!def->hasStats||!TryBindNativePlant41(p,key)||(d->kind==1215&&!EnsureNativeSourceEffect269(p->mBoard,11)))return false;
 SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,s))return false;
 s.timeline.ready=true;s.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->sourceAttack41=std::move(s);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f);
 d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=d->batchMode=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;
 d->productionTicks=d->pendingProductionTicks=d->sourceAttributeCount41=0;d->sourceAttribute41={};
 if(key.kind==1215)d->sourceAttribute41={true,0,-1,0,false,0};
 d->sourcePortalNutRevived1215_41=false;d->sourcePortalNutInvuln1215_41=0;
 if(key.kind==1215)GetNativeContext(key.board)->sourcePortalNutHistory1215_41[key.fullUid]={key.instanceToken,key.epoch,key.lifetimeSerial,0,{}};
 p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=p->mStateCountdown=0;p->mState=STATE_READY;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceTemporalWallNut41(Plant*p)
{
 if(!IsNativeSourceTemporalWallNut41(p))return false;
 if(!TemporalNutHost41(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!WallNut41Fixed(p,key.kind==1215))return true;
 auto*d=GetNativePlantData(p);
 if(key.kind==1215){
  if(AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key&){return true;})==NativeAttributeStep41Result::Refused)return true;
  if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
 }
 if(key.kind==1250&&!(p->mBoard->mMainCounter&1)&&NutWeaponActive41(p)&&d->batchMode==0){
  std::vector<NativePoisonRecipient41> contacts;if(!SquashNutContacts1250_41(p,contacts))return true;
  if(!contacts.empty()){d->batchMode=32;d->sourceAttack41.timeline.shootQueued=true;}
 }
 (void)AdvanceNativeSourcePlantGraph41(key,*FindSourceTemporalWallNut41Profile(key.kind),.01f,false,TemporalNutEvent41);return true;
}
void UpdateNativeSourcePortalNutSnapshot1215_41(Plant*p)
{
 if(!IsNativeSourceTemporalWallNut41(p)||GetNativePlantData(p)->kind!=1215||!TemporalNutHost41(p)||
  p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*h=PortalNutHistory1215_41(key);if(!h)return;
 const float now=float(p->mBoard->mMainCounter)*.01f;
 if(now-h->lastSnapshot>=.1f){h->values.emplace_back(now,p->mPlantHealth);h->lastSnapshot=now;}
 while(!h->values.empty()&&now-h->values.front().first>3.f)h->values.erase(h->values.begin());
 auto*d=GetNativePlantData(p);if(d->sourcePortalNutInvuln1215_41>0)d->sourcePortalNutInvuln1215_41=(std::max)(0.f,d->sourcePortalNutInvuln1215_41-.01f);
}
bool TryNativeSourcePortalNutDie1215_41(Plant*p,int reason)
{
 if(reason!=0||!IsNativeSourceTemporalWallNut41(p)||GetNativePlantData(p)->kind!=1215||!TemporalNutHost41(p))return false;
 auto*d=GetNativePlantData(p);if(d->sourcePortalNutRevived1215_41)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*h=PortalNutHistory1215_41(key);if(!h)return false;
 d->sourcePortalNutRevived1215_41=true; // Consume before Restore/ReplaceSprite/FX; a reentrant Die must reach the base.
 if(!h->values.empty())p->mPlantHealth=h->values.front().second;
 TemporalNutReplace41(p);WallNut41BirthFX(p);
 if((p=WallNut41Allocated(key))){d=GetNativePlantData(p);d->sourcePortalNutInvuln1215_41=3;d->sourceDamage41.flashCountDown=3;}
 return true;
}
namespace {
bool PortalNutBiteDestination1215_41(Zombie*z,float&x,float&y)
{
 if(!z||!z->mBoard)return false;
 // Board.InitPosition: boardMaxX228=Mouse.GetBoxX(last)+2.35;
 // EatEffect uses that exact bound+.5 and Mouse.GetLandY at the new X.
 x=(-4.8f+float(z->mBoard->GetColumnCount()-1)*1.35f)+2.35f;x+=.5f;
 return NativeSourceRowLandY313(z->mBoard,x,z->mRow,y);
}
}
bool CanNativeSourcePortalNutBite1215_41(Zombie*z,Plant*p)
{
 if(!IsNativeSourceTemporalWallNut41(p)||GetNativePlantData(p)->kind!=1215||!TemporalNutHost41(p)||
  !z||z->mBoard!=p->mBoard||!GetNativePlantData(p)->sourceAttribute41.ready)return false;
 if(GetNativePlantData(p)->sourceAttribute41.remaining!=0)return true;
 float x=0,y=0;return PortalNutBiteDestination1215_41(z,x,y)&&CanAdjustNativeSourceAxis313(z,x,y)&&EnsureNativeSourceEffect269(p->mBoard,11);
}
bool ApplyNativeSourcePortalNutBite1215_41(Zombie*z,Plant*p)
{
 if(!CanNativeSourcePortalNutBite1215_41(z,p))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttribute41.remaining!=0||RandRangeInt(0,3)!=0)return true;
 NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;
 float x=0,y=0,px=0,py=0;if(!PortalNutBiteDestination1215_41(z,x,y)||!GetNativeSourceZombie269NodePoint(z,"Shadow",px,py))return false;
 SourceAttributeClock41 countdown;if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,10,countdown))return false;d->sourceAttribute41=countdown;
 (void)SpawnNativeSourceEffect269(p->mBoard,11,px,py-.5f*float(GetNativeFusionPixelsY(p->mBoard)),z->mRenderOrder,true);
 if((z=ResolveNativePoisonRecipient41(victim)))return AdjustNativeSourceAxis313(z,x,y);
 return true;
}
bool TryNativeSourceTemporalWallNutDamage41(Plant*p,int raw,int sourceType)
{
 if(!IsNativeSourceTemporalWallNut41(p))return false;NativePlant41Key key;
 if(!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||
  !NativeSourcePlantDamage41WorldSupported(p->mBoard)||!TryBindNativePlant41(p,key))return true;
 if(key.kind==1215&&GetNativePlantData(p)->sourcePortalNutInvuln1215_41>0)return true;
 ApplyNativeSourcePlantBaseDamage41(p,raw,sourceType);
 if((p=WallNut41Allocated(key)))TemporalNutReplace41(p);return true;
}
void RemoveNativeSourceTemporalWallNut41(Plant*p)
{
 if(!IsNativeSourceTemporalWallNut41(p)||GetNativePlantData(p)->kind!=1215)return;NativePlant41Key key;
 if(TryBindNativePlant41(p,key))GetNativeContext(key.board)->sourcePortalNutHistory1215_41.erase(key.fullUid);
}
bool NativeSourceSquashNut1250CollidersEnabled41(const Plant*p)
{
 if(!IsNativeSourceTemporalWallNut41(p)||GetNativePlantData(p)->kind!=1250)return true;
 const auto*d=GetNativePlantData(p);return d->sourceAttack41.timeline.phase!=SourceAttackPhase41::ShooterShoot||
  (d->batchShotCount&255)<1||(d->batchShotCount&255)>=2;
}
bool GetNativeSourceTemporalWallNutPose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceTemporalWallNut41(p))return false;const auto*d=GetNativePlantData(p);
 const auto&g=*FindSourceTemporalWallNut41Profile(d->kind);const auto&t=d->sourceAttack41.timeline;
 if(!t.ready||!SourceTemporalWallNut41AttackValid(d->kind,d->sourceAttack41,d->batchShotCount))return false;
 const auto input=SourcePlantGraph41Input(g,t,d->animationSpeed);
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&time){
  const auto&clip=g.graph->states[SourcePlantGraph41Index(g,phase)];state=clip.nativeTrack;
  time=float((double(loops)*clip.duration+seconds)/FusionSourceGraph313Rate(clip,FusionSourceGraph313Multiplier(clip,input)));
 };out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
