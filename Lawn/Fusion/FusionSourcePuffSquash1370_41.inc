// Own PuffSquash:Plant, not LittleSquash AUX or inherited Squash damage alias.
namespace PuffSquash1370Native41 {
SourceIronVector41 Read(Board*b,float x,float y){return {(x-b->GetCellCenterX(0,0))/float(kFusionBasePixelsX)-4.8f,2.3f-(y-b->GridToPixelY(0,0)-50)/float(GetNativeFusionPixelsY(b)),0};}
bool Point(Plant*p,const char*path,SourceIronVector41&v){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,path,x,y))return false;v=Read(p->mBoard,x,y);return true;}
bool ZombiePoint(Zombie*z,SourceIronVector41&v){float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;v=Read(z->mBoard,x,y);return true;}
void Root(Plant*p,SourceIronVector41 value){auto&s=GetNativePlantData(p)->sourcePuffSquash1370_41;const auto delta=value-s.root;s.root=value;p->mX+=int(delta.x*float(kFusionBasePixelsX));p->mY-=int(delta.y*float(GetNativeFusionPixelsY(p->mBoard)));}
bool Axis(Plant*p,SourceIronVector41 value){SourceIronVector41 now;if(!Point(p,"Shadow",now))return false;Root(p,GetNativePlantData(p)->sourcePuffSquash1370_41.root+value-now);return true;}
bool Circle(Plant*p,SourceIronVector41 center,float radius,std::vector<NativePoisonRecipient41>&hits)
{
 std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(p->mBoard,order))return false;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));const float x=p->mBoard->GetCellCenterX(0,0)+(center.x+4.8f)*px,y=p->mBoard->GridToPixelY(0,0)+50+(2.3f-center.y)*py;
 for(auto uid:order){auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false,hit=false;if(!QueryNativeSourceRawRootCollider41(z,poly,n,enabled))return false;if(!enabled||n<3)continue;
  for(unsigned i=0;i<n;++i){poly[i].x=(poly[i].x-x)/px;poly[i].y=(poly[i].y-y)/py;}if(!TryMiasmaCirclePolygon41(0,0,radius,{poly.data(),n},hit))return false;
  if(hit){NativePoisonRecipient41 key;if(!CaptureNativePoisonRecipient41(z,key))return false;hits.push_back(key);}}
 return true;
}
bool Allowed(Plant*p,Zombie*z){return z&&!z->mDead&&z->mRow==p->mRow&&!z->mMindControlled&&!SourceLittleSquash41Dodge(GetNativeFusionZombieStatus(z));}
bool Next(Plant*p)
{
 auto*d=GetNativePlantData(p);auto&s=d->sourcePuffSquash1370_41;if(s.status==2){s.status=3;d->sourceAttack41.timeline.shoot2Queued=true;return true;}if(s.status)return true;
 SourceIronVector41 axis;if(!Point(p,"Shadow",axis))return false;auto center=axis;center.x=1.35f*float(p->mPlantCol)-4.8f;std::vector<NativePoisonRecipient41>hits;if(!Circle(p,center,1.5f,hits))return false;
 Zombie*best=nullptr;float closest=(std::numeric_limits<float>::max)();for(auto ref:hits){auto*z=ResolveNativePoisonRecipient41(ref);if(!Allowed(p,z))continue;SourceIronVector41 pos;if(!ZombiePoint(z,pos))return false;const float distance=SourceIronLength41(pos-axis);if(distance<closest){closest=distance;best=z;}}
 if(!best){if(s.back){s.timer=.5f;return true;}s.target=axis+SourceIronVector41{2,1.5f,0};s.target.x=center.x+(d->sourcePuffPlace41==1?.25f:d->sourcePuffPlace41==2?-.25f:0);s.back=true;}
 else{SourceIronVector41 pos;float vx=0,vy=0;if(!ZombiePoint(best,pos)||!QueryNativeSourceZombieKinematics41(best,vx,vy))return false;s.target=pos+SourceIronVector41{vx/float(kFusionBasePixelsX)*.5f,-vy/float(GetNativeFusionPixelsY(p->mBoard))*.5f+1.5f,0};s.back=false;}
 d->sourceAttack41.timeline.shootQueued=true;return true;
}
bool Position(Plant*p)
{
 auto&s=GetNativePlantData(p)->sourcePuffSquash1370_41;SourceIronVector41 axis;if(!Point(p,"Shadow",axis))return false;
 if(s.status==1){const auto delta=s.target-axis;const float distance=SourceIronLength41(delta);if(distance>1e-5f)axis=axis+delta*(.13f/distance);if(!Axis(p,axis))return false;SourceIronVector41 moved;if(!Point(p,"Shadow",moved))return false;if(SourceIronLength41(s.target-moved)<=.13f){s.status=2;s.timer=.2f;return Axis(p,s.target);}return true;}
 if(s.status!=3)return true;float ground=0;if(!NativeSourceRowLandY313(p->mBoard,axis.x,p->mRow,ground))return false;const uint8_t slot=GetNativePlantData(p)->sourcePuffPlace41;ground+=slot?-.1f:.35f;ground+=.3f;if(p->mBoard->GetFlowerPotAt(p->mPlantCol,p->mRow))ground+=.1f;
 if(axis.y>ground){Root(p,s.root+SourceIronVector41{0,-s.moveSpeed*.04f,0});if(!Point(p,"Shadow",axis))return false;}if(axis.y<=ground){axis.y=ground;return Axis(p,axis);}return true;
}
bool Crash(Plant*p)
{
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;SourceIronVector41 axis;if(!Point(p,"Shadow",axis))return false;std::vector<NativePoisonRecipient41>hits;if(!Circle(p,axis,.5f,hits))return false;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 for(auto ref:hits){if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*z=ResolveNativePoisonRecipient41(ref);if(Allowed(p,z))(void)ApplyNativeSourceTypedDamage41(z,11,raw,1370,false);}
 if(!(p=ResolveNativeAttributePlant41(key)))return true;LawnNet::NetPlaySourceSound284(key.app,74,.3f,1.f);if((p=ResolveNativeAttributePlant41(key))){auto&s=GetNativePlantData(p)->sourcePuffSquash1370_41;s.status=0;s.timer=.3f;s.colliderEnabled=true;}return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t)
{if(e==FusionSourceGraph313Event::LittleSquashAnimJump41){auto&s=GetNativePlantData(p)->sourcePuffSquash1370_41;s.status=1;s.colliderEnabled=false;return true;}return e==FusionSourceGraph313Event::LittleSquashAnimCrash41&&Crash(p);}
}
bool IsNativeSourcePuffSquash1370_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==1370&&FusionUsesSource41Plant(1370);}
bool PuffSquash1370Graph41::Input(const Plant*p,FusionSourceGraph313Parameters&i){if(!IsNativeSourcePuffSquash1370_41(p))return false;i.speed=GetNativePlantData(p)->sourceTowerNutSpeed41*GetNativeSourceAttackSpeedFactor41(p);return true;}
void NativeSourcePuffSquash1370Projected41(Plant*p)
{if(!IsNativeSourcePuffSquash1370_41(p))return;auto&s=GetNativePlantData(p)->sourcePuffSquash1370_41;if(!s.ready)return;s.ready=false;SourceIronVector41 root;const bool okay=PuffSquash1370Native41::Point(p,"",root);s.ready=true;if(okay)s.origin=s.root=root;}
bool InitializeNativeSourcePuffSquash1370_41(Plant*p)
{
 if(!IsNativeSourcePuffSquash1370_41(p)||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead||!NativeSourceDamage41WorldSupported(p->mBoard))return false;auto*d=GetNativePlantData(p);d->animationSpeed=RandRangeFloat(.9f,1.1f);d->sourceTowerNutSpeed41=RandRangeFloat(.9f,1.1f);
 if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,0.f))return false;d=GetNativePlantData(p);auto&s=d->sourcePuffSquash1370_41;s={};if(!PuffSquash1370Native41::Point(p,"",s.root))return false;s.origin=s.root;s.ready=s.back=s.colliderEnabled=true;s.timer=.3f;s.moveSpeed=8;
 d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41(17);d->sourceAttribute41={};d->sourceAttributeCount41=0;d->sourceFurnace41={};d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->waterTargetId=d->waterTargetToken=0;d->idleSeconds=0;d->shootSeconds=-1;p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourcePuffSquash1370_41(Plant*p)
{
 if(!IsNativeSourcePuffSquash1370_41(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;auto&s=GetNativePlantData(p)->sourcePuffSquash1370_41;if(!s.ready)return true;
 // Actual parent freeMoving1 water projection precedes this Update; prefab moveSpeed8.
 if(key.board->GetGridSquareTypeAt(p->mPlantCol,p->mRow)==GRIDSQUARE_POOL){auto root=s.origin;root.y+=GetNativeSourceGridWaterLevel41(key.board,p->mPlantCol,p->mRow);PuffSquash1370Native41::Root(p,root);}
 if(s.timer>0){s.timer-=.01f;if(s.timer<=0&&!PuffSquash1370Native41::Next(p))return true;}
 if(!PuffSquash1370Native41::Position(p)||!(p=ResolveNativeAttributePlant41(key)))return true;
 (void)AdvanceNativeSourcePlantGraph41(key,PuffSquash1370Graph41::profile,NativePlantDisabled363(p)||p->mIsAsleep?0.f:.01f,true,PuffSquash1370Native41::Event);return true;
}
bool CrashedNativeSourcePuffSquash1370_41(Plant*p,Zombie*z)
{if(!IsNativeSourcePuffSquash1370_41(p))return false;if(!Host(p)||!NativeSourceDamage41WorldSupported(p->mBoard))return true;if(z&&!z->mDead)ApplyNativeSourcePlantDamage(p,GetNativeSourceZombieBiteDamage(z,50),0);return true;} // Actual ordinary Crashed ignoreslevel/sound; no maker means no damage.
bool GetNativeSourcePuffSquash1370Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{if(!IsNativeSourcePuffSquash1370_41(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;const auto&g=PuffSquash1370Graph41::profile;if(!SourcePuffSquash1370AttackValid41(d->sourceAttack41,d->batchShotCount))return false;const auto sample=[&](SourceAttackPhase41 ph,uint32_t loops,float seconds,const char*&name,float&clock){const auto&state=g.graph->states[SourcePlantGraph41Index(g,ph)];name=state.nativeTrack;clock=float((double(loops)*state.duration+seconds)/(state.speed*d->animationSpeed));};out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;}
