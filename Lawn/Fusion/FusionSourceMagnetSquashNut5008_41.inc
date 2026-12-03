// Source5008 has one shared JumpCycle per launch. Stored and launched visuals
// are real independent GameObjects represented by AUX17, never Bullet/Bucket.
struct NativeSourceMagnetNutFlight41 {
 NativePlant41Key owner;uint32_t id=0;int frame=-1,bornFrame=-1;float time=.5f,speed=1;SourceIronVector41 shape{1,1,1};bool crashed=false,finished=false;
 SourceIronVector41 center;int row=0;
 std::vector<SourceMagnetNutReference5008_41> items;
 std::map<std::pair<uint32_t,uint32_t>,int> assigned;
 bool Same()const{const auto*c=owner.app&&owner.app->mBoard==owner.board&&GetNativeContextLifetimeSerial41(owner.board)==owner.lifetimeSerial?GetNativeContext(owner.board):nullptr;return c&&c->epoch==owner.epoch&&!c->adventureTeardown;}
};
namespace SourceMagnetNutNative5008_41 {
bool World(const NativePlant41Key&k)
{const auto*c=k.app&&k.app->mBoard==k.board&&GetNativeContextLifetimeSerial41(k.board)==k.lifetimeSerial?GetNativeContext(k.board):nullptr;return c&&c->epoch==k.epoch&&!c->adventureTeardown;}
SourceIronVector41 Read(Board*b,float x,float y)
{return {(x-b->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f,2.3f-(y-b->GridToPixelY(0,0)-50)/float(GetNativeFusionPixelsY(b)),0};}
SourceIronVector41 Position(Projectile*p){return Read(p->mBoard,p->mPosX+20,p->mPosY+20);}
void Place(Projectile*p,SourceIronVector41 v)
{auto*b=p->mBoard;p->mPosX=b->GetCellCenterX(0,0)+(v.x+4.8f)*float(kFusionBasePixelsX)-20;p->mPosY=b->GridToPixelY(0,0)+50+(2.3f-v.y)*float(GetNativeFusionPixelsY(b))-20;p->mX=int(p->mPosX);p->mY=int(p->mPosY);}
Projectile* Visual(Board*b,SourceMagnetNutReference5008_41 ref)
{auto*q=b->mProjectiles.DataArrayTryToGet(ref.token);const auto*d=GetNativeWorldRemainder269AuxState(q);return q&&!q->mDead&&q->mNetId==ref.id&&d&&d->instanceToken==ref.token&&d->family==NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41?q:nullptr;}
SourceMagnetNutReference5008_41 Ref(Projectile*p){return {p->mNetId,p->mBoard->mProjectiles.DataArrayGetID(p)};}
void Release(NativeSourceMagnetNutFlight41&g,const SourceMagnetNutVisual5008_41&s)
{if(!s.targetToken)return;const auto found=g.assigned.find({s.targetToken,s.targetId});if(found==g.assigned.end())return;if(--found->second<=0)g.assigned.erase(found);}
Zombie* Target(NativeSourceMagnetNutFlight41&g,bool reserve)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(g.owner.board,order))return nullptr;Zombie*selected=nullptr;int least=(std::numeric_limits<int>::max)();float nearest=(std::numeric_limits<float>::max)();
 for(auto uid:order){auto*z=g.owner.board->mZombies.DataArrayTryToGet(uid);if(!SourceIronStrikeNative41::Target(z))continue;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return nullptr;const auto pos=Read(g.owner.board,x,y);const auto delta=pos-g.center;const float distance=SourceIronDot41(delta,delta);if(distance>16.f)continue;
  const auto found=g.assigned.find({uid,z->mNetId});const int count=found==g.assigned.end()?0:found->second;if(count<least||(count==least&&distance<nearest)){selected=z;least=count;nearest=distance;}}
 if(selected&&reserve)++g.assigned[{g.owner.board->mZombies.DataArrayGetID(selected),selected->mNetId}];return selected;
}
SourceIronVector41 Curve(SourceIronVector41 start,SourceIronVector41 aim,SourceIronVector41 air,float time)
{using SourceIronStrikeNative41::Smooth;if(time<.8333333f)return start+(aim+air+SourceIronVector41{0,3,0}-start)*Smooth((time-.5f)/(.8333333f-.5f));return aim+(air+SourceIronVector41{0,3,0})*(1-Smooth((time-1.f)/(1.1666666f-1.f)));}
void Cycle(NativeSourceMagnetNutFlight41&g)
{
 if(g.frame==g.owner.board->mMainCounter||g.finished)return;g.frame=g.owner.board->mMainCounter;
 auto*p=ResolveNativeAttributePlant41(g.owner);const auto*d=GetNativePlantData(p);
 if(p&&!p->mDead&&d&&d->sourceMagnetNut5008_41.jumping&&d->sourceMagnetNut5008_41.flight==g.id){
  const auto&t=d->sourceAttack41.timeline;if(t.phase!=SourceAttackPhase41(18))return;
  g.time=(std::max)(g.time,t.seconds);if(d->sourceTowerNutSpeed41>0)g.speed=d->sourceTowerNutSpeed41;
  std::array<float,6>root,body;if(GetNativeSourcePlantNodeTransform(p,"",root)&&GetNativeSourcePlantNodeTransform(p,"Wallnut_body",body)){
   const float det=root[0]*root[3]-root[1]*root[2];if(std::abs(det)>1e-12f){const float a=(root[3]*body[0]-root[2]*body[1])/det,b=(-root[1]*body[0]+root[0]*body[1])/det,c=(root[3]*body[2]-root[2]*body[3])/det,e=(-root[1]*body[2]+root[0]*body[3])/det;g.shape={std::hypot(a,b),(a*e-b*c)/std::hypot(a,b),1};}}
  return;
 }
 // The coroutine retains this genuine shared cycle after its plant is gone.
 g.time+=.01f*g.speed;using SourceIronStrikeNative41::Smooth;
 if(g.time<1.1666666f){const float t=Smooth((g.time-1.f)/(1.1666666f-1.f));g.shape={.9009668f+.2615332f*t,1.0491562f-.42915618f*t,1};}
 else {const float t=Smooth((g.time-1.1666666f)/(1.6666666f-1.1666666f));g.shape={1.1625f+(1.f-1.1625f)*t,.62f+(1.f-.62f)*t,1};}
 g.crashed|=g.time>=1.1666666f;g.finished=g.time>=1.6666666f;
}
bool Crash(NativeSourceMagnetNutFlight41&g,Zombie*target,int raw)
{
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(target,"Shadow",x,y))return false;const auto center=Read(g.owner.board,x,y);std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(g.owner.board,order))return false;std::vector<NativePoisonRecipient41>hits;
 for(auto uid:order){auto*z=g.owner.board->mZombies.DataArrayTryToGet(uid);if(!SourceIronStrikeNative41::Target(z))continue;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;const auto delta=Read(g.owner.board,x,y)-center;if(SourceIronLength41(delta)>1.f)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(z,ref)||!CanApplyNativeSourceTypedDamage41(z,11,raw,5008,false))return false;hits.push_back(ref);}
 for(const auto&ref:hits){if(!g.Same())return true;if(auto*z=ResolveNativePoisonRecipient41(ref))(void)ApplyNativeSourceTypedDamage41(z,11,raw,5008,false);}return true;
}
bool Start(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceMagnetNut5008_41;if(!s.jumping||s.launched)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key)||!World(key))return false;
 float x=0,y=0;int raw=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y)||!GetNativeSourceAttackDamage41(p,raw))return false;
 auto group=std::make_shared<NativeSourceMagnetNutFlight41>();group->owner=key;group->bornFrame=key.board->mMainCounter;group->center=Read(key.board,x,y);group->row=p->mRow;group->speed=d->sourceTowerNutSpeed41;
 const auto refs=s.stored;s.launched=true;s.collidersEnabled=false;group->items=refs;group->id=refs.empty()?key.fullUid:refs.front().token;s.flight=group->id;
 GetNativeContext(key.board)->sourceMagnetNutFlights5008_41[group->id]=group;
 size_t index=0;for(auto ref:refs){if(!group->Same())return true;auto*q=Visual(key.board,ref);if(q){auto&v=EditNativeWorldRemainder269AuxState(q)->magnetNutVisual5008_41;
  const float radius=std::sqrt((float(index)+.5f)/10.f),angle=float(index)*2.3999631f;v.airOffset={std::cos(angle)*.8f*radius,std::sin(angle)*.4f*radius,0};
  v.damage=std::bit_cast<int32_t>(uint32_t(raw)+uint32_t(v.damage));v.launched=true;v.flight=group->id;v.start=Position(q);}
  ++index;}
 if((p=ResolveNativeAttributePlant41(key)))GetNativePlantData(p)->sourceMagnetNut5008_41.stored.clear();if(group->Same())LawnNet::NetPlaySourceSound284(key.app,83,.5f,1.f);return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourceMagnetNut5008_41;auto*c=GetNativeContext(p->mBoard);const auto found=c->sourceMagnetNutFlights5008_41.find(s.flight);auto group=found==c->sourceMagnetNutFlights5008_41.end()?nullptr:found->second;
 switch(e){
 case FusionSourceGraph313Event::PlantStartJump41:return Start(p);
 case FusionSourceGraph313Event::MagnetNutJumpPeak5008_41:if(group)group->time=(std::max)(group->time,.8333333f);return true;
 case FusionSourceGraph313Event::MagnetNutJumpFall5008_41:if(group)group->time=(std::max)(group->time,1.f);return true;
 case FusionSourceGraph313Event::PlantAnimCrash41:if(group){group->time=(std::max)(group->time,1.1666666f);group->crashed=true;}s.collidersEnabled=true;LawnNet::NetPlaySourceSound284(p->mApp,74,.3f,1.f);return true;
 case FusionSourceGraph313Event::PlantDefaultStatus41:if(group)group->finished=true;s.jumping=s.launched=false;s.collidersEnabled=true;p->mState=STATE_READY;return true;
 default:return false;
 }
}
bool Search(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;y-=.5f*float(GetNativeFusionPixelsY(key.board));
 std::vector<std::pair<uint32_t,uint16_t>>order;Projectile*q=nullptr;while(key.board->IterateProjectiles(q))order.push_back({key.board->mProjectiles.DataArrayGetID(q),q->mNetId});
 for(auto ref:order){if(!World(key)||(p=ResolveNativeAttributePlant41(key))==nullptr)return true;auto&own=GetNativePlantData(p)->sourceMagnetNut5008_41;if(own.stored.size()>=10)return true;
  q=key.board->mProjectiles.DataArrayTryToGet(ref.first);auto*d=GetNativeProjectileData(q);if(!q||q->mDead||q->mNetId!=ref.second||!d||!d->sourceRevision41||d->sourceBlocked41||d->isZombieBullet||d->kind==165||(d->sourceMovingWay41!=0&&d->sourceMovingWay41!=2))continue;
  int maxHits=d->sourcePierceMaxHits41>0?d->sourcePierceMaxHits41:1;const auto*c=GetNativeContext(key.board);if(auto found=c->lobberPierceLimits.find(ref.first);found!=c->lobberPierceLimits.end())maxHits=found->second;if(q->mNumPierced>=maxHits)continue;
  bool hit=false;auto*sourceVisuals=GetNativeContext(key.board)->visuals.get();if(!sourceVisuals||!sourceVisuals->SourceProjectileCircle41(q,x,y,4.f,hit))return false;if(!hit)continue;
  SourceFrozenBulletVisual41 frozen;float rootX=0,rootY=0;auto*context=GetNativeContext(key.board);if(key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize||!context->visuals||!context->visuals->CaptureProjectileVisual41(q,frozen,rootX,rootY))return false;
  const int raw=d->damage;const auto initial=Read(key.board,rootX,rootY);const auto center=Read(key.board,x,y);const float angle=std::atan2(initial.y-center.y,initial.x-center.x);d->sourceBlocked41=true;
  auto*copy=CreateNativeAuxiliary269Carrier(key.board,q->mRow,rootX,rootY);if(!copy)return false;auto*aux=EditNativeWorldRemainder269AuxState(copy,true);if(!aux){copy->Die();return false;}
  *aux={};aux->family=NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41;aux->instanceToken=key.board->mProjectiles.DataArrayGetID(copy);auto&v=aux->magnetNutVisual5008_41;v.ready=true;v.damage=raw;v.angle=angle;v.frozen=std::move(frozen);
  if(!(p=ResolveNativeAttributePlant41(key))){copy->Die();return true;}GetNativePlantData(p)->sourceMagnetNut5008_41.stored.push_back(Ref(copy));
  q=key.board->mProjectiles.DataArrayTryToGet(ref.first);if(q&&!q->mDead&&q->mNetId==ref.second)q->Die(); // Actual Bullet.Die, with no Hit/OnThrowHit side effect.
 }
 return true;
}
}
bool IsNativeSourceMagnetNut5008_41(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&d->kind==5008&&FusionUsesSource41Plant(5008);}
bool ReadNativeSourceMagnetNut5008Input41(const Plant*p,FusionSourceGraph313Parameters&i)
{if(!IsNativeSourceMagnetNut5008_41(p))return false;const auto*d=GetNativePlantData(p);i.speed=d->sourceTowerNutSpeed41;if(d->sourceMagnetNut5008_41.jumpQueued)i.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantJump41);return true;}
bool ConsumeNativeSourceMagnetNut5008Input41(Plant*p,FusionSourceGraph313TriggerMask mask)
{if(!IsNativeSourceMagnetNut5008_41(p))return false;if(mask&FusionSourceGraph313Trigger(FusionSourceGraph313Param::PlantJump41))GetNativePlantData(p)->sourceMagnetNut5008_41.jumpQueued=false;return true;}
bool InitializeNativeSourceMagnetNut5008_41(Plant*p)
{
 if(!IsNativeSourceMagnetNut5008_41(p)||!Host(p)||!NativeSourceDamage41WorldSupported(p->mBoard)||!LawnNet::NetSourceSound284Ready(p->mApp,74)||!LawnNet::NetSourceSound284Ready(p->mApp,83))return false;
 auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(5008);if(!def||!def->hasStats||!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,def->damage,0,0,d->sourceAttack41))return false;
 d->sourceMagnetNut5008_41={};d->sourceMagnetNut5008_41.ready=true;d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41(17);
 d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f);d->idleSeconds=0;d->shootSeconds=-1;d->damageStage=0;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mLaunchCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;return true;
}
void ReplaceNativeSourceMagnetNut5008_41(Plant*p)
{if(IsNativeSourceMagnetNut5008_41(p))GetNativePlantData(p)->damageStage=SourcePumpkinCrack41(p->mPlantHealth,p->mPlantMaxHealth);}
bool UpdateNativeSourceMagnetNut5008_41(Plant*p)
{
 using namespace SourceMagnetNutNative5008_41;if(!IsNativeSourceMagnetNut5008_41(p))return false;if(!Host(p)||p->mBoard->mPaused||p->mDead||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*d=GetNativePlantData(p);if(!d->sourceMagnetNut5008_41.ready||NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 d->idleSeconds+=.01f*d->sourceTowerNutSpeed41;std::erase_if(d->sourceMagnetNut5008_41.stored,[&](auto r){return !Visual(key.board,r);});
 if(!(key.board->mMainCounter&1)&&!p->mIsAsleep&&!NativePlantDisabled363(p)&&!d->sourceMagnetNut5008_41.jumping){
  if(!Search(p))return true;if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);
  const auto*pumpkin=GetNativePlantData(key.board->GetPumpkinAt(p->mPlantCol,p->mRow));if(d->sourceMagnetNut5008_41.stored.size()>=10&&(!pumpkin||pumpkin->kind!=1202||key.board->IsPoolSquare(p->mPlantCol,p->mRow))){
   NativeSourceMagnetNutFlight41 query;query.owner=key;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return true;query.center=Read(key.board,x,y);query.row=p->mRow;
   if(Target(query,false)){d->sourceMagnetNut5008_41.jumping=true;d->sourceMagnetNut5008_41.launched=false;d->sourceMagnetNut5008_41.jumpQueued=true;}}
 }
 if(!(p=ResolveNativeAttributePlant41(key)))return true;d=GetNativePlantData(p);float bx=0,by=0;if(!GetNativeSourcePlantNodePoint(p,"Wallnut_body",bx,by))return true;auto center=Read(key.board,bx,by);center.y+=.4f;
 for(auto ref:d->sourceMagnetNut5008_41.stored)if(auto*q=Visual(key.board,ref)){auto&v=EditNativeWorldRemainder269AuxState(q)->magnetNutVisual5008_41;v.angle+=.01f*3.f;const auto aim=center+SourceIronVector41{std::cos(v.angle)*1.1f,std::sin(v.angle)*1.1f,0};const auto current=Position(q);Place(q,current+(aim-current)*(1-std::exp(-8.f*.01f)));}
 if(!NativePlantDisabled363(p))(void)AdvanceNativeSourcePlantGraph41(key,SourceMagnetNut5008Profile41(),.01f,true,Event);return true;
}
void RemoveNativeSourceMagnetNut5008_41(Plant*p)
{
 using namespace SourceMagnetNutNative5008_41;if(!IsNativeSourceMagnetNut5008_41(p)||!Host(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 auto&own=GetNativePlantData(p)->sourceMagnetNut5008_41;const auto refs=std::move(own.stored);own.stored.clear();
 for(auto ref:refs){if(!World(key))return;if(auto*q=Visual(key.board,ref))q->Die();} // Launched list was cleared at StartJump; Board-lifetime flights continue.
}
bool UpdateNativeSourceMagnetNutVisual5008_41(Projectile*p)
{
 using namespace SourceMagnetNutNative5008_41;auto*aux=EditNativeWorldRemainder269AuxState(p);if(!aux||aux->family!=NativeWorldRemainder269Family::MagnetSquashNutVisual5008_41)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused)return true;auto&s=aux->magnetNutVisual5008_41;if(!s.launched)return true;
 auto*context=GetNativeContext(p->mBoard);const auto found=context->sourceMagnetNutFlights5008_41.find(s.flight);if(found==context->sourceMagnetNutFlights5008_41.end()){p->Die();return true;}auto group=found->second;if(!group->Same()||group->bornFrame==p->mBoard->mMainCounter)return true;const auto self=Ref(p);
 Cycle(*group);if(group->finished){Release(*group,s);p->Die();return true;}
 if(!s.hit){auto*z=group->owner.board->mZombies.DataArrayTryToGet(s.targetToken);if(!z||z->mNetId!=s.targetId||!SourceIronStrikeNative41::Target(z)){
   Release(*group,s);z=Target(*group,true);if(!z){p->Die();return true;}s.targetToken=group->owner.board->mZombies.DataArrayGetID(z);s.targetId=z->mNetId;p->mRow=z->mRow;p->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,z->mRow,0);
   if(s.aimed){s.retargetTime=group->time;s.retargetEnd=group->time<.8333333f?.8333333f:1.1666666f;SourceIronVector41 aim;if(!SourceIronStrikeNative41::BoundsCenter(z,aim))return true;s.offset=Position(p)-Curve(s.start,aim,s.airOffset,group->time);}s.aimed=true;
  }
  SourceIronVector41 aim;if(!SourceIronStrikeNative41::BoundsCenter(z,aim))return true;auto position=Curve(s.start,aim,s.airOffset,group->time);if(s.retargetEnd>s.retargetTime)position=position+s.offset*(1-SourceIronStrikeNative41::Smooth((group->time-s.retargetTime)/(s.retargetEnd-s.retargetTime)));Place(p,position);
  if(group->crashed){s.contact=aim;Place(p,aim);s.hit=true;const int raw=s.damage;if(!Crash(*group,z,raw))return true;if(!group->Same()||!(p=Visual(group->owner.board,self)))return true;}
 }else Place(p,s.contact);
 if(!group->Same()||!(p=Visual(group->owner.board,self)))return true;auto&current=EditNativeWorldRemainder269AuxState(p)->magnetNutVisual5008_41;current.shape=group->shape;if(current.hit)current.alpha=1-SourceIronStrikeNative41::Smooth((group->time-1.1666666f)/(1.6666666f-1.1666666f));return true;
}
bool GetNativeSourceMagnetNut5008Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 if(!IsNativeSourceMagnetNut5008_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&g=SourceMagnetNut5008Profile41();if(!SourcePlantGraph41TimelineValid(g,t,d->batchShotCount,true))return false;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,g,t,d->animationSpeed,input))return false;const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&c=g.graph->states[SourcePlantGraph41Index(g,phase)];name=c.nativeTrack;const float rate=FusionSourceGraph313Rate(c,FusionSourceGraph313Multiplier(c,input));time=rate>0?float((double(loops)*c.duration+seconds)/rate):0;};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void PruneNativeSourceMagnetSquashFlights41(Board*b)
{
 auto*c=GetNativeContext(b);if(!c)return;for(auto it=c->sourceIronStrikeBatches41.begin();it!=c->sourceIronStrikeBatches41.end();){auto&items=it->second->items;std::erase_if(items,[&](auto r){return !ResolveNativeEquipment(b,r.id,r.token);});if(items.empty())it=c->sourceIronStrikeBatches41.erase(it);else ++it;}
 for(auto it=c->sourceMagnetNutFlights5008_41.begin();it!=c->sourceMagnetNutFlights5008_41.end();){auto&items=it->second->items;std::erase_if(items,[&](auto r){return !SourceMagnetNutNative5008_41::Visual(b,r);});if(items.empty())it=c->sourceMagnetNutFlights5008_41.erase(it);else ++it;}
}
