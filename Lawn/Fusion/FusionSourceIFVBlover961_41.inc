// Actual IFVBlover/IFVWingman. The MonoBehaviour uses a genuine AUX lifetime.
namespace IFVBlover961Native41 {
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==961&&FusionUsesSource41Plant(961);}
struct WingKey {
 NativePlant41Key parent;uint32_t uid=0,token=0;uint16_t net=0;
 bool World()const{NativePlant41Facts f;return TryReadNativePlant41(parent,f);}
 Projectile*P()const{if(!World())return nullptr;auto*p=parent.board->mProjectiles.DataArrayTryToGet(uid);const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&!p->mDead&&p->mNetId==net&&s&&s->instanceToken==token&&s->family==NativeWorldRemainder269Family::IFVWingman961_41?p:nullptr;}
};
Projectile* Wingman(Plant*p){
 const auto*d=GetNativePlantData(p);if(!d||!Owned(p))return nullptr;const auto ref=d->sourceIfvWingman961_41;if(!ref.id)return nullptr;
 Projectile*q=nullptr;while(p->mBoard->mProjectiles.IterateNext(q)){const auto*s=GetNativeWorldRemainder269AuxState(q);if(!q->mDead&&q->mNetId==ref.id&&s&&s->instanceToken==ref.token&&s->family==NativeWorldRemainder269Family::IFVWingman961_41&&s->parent.id==p->mNetId&&s->parent.token==d->instanceToken)return q;}return nullptr;}
Plant* Parent(Projectile*q){
 const auto*s=GetNativeWorldRemainder269AuxState(q);if(!s)return nullptr;Plant*p=nullptr;while(q->mBoard->mPlants.IterateNext(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&Owned(p)&&d&&p->mNetId==s->parent.id&&d->instanceToken==s->parent.token&&Wingman(p)==q)return p;}return nullptr;}
