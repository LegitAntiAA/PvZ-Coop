// DiamondImitater5277B0/528440, inherited Imitater529260/5437D0.
namespace DiamondImitater227Native41 {
struct World {
 LawnApp* app;Board* board;uint64_t serial;uint32_t epoch;
 explicit World(Board*b):app(b?b->mApp:nullptr),board(b),serial(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)?GetNativeContext(b)->epoch:0){}
 bool Same()const{if(!app||app->mBoard!=board||!serial||GetNativeContextLifetimeSerial41(board)!=serial)return false;const auto*c=GetNativeContext(board);return c&&c->epoch==epoch&&!c->adventureTeardown;}
};
bool Host(Board*b){return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&GetNativeContext(b)&&NativeSourceDamage41WorldSupported(b);}
struct Origin {World world;int col,row,order;float x,y,sourceX,ground;explicit Origin(Plant*p):world(p->mBoard),col(p->mPlantCol),row(p->mRow),order(p->mRenderOrder),x(0),y(0),sourceX(0),ground(float(p->mBoard->GridToPixelY(col,row)+50)){};};
bool Capture(Plant*p,Origin&o){NativePlant41Key key;float sy=0;return TryBindNativePlant41(p,key)&&GetNativeSourcePlantNodePoint(p,"",o.x,o.y)&&NativeBoardPointToSource313(p->mBoard,o.row,o.ground,o.x,o.y,o.sourceX,sy);}
bool Water(uint16_t kind){const auto*p=FindSourceSetPlantProfile41(kind);return p&&(p->categories&((1u<<7)|(1u<<8)|(1u<<9)));}
bool UltimatePool(Board*b,std::vector<uint16_t>&pool){if(!CaptureNativeSourceAllPlantTypes41(b,pool))return false;std::erase_if(pool,[](auto k){return !SourceIsUltiPlant41(k)||Water(k);});return !pool.empty();}
bool Circle(const Origin&o,std::span<const MiasmaPoint41>boardPoints,bool&touches){
 std::vector<MiasmaPoint41>source;source.reserve(boardPoints.size());const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(o.world.board));
 for(const auto&p:boardPoints)source.push_back({(p.x-o.x)/px,(o.y-.5f*py-p.y)/py});
 return TryMiasmaCirclePolygon41(0,0,2,source,touches);
}
bool DiamondVictims(const Origin&o,std::vector<NativePoisonRecipient41>&out){
 auto*b=o.world.board;auto*c=GetNativeContext(b);if(!c||!c->zombieVisuals)return false;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(b,order))return false;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  // Metadata1834CA950 is TryGetComponent<DiamondRandomZombie>, NOT Zombie.
  if(!z||z->mDead||!d||d->kind!=215||z->mMindControlled||std::abs(z->mRow-o.row)>=2)continue;
  std::array<MiasmaPoint41,8>polygon{};uint8_t count=0;bool enabled=false,touch=false;
  if(!c->zombieVisuals->MiasmaRootCollider41(z,polygon,count,enabled,true))return false;
  if(enabled&&(!Circle(o,std::span<const MiasmaPoint41>(polygon.data(),count),touch)))return false;
  if(touch){NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;out.push_back(key);}
 }
 return true;
}
bool PlantVictims(const Origin&o,const Plant*retiring,std::vector<NativePlant41Key>&out){
 std::vector<NativePlant41Key>order;if(!CaptureNativeSourcePlantListOrder41(o.world.board,order,false))return false;
 for(const auto&key:order){auto*p=ResolveNativeAttributePlant41(key);if(!p||p==retiring||std::abs(p->mRow-o.row)>=2||!NativeSourcePlantColliderEnabled(p))continue;
  std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(p,boxes))return false;
  for(const auto&box:boxes){std::array<MiasmaPoint41,4>points{};for(size_t i=0;i<4;++i)points[i]={box.corners[i][0],box.corners[i][1]};bool touch=false;
   if(!Circle(o,points,touch))return false;if(!touch)continue;
   // Collider2D.contactCaptureLayers.value !=0 is an actual source filter.
   if(!box.contactCaptureKnown)return false;if(!box.contactCaptureLayers)continue;
   out.push_back(key); // Preserve multiple root colliders and their callbacks.
  }
 }
 return true;
}
bool FireRows(const Origin&o,std::vector<std::array<float,3>>&out){
 auto*b=o.world.board;for(int row=0;row<GetNativeFusionRowCount(b);++row){if(b->mPlantRow[row]==PLANTROW_POOL)continue;
  const float x=float(b->GetCellCenterX(0,row)),y=float(b->GridToPixelY(0,row)+50);
  if(!CanCreateNativeSourceDiamondFireBall227_41(b,row,x,y))return false;out.push_back({float(row),x,y});
 }
 return b->mProjectiles.mBlock&&b->mProjectiles.mSize+out.size()*2<=b->mProjectiles.mMaxSize;
}
bool Ready(Plant*p){
 if(!IsNativeSourceDiamondImitater227_41(p)||!Host(p->mBoard))return false;Origin o(p);if(!Capture(p,o))return false;auto*b=o.world.board;
 // Close every actual outcome BEFORE Die2/first RNG; no filtered pool, reroll,
 // substituted card or SourceNull is used to conceal an unavailable actor.
 if(!EnsureNativeSourceEffect269(b,11)||!CanCreateNativeSourceFreeSet41(b,256)||!CanOpenNativeSourcePresent256At41(b,o.col,o.row,p)||!NativeSourceSunCoinCanFit41(b,8,false))return false;
 const uint16_t roots[]={110,215};if(!EnsureNativeSourceZombieClosure280(b,roots)||!CanAllocateNativeSourceZombieBatch280(b,roots))return false;
 std::vector<uint16_t>pool;if(!UltimatePool(b,pool))return false;for(auto kind:pool)if(!CanCreateNativeSourceFreeSet41(b,kind))return false;
 std::vector<std::array<float,3>>rows;if(!FireRows(o,rows))return false;
 std::vector<NativePoisonRecipient41>zombies;if(!DiamondVictims(o,zombies))return false;
 std::vector<uint32_t>uids;for(const auto&key:zombies)uids.push_back(key.localUID);if(!CanRetireNativeSourceZombieBatch313(b,uids,2))return false;
 std::vector<NativePlant41Key>plants;if(!PlantVictims(o,p,plants))return false;
 for(uint16_t sound:{uint16_t(0),uint16_t(1),uint16_t(2)})if(!LawnNet::NetSourceSound284Ready(b->mApp,sound))return false;
 return true;
}
bool RandomZombie(const Origin&o,uint16_t kind,bool leader,bool buff){
 auto*b=o.world.board;NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=o.row;request.positioned=true;request.shadowX=o.sourceX;request.withEffect=false;
 auto*z=SpawnNativeSourceZombie(b,request);if(!o.world.Same())return true;if(!z)return false;
 NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;
 if(kind==215&&!SetNativeSourceDiamondRandomLeader41(z,leader))return false;
 if(buff&&!SetNativeSourceRandomBuff41(z,true))return false;
 // This is the actual first armor field, not total HP, second armor, stage,
 // Caltrop or an invented immediate random-zombie replacement.
 z->mHelmHealth=1;
 if(!CanApplyNativeSourceTypedDamage41(z,0,1,-1,false))return false;
 z=ResolveNativePoisonRecipient41(key);return !z||ApplyNativeSourceTypedDamage41(z,0,1,-1,false);
}
bool FireBall(const Origin&o){std::vector<std::array<float,3>>rows;if(!FireRows(o,rows))return false;for(const auto&r:rows){if(!o.world.Same())return true;if(!CreateNativeSourceDiamondFireBall227_41(o.world.board,int(r[0]),r[1],r[2]))return false;}return true;}
bool Effect(const Origin&o,int chosen){
 if(chosen==0)return RandomZombie(o,215,false,true); // buff697 write; ordinary isSuperRandom remains false.
 if(chosen==1){
  auto*b=o.world.board;const float x=float(b->GetCellCenterX(o.col,o.row)),y=o.ground-float(GetNativeFusionPixelsY(b));
  for(int i=0;i<8;++i){if(!o.world.Same())return true;const bool sourceNull=NativeSourceSetCoinSunNull41(b,false);auto*coin=CreateNativeSourceSunItemAt41(b,0,x,y,0,false);if(!o.world.Same())return true;if(!coin&&!sourceNull)return false;}return true;
 }
 if(chosen==2)return FireBall(o);
 if(chosen==3){std::vector<NativePoisonRecipient41>targets;if(!DiamondVictims(o,targets))return false;for(const auto&key:targets){if(!o.world.Same())return true;auto*z=ResolveNativePoisonRecipient41(key);if(z&&!z->mDead&&!RetireNativeSourceZombie313(z,2))return false;}return true;}
 if(chosen==4){std::vector<NativePlant41Key>targets;if(!PlantVictims(o,nullptr,targets))return false;
  for(const auto&key:targets){if(!o.world.Same())return true;auto*p=ResolveNativeAttributePlant41(key);if(!p)continue;
   float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;const int row=p->mRow;
   const auto sound=uint16_t(RandRangeInt(0,2));if(!LawnNet::NetPlaySourceSound284(o.world.app,sound,.5f,1))return false;if(!o.world.Same())return true;
   p=ResolveNativeAttributePlant41(key);if(!p)continue;ApplyNativeSourcePlantDamage(p,4000,0);if(!o.world.Same())return true;
   NativePlant41Facts facts;if(!TryReadNativePlant41(key,facts))continue;
   // Plant.FlashOnce is a finite cosmetic tail for alwaysLightUp/retained
   // destroyed objects; the typed4000 callback and own FX11 are not replaced.
   SpawnNativeSourceEffect269(o.world.board,11,x,y-.5f*float(GetNativeFusionPixelsY(o.world.board)),Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,0),true);
  }return true;
 }
 return false;
}
bool Explode(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p||!Ready(p))return false;p=ResolveNativeAttributePlant41(key);if(!p)return true;Origin o(p);if(!Capture(p,o))return false;
 p->Die(2);if(!o.world.Same())return true;
 const int draw=RandRangeInt(0,99);
 if(draw<10)return RandomZombie(o,215,true,false);
 if(draw<15)return Effect(o,RandRangeInt(0,4));
 if(draw<25)return RandomZombie(o,110,false,false);
 if(draw<35)return RandomZombie(o,215,false,false);
 if(draw<90){auto*gift=TryCreateNativeSourceFreeSet41(o.world.board,o.col,o.row,256);if(!o.world.Same())return true;if(!gift)return false;Plant*result=nullptr;return OpenNativeSourcePresent256_41(gift,result)!=NativeSourcePresent41Result::Unavailable;}
 std::vector<uint16_t>pool;if(!UltimatePool(o.world.board,pool))return false;const uint16_t kind=pool[size_t(RandRangeInt(0,int(pool.size())-1))];
 auto*born=TryCreateNativeSourceFreeSet41(o.world.board,o.col,o.row,kind);if(!o.world.Same())return true;
 const bool effect=SpawnNativeSourceEffect269(o.world.board,11,o.x,o.y-.5f*float(GetNativeFusionPixelsY(o.world.board)),o.order,true)!=nullptr;return born&&effect;
}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);auto*d=GetNativePlantData(p);if(!d)return false;d->sourceAttack41.timeline.shootQueued=true;return true;}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event!=FusionSourceGraph313Event::PlantImitaterExplode41)return true;NativePlant41Key key;return TryBindNativePlant41(p,key)&&Explode(key);}
}
bool IsNativeSourceDiamondImitater227_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==227&&FusionUsesSource41Plant(227);}
bool InitializeNativeSourceDiamondImitater227_41(Plant*p){
 if(!IsNativeSourceDiamondImitater227_41(p)||!DiamondImitater227Native41::Host(p->mBoard))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0))return false;d=GetNativePlantData(p);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);
 d->sourceAttribute41={true,1.5f,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceDiamondStartPending22741=true;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool StartNativeSourceDiamondImitater227_41(Plant*p){
 if(!IsNativeSourceDiamondImitater227_41(p)||!DiamondImitater227Native41::Host(p->mBoard))return true;auto*d=GetNativePlantData(p);if(!d->sourceDiamondStartPending22741)return true;
 if(p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return false;d->sourceDiamondStartPending22741=false;return true;
}
bool UpdateNativeSourceDiamondImitater227_41(Plant*p){
 using namespace DiamondImitater227Native41;if(!IsNativeSourceDiamondImitater227_41(p))return false;
 if(!Host(p->mBoard)||p->mNetGhost||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 const auto result=AdvanceNativeAttributeClock41(p,.01f,DiamondImitater227Native41::Attribute);p=ResolveNativeAttributePlant41(key);if(!p||result==NativeAttributeStep41Result::Refused)return true;
 const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&profile=SourceDiamondImitater227Graph41::profile;
 if(t.phase==SourceAttackPhase41::ShooterShoot){FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return true;
  const auto&s=profile.graph->states[1];const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));
  if(t.seconds<=1.5f&&t.seconds+.01f*rate>=1.5f&&!Ready(p))return true;
 }
 GetNativePlantData(p)->idleSeconds+=.01f*d->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,profile,.01f,false,Event);return true;
}
bool GetNativeSourceDiamondImitater227Pose41(const Plant*p,SourceAttackTimelinePose41&out){
 const auto*d=GetNativePlantData(p);if(!IsNativeSourceDiamondImitater227_41(p)||!d->sourceAttack41.timeline.ready)return false;
 const auto&profile=SourceDiamondImitater227Graph41::profile;const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
