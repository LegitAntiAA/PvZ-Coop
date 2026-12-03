// Genuine Plantwalker/TumbleSnow inheritance, shared by its five own prefabs.
namespace {
bool Tumble41Owned(const Plant*p)
{const auto*d=GetNativePlantData(p);return d&&FusionUsesSource41Plant(d->kind)&&(SourceTumble41Kind(d->kind)||d->kind==4000||d->kind==4001);}
Plant*Tumble41Resolve(const NativePlant41Key&key,bool live=true)
{NativePlant41Facts f;if(!TryReadNativePlant41(key,f)||(live&&f.dead))return nullptr;return key.board->mPlants.DataArrayTryToGet(key.fullUid);}
bool Tumble41Land(int s)
{if(s>=3&&s<=13)return s==4||s==5||s==6||s==8||s==11;if(s>=16&&s<=24)return s==17||s==18||s==19||s==22;return s>=0&&s<=48&&s!=44;}
bool Tumble41Enemy(Plant*p,Zombie*z,bool sameRow=true)
{return z&&!z->mDead&&GetNativeSourceZombieData(z)&&!z->mMindControlled&&(!sameRow||z->mRow==p->mRow)&&Tumble41Land(GetNativeFusionZombieStatus(z));}
Zombie*Tumble41Target(const Plant*p)
{
 const auto*d=GetNativePlantData(p);if(!d||!d->waterTargetId)return nullptr;Zombie*z=nullptr;
 while(p->mBoard->IterateZombies(z))if(z->mNetId==d->waterTargetId){const auto*zd=GetNativeSourceZombieData(z);return zd&&zd->instanceToken==d->waterTargetToken?z:nullptr;}
 return nullptr;
}
void Tumble41NativePosition(Plant*p)
{
 const auto&s=GetNativePlantData(p)->sourcePlantwalker41;float x=0,y=0;
 if(p->GetShadowCenter(x,y)){p->mX+=int(s.worldX-x);p->mY+=int(s.worldY-y);}
}
bool Tumble41Contact(Plant*p,Zombie*z,bool&hit)
{
 hit=false;std::vector<FusionAnimationBoxCollider303>boxes;
 std::array<MiasmaPoint41,8>shape{};uint8_t count=0;bool enabled=false;
 if(!GetNativeSourcePlantRootBoxes41(p,boxes)||!QueryNativeSourceRawRootCollider41(z,shape,count,enabled))return false;
 if(!enabled)return true;
 for(const auto&box:boxes){std::array<MiasmaPoint41,4>corners;
  for(unsigned i=0;i<4;++i)corners[i]={box.corners[i][0],box.corners[i][1]};
  if(SourceMine41PolygonsTouch(corners,{shape.data(),count})){hit=true;break;}}
 return true;
}
bool Tumble41SearchSide(Plant*p,float x,float y,int sign,bool&found)
{
 found=false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 const float end=x+float(sign)*10.f*px,left=(std::min)(x,end),right=(std::max)(x,end);
 const std::array<MiasmaPoint41,4>rect={MiasmaPoint41{left,y-1.5f*py},{right,y-1.5f*py},{right,y+1.5f*py},{left,y+1.5f*py}};
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Tumble41Enemy(p,z)||GetNativeSourceZombieData(z)->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;
  if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled))return false;
  if(enabled&&SourceMine41PolygonsTouch(rect,{shape.data(),n})){found=true;break;}}
 return true;
}
bool Tumble41Fixed(Plant*p)
{
 auto*d=GetNativePlantData(p);if(!d->sourcePlantwalker41.startMove)return true;
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;
 float axisX=0,axisY=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",axisX,axisY))return false;
 Zombie*nearest=nullptr;float closest=(std::numeric_limits<float>::max)();
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);if(!Tumble41Enemy(p,z))continue;bool contact=false;
  if(!Tumble41Contact(p,z,contact))return false;if(!contact)continue;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  const float distance=std::abs(x-axisX);if(distance<closest){closest=distance;nearest=z;}}
 d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(nearest);
 d->waterTargetId=nearest?nearest->mNetId:0;d->waterTargetToken=zd?zd->instanceToken:0;
 const float left=float(p->mBoard->GetCellCenterX(0,p->mRow)-1.35*kFusionBasePixelsX);
 const float right=float(p->mBoard->GetCellCenterX(p->mBoard->GetColumnCount()-1,p->mRow)+2.35*kFusionBasePixelsX);
 if(axisX<left||axisX>right){p->Die(0);return true;}
 if(nearest)return true;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 d->sourcePlantwalker41.towards=1;bool found=false;if(!Tumble41SearchSide(p,x,y,-1,found))return false;
 if(found)d->sourcePlantwalker41.towards=0;
 else if(!Tumble41SearchSide(p,x,y,1,found))return false;
 d->sourcePlantwalker41.rollSpeed=found?1.f:.2f;return true;
}
bool Tumble41Effect(Plant*p,uint16_t effect)
{float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 (void)SpawnNativeSourceEffect269(p->mBoard,effect,x,y,p->mRenderOrder+1,true);LawnNet::NetPlaySourceSound284(p->mApp,uint16_t(RandRangeInt(0,2)),.5f,1.f);return true;}
bool Tumble41CircleRaw(Zombie*z,float x,float y,float radius,bool&hit)
{
 std::array<MiasmaPoint41,8>shape{};uint8_t n=0;bool enabled=false;hit=false;
 if(!QueryNativeSourceRawRootCollider41(z,shape,n,enabled))return false;if(!enabled)return true;
 for(unsigned i=0;i<n;++i){shape[i].x=float((shape[i].x-x)/kFusionBasePixelsX);shape[i].y=float((shape[i].y-y)/GetNativeFusionPixelsY(z->mBoard));}
 return TryMiasmaCirclePolygon41(0,0,radius,{shape.data(),n},hit);
}
bool Tumble41ParentAttack(const NativePlant41Key&key,const NativePoisonRecipient41&recipient)
{
 auto*p=Tumble41Resolve(key,false);auto*z=ResolveNativePoisonRecipient41(recipient);if(!p||!z)return true;
 const int raw=GetNativePlantData(p)->sourceAttack41.damage;if(!CanApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))return false;
 (void)ApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false);
 p=Tumble41Resolve(key,false);return !p||Tumble41Effect(p,24);
}
bool Tumble41Attack(Plant*p,Zombie*z)
{
 NativePlant41Key key;NativePoisonRecipient41 victim;
 if(!TryBindNativePlant41(p,key)||!CaptureNativePoisonRecipient41(z,victim))return false;
 if(key.kind==1468){
  const bool frozen=z->mIceTrapCounter>0;const bool icy=GetNativePlantData(p)->sourcePlantwalker41.iceFrozen;
  if(icy){(void)AddNativeColdLevel(z,10,1,true);p=Tumble41Resolve(key,false);z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
   (void)ApplyNativeColdSlowFor41(z,1500,1,true);p=Tumble41Resolve(key,false);z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;}
  int raw=GetNativePlantData(p)->sourceAttack41.damage;
  if(icy)raw=std::bit_cast<int32_t>(uint32_t(raw)*(frozen?8u:2u));
  if(!CanApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false))return false;
  (void)ApplyNativeSourceTypedDamage41(z,1,raw,key.kind,false);p=Tumble41Resolve(key,false);return !p||Tumble41Effect(p,icy?24:32);
 }
 if(!Tumble41ParentAttack(key,victim))return false;
 p=Tumble41Resolve(key,false);z=ResolveNativePoisonRecipient41(victim);if(!p||!z)return true;
 if(key.kind==1465||key.kind==1466){const auto*zd=GetNativeSourceZombieData(z);auto&s=GetNativePlantData(p)->sourcePlantwalker41;const bool red=key.kind==1466;
  if(zd&&NativeSourceSignalRecipient41(zd->kind,red)&&!zd->sourceLostBroken41&&!s.signalUsed){
   float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
   const int col=p->mBoard->PixelToGridX(int(x),int(y)),row=z->mRow;
   if(!CanApplyNativeSourceSignalBreakdown41(z,col,row,red))return false;s.signalUsed=true;return ApplyNativeSourceSignalBreakdown41(z,col,row,red);}
 }
 if(key.kind!=1475)return true;
 const int initialRow=z->mRow;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 std::vector<NativePoisonRecipient41>area;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*q=key.board->mZombies.DataArrayTryToGet(uid);if(!q||q->mDead||q==z||!GetNativeSourceZombieData(q)||GetNativeSourceZombieData(q)->collisionLayer41!=MiasmaSourceLayer41::Zombie||!Tumble41Land(GetNativeFusionZombieStatus(q))||std::abs(q->mRow-initialRow)>=2)continue;
  bool hit=false;if(!Tumble41CircleRaw(q,x,y,2,hit))return false;if(!hit)continue;
  NativePoisonRecipient41 ref;if(!CaptureNativePoisonRecipient41(q,ref))return false;area.push_back(ref);}
 for(const auto&ref:area){p=Tumble41Resolve(key,false);auto*q=ResolveNativePoisonRecipient41(ref);if(!p)return true;if(!q)continue;
  if(!Tumble41ParentAttack(key,ref))return false;p=Tumble41Resolve(key,false);q=ResolveNativePoisonRecipient41(ref);if(!p)return true;if(!q)continue;
  float qx=0,qy=0;if(!GetNativeSourceZombie269NodePoint(q,"Shadow",qx,qy))return false;(void)SpawnNativeSourceEffect269(key.board,166,qx,qy,q->mRenderOrder+1,true);}
 return true;
}
bool Tumble41Event(Plant*p,FusionSourceGraph313Event event,int32_t)
{if(event!=FusionSourceGraph313Event::PlantAnimAttack41)return false;auto*z=Tumble41Target(p);return !Tumble41Enemy(p,z)||Tumble41Attack(p,z);}
bool Tumble41Attribute(const NativePlant41Key&key)
{
 auto*p=Tumble41Resolve(key);if(!p)return true;
 GetNativePlantData(p)->sourcePlantwalker41.startMove=true;
 if(!CrossFadeNativeSourcePlantGraph41(key,SourcePlantwalker41Profile(),SourceAttackPhase41::GatlingShooting,.2f,Tumble41Event))return false;
 if((p=Tumble41Resolve(key)))std::erase(GetNativeContext(key.board)->sourceGridPlantOrder41,key.fullUid);return true;
}
bool Tumble41Terrain(Plant*p)
{if(p->mBoard->IsPoolSquare(p->mPlantCol,p->mRow)){p->Die(0);return false;}return true;}
}
bool ReadNativeSourcePlantwalker41Graph(const Plant*p,FusionSourceGraph313Parameters&input)
{const auto*d=GetNativePlantData(p);if(!d||!SourceTumble41Kind(d->kind))return false;input.attacking=Tumble41Target(p)!=nullptr;input.rollSpeed=d->sourcePlantwalker41.rollSpeed;return true;}
bool MoveNativeSourcePlantwalker41Root(Plant*p,const SourceAttackTimeline41&before,const SourceAttackTimeline41&after,float)
{
 auto*d=GetNativePlantData(p);if(!d||!d->sourcePlantwalker41.ready)return false;
 const auto delta=[](SourceAttackPhase41 phase,uint32_t a,float at,uint32_t b,float bt){return phase==SourceAttackPhase41::GatlingShooting?SourceTumble41WalkAt(b,bt)-SourceTumble41WalkAt(a,at):0.;};
 double movement=delta(before.phase,before.loops,before.seconds,after.loops,after.seconds);
 if(before.blending){const float weight=(std::min)(1.f,(before.fadeElapsed+after.fadeElapsed)*.5f/before.fadeDuration);
  const double outgoing=delta(before.outgoing,before.outgoingLoops,before.outgoingSeconds,after.outgoingLoops,after.outgoingSeconds);movement=outgoing*(1.-weight)+movement*weight;}
 auto&s=d->sourcePlantwalker41;const float old=s.worldX;s.worldX+=float(movement*.2*kFusionBasePixelsX*(s.towards==0?-1:1));
 s.worldY+=p->mBoard->GetPosYBasedOnRow(s.worldX,p->mRow)-p->mBoard->GetPosYBasedOnRow(old,p->mRow);Tumble41NativePosition(p);return true;
}
bool InitializeNativeSourcePlantwalker41(Plant*p)
{
 if(!Tumble41Owned(p)||!NativeSourceDamage41WorldSupported(p->mBoard))return false;
 if(p->mNetGhost||p->mApp->NetIsClient())return true;auto*d=GetNativePlantData(p);
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
 d->sourcePlantwalker41={};auto&s=d->sourcePlantwalker41;s.ready=true;s.worldX=x;s.worldY=y;
 d->sourceAttribute41={true,1.f,-1.f,0.f,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->idleSeconds=0;d->shootSeconds=-1;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=0;d->waterTargetId=d->waterTargetToken=0;
 p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->mState=STATE_READY;p->SetSleeping(false);p->mWakeUpCounter=0;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,p->mPlantCol,p->mRow,cell))return false;
 for(const auto&other:cell)if(other.kind==35)if(auto*q=ResolveNativeAttributePlant41(other))if(auto*c=EditNativeAttributeClock41(q)){
  SourceAttributeClock41 next;if(TryAssignSourceAttributeCountdown41(*c,.01f,next))*c=next;}
 (void)Tumble41Terrain(p);return true;
}
bool UpdateNativeSourcePlantwalker41(Plant*p)
{
 if(const auto*d=GetNativePlantData(p);d&&(d->kind==4000||d->kind==4001)&&FusionUsesSource41Plant(d->kind))return UpdateNativeSourceNightWalker41(p);
 if(!Tumble41Owned(p))return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto*c=GetNativeContext(p->mBoard);
 if(auto i=c->sourcePlantwalkerMoveYield41.find(key.fullUid);i!=c->sourcePlantwalkerMoveYield41.end()){
  const auto pending=i->second;
  if(pending.first!=key.instanceToken)c->sourcePlantwalkerMoveYield41.erase(i);
  else if(pending.second!=key.board->mMainCounter){c->sourcePlantwalkerMoveYield41.erase(i);if(!Tumble41Terrain(p))return true;}}
 if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;
 (void)AdvanceNativeAttributeClock41(p,.01f,Tumble41Attribute);if(!(p=Tumble41Resolve(key)))return true;
 if(!(key.board->mMainCounter&1)){if(!Tumble41Fixed(p))return true;if(!(p=Tumble41Resolve(key)))return true;}
 (void)AdvanceNativeSourcePlantGraph41(key,SourcePlantwalker41Profile(),.01f,false,Tumble41Event);return true;
}
bool NativeSourcePlantwalker41Moving(const Plant*p)
{const auto*d=GetNativePlantData(p);return Tumble41Owned(p)&&d->sourcePlantwalker41.ready&&d->sourcePlantwalker41.startMove;}
bool NativeSourcePlantwalker41Ground(const Plant*p,float&x,float&y)
{const auto*d=GetNativePlantData(p);if(!Tumble41Owned(p)||!d->sourcePlantwalker41.ready)return false;x=d->sourcePlantwalker41.worldX;y=d->sourcePlantwalker41.worldY;return true;}
bool GetNativeSourcePlantwalker41Pose(const Plant*p,const char*&state,float&seconds,const char*&outgoing,float&outSeconds,float&weight)
{
 const auto*d=GetNativePlantData(p);if(d&&(d->kind==4000||d->kind==4001))return GetNativeSourceNightWalker41Pose(p,state,seconds,outgoing,outSeconds,weight);
 if(!Tumble41Owned(p)||!SourcePlantwalker41AttackValid(d->sourceAttack41,d->batchShotCount))return false;
 const auto&profile=SourcePlantwalker41Profile();const auto&t=d->sourceAttack41.timeline;FusionSourceGraph313Parameters input;
 if(!ReadNativeSourcePlantGraph41Input(p,profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float clock,const char*&name,float&time){const auto&s=profile.graph->states[SourcePlantGraph41Index(profile,phase)];name=s.nativeTrack;
  const auto rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));time=rate>0?float((double(loops)*s.duration+clock)/rate):0;};
 sample(t.phase,t.loops,t.seconds,state,seconds);outgoing=nullptr;outSeconds=0;weight=1;
 if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,outgoing,outSeconds);weight=t.fadeElapsed/t.fadeDuration;}return true;
}
void NativeSourcePlantwalker41Moved(Plant*p)
{
 NativePlant41Key key;if(!Tumble41Owned(p)||!TryBindNativePlant41(p,key)||key.app->NetIsClient())return;
 float x=0,y=0;if(!p->GetShadowCenter(x,y))return;auto&s=GetNativePlantData(p)->sourcePlantwalker41;s.worldX=x;s.worldY=y;
 GetNativeContext(key.board)->sourcePlantwalkerMoveYield41[key.fullUid]={key.instanceToken,key.board->mMainCounter};
 if(s.startMove)std::erase(GetNativeContext(key.board)->sourceGridPlantOrder41,key.fullUid);
}
void InfluenceNativeSourcePlantwalker41ByIce(Plant*p)
{
 NativePlant41Key key;if(!Tumble41Owned(p)||GetNativePlantData(p)->kind!=1468||!TryBindNativePlant41(p,key)||key.app->NetIsClient())return;
 auto&s=GetNativePlantData(p)->sourcePlantwalker41;if(s.iceFrozen)return;
 p->mPlantMaxHealth=std::bit_cast<int32_t>(uint32_t(p->mPlantMaxHealth)+500u);s.iceFrozen=true;(void)RecoverNativeSourcePlant41(p,500);
}
bool NativeSourcePlantwalker41Crashed(Plant*p,Zombie*maker)
{if(Tumble41Owned(p)&&GetNativePlantData(p)->kind==4000){if(!GetNativePlantData(p)->sourcePlantwalker41.dying)ApplyNativeSourcePlantDamage(p,20,0);return true;} // Optional Talent10 crush protection is off in the ordinary empty profile.
 if(!Tumble41Owned(p)||GetNativePlantData(p)->kind!=1466)return false;ApplyNativeSourcePlantDamage(p,500,0,maker);return true;}
