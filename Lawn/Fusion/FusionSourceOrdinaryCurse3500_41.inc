namespace CurseOrdinary3500Native41 {
bool Host(Plant*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mNetGhost&&!p->mApp->NetIsClient()&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool SameWorld(const NativePlant41Key&key){if(!key.app||key.app->mBoard!=key.board||GetNativeContextLifetimeSerial41(key.board)!=key.lifetimeSerial)return false;const auto*c=GetNativeContext(key.board);return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
thread_local std::vector<NativePlant41Key> forwarding;
struct ForwardScope {explicit ForwardScope(const NativePlant41Key&key){forwarding.push_back(key);}~ForwardScope(){forwarding.pop_back();}};
}
bool IsNativeSourceOrdinaryCurse3500_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceOrdinaryCurse3500Kind41(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSourceOrdinaryCurse3500_41(Plant*p){
 if(!IsNativeSourceOrdinaryCurse3500_41(p)||!CurseOrdinary3500Native41::Host(p)||!FusionUsesSource41Plant(256)||!EnsureNativePlantVisuals(p->mBoard,256)||!EnsureNativeSourceEffect269(p->mBoard,11))return false;
 auto*d=GetNativePlantData(p);SourcePlantAttack41State s;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,0,0,0,s))return false;d->sourceAttack41=std::move(s);
 d->sourceCurseStartPending3500_41=true;d->sourceAttributeCount41=0;d->sourceAttribute41={true,d->kind==3501?25.f:0.f,-1,0,false,0};
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=d->batchMode=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool StartNativeSourceOrdinaryCurse3500_41(Plant*p){
 if(!IsNativeSourceOrdinaryCurse3500_41(p)||!CurseOrdinary3500Native41::Host(p)||p->mDead)return true;auto*d=GetNativePlantData(p);if(!d->sourceCurseStartPending3500_41)return true;
 if(p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!FusionUsesSource41Plant(256))return false;const int col=p->mPlantCol,row=p->mRow;
 // Source3500/3501/3502 Start bodies are identical after base Plant.Start:
 // ordinary Board.isCurseStar260=false AND isEveStarted247=false. Retire the
 // actual actor FIRST, then SetPlant256 withEffect=true/isFreeSet=true.
 // Their own DieEvent special branches are all gated by isCurseStar.
 d->sourceCurseStartPending3500_41=false;p->Die(0);if(!CurseOrdinary3500Native41::SameWorld(key))return false;
 Plant*result=nullptr;(void)TryCreateNativeSourceSetPlant41(key.board,col,row,256,result,true);return false;
}
bool TryNativeSourceCursePumpkin3502Damage41(Plant*p,int raw,int type,Zombie*maker){
 if(!IsNativeSourceOrdinaryCurse3500_41(p)||GetNativePlantData(p)->kind!=3502)return false;
 if(!CurseOrdinary3500Native41::Host(p)||p->mDead)return true;NativePlant41Key owner;if(!TryBindNativePlant41(p,owner))return true;
 // The original forwards to the FIRST other entry, not every occupant. A
 // cyclic exceptional source list must not overflow the native process stack.
 for(const auto&key:CurseOrdinary3500Native41::forwarding)if(key.board==owner.board&&key.lifetimeSerial==owner.lifetimeSerial&&key.fullUid==owner.fullUid&&key.instanceToken==owner.instanceToken)return true;
 CurseOrdinary3500Native41::ForwardScope scope(owner);std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,p->mPlantCol,p->mRow,cell))return true;
 for(const auto&key:cell){if(key.fullUid==owner.fullUid&&key.instanceToken==owner.instanceToken)continue;auto*q=ResolveNativeAttributePlant41(key);if(!q)continue;
  if(maker)ApplyNativeSourcePlantDamage(q,raw,type,maker);else ApplyNativeSourcePlantDamage(q,raw,type);return true;
 }return true;
}
