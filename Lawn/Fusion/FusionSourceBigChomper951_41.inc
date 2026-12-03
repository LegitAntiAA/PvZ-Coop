// UltimateBigChomper : BigChomper1174. No StrongChomper/1013 route.
namespace {
bool Big951Read41(const Plant*p,FusionSourceGraph313Parameters&input)
{if(p->mState==STATE_CHOMPER_BITING_MISSED)input.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantChompBack41);return true;}
bool Big951Consume41(Plant*p,FusionSourceGraph313TriggerMask consumed)
{if(consumed&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantChompBack41))p->mState=STATE_READY;return true;}
const SourcePlantGraph41Profile&Big951Profile41()
{static const auto profile=[](){auto p=SourceBigChomper951Graph41::profile;p.readParameters=Big951Read41;p.consumeParameters=Big951Consume41;return p;}();return profile;}
// Board.GetBoxType478070 clamps both indices before Grid.GetGrid.
// Ordinary native Board adaptation: Grass/Water/Dirt/Roof. No claim for
// source Stone/River/Dirt_water/Lava worlds absent from this native carrier.
int Big951Terrain41(Board*b,int col,int row)
{col=(std::clamp)(col,0,b->GetColumnCount()-1);row=(std::clamp)(row,0,GetNativeFusionRowCount(b)-1);if(b->IsPoolSquare(col,row))return 1;if(b->StageHasRoof())return 3;return b->mPlantRow[row]==PLANTROW_DIRT?2:0;}
bool Big951Circle41(Zombie*z,float x,float y)
{std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled||n<3)return false;const float py=float(GetNativeFusionPixelsY(z->mBoard));for(unsigned i=0;i<n;++i){poly[i].x=(poly[i].x-x)/float(kFusionBasePixelsX);poly[i].y=(poly[i].y-y)/py;}bool hit=false;return TryMiasmaCirclePolygon41(0,0,3,{poly.data(),n},hit)&&hit;}
void Big951Swallow41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return;
 const int terrain=Big951Terrain41(key.board,p->mPlantCol,p->mRow);if(terrain<0)return;
 x+=4*float(kFusionBasePixelsX);y-=.5f*float(GetNativeFusionPixelsY(key.board));
 struct Victim{uint32_t uid,token;};std::vector<Victim> victims;Zombie*z=nullptr;
 while(key.board->IterateZombies(z)){
  const auto*d=GetNativeSourceZombieData(z);if(!d||std::abs(z->mRow-p->mRow)!=1||!ChomperCheck41(p,z)||SourceBigChomper951Driver41(d->kind)||!Big951Circle41(z,x,y))continue;
  float zx=0,zy=0;if(!GetNativeSourceZombie269NodePoint(z,"axis",zx,zy))continue;
  const int column=key.board->PixelToGridX(int(zx),int(zy));if(Big951Terrain41(key.board,column,z->mRow)!=terrain)continue;
  victims.push_back({key.board->mZombies.DataArrayGetID(z),d->instanceToken});
 }
 for(const auto&r:victims){if(!(p=ResolveNativeAttributePlant41(key)))return;z=key.board->mZombies.DataArrayTryToGet(r.uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->instanceToken!=r.token||z->mDead)continue;(void)MoveNativeSourceZombieToRow41(z,p->mRow);}
 // Source593FD0 virtual Recover(maxHealth, type0, particle=true, continuous=false).
 if((p=ResolveNativeAttributePlant41(key)))(void)RecoverNativeSourcePlant41(p,float(p->mPlantMaxHealth));
}
bool Big951Event41(Plant*p,FusionSourceGraph313Event event,int32_t)
{
 if(!IsNativeSourceBigChomper951_41(p))return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(event==FusionSourceGraph313Event::PlantChompBite41){
  FusionChomperTiming timing;if(!TryGetSourceChomper41Timing(951,GetNativePlantData(p)->animationSpeed,timing)||!ChomperDerivedBite41(p,timing))return false;
  if(!(p=ResolveNativeAttributePlant41(key)))return true;p->mStateCountdown=0;
  if(p->mState==STATE_CHOMPER_BITING_GOT_ONE){p->mState=STATE_CHOMPER_DIGESTING;return CrossFadeNativeSourcePlantGraph41(key,Big951Profile41(),SourceBigChomper951Graph41::phases[2],.5f*SourceBigChomper951Graph41::states[1].duration,Big951Event41);}
  // Chomper.ChompBack clears target and queues the real back trigger.
  p->mTargetZombieID=ZOMBIEID_NULL;return true;
 }
 if(event==FusionSourceGraph313Event::PlantToChew41)return true; // BigChomper.Chomp already CrossFaded; base isChomp flag stays false.
 if(event==FusionSourceGraph313Event::PlantChomperSwallow951_41){Big951Swallow41(p);return true;}
 return false;
}
}
bool IsNativeSourceBigChomper951_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&d->kind==951&&FusionUsesSource41Plant(951);}
bool InitializeNativeSourceBigChomper951_41(Plant*p)
{
 if(!IsNativeSourceBigChomper951_41(p)||!HostPlant(p)||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return false;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0)||!InitializeNativeSourcePlantLight31641(p))return false;
 (void)RandRangeFloat(.9f,1.1f); // 455A00 transient attackSpeed348, separate from Awake origin372.
 auto*d=GetNativePlantData(p);d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto&t=d->sourceAttack41.timeline;t={};t.ready=true;t.phase=SourceBigChomper951Graph41::phases[0];p->mStateCountdown=p->mLaunchCounter=p->mTargetX=0;return NativePlantSourceAttack41Valid(*d);
}
bool UpdateNativeSourceBigChomper951_41(Plant*p)
{
 if(!IsNativeSourceBigChomper951_41(p))return false;if(!HostPlant(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 // Plant.Update spends the PREVIOUS attributeSpeed before own Update rewrites16C.
 const bool animatorRunning=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE;
 // AdvanceNativeAttributeClock41 itself applies the previous attributeSpeed.
 if(animatorRunning&&AdvanceNativeAttributeClock41(p,.01f,[](const NativePlant41Key&owner){auto*q=ResolveNativeAttributePlant41(owner);if(!q)return false;GetNativePlantData(q)->sourceAttack41.timeline.shoot2Queued=true;q->mLaunchCounter=0;AddNativeSourceStarMissionCount41(owner.board,6);return true;})!=NativeAttributeStep41Result::Advanced)return true;
 if(!(p=ResolveNativeAttributePlant41(key)))return true;int light=0;if(!GetNativeSourcePlantLight31641(p,light))return true;
 auto*d=GetNativePlantData(p);d->sourceAttack41.attributeSpeed=(std::max)(1.f,1.f+float(light)*.3f);
 if(!animatorRunning)return true;
 if(d->sourceAttack41.timeline.phase==SourceBigChomper951Graph41::phases[0]){
  p->mState=STATE_READY;
  if(!(key.board->mMainCounter&1))if(auto*z=SourceChomperTarget41(p)){p->mTargetZombieID=key.board->ZombieGetID(z);p->mState=STATE_CHOMPER_BITING;d->sourceAttack41.timeline.shootQueued=true;}
 }
 (void)AdvanceNativeSourcePlantGraph41(key,Big951Profile41(),.01f,true,Big951Event41);return true;
}
bool GetNativeSourceBigChomper951Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceBigChomper951_41(p))return false;const auto*d=GetNativePlantData(p);const auto&profile=Big951Profile41();const auto&t=d->sourceAttack41.timeline;
 if(!SourcePlantGraph41TimelineValid(profile,t,d->batchShotCount,true))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&state,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];state=s.name;FusionSourceGraph313Parameters input;input.speed=d->animationSpeed;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));if(!std::isfinite(rate)||rate<=0)return false;clock=float((double(loops)*s.duration+seconds)/rate);return true;};
 out={};if(!sample(t.phase,t.loops,t.seconds,out.state,out.seconds))return false;if(t.blending){if(!sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds))return false;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
