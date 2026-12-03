// Included in LawnFusion by the existing native Pot module.
namespace {
bool PotBuffWorld41(Board*b)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourcePlantDamage41WorldSupported(b))return false;
 const auto*c=GetNativeContext(b);const auto*t=GetNativeTravelBuff369(b);
 // The admitted ordinary raw0 branch has boardTag.isTravel=false and no
 // TravelAdvanced37; DragonPot.Start's optional PierdUpdate is not started.
 return c&&!c->adventureTeardown&&c->sourceCampaign41Enabled&&FusionCampaign41OrdinaryActorMode(c->sourceCampaign41Key.mode)&&t&&!t->advanced&&!t->ultimate;
}
Plant* PotBuffOwner41(const NativePlant41Key& key)
{
 NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))return nullptr;
 return key.board->mPlants.DataArrayTryToGet(key.fullUid); // Source delegate may retain a retired but allocated owner.
}
std::vector<NativePlant41Key> PotBuffCell41(const NativePlant41Key& owner)
{
 std::vector<NativePlant41Key> refs;auto*p=PotBuffOwner41(owner);if(!p)return refs;
 const int col=p->mPlantCol,row=p->mRow;Plant*q=nullptr;
 while(owner.board->IteratePlants(q))if(!q->mDead&&q->mIsOnBoard&&q->mPlantCol==col&&q->mRow==row){
  NativePlant41Key ref;if(TryBindNativePlant41(q,ref))refs.push_back(ref);}
 return refs;
}
SourcePotAuraRecipient41 PotAuraRef41(const NativePlant41Key& key)
{const auto*p=ResolveNativeAttributePlant41(key);return {key.fullUid,key.instanceToken,key.kind,p?p->mNetId:uint16_t(0)};}
Plant* PotAuraResolve41(const NativePlant41Key& owner,const SourcePotAuraRecipient41& ref)
{
 if(!PotBuffOwner41(owner))return nullptr;
 auto*q=owner.board->mPlants.DataArrayTryToGet(ref.uid);const auto*d=GetNativePlantData(q);
 return q&&!q->mDead&&q->mNetId==ref.netId&&d&&d->kind==ref.kind&&d->instanceToken==ref.token?q:nullptr;
}
void DragonPotDamage41(const NativePlant41Key& owner)
{
 auto*p=PotBuffOwner41(owner);if(!p)return;
 const auto previous=GetNativePlantData(p)->sourcePotExtra41.dragonRecipients;
 for(const auto& ref:previous){auto*q=PotAuraResolve41(owner,ref);if(q)(void)ModifyNativeSourcePlantDamage41(q,58,0.f,false);}
 p=PotBuffOwner41(owner);if(!p)return;
 GetNativePlantData(p)->sourcePotExtra41.dragonRecipients.clear();
 for(const auto& ref:PotBuffCell41(owner)){
  if(!PotBuffOwner41(owner))return;auto*q=ResolveNativeAttributePlant41(ref);if(!q)continue;
  const float value=SourcePotBuff41Combined1179(ref.kind)?.6f:
   (SourcePotBuff41Combined16(ref.kind)||SourcePotBuff41Combined2(ref.kind))?.3f:0.f;
  if(value==0)continue;
  if(!ModifyNativeSourcePlantDamage41(q,58,value,false))continue;
  p=PotBuffOwner41(owner);if(!p)return;
  auto& recipients=GetNativePlantData(p)->sourcePotExtra41.dragonRecipients;
  if(std::none_of(recipients.begin(),recipients.end(),[&](const auto& e){return e.uid==ref.fullUid&&e.token==ref.instanceToken;}))
   recipients.push_back(PotAuraRef41(ref));
 }
}
void ThreePotDamage41(const NativePlant41Key& owner)
{
 auto*p=PotBuffOwner41(owner);if(!p)return;
 const auto previous=GetNativePlantData(p)->sourcePotExtra41.threeRecipients;
 for(const auto& ref:previous){auto*q=PotAuraResolve41(owner,ref);if(q)(void)ModifyNativeSourcePlantDamage41(q,56,0.f,false);}
 p=PotBuffOwner41(owner);if(!p)return;GetNativePlantData(p)->sourcePotExtra41.threeRecipients.clear();
 // Actual Combined14 includes descendants plus base14 (it has no ancestors).
 for(const auto& ref:PotBuffCell41(owner)){
  if(ref.kind!=14&&!SourcePotBuff41CanMix14(ref.kind))continue;
  if(!PotBuffOwner41(owner))return;auto*q=ResolveNativeAttributePlant41(ref);if(!q)continue;
  if(!ModifyNativeSourcePlantDamage41(q,56,.2f,false))continue;
  p=PotBuffOwner41(owner);if(!p)return;
  GetNativePlantData(p)->sourcePotExtra41.threeRecipients.push_back(PotAuraRef41(ref));
 }
}

}
bool InitializeNativeSourcePotBuff41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||(d->kind!=1442&&d->kind!=1474&&d->kind!=5005)||!FusionUsesSource41Plant(d->kind)||!Host(p)||!PotBuffWorld41(p->mBoard))return false;
 auto& state=GetNativePlantData(p)->sourcePotExtra41;state.fireCooldown=state.dragonRecoveryCooldown=0;
 state.dragonDamageCountdown=d->kind==5005?1.f:0.f;state.dragonRecipients.clear();
 state.threeDamageCountdown=0;state.threeRecipients.clear();return true;
}
bool CanApplyNativeSourcePotFire41(Plant*p)
{
 const auto*d=GetNativePlantData(p);return d&&(d->kind==1474||d->kind==5005)&&FusionUsesSource41Plant(d->kind)&&!p->mNetGhost&&PotBuffWorld41(p->mBoard);
}
bool ApplyNativeSourcePotFire41(Plant*p)
{
 if(!CanApplyNativeSourcePotFire41(p))return false;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 auto*d=GetNativePlantData(p);if(d->sourcePotExtra41.fireCooldown>0)return true;
 // Source stores .2 before JalaPot's isTravel return and before Get1x1Plants.
 d->sourcePotExtra41.fireCooldown=.2f;
 for(const auto& ref:PotBuffCell41(owner)){
  if(!PotBuffOwner41(owner))return true;auto*q=ResolveNativeAttributePlant41(ref);uint32_t tags=0;
  if(!q||!TryGetNativeSourcePlantTags41(q,tags)||(tags&Source41Generated::Tag41_flyingPlant)||!SourcePotBuff41CanMix16(ref.kind))continue;
  if(owner.kind==1474){
   if(!SourcePotBuff41Shooter(ref.kind))continue;
   (void)RecoverNativeSourcePlantTyped41(q,20,0);
   if(!PotBuffOwner41(owner))return true;q=ResolveNativeAttributePlant41(ref);
   if(q)(void)AddNativeSourcePotSpeedLease41(q,.5f);
  }else{
   if(ref.kind==927||ref.kind==946)continue;
   if(SourcePotBuff41CanMix0(ref.kind)||SourcePotBuff41CanMix14(ref.kind))(void)AddNativeSourcePotSpeedLease41(q,.05f);
   p=PotBuffOwner41(owner);if(!p)return true;q=ResolveNativeAttributePlant41(ref);
   if(q)(void)RecoverNativeSourcePlantTyped41(q,p->mPlantMaxHealth/3,0);
  }
 }
 return true;
}
bool ApplyNativeSourceDragonPotRecovery41(Plant*p,bool /*real*/)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=5005||!CanApplyNativeSourcePotFire41(p))return false;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return false;
 if(d->sourcePotExtra41.dragonRecoveryCooldown>0)return true;
 GetNativePlantData(p)->sourcePotExtra41.dragonRecoveryCooldown=.2f;
 for(const auto& ref:PotBuffCell41(owner)){
  if(!PotBuffOwner41(owner))return true;auto*q=ResolveNativeAttributePlant41(ref);uint32_t tags=0;
  if(!q||!TryGetNativeSourcePlantTags41(q,tags)||(tags&Source41Generated::Tag41_flyingPlant)||
     !SourcePotBuff41CanMix2(ref.kind)||ref.kind==903)continue;
  if(SourcePotBuff41CanMix0(ref.kind)||SourcePotBuff41CanMix14(ref.kind))(void)AddNativeSourcePotSpeedLease41(q,.1f);
  p=PotBuffOwner41(owner);if(!p)return true;q=ResolveNativeAttributePlant41(ref);
  if(q)(void)RecoverNativeSourcePlantTyped41(q,p->mPlantMaxHealth/3,0);
 }
 return true;
}
void UpdateNativeSourcePotBuffs41(Board*b)
{
 if(!PotBuffWorld41(b)||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return;
 float effectiveSpeed=1.f;
#ifdef _REPLANTED_SPEED_CONTROL
 if(b->mAllowSpeedMod&&!b->mLevelAwardSpawned&&b->mApp->mGameScene==SCENE_PLAYING)
  effectiveSpeed=b->GetSpeedValue(b->mSpeedMod);
#endif
 // Existing host100Hz source-time step; Board's actual Q/E update-frequency
 // factor projects unscaledDelta. No second clock or QPC/wall timer.
 const float sourceDelta=.01f,unscaledDelta=sourceDelta/effectiveSpeed;
 std::vector<NativePlant41Key> plants;Plant*p=nullptr;
 while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);NativePlant41Key ref;
  if(d&&FusionUsesSource41Plant(d->kind)&&TryBindNativePlant41(p,ref))plants.push_back(ref);}
 for(const auto& ref:plants){
  p=ResolveNativeAttributePlant41(ref);if(!p)continue;auto*d=GetNativePlantData(p);
  if(!d->sourceAttack41.potSpeed41.empty()){
   auto next=d->sourceAttack41;if(TryStepSourcePotSpeedLeases41(next,sourceDelta,b->mMainCounter))d->sourceAttack41=std::move(next);
  }
  auto& state=d->sourcePotExtra41;
  if(ref.kind==1442){
   if(!(b->mMainCounter&1)&&!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished&&p->mOnBungeeState==PlantOnBungeeState::NOT_ON_BUNGEE){
    state.threeDamageCountdown-=.02f;
    if(state.threeDamageCountdown<=0){state.threeDamageCountdown=1.f;ThreePotDamage41(ref);}
   }
  }
  else if(ref.kind==1474){if(state.fireCooldown>0)state.fireCooldown-=sourceDelta;}
  else if(ref.kind==5005){
   // OnUpdate is independent of Plant.Active; unscaled aura runs before scaled cooldowns.
   state.dragonDamageCountdown-=unscaledDelta;
   if(state.dragonDamageCountdown<=0){state.dragonDamageCountdown=1;DragonPotDamage41(ref);}
   p=ResolveNativeAttributePlant41(ref);if(!p)continue;auto& current=GetNativePlantData(p)->sourcePotExtra41;
   if(current.fireCooldown>0)current.fireCooldown-=sourceDelta;
   if(current.dragonRecoveryCooldown>0)current.dragonRecoveryCooldown-=sourceDelta;
  }
 }
}
void NativeSourceDragonPotDeath41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=5005||!FusionUsesSource41Plant(5005)||!PotBuffWorld41(p->mBoard)||reason!=7)return;
 float x=0,y=0;if(CanCreateNativeDroppedCard269(p->mBoard,979,0)&&GetNativeSourcePlantNodePoint(p,"",x,y))
  (void)CreateNativeDroppedCard269(p->mBoard,979,0,x,y,true);
 // Actual DragonPot.Die has no key58 cleanup. Its old recipients retain the
 // last contribution; independent speed waiters belong to each recipient.
}
bool CanApplyNativeSourcePotFireRow41(Board*b,int row)
{
 if(!b||row<0||row>=GetNativeFusionRowCount(b))return false;Plant*p=nullptr;
 while(b->IteratePlants(p)){
  const auto*d=GetNativePlantData(p);if(!d||p->mDead||p->mRow!=row)continue;
  if(FusionUsesSource41Plant(d->kind)&&SourceWallNut41JalaKind(d->kind)){
   if(!CanInfluenceNativeSourceWallNutByFire41(p))return false;continue;
  }
  if(d->kind!=1474&&d->kind!=5005)continue;
  if(!CanApplyNativeSourcePotFire41(p))return false;
 }
 return true;
}
void ApplyNativeSourcePotFireRow41(Board*b,int row)
{
 if(!CanApplyNativeSourcePotFireRow41(b,row))return;
 for(int col=0;col<b->GetColumnCount();++col){
  std::vector<NativePlant41Key> refs;Plant*p=nullptr;
  while(b->IteratePlants(p)){
   const auto*d=GetNativePlantData(p);NativePlant41Key ref;
   if(d&&!p->mDead&&p->mRow==row&&p->mPlantCol==col&&(d->kind==1474||d->kind==5005||((d->kind==958||d->kind==996||SourceWallNut41JalaKind(d->kind))&&FusionUsesSource41Plant(d->kind)))&&TryBindNativePlant41(p,ref))refs.push_back(ref);
  }
  for(const auto& ref:refs){p=PotBuffOwner41(ref);if(p){if(SourceWallNut41JalaKind(ref.kind))(void)InfluenceNativeSourceWallNutByFire41(p);else if(ref.kind==958)(void)ChargeNativeSourceUltimateCattail958_41(p,60);else if(ref.kind==996)(void)ChargeNativeSourceFireSea996_41(p,60);else (void)ApplyNativeSourcePotFire41(p);}}
 }
}

void RemoveNativeSourceThreePot41(Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1442||!FusionUsesSource41Plant(1442)||!PotBuffWorld41(p->mBoard))return;
 NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return;
 const auto previous=d->sourcePotExtra41.threeRecipients;
 for(const auto& ref:previous){auto*q=PotAuraResolve41(owner,ref);if(q)(void)ModifyNativeSourcePlantDamage41(q,56,0.f,false);}
 p=PotBuffOwner41(owner);if(p)GetNativePlantData(p)->sourcePotExtra41.threeRecipients.clear();
}