bool Bind(Projectile*q,WingKey&k){auto*p=Parent(q);if(!p||!TryBindNativePlant41(p,k.parent))return false;const auto*s=GetNativeWorldRemainder269AuxState(q);k.uid=q->mBoard->mProjectiles.DataArrayGetID(q);k.token=s->instanceToken;k.net=q->mNetId;return k.P()==q;}
bool ReadGraph(const Plant*p,SourceAttackTimeline41&t,uint32_t&e){auto*q=Wingman(const_cast<Plant*>(p));if(!q)return false;const auto&s=GetNativeWorldRemainder269AuxState(q)->ifvWingman961_41;t=s.timeline;e=s.events;return true;}
bool WriteGraph(Plant*p,const SourceAttackTimeline41&t,uint32_t e){auto*q=Wingman(p);if(!q)return false;auto&s=EditNativeWorldRemainder269AuxState(q)->ifvWingman961_41;s.timeline=t;s.events=e;return true;}
bool Parameters(const Plant*p,FusionSourceGraph313Parameters&v){auto*q=Wingman(const_cast<Plant*>(p));if(!q)return false;const auto&s=GetNativeWorldRemainder269AuxState(q)->ifvWingman961_41;v.speed=s.speed;v.shooting=s.shooting;return true;}
const SourcePlantGraph41Profile& WingProfile(){static const auto profile=[](){auto p=SourceIFVWingman961Graph41::profile;p.readState=ReadGraph;p.writeState=WriteGraph;p.readParameters=Parameters;return p;}();return profile;}
void Position(Projectile*p,float x,float y){p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);p->mShadowY=y+float(GetNativeFusionPixelsY(p->mBoard));}
bool RayTouches(float x,float y,const std::array<MiasmaPoint41,8>&points,uint8_t count,Board*b){
 const double px=kFusionBasePixelsX,py=GetNativeFusionPixelsY(b);
 for(unsigned i=0;i<count;++i){const auto&a=points[i];const auto&z=points[(i+1)%count];const double ax=(a.x-x)/px,ay=-(a.y-y)/py,ex=(z.x-a.x)/px,ey=-(z.y-a.y)/py,det=2*ey+ex;
  if(std::abs(det)<1e-12){if(std::abs(2*ay+ax)<1e-10&&(2*ax-ay>=0||2*((z.x-x)/px)+(z.y-y)/py>=0))return true;continue;}
  const double t=(ax*ey-ay*ex)/det,u=(ax*-1-ay*2)/det;if(t>=0&&u>=0&&u<=1)return true;}return false;
}
bool Search(Projectile*p){
 auto&s=EditNativeWorldRemainder269AuxState(p)->ifvWingman961_41;bool shooting=false;Zombie*z=nullptr;
 while(p->mBoard->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mMindControlled||z->mRow!=s.row||!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)))continue;
  std::array<MiasmaPoint41,8>points;uint8_t count=0;bool enabled=false;if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled))return false;if(enabled&&count&&RayTouches(p->mPosX+20,p->mPosY+20,points,count,p->mBoard)){shooting=true;break;}}
 s.shooting=shooting;return true;
}
void Move(Projectile*p){
 auto&s=EditNativeWorldRemainder269AuxState(p)->ifvWingman961_41;auto*b=p->mBoard;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));
 const float box=b->GetCellCenterX(s.column,s.row),x=box-2*px,y=NativeSourceLobberShadowY41(b,box,s.row)-2*py;
 const float dx=(x-p->mPosX-20)/px,dy=-(y-p->mPosY-20)/py,distance=std::hypot(dx,dy);float angle=0;
 if(distance<=.1f){Position(p,x,y);s.nearTarget=true;}
 else {const float step=(std::min)(.06f,distance);Position(p,p->mPosX+20+dx/distance*step*px,p->mPosY+20-dy/distance*step*py);angle=std::atan2(dy,dx);s.nearTarget=false;}
 float delta=std::remainder(angle-p->mRotation,6.28318530718f);p->mRotation+=delta*(s.nearTarget?.04f:.01f);
}
bool Shoot(Plant*owner,FusionSourceGraph313Event event,int32_t){
 if(event!=FusionSourceGraph313Event::PlantAnimShoot41)return false;auto*q=Wingman(owner);WingKey key;if(!q||!Bind(q,key))return false;
 const auto target=GetNativeWorldRemainder269AuxState(q)->ifvWingman961_41;constexpr const char*paths[]={"Body_outter/outmouth ","Body_center/outmouth_1","Body_inner/outmouth_2"};
 for(const char*path:paths){q=key.P();owner=ResolveNativeAttributePlant41(key.parent);if(!q||!owner)return true;float x=0,y=0;int raw=0;
  if(!GetNativeWorldRemainder269AuxNodePoint(q,path,x,y)||!GetNativeSourceAttackDamage41(owner,raw))return false;
  auto*shot=CreateNativeSourceIFVIronPea90_41(key.parent.board,target.row,x,y,raw);if(!shot)return false;if(!key.P())return true;
  auto*d=GetNativeProjectileData(shot);d->sourceFromType41=961;shot->mRotation=std::atan2(-1.f,2.f);shot->mVelX=6.f*2/std::sqrt(5.f)*float(kFusionBasePixelsX)*.01f;shot->mVelY=6.f/std::sqrt(5.f)*float(GetNativeFusionPixelsY(key.parent.board))*.01f;
 }return true;
}
bool SetTarget(Plant*p,int col,int row){
 auto*q=Wingman(p);if(!q||!p->mBoard->IsValidGridCell(col,row))return false;auto&s=EditNativeWorldRemainder269AuxState(q)->ifvWingman961_41;
 s.column=uint8_t(col);s.row=uint8_t(row);s.hasTarget=true;s.shooting=false;q->mRow=row;q->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0);return true;
}
bool SetWingman(Plant*owner){
 NativePlant41Key key;if(!TryBindNativePlant41(owner,key)||!EnsureNativeWorldRemainder269Assets(key.board,NativeWorldRemainder269Family::IFVWingman961_41,0)||key.board->mProjectiles.mSize>=key.board->mProjectiles.mMaxSize)return false;
 float x=0,y=0;if(!GetNativeSourcePlantNodePoint(owner,"Shadow",x,y))return false;if(auto*old=Wingman(owner))old->Die();
 auto*q=CreateNativeAuxiliary269Continuation41(key,owner->mRow,x,y-.5f*float(GetNativeFusionPixelsY(key.board)));if(!q)return false;
 auto*s=EditNativeWorldRemainder269AuxState(q,true);if(!s){q->Die();return false;}s->family=NativeWorldRemainder269Family::IFVWingman961_41;s->instanceToken=key.board->mProjectiles.DataArrayGetID(q);s->parent={owner->mNetId,key.instanceToken};
 auto&v=s->ifvWingman961_41;v.ready=true;v.speed=RandRangeFloat(.95f,1.05f);v.timeline.ready=true;v.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 owner=ResolveNativeAttributePlant41(key);if(!owner){q->Die();return true;}GetNativePlantData(owner)->sourceIfvWingman961_41={q->mNetId,s->instanceToken};Position(q,x,y-.5f*float(GetNativeFusionPixelsY(key.board)));
 if(!SetTarget(owner,owner->mPlantCol,owner->mRow))return false;LawnNet::NetPlaySourceSound284(key.app,83,.5f,1.f);
 // Actual RandomCloud_small126 is an explicit cosmetic tail if no source PS renderer exists.
 if(EnsureNativeSourceEffect269(key.board,126))(void)SpawnNativeSourceEffect269(key.board,126,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),q->mRenderOrder,true);
 return true;
}
bool Blow(Plant*p,FusionSourceGraph313Event event,int32_t){
 if(event!=FusionSourceGraph313Event::PlantAnimBlow41)return false;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;
 std::vector<uint32_t>ids;Zombie*z=nullptr;while(key.board->IterateZombies(z))if(!z->mDead&&!z->mMindControlled&&GetNativeFusionZombieStatus(z)==10){if(!CanAttachNativeSourceBlow41(z))return false;ids.push_back(key.board->mZombies.DataArrayGetID(z));}
 LawnNet::NetPlaySourceSound284(key.app,87,.5f,1.f);for(auto uid:ids){p=ResolveNativeAttributePlant41(key);if(!p)return true;z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead)(void)AttachNativeSourceBlow41(z);}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;if(key.board->mBackground==BACKGROUND_4_FOG)key.board->mFogBlownCountDown=3000;return SetWingman(p);
}
bool Pose(const SourcePlantGraph41Profile&profile,const SourceAttackTimeline41&t,float speed,SourceAttackTimelinePose41&out){
 if(!t.ready)return false;FusionSourceGraph313Parameters input;input.speed=speed;out={};
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const int index=SourcePlantGraph41Index(profile,phase);if(index<0)return false;const auto&s=profile.graph->states[index];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;return true;};
 if(!sample(t.phase,t.loops,t.seconds,out.state,out.seconds))return false;if(t.blending){if(!sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds))return false;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
}
bool IsNativeSourceIFVBlover961_41(const Plant*p){return IFVBlover961Native41::Owned(p);}
bool CanAimNativeSourceIFVBlover961_41(const Plant*p){return IsNativeSourceIFVBlover961_41(p)&&!p->mDead&&p->mIsOnBoard&&IFVBlover961Native41::Wingman(const_cast<Plant*>(p));}
bool AimNativeSourceIFVBlover961_41(Plant*p,int col,int row,bool all){
 using namespace IFVBlover961Native41;NativePlant41Key key;if(!CanAimNativeSourceIFVBlover961_41(p)||!Host(p)||!TryBindNativePlant41(p,key)||!key.board->IsValidGridCell(col,row))return false;
 if(!all)return SetTarget(p,col,row);std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(key.board,list))return false;
 for(const auto&ref:list){if(!(p=ResolveNativeAttributePlant41(key)))return true;auto*q=ResolveNativeAttributePlant41(ref);if(q&&Owned(q)&&Wingman(q))(void)SetTarget(q,col,row);}return true;
}
bool InitializeNativeSourceIFVBlover961_41(Plant*p){
 using namespace IFVBlover961Native41;if(Owned(p)&&GetNativePlantData(p)->sourceAttack41.timeline.ready)return NativePlantSourceAttack41Valid(*GetNativePlantData(p));if(!Owned(p)||!Host(p)||!NativeSourceBlover41WorldSupported(p->mBoard)||!EnsureNativePlantVisuals(p->mBoard,961)||!EnsureNativeWorldRemainder269Assets(p->mBoard,NativeWorldRemainder269Family::IFVWingman961_41,0)||!LawnNet::NetSourceSound284Ready(p->mApp,87)||!EnsureNativeProjectileVisuals(p->mBoard,90)||!EnsureNativeSourceEffect269(p->mBoard,18))return false;
 auto*d=GetNativePlantData(p);if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::DamageOnly,80))return false;
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f);
 d->sourceIfvStartPending961_41=true;d->sourceIfvWingman961_41={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 d->sourceAttribute41={};d->sourceAttributeCount41=0;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;
 p->mState=STATE_READY;p->mStateCountdown=p->mDoSpecialCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDisappearCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return true;
}
bool UpdateNativeSourceIFVBlover961_41(Plant*p){
 using namespace IFVBlover961Native41;if(!Owned(p))return false;if(!Host(p)||p->mDead||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 auto*d=GetNativePlantData(p);if(d->sourceIfvStartPending961_41){d->sourceIfvStartPending961_41=false;d->sourceAttack41.timeline.shootQueued=true;}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;if(NativePlantDisabled363(p)||p->mIsAsleep||p->mSquished)return true;GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;
 (void)AdvanceNativeSourcePlantGraph41(key,SourceIFVBlover961Graph41::profile,.01f,false,Blow);return true;
}
bool UpdateNativeSourceIFVWingman961_41(Projectile*q){
 using namespace IFVBlover961Native41;const auto*raw=GetNativeWorldRemainder269AuxState(q);if(!raw||raw->family!=NativeWorldRemainder269Family::IFVWingman961_41)return false;
 if(!Host(q)||q->mDead||q->mBoard->mPaused||q->mApp->mGameScene!=SCENE_PLAYING)return true;WingKey key;if(!Bind(q,key)){q->Die();return true;}
 auto&v=EditNativeWorldRemainder269AuxState(q)->ifvWingman961_41;
 if(!(q->mBoard->mMainCounter&1)&&v.nearTarget)(void)Search(q);q=key.P();if(!q)return true;
 if(GetNativeWorldRemainder269AuxState(q)->ifvWingman961_41.hasTarget)Move(q);
 auto*p=ResolveNativeAttributePlant41(key.parent);if(!p){q->Die();return true;}(void)AdvanceNativeSourcePlantGraph41(key.parent,WingProfile(),.01f,false,Shoot);return true;
}
bool GetNativeSourceIFVBlover961Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);return IsNativeSourceIFVBlover961_41(p)&&d&&SourceIFVBlover961AttackValid41(d->sourceAttack41,d->batchShotCount)&&IFVBlover961Native41::Pose(SourceIFVBlover961Graph41::profile,d->sourceAttack41.timeline,d->animationSpeed,out);}
bool GetNativeSourceIFVWingman961Pose41(const Projectile*p,SourceAttackTimelinePose41&out){const auto*d=GetNativeWorldRemainder269AuxState(p);return d&&d->family==NativeWorldRemainder269Family::IFVWingman961_41&&SourceIFVWingman961Valid41(d->ifvWingman961_41)&&IFVBlover961Native41::Pose(SourceIFVWingman961Graph41::profile,d->ifvWingman961_41.timeline,d->ifvWingman961_41.speed,out);}
