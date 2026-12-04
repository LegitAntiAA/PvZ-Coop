namespace Prism34Native41 {
struct World {
 NativePlant41Key key{};FusionWorld269Reference owner{};int row=0;
 explicit World(Plant*p){if(TryBindNativePlant41(p,key)){owner=Ref(p);row=p->mRow;}}
 bool Same()const{const auto*c=key.app&&key.app->mBoard==key.board&&GetNativeContextLifetimeSerial41(key.board)==key.lifetimeSerial?GetNativeContext(key.board):nullptr;return c&&c->epoch==key.epoch&&!c->adventureTeardown;}
 Plant* PlantNow()const{return Same()?ResolveNativeAttributePlant41(key):nullptr;}
};
bool Host(Plant*p){return p&&p->mApp&&p->mBoard&&p->mApp->mBoard==p->mBoard&&!p->mApp->NetIsClient()&&!p->mNetGhost&&!p->mDead&&p->mIsOnBoard&&NativeSourcePlantDamage41WorldSupported(p->mBoard);}
bool Eligible(Zombie*z){return z&&!z->mDead&&GetNativeSourceZombieData(z)&&FusionPlantSearchUniqueZombieAllowed(GetNativeFusionZombieStatus(z),z->mMindControlled,false);}
Zombie* Target(Board*b,FusionWorld269Reference ref){if(!ref.id)return nullptr;Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&z->mNetId==ref.id&&Ref(z).token==ref.token)return z;return nullptr;}
bool Sphere(Board*b,Zombie*z,float x,float y,float radius){
 const auto*d=GetNativeSourceZombieData(z);if(!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
 std::array<MiasmaPoint41,8>poly{};uint8_t count=0;bool enabled=false,hit=false;
 if(!QueryNativeSourceRawRootCollider41(z,poly,count,enabled)||!enabled||count<3)return false;
 for(unsigned i=0;i<count;++i)poly[i]={float((poly[i].x-x)/kFusionBasePixelsX),float((poly[i].y-y)/GetNativeFusionPixelsY(b))};
 return TryMiasmaCirclePolygon41(0,0,radius,{poly.data(),count},hit)&&hit;
}
bool EndPoint(Zombie*z,float&x,float&y){if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;y-=.8f*float(GetNativeFusionPixelsY(z->mBoard));return true;}
Zombie* Nearest(Plant*p,bool fallback){
 float x=0,y=0;if(!Muzzle(p,x,y))return nullptr;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return nullptr;
 Zombie*result=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  if(!Eligible(z)||(!fallback&&std::abs(z->mRow-p->mRow)>2)||(fallback&&d->beforeDying)||!Sphere(p->mBoard,z,x,y,4))continue;
  float zx=0,zy=0;if(!EndPoint(z,zx,zy))continue;const float dx=(zx-x)/float(kFusionBasePixelsX),dy=(zy-y)/float(GetNativeFusionPixelsY(p->mBoard));const float distance=std::sqrt(dx*dx+dy*dy);
  if(distance<closest){closest=distance;result=z;}
 }return result;
}
bool Line(const World&w,float x,float y,float tx,float ty,float added,int row,bool endpoint){
 if(!w.Same())return false;NativeWorld269BeamState beam;beam.ownerId=w.owner.id;beam.ownerToken=w.owner.token;beam.startX=x;beam.startY=y;beam.endX=tx;beam.endY=ty;beam.width=.2f+added;beam.sortingRow=row;beam.sourceLaserStyle41=4;
 if(!CreateNativeWorld269BeamCarrier(w.key.board,beam))return false;
 // Source4.1 Particle99 is HypnoEmperorSkinCloud. The old source-99 package
 // contains legacy ElectricSplat, so the endpoint cosmetic stays deferred.
 (void)endpoint;
 return true;
}
bool Attribute(const NativePlant41Key&key){
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;World w(p);auto*d=GetNativePlantData(p);
 if(d->batchMode==0)if(auto*z=Nearest(p,false)){
  auto*s=EditNativeWorld269PlantState(p);if(!s)return false;s->zombies[0]=Ref(z);s->contributors=0;d->batchMode=11;d->sourceAttack41.timeline.shootQueued=true;
  std::vector<NativePlant41Key>order;if(!CaptureNativeSourcePlantListOrder41(key.board,order))return false;
  for(const auto&ref:order){p=w.PlantNow();if(!p)return true;auto*other=ResolveNativeAttributePlant41(ref);auto*od=GetNativePlantData(other);
   if(!other||other==p||!od||od->kind!=34||od->batchMode||std::abs(other->mPlantCol-p->mPlantCol)>=3||std::abs(other->mRow-p->mRow)>=3)continue;
   auto*os=EditNativeWorld269PlantState(other);if(!os)return false;SourceAttributeClock41 clock;
   if(!TryAssignSourceAttributeCountdown41(od->sourceAttribute41,1.4f,clock))return false;
   od->sourceAttribute41=clock;od->sourceAttack41.timeline.shootQueued=true;od->batchMode=11;os->receiver=w.owner;
   s=EditNativeWorld269PlantState(p);s->contributors=std::bit_cast<int32_t>(uint32_t(s->contributors)+1u);
  }
  if(w.Same())LawnNet::NetPlaySourceSound284(key.app,127,.4f,1.f);
 }
 p=w.PlantNow();if(!p)return true;auto*current=GetNativePlantData(p);SourceAttributeClock41 next;
 if(!TryAssignSourceAttributeCountdown41(current->sourceAttribute41,1.5f,next))return false;current->sourceAttribute41=next;return true;
}
int Damage(float raw){return !std::isfinite(raw)||raw>=2147483648.f||raw< -2147483648.f?(std::numeric_limits<int32_t>::min)():int(raw);}
void Chain(const World&w,uint32_t primaryUid,uint16_t primaryNet,int originalRow,float x,float y,int raw){
 if(!w.Same())return;int row=originalRow;if(auto*z=w.key.board->mZombies.DataArrayTryToGet(primaryUid);z&&z->mNetId==primaryNet)row=z->mRow;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(w.key.board,order))return;
 std::vector<uint32_t>overlap;for(auto uid:order){auto*z=w.key.board->mZombies.DataArrayTryToGet(uid);if(z&&Sphere(w.key.board,z,x,y,2))overlap.push_back(uid);}
 unsigned count=0;
 for(auto uid:overlap){if(!w.Same())return;auto*z=w.key.board->mZombies.DataArrayTryToGet(uid);
  if(auto*primary=w.key.board->mZombies.DataArrayTryToGet(primaryUid);primary&&primary->mNetId==primaryNet)row=primary->mRow;
  if(uid==primaryUid||!Eligible(z)||std::abs(z->mRow-row)>=2)continue;
  float zx=0,zy=0;if(!EndPoint(z,zx,zy))continue;const auto net=z->mNetId;
  if(!Line(w,x,y,zx,zy,0,(std::max)(row,z->mRow),true))return;
  if(!w.Same())return;z=w.key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&z->mNetId==net)(void)ApplyNativeSourceTypedDamage41(z,0,raw,34,false);
  if(++count==3)return;
 }
}
bool Shoot(Plant*p){
 World w(p);const auto*s=GetNativeWorld269PlantState(p);if(!w.Same()||!s)return false;const auto saved=*s;
 struct Clear {World world;~Clear(){if(auto*p=world.PlantNow())if(auto*s=EditNativeWorld269PlantState(p)){s->zombies[0]={};s->receiver={};}}}clear{w};
 float x=0,y=0;if(!Muzzle(p,x,y))return false;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 const int damage=Damage((float(saved.contributors)*1.5f+1.f)*float(raw));
 if(auto*z=Target(w.key.board,saved.zombies[0])){
  float tx=0,ty=0;if(!EndPoint(z,tx,ty))return false;const auto uid=w.key.board->mZombies.DataArrayGetID(z);const auto net=z->mNetId;const int row=z->mRow;
  if(!Line(w,x,y,tx,ty,(std::min)(.25f,float(saved.contributors)*.05f),(std::max)(w.row,row),true))return false;
  if(!w.Same())return true;LawnNet::NetPlaySourceSound284(w.key.app,128,.5f,1.f);z=w.key.board->mZombies.DataArrayTryToGet(uid);
  if(z&&!z->mDead&&z->mNetId==net)(void)ApplyNativeSourceTypedDamage41(z,0,damage,34,false);
  Chain(w,uid,net,row,tx,ty,damage/2);return true;
 }
 if(auto*receiver=ResolvePlant(w.key.board,saved.receiver)){
  float tx=0,ty=0;if(!Muzzle(receiver,tx,ty))return false;return Line(w,x,y,tx,ty,0,(std::max)(w.row,receiver->mRow),false);
 }
 // The source's null-target branch builds a plain-width ribbon directly;
 // it retains lightCount damage but has no chain, endpoint99, or talent17.
 if(auto*z=Nearest(p,true)){
  float tx=0,ty=0;if(!EndPoint(z,tx,ty))return false;const auto uid=w.key.board->mZombies.DataArrayGetID(z);const auto net=z->mNetId;
  if(!Line(w,x,y,tx,ty,0,(std::max)(w.row,z->mRow),false))return false;
  if(!w.Same())return true;z=w.key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&z->mNetId==net)(void)ApplyNativeSourceTypedDamage41(z,0,damage,34,false);
  if(w.Same())LawnNet::NetPlaySourceSound284(w.key.app,128,.5f,1.f);
 }return true;
}
bool Event(Plant*p,FusionSourceGraph313Event event,int32_t){if(event==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}return event==FusionSourceGraph313Event::PlantAnimShoot41&&Shoot(p);}
}
bool IsNativeSourcePrism34_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==34&&FusionUsesSource41Plant(34);}
bool InitializeNativeSourcePrism34_41(Plant*p){using namespace Prism34Native41;
 if(!IsNativeSourcePrism34_41(p)||!Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;
 const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=1.5f*RandRangeFloat(.2f,.8f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,initial))return false;d=GetNativePlantData(p);d->animationSpeed=speed;d->sourceAttribute41={true,1.5f,-1,0,false,0};d->sourceAttributeCount41=0;
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 auto*s=EditNativeWorld269PlantState(p,true);if(!s)return false;*s={};
 p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;
 return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourcePrism34_41(Plant*p){using namespace Prism34Native41;
 if(!IsNativeSourcePrism34_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 World w(p);if(!w.Same())return true;
 if(!StepNativeSourceAttack41(p,.01f,1.f,false))return true;p=w.PlantNow();if(!p)return true;
 if(!NativePlantDisabled363(p)&&!p->mIsAsleep){
  (void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=w.PlantNow();if(!p)return true;
  auto*d=GetNativePlantData(p);d->idleSeconds+=.01f*d->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(w.key,SourcePrism34Graph41::profile,.01f,false,Event);
 }return true;
}
bool GetNativeSourcePrism34Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourcePrism34_41(p)||!SourcePrism34AttackValid41(d->sourceAttack41,d->batchShotCount))return false;const auto&t=d->sourceAttack41.timeline;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,SourcePrism34Graph41::profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourcePrism34Graph41::states[SourcePlantGraph41Index(SourcePrism34Graph41::profile,phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
