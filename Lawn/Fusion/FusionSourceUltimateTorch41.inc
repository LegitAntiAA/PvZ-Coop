namespace UltimateTorch41Native {
bool World(const NativePlant41Key&key){const auto*c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
Plant*Owner(const NativePlant41Key&key,bool live=true){if(!World(key))return nullptr;auto*p=key.board->mPlants.DataArrayTryToGet(key.fullUid);const auto*d=GetNativePlantData(p);return p&&d&&(!live||!p->mDead)&&d->instanceToken==key.instanceToken&&d->kind==key.kind?p:nullptr;}
bool Host(Plant*p){return p&&p->mApp&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourceDamage41WorldSupported(p->mBoard);}
bool Attribute(const NativePlant41Key&key){
 auto*p=Owner(key);if(!p)return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;y-=.7f*float(GetNativeFusionPixelsY(key.board));
 int raw=GetNativePlantData(p)->sourceAttack41.damage;const int row=p->mRow;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 std::vector<NativePoisonRecipient41>targets;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||std::abs(z->mRow-row)>1||!SourceTorchFumeInLand41(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled)||!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i)poly[i]={(poly[i].x-x)/px,(poly[i].y-y)/py};if(!TryMiasmaCirclePolygon41(0,0,2,{poly.data(),n},hit)||!hit)continue;
  NativePoisonRecipient41 target;if(CaptureNativePoisonRecipient41(z,target))targets.push_back(target);
 }
 int particles=3;
 for(const auto&ref:targets){if(!World(key))return true;if(auto*current=Owner(key,false))raw=GetNativePlantData(current)->sourceAttack41.damage;auto*z=ResolveNativePoisonRecipient41(ref);if(!z)continue;
  (void)ApplyNativeSourceTypedDamage41(z,1,raw/6,key.kind,false);if(!World(key))return true;
  (void)WarmNativeSourceZombieAllocated41(ref);if(!World(key))return true;
  if(particles-->=0){z=ResolveNativePoisonRecipient41(ref);float zx=0,zy=0;bool active=false;
   if(z&&QueryNativeSourceZombieColCenter41(z,zx,zy,active))(void)SpawnNativeSourceEffect269(key.board,63,zx,zy,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,z->mRow,0),true);
   LawnNet::NetPlaySourceSound284(key.app,61,.5f,1.f);
  }
 }
 if(auto*current=Owner(key,false)){SourceAttributeClock41 next;auto*d=GetNativePlantData(current);if(!TryAssignSourceAttributeCountdown41(d->sourceAttribute41,3,next))return false;d->sourceAttribute41=next;}return true;
}
bool Summon(const NativePlant41Key&key){
 auto*p=Owner(key,false);if(!p)return false;const int row=p->mRow,start=p->mPlantCol+1;const uint16_t child=key.kind==948?1198:1054;
 for(int col=start;col<key.board->GetColumnCount();++col){
  // The accepted native source world binds its actual grid water/roof to
  // BoxType1/3; ordinary Plant.level is0. Travel/Upgrade branches stay closed.
  if(!(p=Owner(key,false)))return false;Plant*base=nullptr;
  if(key.board->IsPoolSquare(col,row))(void)TryCreateNativeSourceSetPlant41(key.board,col,row,12,base,true);
  else if(key.board->StageHasRoof())(void)TryCreateNativeSourceSetPlant41(key.board,col,row,27,base,true);
  if(!World(key))return false;Plant*born=nullptr;const auto result=TryCreateNativeSourceSetPlant41(key.board,col,row,child,born,true);
  if(!World(key))return false;if(result==NativeSourceExistingPlacement41Result::Unavailable)return false;
  if(born){return true;} // Actual CreateParticle11 at born.axis+Y.5 is a separately deferred cosmetic tail.
 }return false;
}
void Count(const NativePlant41Key&key,int amount){auto*p=Owner(key,false);if(!p)return;auto*d=GetNativePlantData(p);d->batchShotCount+=uint32_t(amount);
 if(d->batchShotCount>uint32_t(d->sourceAttributeCount41)){d->batchShotCount=0;(void)Summon(key);}
}
}
bool IsNativeSourceUltimateTorch41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&SourceUltimateTorch41Kind(d->kind)&&FusionUsesSource41Plant(d->kind);}
bool InitializeNativeSourceUltimateTorch41(Plant*p){
 using namespace UltimateTorch41Native;if(!IsNativeSourceUltimateTorch41(p)||!Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttribute41.ready)return true;
 if(!EnsureNativeSourceEffect269(p->mBoard,63)||!LawnNet::NetSourceSound284Ready(p->mApp,61))return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f); // Zero attack/production intervals consume neither countdown draw.
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);SourceAttributeClock41 clock=d->sourceAttribute41;clock.ready=true;
 if(!TryAssignSourceAttributeCountdown41(clock,3,clock))return false;d->sourceAttribute41=clock;d->sourceAttributeCount41=d->kind==948?120:60;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceUltimateTorch41(Plant*p){
 using namespace UltimateTorch41Native;if(!IsNativeSourceUltimateTorch41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){(void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=Owner(key);if(!p)return true;GetNativePlantData(p)->idleSeconds+=.01f;}
 if(key.board->mMainCounter&1)return true;const auto previous=GetNativeContext(key.board)->sourceUltimateTorchContacts41[key.fullUid];std::vector<uint32_t>touching,entered;Projectile*q=nullptr;
 while(key.board->IterateProjectiles(q)){const auto*s=GetNativeProjectileData(q);if(!q->mDead&&!q->mNetGhost&&s&&s->sourceRevision41&&Pudding218Native41::Touches(p,q)){
  const auto uid=key.board->mProjectiles.DataArrayGetID(q);touching.push_back(uid);if(std::find(previous.begin(),previous.end(),uid)==previous.end())entered.push_back(uid);}}
 GetNativeContext(key.board)->sourceUltimateTorchContacts41[key.fullUid]=std::move(touching);
 for(auto uid:entered){p=Owner(key);if(!p)return true;q=key.board->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeProjectileData(q);const auto*d=GetNativePlantData(p);
  if(!q||q->mDead||!s||!s->sourceRevision41||s->isZombieBullet||(s->lastTorchId==p->mNetId&&s->lastTorchToken==key.instanceToken)||!CanAttractNativeSourceBullet41(q))continue;
  const auto way=s->sourceMovingWay41;if(way!=3&&way!=5&&way!=12&&way!=16&&q->mRow!=p->mRow)continue;
  (void)NativeSourceUltimateTorchContact41(p,q);
 }return true;
}
void RemoveNativeSourceUltimateTorch41(Plant*p){if(!IsNativeSourceUltimateTorch41(p)||!p->mBoard)return;if(auto*c=GetNativeContext(p->mBoard))c->sourceUltimateTorchContacts41.erase(p->mBoard->mPlants.DataArrayGetID(p));}
void NativeSourceUltimateTorchConversionCommitted41(Plant*p){NativePlant41Key key;if(IsNativeSourceUltimateTorch41(p)&&TryBindNativePlant41(p,key))UltimateTorch41Native::Count(key,1);}
bool NativeSourceUltimateTorchContact41(Plant*p,Projectile*q){
 using namespace UltimateTorch41Native;NativePlant41Key key;const auto*plant=GetNativePlantData(p);const auto*data=GetNativeProjectileData(q);if(!plant||!data||!TryBindNativePlant41(p,key))return false;
 if(key.kind==902){const uint16_t converted=SourceSquashDoomOutput41(data->kind);if(converted){if(!EmitNativeSourceUltimateTorchConversion41(p,q,converted,data->damage))return false;if(World(key))Count(key,3);return true;}bool counted=false;return TryConvertNativeTorchProjectile(p,q,902,counted);} // Existing dictionary debt is explicit; shared aura/count/Die is genuine.
 if(key.kind!=948)return false;const auto input=*data;
 if(SourceBulletHitPlantClass41(input.kind)==SourceBulletHitPlant41::Star){
  if(input.kind==144||input.kind==146||input.kind==147||input.kind==190||input.kind==254||input.kind==255)return false;
  const int raw=std::bit_cast<int32_t>(uint32_t(input.damage)*2u);if(!ConvertNativeSourceUltimateTorchStar41(p,q,SourceUltimateStarTorch948Star41(input.kind),raw))return false;
  if(World(key))Count(key,1);return true;
 }
 const uint16_t source=input.kind==0&&input.fireState?uint16_t(24+input.fireState):input.kind;
 const auto*tuple=FindSourceUltimateStarTorch948Tuple41(source);if(!tuple)return false;
 const int addition=tuple->fixed?tuple->fixed:std::bit_cast<int32_t>(uint32_t(input.damage)*uint32_t(tuple->multiplier));
 const int raw=std::bit_cast<int32_t>(uint32_t(input.damage)+uint32_t(addition));
 if(!EmitNativeSourceUltimateTorchConversion41(p,q,tuple->output,raw))return false;
 if(World(key))Count(key,tuple->count);return true;
}
bool NativeSourceUltimateTorchDie41(Plant*p){if(!IsNativeSourceUltimateTorch41(p))return false;const auto*d=GetNativePlantData(p);if(!p->mApp||p->mApp->NetIsClient()||p->mNetGhost||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 const int raw=d->sourceAttack41.damage,kind=d->kind,row=p->mRow;(void)ApplyNativeSourceFireLine363(p->mBoard,row,false,kind,raw,false);return true;}
