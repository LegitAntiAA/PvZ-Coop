// Source PinkOnion567120/330/490/4D0/990/BF0 and Attacking577610.
namespace Pink973Native41 {
using World=Prism34Native41::World;
bool SameRef(FusionWorld269Reference a,FusionWorld269Reference b){return a.id==b.id&&a.token==b.token;}
Zombie* Allocated(Board*b,FusionWorld269Reference r){const auto*c=GetNativeContext(b);if(!c||!r.id||!r.token)return nullptr;for(auto&[uid,d]:c->sourceZombies){if(d.instanceToken!=r.token)continue;auto*z=b->mZombies.DataArrayTryToGet(uid);if(z&&z->mNetId==r.id)return z;}return nullptr;}
bool Line(const World&w,float x,float y,float tx,float ty,float added,int row){if(!w.Same())return false;NativeWorld269BeamState beam;beam.ownerId=w.owner.id;beam.ownerToken=w.owner.token;beam.startX=x;beam.startY=y;beam.endX=tx;beam.endY=ty;beam.width=.2f+added;beam.sortingRow=row;beam.sourceLaserStyle41=5;return CreateNativeWorld269BeamCarrier(w.key.board,beam)!=nullptr;}
bool Apply(const World&w,FusionWorld269Reference ref,int raw){
 if(!w.Same())return false;auto*z=Allocated(w.key.board,ref);const auto*data=GetNativeSourceZombieData(z);if(!z||!data)return true;const bool before=data->beforeDying;const auto hp=GetNativeFusionZombieHealth(z);
 if(!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,0,raw,973,false);if(!w.Same())return false;z=Allocated(w.key.board,ref);data=GetNativeSourceZombieData(z);if(!z||!data)return true;
 const bool killed=(!before&&data->beforeDying)||(hp>0&&GetNativeFusionZombieHealth(z)<1&&!data->beforeDying);
 if(killed){std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(w.key.board,list))return false;std::vector<NativePlant41Key>lours;for(const auto&key:list)if(key.kind==926)lours.push_back(key);
  if(!lours.empty()){const auto key=lours[size_t(RandRangeInt(0,int(lours.size())-1))];if(auto*p=ResolveNativeAttributePlant41(key))(void)SupplyNativeSourceCattailLour926_41(p,true);}}
 if(!w.Same())return false;z=Allocated(w.key.board,ref);if(auto*d=GetNativeSourceZombieData(z)){d->sourceArmor41-=NativeSourceIsLeaderZombie41(d->kind)?1.f:3.f;if(d->sourceArmor41<0)d->sourceArmor41=0;}return true;
}
bool Center(Board*b,Zombie*z,float&x,float&y){std::array<MiasmaPoint41,8>points;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,points,n,enabled)||!enabled||!n)return false;float l=points[0].x,r=l,t=points[0].y,bottom=t;for(unsigned i=1;i<n;++i){l=(std::min)(l,float(points[i].x));r=(std::max)(r,float(points[i].x));t=(std::min)(t,float(points[i].y));bottom=(std::max)(bottom,float(points[i].y));}x=(l+r)*.5f;y=(t+bottom)*.5f;return true;}
bool RayPolygon(float x,float y,float tx,float ty,std::span<const MiasmaPoint41>p,double&entry){
 if(p.size()<3)return false;const double dx=tx-x,dy=ty-y;double area=0;for(size_t i=0;i<p.size();++i)area+=p[i].x*p[(i+1)%p.size()].y-p[(i+1)%p.size()].x*p[i].y;double lo=0,hi=1;const double sign=area>=0?1:-1;
 for(size_t i=0;i<p.size();++i){const auto a=p[i],b=p[(i+1)%p.size()];const double ex=b.x-a.x,ey=b.y-a.y,c=sign*(ex*(y-a.y)-ey*(x-a.x)),v=sign*(ex*dy-ey*dx);if(std::abs(v)<1e-12){if(c<0)return false;continue;}const double k=-c/v;if(v>0)lo=(std::max)(lo,k);else hi=(std::min)(hi,k);if(lo>hi)return false;}entry=lo;return hi>=0&&lo<=1;
}
bool Pulse(const World&w,SourcePink973Chain41&c,size_t index){
 if(!w.Same())return false;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(w.key.board,order))return false;std::vector<FusionWorld269Reference>candidates;
 for(auto uid:order){auto*z=w.key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&!SameRef(Ref(z),c.target)&&SourcePink973InLand41(GetNativeFusionZombieStatus(z))&&Prism34Native41::Sphere(w.key.board,z,c.x,c.y,3))candidates.push_back(Ref(z));}
 if(candidates.empty())return false;std::vector<FusionWorld269Reference>pool;int32_t least=(std::numeric_limits<int32_t>::max)();
 for(auto r:candidates){const auto it=std::find_if(c.counts.begin(),c.counts.end(),[&](const auto&q){return SameRef(q.zombie,r);});if(it==c.counts.end())pool.push_back(r);else least=(std::min)(least,it->count);}
 if(pool.empty())for(auto r:candidates){const auto it=std::find_if(c.counts.begin(),c.counts.end(),[&](const auto&q){return SameRef(q.zombie,r);});if(it!=c.counts.end()&&it->count==least)pool.push_back(r);}
 const auto chosen=pool[size_t(RandRangeInt(0,int(pool.size())-1))];auto*target=Allocated(w.key.board,chosen);float x=0,y=0;if(!target||!Center(w.key.board,target,x,y))return false;
 const int row=target->mRow;int previousRow=c.targetRow;if(auto*z=Allocated(w.key.board,c.target))previousRow=z->mRow;auto found=std::find_if(c.counts.begin(),c.counts.end(),[&](const auto&q){return SameRef(q.zombie,chosen);});if(found==c.counts.end())c.counts.push_back({chosen,1});else ++found->count;
 if(auto*p=w.PlantNow())if(auto*s=EditNativeWorld269PlantState(p);s&&index<s->pinkChains973_41.size())s->pinkChains973_41[index]=c;
 if(!Line(w,c.x,c.y,x,y,0,(std::max)(previousRow,row)))return false;
 std::vector<std::pair<double,FusionWorld269Reference>>hits;
 for(auto uid:order){auto*z=w.key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;std::array<MiasmaPoint41,8>poly;uint8_t n=0;bool enabled=false;double entry=0;if(QueryNativeSourceRawRootCollider41(z,poly,n,enabled)&&enabled&&RayPolygon(c.x,c.y,x,y,{poly.data(),n},entry))hits.push_back({entry,Ref(z)});}
 std::stable_sort(hits.begin(),hits.end(),[](const auto&a,const auto&b){return a.first<b.first;});
 // RaycastAll applies own ApplyDamage, then selected endpoint is hit again.
 for(const auto&hit:hits){if(!w.Same())return false;auto*z=Allocated(w.key.board,hit.second);if(z&&!z->mMindControlled&&SourcePink973InLand41(GetNativeFusionZombieStatus(z)))if(!Apply(w,hit.second,c.raw))return false;}
 if(!Apply(w,chosen,c.raw))return false;if(!w.Same())return false;LawnNet::NetPlaySourceSound284(w.key.app,128,.1f,1);c.x=x;c.y=y;c.target=chosen;c.targetRow=row;return true;
}
void Chains(Plant*p){World w(p);auto*s=EditNativeWorld269PlantState(p);if(!s)return;size_t left=s->pinkChains973_41.size(),index=0;
 while(left--){p=w.PlantNow();if(!p)return;s=EditNativeWorld269PlantState(p);if(!s||index>=s->pinkChains973_41.size())return;auto c=s->pinkChains973_41[index];c.remaining-=.01f;if(c.remaining>0){s->pinkChains973_41[index++]=std::move(c);continue;}
  if(c.phase==1){c.phase=2;c.left=std::bit_cast<int32_t>(uint32_t(s->contributors)*3u+5u);c.counts={{c.target,1}};}
  if(c.left<=0){s->pinkChains973_41.erase(s->pinkChains973_41.begin()+index);continue;}--c.left;c.remaining=.02f;
  // Commit wait/counter before managed damage callbacks; live state is rebound.
  s->pinkChains973_41[index]=c;const bool keep=Pulse(w,c,index);p=w.PlantNow();if(!p)return;s=EditNativeWorld269PlantState(p);if(!s||index>=s->pinkChains973_41.size())return;
  if(keep)s->pinkChains973_41[index++]=std::move(c);else s->pinkChains973_41.erase(s->pinkChains973_41.begin()+index);
 }
}
bool Attribute(const NativePlant41Key&key){auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;World w(p);const auto*state=GetNativeWorld269PlantState(p);if(!state)return false;
 if(state->main)if(auto*z=Prism34Native41::Nearest(p,false)){auto*s=EditNativeWorld269PlantState(p);s->zombies[0]=Ref(z);s->contributors=0;auto*d=GetNativePlantData(p);d->batchMode=11;d->sourceAttack41.timeline.shootQueued=true;
  std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(key.board,list))return false;
  for(const auto&otherKey:list){p=w.PlantNow();if(!p)return true;auto*other=ResolveNativeAttributePlant41(otherKey);if(!other||other==p||otherKey.kind!=973)continue;auto*od=GetNativePlantData(other);auto*os=EditNativeWorld269PlantState(other);if(!os)return false;SourceAttributeClock41 clock;if(!TryAssignSourceAttributeCountdown41(od->sourceAttribute41,1.4f,clock))return false;od->sourceAttribute41=clock;od->batchMode=11;od->sourceAttack41.timeline.shootQueued=true;os->receiver=w.owner;s=EditNativeWorld269PlantState(p);s->contributors=std::bit_cast<int32_t>(uint32_t(s->contributors)+1u);}
  if(w.Same())LawnNet::NetPlaySourceSound284(key.app,127,.4f,1);
 }
 p=w.PlantNow();if(!p)return true;SourceAttributeClock41 clock;if(!TryAssignSourceAttributeCountdown41(GetNativePlantData(p)->sourceAttribute41,1.5f,clock))return false;GetNativePlantData(p)->sourceAttribute41=clock;return true;
}
bool Shoot(Plant*p){World w(p);const auto*s=GetNativeWorld269PlantState(p);if(!s||!w.Same())return false;const auto saved=*s;float x=0,y=0;if(!Muzzle(p,x,y))return false;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;const int damage=Prism34Native41::Damage((float(saved.contributors)*1.5f+1)*float(raw));
 struct Clear{World w;~Clear(){if(auto*p=w.PlantNow())if(auto*s=EditNativeWorld269PlantState(p)){s->zombies[0]={};s->receiver={};}}}clear{w};
 if(auto*z=Prism34Native41::Target(w.key.board,saved.zombies[0])){float tx=0,ty=0;if(!Prism34Native41::EndPoint(z,tx,ty))return false;const auto ref=Ref(z);const int row=z->mRow;
  if(!Line(w,x,y,tx,ty,(std::min)(.25f,float(saved.contributors)*.05f),(std::max)(w.row,row)))return false;LawnNet::NetPlaySourceSound284(w.key.app,128,.5f,1);(void)ApplyNativeSourceTypedDamage41(z,0,damage,973,false);
  p=w.PlantNow();if(!p)return true;SourcePink973Chain41 c;c.x=tx;c.y=ty;c.raw=damage/2;c.target=ref;c.targetRow=row;EditNativeWorld269PlantState(p)->pinkChains973_41.push_back(std::move(c));return true;
 }
 if(auto*receiver=ResolvePlant(w.key.board,saved.receiver)){float tx=0,ty=0;if(!Muzzle(receiver,tx,ty))return false;return Line(w,x,y,tx,ty,0,(std::max)(w.row,receiver->mRow));}
 if(auto*z=Prism34Native41::Nearest(p,true)){float tx=0,ty=0;if(!Prism34Native41::EndPoint(z,tx,ty))return false;if(!Line(w,x,y,tx,ty,0,(std::max)(w.row,z->mRow)))return false;(void)ApplyNativeSourceTypedDamage41(z,0,damage,973,false);if(w.Same())LawnNet::NetPlaySourceSound284(w.key.app,128,.5f,1);}return true;
}
bool Event(Plant*p,FusionSourceGraph313Event e,int32_t){if(e==FusionSourceGraph313Event::PlantDefaultStatus41){GetNativePlantData(p)->batchMode=0;return true;}return e==FusionSourceGraph313Event::PlantAnimShoot41&&Shoot(p);}
}
bool IsNativeSourcePinkOnion973_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==973&&FusionUsesSource41Plant(973);}
bool IsNativeSourcePinkOnion973Main41(const Plant*p){const auto*s=GetNativeWorld269PlantState(p);return IsNativeSourcePinkOnion973_41(p)&&s&&s->main;}
bool SetNativeSourcePinkOnion973Main41(Plant*p){if(!IsNativeSourcePinkOnion973_41(p)||!Prism34Native41::Host(p))return false;std::vector<NativePlant41Key>list;if(!CaptureNativeSourcePlantListOrder41(p->mBoard,list))return false;for(auto key:list)if(key.kind==973)if(auto*other=ResolveNativeAttributePlant41(key))if(auto*s=EditNativeWorld269PlantState(other))s->main=false;auto*s=EditNativeWorld269PlantState(p);if(!s)return false;s->main=true;return true;}
bool InitializeNativeSourcePinkOnion973_41(Plant*p){if(!IsNativeSourcePinkOnion973_41(p)||!Prism34Native41::Host(p))return false;auto*d=GetNativePlantData(p);if(d->sourceAttack41.timeline.ready)return true;float x=0,y=0;if(!Muzzle(p,x,y))return false;const float speed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);const float initial=1.5f*RandRangeFloat(.2f,.8f);if(!InitializeNativeSourceAttack41(p,SourcePlantAttack41Policy::PlainPlant,initial))return false;d=GetNativePlantData(p);d->animationSpeed=speed;d->sourceAttribute41={true,1.5f,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->batchMode=d->damageStage=d->batchShotCount=d->batchBagCount=d->batchRageTicks=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;auto*s=EditNativeWorld269PlantState(p,true);if(!s)return false;*s={};p->mState=STATE_READY;p->mStateCountdown=p->mLaunchCounter=p->mShootingCounter=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;return SetNativeSourcePinkOnion973Main41(p)&&NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);}
bool UpdateNativeSourcePinkOnion973_41(Plant*p){using namespace Pink973Native41;if(!IsNativeSourcePinkOnion973_41(p))return false;if(!Prism34Native41::Host(p)||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;World w(p);Chains(p);p=w.PlantNow();if(!p)return true;if(!StepNativeSourceAttack41(p,.01f,1,false))return true;if(!NativePlantDisabled363(p)&&!p->mIsAsleep){(void)AdvanceNativeAttributeClock41(p,.01f,Attribute);p=w.PlantNow();if(!p)return true;GetNativePlantData(p)->idleSeconds+=.01f*GetNativePlantData(p)->animationSpeed;(void)AdvanceNativeSourcePlantGraph41(w.key,SourcePinkOnion973Graph41::profile,.01f,false,Event);}return true;}
void NativeSourcePinkOnion973ZombieRemoving41(Zombie*z){if(!z||!z->mBoard)return;auto*c=GetNativeContext(z->mBoard);const auto*d=GetNativeSourceZombieData(z);if(!c||!d)return;const auto ref=Ref(z);for(auto&[uid,state]:c->worldPlants269)for(auto&chain:state.pinkChains973_41)if(Pink973Native41::SameRef(chain.target,ref))chain.targetRow=z->mRow;}

bool GetNativeSourcePinkOnion973Pose41(const Plant*p,SourceAttackTimelinePose41&out){const auto*d=GetNativePlantData(p);
 if(!IsNativeSourcePinkOnion973_41(p)||!SourcePinkOnion973AttackValid41(d->sourceAttack41,d->batchShotCount))return false;const auto&t=d->sourceAttack41.timeline;
 FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,SourcePinkOnion973Graph41::profile,t,d->animationSpeed,input))return false;
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&time){const auto&st=SourcePinkOnion973Graph41::states[SourcePlantGraph41Index(SourcePinkOnion973Graph41::profile,phase)];name=st.nativeTrack;const float rate=FusionSourceGraph313Rate(st,FusionSourceGraph313Multiplier(st,input));time=rate>0?float((double(loops)*st.duration+seconds)/rate):0;};
 out={};sample(t.phase,t.loops,t.seconds,out.state,out.seconds);if(t.blending){sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds);out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