bool NativeSourcePlantwalker41DamageMaker(Plant*p,Zombie*maker)
{
 if(!Tumble41Owned(p)||GetNativePlantData(p)->kind!=1466||!maker)return true;
 auto*d=GetNativePlantData(p);const auto*zd=GetNativeSourceZombieData(maker);
 if(d->sourcePlantwalker41.signalUsed||!zd||!NativeSourceSignalRecipient41(zd->kind,true)||zd->sourceLostBroken41)return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 if(!CanApplyNativeSourceSignalBreakdown41(maker,p->mPlantCol,p->mRow,true))return false;
 d->sourcePlantwalker41.signalUsed=true;(void)ApplyNativeSourceSignalBreakdown41(maker,p->mPlantCol,p->mRow,true);return Tumble41Resolve(key,false)!=nullptr;
}
void ProjectNativeSourcePlantwalker41Frame(NativeSnapshotFrame&frame)
{
 for(auto&record:frame.plants){auto&d=record.data;if(!FusionUsesSource41Plant(d.kind)||(!SourceTumble41Kind(d.kind)&&d.kind!=4000&&d.kind!=4001)||!d.waterTargetId)continue;
  const bool present=std::any_of(frame.zombieIdentities.begin(),frame.zombieIdentities.end(),[&](const auto&z){return z.id==d.waterTargetId&&z.data==d.waterTargetToken;});
  if(!present){d.waterTargetId=0;d.waterTargetToken=0;}}
}
void AdoptNativeSourcePlantwalker41Position(Plant*p)
{if(Tumble41Owned(p)&&GetNativePlantData(p)->sourcePlantwalker41.ready)Tumble41NativePosition(p);}
