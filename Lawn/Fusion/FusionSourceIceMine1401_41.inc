// IceMine's async Freeze keeps the Board cancellation token, including after
// virtual PotatoMine.Explode has removed the mine. Each call owns its own set.
struct SourceIceMineHost41 {
 NativePlant41Key owner;
 int32_t ordinal=0;
 int raw=0;
 std::vector<NativePoisonRecipient41> seen;
};
namespace {
bool IceMine1401Alive41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==1401&&FusionUsesSource41Plant(1401)&&!p->mDead&&!(d->crushFlags366&2);}
bool IceMine1401Event41(Plant*,FusionSourceGraph313Event,int32_t){return false;}
void IceMine1401Queue41(const NativePlant41Key&owner,uint8_t index,int ordinal,float seconds)
{
 SourceDelayedAction41 a;a.kind=SourceDelayedAction41Kind::IceMineAsync41;a.remaining=seconds;a.initialNativeTick=owner.board->mMainCounter;
 a.epoch=owner.epoch;a.lifetimeSerial=owner.lifetimeSerial;a.ownerFullUid=owner.fullUid;a.ownerToken=owner.instanceToken;
 const auto*p=DeathMine983Allocated41(owner);if(!p)return;
 a.ownerNetId=p->mNetId;a.capturedReport=1401;a.index=index;a.ordinal=ordinal;
 if(SourceDelayedAction41Valid(a))GetNativeContext(owner.board)->sourceDelayedActions41.push_back(a);
}
bool IceMine1401Circle41(Board*b,float x,float y,std::vector<NativePoisonRecipient41>&out)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);bool hit=false;
  if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  if(!PotatoCircleHit41(z,x,y,2,hit))return false;if(!hit)continue;
  NativePoisonRecipient41 key;if(CaptureNativePoisonRecipient41(z,key))out.push_back(key);
 }return true;
}
int IceMine1401Column41(Board*b,Zombie*z)
{
 // Keep the source truncation for a point outside the board as well.
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return INT_MIN;
 const float first=float(b->GetCellCenterX(0,z->mRow));
 return int((x-first+float(kFusionBasePixelsX)*.5f)/float(kFusionBasePixelsX));
}
bool IceMine1401Hit41(const std::shared_ptr<SourceIceMineHost41>&job,const NativePoisonRecipient41&target,int col,int row)
{
 auto*z=ResolveNativePoisonRecipient41(target);if(!z||z->mDead||!SourceSquash41IceStatus(GetNativeFusionZombieStatus(z)))return true;
 const int zcol=IceMine1401Column41(job->owner.board,z);if(zcol==INT_MIN||std::abs(zcol-col)>1||std::abs(z->mRow-row)>1)return true;
 for(const auto&old:job->seen)if(old.localUID==target.localUID&&old.instanceToken==target.instanceToken)return true;
 World world(job->owner.board);
 if(!ApplyNativeColdFreeze(z,400,0))return false;if(!world.Same())return true;
 if(auto*p=DeathMine983Allocated41(job->owner))job->raw=GetNativePlantData(p)->sourceAttack41.damage;
 z=ResolveNativePoisonRecipient41(target);if(z&&!ApplyNativeSourceTypedDamage41(z,3,job->raw/3,1401,false))return false;
 if(world.Same())job->seen.push_back(target);
 return true;
}
bool IceMine1401Freeze41(Plant*p)
{
 NativePlant41Key owner;float x=0,y=0;if(!TryBindNativePlant41(p,owner)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 auto*c=GetNativeContext(owner.board);if(c->sourceIceMineNext41==INT_MAX)return false;
 auto job=std::make_shared<SourceIceMineHost41>();job->owner=owner;job->ordinal=++c->sourceIceMineNext41;job->raw=GetNativePlantData(p)->sourceAttack41.damage;
 const int col=p->mPlantCol,row=p->mRow;y-=.5f*float(GetNativeFusionPixelsY(owner.board));
 std::vector<NativePoisonRecipient41>targets;if(!IceMine1401Circle41(owner.board,x,y,targets))return false;
 World world(owner.board);
 for(const auto&target:targets){if(!world.Same())return true;if(!IceMine1401Hit41(job,target,col,row))return false;}
 if(!world.Same())return true;
 GetNativeContext(owner.board)->sourceIceMineJobs41.emplace(job->ordinal,job);
 IceMine1401Queue41(owner,1,job->ordinal,.15f);return true;
}
bool IceMine1401Attribute41(const NativePlant41Key&owner)
{
 auto*p=ResolveNativeAttributePlant41(owner);if(!p)return true;auto*d=GetNativePlantData(p);
 d->batchMode=30;d->sourcePotathisom41.invincible=true;
 if(!PlayNativeSourcePlantGraph41(owner,SourceIceMine1401Graph41::profile,SourceAttackPhase41::GatlingShooting,IceMine1401Event41))return false;
 IceMine1401Queue41(owner,0,0,.5f);LawnNet::NetPlaySourceSound284(owner.app,48,.5f,1.f);
 // Source GameAPP.particle[9] is only a presentation effect.
 return true;
}
bool IceMine1401Initialize41(Plant*p)
{
 auto*d=GetNativePlantData(p);d->sourceAttribute41={true,RandRangeFloat(14,16),-1,0,false,0};(void)RandRangeFloat(.9f,1.1f);
 d->sourceAttributeCount41=0;d->sourceFurnace41={};d->sourcePotathisom41={};auto&s=d->sourcePotathisom41;s.ready=true;s.flashInterval=s.flashTime=2;
 auto&t=d->sourceAttack41.timeline;t.ready=true;t.phase=SourceAttackPhase41::ShooterShoot; // Start.Play("Unearthed").
 d->batchMode=29;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_NOTREADY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool IceMine1401Explode41(Plant*p,bool contact)
{
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;World world(owner.board);
 const int row=p->mRow;const int raw=GetNativePlantData(p)->sourceAttack41.damage;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 // Actual parent virtual Explode: Die0, SmallBombPotato; then own Freeze.
 if(!ExplodeMine(p)||!world.Same())return true;
 p=DeathMine983Allocated41(owner);if(!p)return true;if(!IceMine1401Freeze41(p)||!world.Same())return true;
 p=DeathMine983Allocated41(owner);if(p)p->Die(0);if(!world.Same())return true;
 if(contact){(void)ApplyNativeSourcePotatoArea41(owner.board,x,y,row,raw,1401);if(world.Same())LawnNet::NetPlaySourceSound284(owner.app,47,.5f,1.f);}
 // Particle149/quake.15 are independent source presentation tails.
 return true;
}
bool IceMine1401Update41(Plant*p)
{
 NativePlant41Key owner;if(!IceMine1401Alive41(p)||!TryBindNativePlant41(p,owner))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,IceMine1401Attribute41);
 if(!(p=ResolveNativeAttributePlant41(owner)))return true;auto*d=GetNativePlantData(p);
 if(d->batchMode==0&&!d->sourceMineExploded41&&!(owner.board->mMainCounter&1)){bool touch=false;
  if(SeaMine41Contact(p,touch)&&touch){d->sourceMineExploded41=true;return IceMine1401Explode41(p,true);}}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 float interval=0;if(SeaMine41NearestInterval(p,interval))d->sourcePotathisom41.flashInterval=interval;
 const auto before=d->sourceAttack41.timeline.phase;const SourcePlantGraph41Profile*profiles[]={&SourceIceMine1401Graph41::profile};
 (void)AdvanceNativeSourcePlantGraphs41(owner,profiles,1,.01f,nullptr,IceMine1401Event41);
 if((p=ResolveNativeAttributePlant41(owner))){d=GetNativePlantData(p);
  if(before==SourceAttackPhase41::GatlingShooting&&d->sourceAttack41.timeline.phase!=before)d->batchMode=0; // DefaultStatus.OnStateExit.
 }return true;
}
}
void ResumeNativeSourceIceMine1401_41(Board*b,const SourceDelayedAction41&a)
{
 auto*c=GetNativeContext(b);if(!c||c->epoch!=a.epoch||c->lifetimeSerial!=a.lifetimeSerial)return;
 if(a.index==0){auto*p=b->mPlants.DataArrayTryToGet(a.ownerFullUid);const auto*d=GetNativePlantData(p);
  if(IceMine1401Alive41(p)&&d&&d->instanceToken==a.ownerToken&&p->mNetId==a.ownerNetId)(void)IceMine1401Freeze41(p);return;}
 const auto it=c->sourceIceMineJobs41.find(a.ordinal);if(it==c->sourceIceMineJobs41.end())return;
 const auto job=it->second;const auto previous=job->seen;const size_t before=job->seen.size();World world(b);
 // ToArray is taken before the iteration; new members are visited next wave.
 for(const auto&center:previous){if(!world.Same())return;auto*z=ResolveNativePoisonRecipient41(center);if(!z||z->mDead)continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))continue;
  const int col=IceMine1401Column41(b,z),row=z->mRow;if(col==INT_MIN)continue;y-=.7f*float(GetNativeFusionPixelsY(b));
  std::vector<NativePoisonRecipient41>targets;if(!IceMine1401Circle41(b,x,y,targets))return;
  for(const auto&target:targets){if(!world.Same())return;if(!IceMine1401Hit41(job,target,col,row))return;}
 }
 if(!world.Same())return;c=GetNativeContext(b);
 if(job->seen.size()==before){c->sourceIceMineJobs41.erase(a.ordinal);return;}
 auto next=a;next.remaining=.15f;next.initialNativeTick=b->mMainCounter;c->sourceDelayedActions41.push_back(next);
}
bool CrashedNativeSourceIceMine1401_41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1401||!FusionUsesSource41Plant(1401))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;
 if(d->batchMode==0){(void)IceMine1401Explode41(p,false);return true;}
 if(d->sourcePotathisom41.isAready){(void)ExplodeMine(p);return true;}return false;
}
bool GetNativeSourceIceMine1401Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1401||!FusionUsesSource41Plant(1401))return false;
 const auto&profile=SourceIceMine1401Graph41::profile;const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,false))return false;
 const auto&state=profile.graph->states[SourcePlantGraph41Index(profile,t.phase)];out={};out.state=state.nativeTrack;
 out.seconds=(float(t.loops)*state.duration+t.seconds)/(state.speedParameter?d->animationSpeed:1.f);return true;
}
