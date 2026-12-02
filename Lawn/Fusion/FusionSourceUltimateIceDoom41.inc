// UltimateIceDoom981, with genuine ConnectPortal and the exact957 drop closure.
namespace {
Plant* UltimateIceDoomAllocated41(const NativePlant41Key&key)
{NativePlant41Facts facts;return TryReadNativePlant41(key,facts)?key.board->mPlants.DataArrayTryToGet(key.fullUid):nullptr;}
struct UltimateIceDoomTarget41 {uint32_t uid=0,token=0;uint16_t net=0;};
Zombie* UltimateIceDoomTargetGet41(const World&w,UltimateIceDoomTarget41 ref)
{if(!w.Same()||!ref.uid)return nullptr;auto*z=w.b->mZombies.DataArrayTryToGet(ref.uid);const auto*d=GetNativeSourceZombieData(z);return z&&!z->mDead&&z->mNetId==ref.net&&d&&d->instanceToken==ref.token?z:nullptr;}
bool UltimateIceDoomSelect41(Board*b,int column,int row,UltimateIceDoomTarget41&out)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;
 bool found=false;int64_t largest=0;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  // GetZombiesByRow(row,false), then actual Column, stable OrderByDescending
  // CurrentAllHealth. No collider, status, HP-positive or layer predicate.
  if(!z||z->mDead||!d||z->mMindControlled||z->mRow!=row)continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)&&!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;
  const float sourceX=float((x-b->GetCellCenterX(0,0))/kFusionBasePixelsX)-4.8f;
  if(int((sourceX+5.6f)/1.35f)!=column)continue;
  const int64_t total=int64_t(d->health)+z->mHelmHealth+z->mShieldHealth;
  if(!found||total>largest){largest=total;found=true;out={uid,d->instanceToken,z->mNetId};}
 }
 return true;
}
struct UltimateIceDoomCall41 {World world;int damage;};
bool UltimateIceDoomPortalReady41(Zombie*z,void*opaque)
{
 auto&a=*static_cast<UltimateIceDoomCall41*>(opaque);if(!a.world.Same()||!z)return false;
 const auto*s=ReadNativeSourcePortalEffect41(z);
 return s&&s->present?SourcePortalEffect41Valid(*s)&&std::isfinite(s->elapsed+float((std::max)(a.damage,108))):CanSetNativeSourcePortaled41(z,4.f);
}
void UltimateIceDoomPortalAfter41(Zombie*z,void*opaque)
{
 auto&a=*static_cast<UltimateIceDoomCall41*>(opaque);if(!a.world.Same()||!z||z->mDead)return;
 auto*s=EditNativeSourcePortalEffect41(z);
 // Actual180B14BF0 is signed Math.Max(int,int), despite the dump's generic
 // helper label. Modify Effect5.totalDuration, never its remaining duration.
 if(s&&s->present){s->elapsed+=float((std::max)(a.damage,108));return;}
 (void)SetNativeSourcePortaled41(z,4.f);
}
void UltimateIceDoomPoint41(Board*b,int column,int row,float&x,float&y)
{x=float(b->GetCellCenterX(column,row)-.3*kFusionBasePixelsX);y=float(b->GetPosYBasedOnRow(x,row)+50-.2*GetNativeFusionPixelsY(b));}
bool ExplodeUltimateIceDoom41(Plant*p,int column,int row)
{
 NativePlant41Key key;if(!p||!TryBindNativePlant41(p,key)||key.kind!=981||!key.board->IsValidGridCell(column,row)||!NativeSourceDamage41WorldSupported(key.board))return false;
 auto*d=GetNativePlantData(p);int stage=d->sourceAttributeCount41;
 int attack=0;if(stage<0||stage>2||!GetNativeSourceAttackDamage41(p,attack)||int64_t(attack)*(stage==2?30:stage?3:1)>(std::numeric_limits<int>::max)())return false;
 int shots=stage==2?8:stage?2:1;const int raw=attack*(stage?3:1);float x=0,y=0;UltimateIceDoomPoint41(key.board,column,row,x,y);
 World world(key.board);UltimateIceDoomCall41 call{world,raw};const NativeSourceBlastAfter41 after{UltimateIceDoomPortalReady41,UltimateIceDoomPortalAfter41,&call};
 if(!CanCreateNativeSourceConnectPortal41(key.board,5,shots,attack)||!CanApplyNativeSourceDoom41(key.board,x,y,column,row,true,false,raw,981,&after))return false;
 UltimateIceDoomTarget41 target;
 if(stage==2){
  // No old-version957 actor is an acceptable dropped-card closure.
  if(!FusionUsesSource41Plant(957)||!CanCreateNativeDroppedCard269(key.board,957,0)||!UltimateIceDoomSelect41(key.board,column,row,target))return false;
  if(auto*z=UltimateIceDoomTargetGet41(world,target))if(!CanSetNativeSourcePortaled41(z,30.f)||!CanApplyNativeSourceCharred315(z,raw*10,nullptr,981,false))return false;
 }
 // Source Explode's first operation is virtual Die0. Preserve the allocated
 // owner and reload its currentAttack after synchronous real death callbacks.
 p->Die(0);if(!world.Same())return true;p=UltimateIceDoomAllocated41(key);if(!p)return true;
 d=GetNativePlantData(p);if(!d||!NativePlantSourceAttack41Valid(*d)||d->sourceAttack41.policy!=SourcePlantAttack41Policy::DamageOnly)return true;
 stage=d->sourceAttributeCount41;attack=d->sourceAttack41.damage;if(stage<0||stage>2||attack<0||int64_t(attack)*(stage==2?30:stage?3:1)>(std::numeric_limits<int>::max)())return true;
 shots=stage==2?8:stage?2:1;
 call.damage=attack*(stage?3:1);
 if(!SetNativeSourceIceDoomFreeze41(key.board,stage==2?10.f:stage?3.f:1.f))return true;
 if(stage==2){
  // Selection occurs after Die. Re-read the genuine ordered list rather than
  // retaining the query-only preflight's winner across death callbacks.
  target={};if(!UltimateIceDoomSelect41(key.board,column,row,target))return true;
  if(auto*z=UltimateIceDoomTargetGet41(world,target)){
   (void)SetNativeSourcePortaled41(z,30.f);if(!world.Same())return true;
   if((z=UltimateIceDoomTargetGet41(world,target)))(void)ApplyNativeSourceCharred315(z,call.damage*10,981,false);
  }
  if(!world.Same())return true;p=UltimateIceDoomAllocated41(key);float rootX=0,rootY=0;if(!p||!RootPoint(p,rootX,rootY))return true;
  (void)CreateNativeDroppedCard269(key.board,957,0,rootX,rootY-.5f*float(GetNativeFusionPixelsY(key.board)),true);
 }
 if(!world.Same())return true;
 // Exact operands: iceDoom=false, effect0, existParticle=false, report981,
 // id25, pit=true. Board.iceDoomFreezeTime was set independently above.
 (void)ApplyNativeSourceDoom41(key.board,x,y,column,row,true,false,call.damage,981,&after);
 if(!world.Same())return true;p=UltimateIceDoomAllocated41(key);d=GetNativePlantData(p);if(!p||!d||!NativePlantSourceAttack41Valid(*d))return true;attack=d->sourceAttack41.damage;
 // Shared native Doom presentation honestly adapts the separate source
 // DoomType4 birth. Exact source PS11/flash visuals remain a cosmetic tail.
 const float sourceX=-4.8f+float(column)*1.35f;
 (void)CreateNativeSourceConnectPortal41(key.board,5,shots,sourceX,attack,&key);return true;
}
bool UltimateIceDoomAttribute41(const NativePlant41Key&key)
{auto*p=ResolveNativeAttributePlant41(key);return p?ExplodeUltimateIceDoom41(p,p->mPlantCol,p->mRow):true;}
bool InitializeUltimateIceDoom41(Plant*p)
{
 auto*d=GetNativePlantData(p);const int stage=d->sourceAttributeCount41;if(stage<0||stage>2)return false;
 d->sourceAttribute41={true,stage==2?10.f:0.f,-1.f,0.f,false,0};d->sourceFurnace41={};
 d->productionTicks=d->pendingProductionTicks=d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_NOTREADY;p->mDoSpecialCountdown=p->mStateCountdown=p->mShootingCounter=p->mLaunchCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateUltimateIceDoom41(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,UltimateIceDoomAttribute41);p=ResolveNativeAttributePlant41(key);if(!p)return true;
 auto*d=GetNativePlantData(p);if(d->batchMode!=5)return true;
 const float next=(std::min)(1.6666666f,d->shootSeconds+.01f*d->animationSpeed);d->shootSeconds=next;
 if(!d->batchShotCount&&next>=.6666667f){d->batchShotCount=1;LawnNet::NetPlaySourceSound284(key.app,39,.5f,1.f);}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;d=GetNativePlantData(p);
 if(next>=1.6666666f)(void)ExplodeUltimateIceDoom41(p,d->batchBagCount,d->batchRageTicks);return true;
}
}
bool IsNativeSourceUltimateIceDoom41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==981&&FusionUsesSource41Plant(981);}
bool CanSelectNativeSourceUltimateIceDoom41(const Plant*p)
{return p&&!p->mDead&&p->mIsOnBoard&&IsNativeSourceUltimateIceDoom41(p);}
bool CommitNativeSourceUltimateIceDoomTarget41(Plant*p,int boardX,int boardY)
{
 if(!CanSelectNativeSourceUltimateIceDoom41(p)||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 auto*b=p->mBoard;const int column=b->PixelToGridX(boardX,boardY),row=b->PixelToGridY(boardX,boardY);if(!b->IsValidGridCell(column,row)||!LawnNet::NetSourceSound284Ready(p->mApp,95)||!LawnNet::NetSourceSound284Ready(p->mApp,39))return false;
 auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,0.f,next))return false;*c=next;
 auto*d=GetNativePlantData(p);
 // Only idle has a portal transition. A second trigger during portal updates
 // the target but has no transition that could restart its existing clip.
 if(d->batchMode!=5){d->batchMode=5;d->shootSeconds=0;d->batchShotCount=0;}
 d->batchBagCount=uint16_t(column);d->batchRageTicks=uint16_t(row);LawnNet::NetPlaySourceSound284(p->mApp,95,.5f,1.f);return true;
}
bool CanFeedNativeSourceUltimateIceDoom41(const Plant*p,uint16_t incoming)
{const auto*d=GetNativePlantData(p);return incoming==11&&CanSelectNativeSourceUltimateIceDoom41(p)&&d&&d->sourceAttributeCount41<2;}
bool FeedNativeSourceUltimateIceDoom41(Plant*p,uint16_t incoming)
{
 if(!CanFeedNativeSourceUltimateIceDoom41(p,incoming)||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 auto*d=GetNativePlantData(p);if(d->sourceAttributeCount41==1){auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,10.f,next))return false;*c=next;}
 ++d->sourceAttributeCount41;return true;
}
