// UltimateMagnet5A2B60..5A4480, actual LanternMagnet/Magnetshroom parents.
namespace UltimateMagnet944Native41 {
constexpr float tau=6.28318530718f;
bool Owned(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==944&&FusionUsesSource41Plant(944);}
bool World(const NativePlant41Key&k){return SourceMagnetIronCollectNative41::World(k);}
SourceUltimateMagnet944Plant41* State(Plant*p){auto*s=GetNativeEquipmentPlantState(p);return s?&s->sourceUltimate944_41:nullptr;}
Coin* Item(const NativePlant41Key&k,SourceUltimateMagnet944Ref41 r)
{if(!World(k))return nullptr;auto*c=ResolveNativeEquipment(k.board,r.id,r.token);const auto*d=GetNativeEquipmentData(c);return c&&!c->mDead&&d&&d->sourcePlantId==(k.board->mPlants.DataArrayTryToGet(k.fullUid)?k.board->mPlants.DataArrayTryToGet(k.fullUid)->mNetId:0)&&d->sourcePlantToken==k.instanceToken&&d->sourceUltimate944_41.mode?c:nullptr;}
bool Parameters(const Plant*p,FusionSourceGraph313Parameters&v)
{const auto*s=GetNativeEquipmentPlantState(p);if(!s||!Owned(p))return false;v.plantMagnetOrbit94441=!s->sourceUltimate944_41.buckets.empty();return true;}
const SourcePlantGraph41Profile& Profile(){static const auto profile=[](){auto p=SourceUltimateMagnet944Profile41();p.readParameters=Parameters;return p;}();return profile;}
bool Noop(const NativePlant41Key&){return true;}
bool GraphEvent(Plant*,FusionSourceGraph313Event,int32_t){return false;} // This exact controller has no gameplay/SMB events.
bool Countdown(Plant*p,float seconds)
{auto*c=EditNativeAttributeClock41(p);SourceAttributeClock41 next;if(!c||!TryAssignSourceAttributeCountdown41(*c,seconds,next))return false;*c=next;return true;}
bool Touch(Plant*p,Zombie*z,float radius,float x,float y)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)return false;
 std::array<MiasmaPoint41,8>v{};uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,v,n,enabled)||!enabled||!n)return false;
 for(unsigned i=0;i<n;++i){v[i].x=(v[i].x-x)/float(kFusionBasePixelsX);v[i].y=(v[i].y-y)/float(GetNativeFusionPixelsY(p->mBoard));}
 bool hit=false;return TryMiasmaCirclePolygon41(0,0,radius,{v.data(),n},hit)&&hit;
}
bool Land(const Zombie*z){return SourceGloomStatus41(GetNativeFusionZombieStatus(z),z->mMindControlled,true);}
void SourceXY(Board*b,float x,float y,float&sx,float&sy)
{const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(b));sx=(x-b->GetCellCenterX(0,0))/px-4.8f;sy=2.3f-(y-b->GridToPixelY(0,0)-50)/py;}
int Row(Board*b,float x,float y)
{
 // Mouse.GetRow759250: slope branch is Board.boardTag.isRoof(+268).
 float sx=0,sy=0;SourceXY(b,x,y,sx,sy);const int rows=GetNativeFusionRowCount(b);int row;
 if(b->StageHasRoof()&&sx<=1.5f){const float f=sy-sx*.22f-.5f;return f>1.6f?0:int((1.6f-f)/1.4f)+1;}
 if(sy>3.7f)return 0;row=int(((b->StageHasRoof()?4.f:3.7f)-sy)/((b->StageHasRoof()||rows==6)?1.45f:1.67f));return (std::min)(row,rows-1);
}
bool Burst(const NativePlant41Key&key,float x,float y,int row)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;if(GetNativeFireLightLevel(p)<2)return true;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;
 std::vector<NativePoisonRecipient41> hits;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mRow!=row||!Land(z)||!Touch(p,z,1,x,y))continue;
  NativePoisonRecipient41 hit;if(!CaptureNativePoisonRecipient41(z,hit)||!CanApplyNativeSourceTypedDamage41(z,4,raw,944,false))return false;hits.push_back(hit);}
 for(const auto&hit:hits){if(!ResolveNativeAttributePlant41(key))return true;if(auto*z=ResolveNativePoisonRecipient41(hit);z&&!z->mDead)(void)ApplyNativeSourceTypedDamage41(z,4,raw,944,false);}
 if(!ResolveNativeAttributePlant41(key))return true;
 // Source PS48 is visual only; retaining its genuine package is optional to gameplay.
 if(EnsureNativeSourceEffect269(key.board,48))(void)SpawnNativeSourceEffect269(key.board,48,x,y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),true);
 return true;
}
bool CanCapture(const NativePlant41Key&key,FusionEquipmentType type,float x,float y,int row,bool retained=false)
{
 auto*p=ResolveNativeAttributePlant41(key);float ex=0,ey=0;if(!p||!GetNativeSourcePlantNodePoint(p,"Position",ex,ey)||!LawnNet::NetSourceSound284Ready(key.app,83)||!CanCreateNativeEquipmentVisual(key.board,type,true)||(!retained&&!CanCreateNativeDisabledBucket41(key.board,type)))return false;
 if(GetNativeFireLightLevel(p)<2)return true;int raw=0;if(!GetNativeSourceAttackDamage41(p,raw))return false;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&z->mRow==row&&Land(z)&&Touch(p,z,1,x,y)&&!CanApplyNativeSourceTypedDamage41(z,4,raw,944,false))return false;}return true;
}
bool Capture(const NativePlant41Key&key,FusionEquipmentType type,float x,float y,int row,Coin*retained=nullptr)
{
 if(!CanCapture(key,type,x,y,row,retained!=nullptr))return false;
 const auto*old=GetNativeEquipmentData(retained);const SourceUltimateMagnet944Ref41 retainedKey{retained?retained->mNetId:uint16_t(0),old?old->instanceToken:0};
 if(!Burst(key,x,y,row))return false;auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float ex=0,ey=0;
 if(retainedKey.id){retained=ResolveNativeEquipment(key.board,retainedKey.id,retainedKey.token);if(!retained)return false;}
 if(!GetNativeSourcePlantNodePoint(p,"Position",ex,ey)||!LawnNet::NetSourceSound284Ready(key.app,83))return false;
 // Returned106/109 Bucket is the same Coin. All other proven prefab slots
 // lack Bucket and instantiate the real type's own source package instead.
 if(!CanCreateNativeEquipmentVisual(key.board,type,true))return false;
 auto*c=retained?retained:CreateNativeEquipmentForCapture(p,type,x,y,ex,ey);if(!c)return false;
 if(retained&&!BeginNativeEquipmentPull(c,p,ex,ey))return false;
 auto*d=GetNativeEquipmentData(c);d->sourceUltimate944_41.mode=1;d->sourceUltimate944_41.startPending=true;d->disappear=false;
 const SourceUltimateMagnet944Ref41 ref{c->mNetId,d->instanceToken};auto*s=State(p);if(!s)return false;s->buckets.push_back(ref);
 if(s->buckets.size()>1){const auto*first=GetNativeEquipmentData(Item(key,s->buckets.front()));if(!first)return false;const float angle=first->sourceUltimate944_41.angle,step=tau/float(s->buckets.size());
  for(size_t i=1;i<s->buckets.size();++i)if(auto*q=Item(key,s->buckets[i])){float a=angle+float(i)*step;a-=std::floor(a/tau)*tau;GetNativeEquipmentData(q)->sourceUltimate944_41.angle=(std::max)(0.f,(std::min)(tau,a));}}
 if(!Countdown(p,.5f))return false;LawnNet::NetPlaySourceSound284(key.app,83,.5f,1);return true;
}
bool More(const NativePlant41Key&key,Zombie*z,bool&consumed)
{
 consumed=false;const auto*d=GetNativeSourceZombieData(z);if(!d)return false;const auto kind=d->kind;NativePoisonRecipient41 victim;if(!CaptureNativePoisonRecipient41(z,victim))return false;
 if(kind==206){float x=0,y=0;if(!CanRetireNativeSourceZombie313(z,2)||!GetNativeSourceZombie269NodePoint(z,"Superbomb_1",x,y))return false;
  if(!Capture(key,FusionEquipmentType::Jackbox,x,y,z->mRow))return false;if(!World(key))return true;z=ResolveNativePoisonRecipient41(victim);if(z&&!z->mDead&&!RetireNativeSourceZombie313(z,2))return false;consumed=true;return true;}
 if(kind==209||kind==324||kind==325||kind==326){const auto*s=GetNativeHeavyZombie313B(z);if(!s||!s->initialized||s->failed)return false;if(s->lostJumper)return true;
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Zombie_pogo_stick",x,y)||!Capture(key,FusionEquipmentType::Jackbox,x,y,z->mRow))return false;
  if(!World(key))return true;z=ResolveNativePoisonRecipient41(victim);if(z&&!z->mDead&&!NativeHeavyZombie313BActorLoseObject(z,0))return false;consumed=true;return true;}
 if(kind==202||kind==204||(kind>=303&&kind<=306)||(kind>=315&&kind<=317)){
  auto*p=ResolveNativeAttributePlant41(key);int raw=0;if(!p||!GetNativeSourceAttackDamage41(p,raw)||!Countdown(p,.5f))return false;
  if(HasNativeTravelAdvanced369(key.board,27))raw=std::bit_cast<int32_t>(uint32_t(raw)*3u);
  z=ResolveNativePoisonRecipient41(victim);if(z&&!z->mDead&&!ApplyNativeSourceTypedDamage41(z,4,raw,944,false))return false;
 }return true; // Actual base MoreAttrack405280 returns false, even after damage.
}
bool TryZombie(const NativePlant41Key&key,Zombie*z,bool&consumed)
{
 consumed=false;const auto*d=GetNativeSourceZombieData(z);if(!d||z->mDead||z->mMindControlled)return true;const auto*a=FindSourceMagnetAnchor41(d->kind);if(!a)return false;
 int slot=-1;uint8_t raw=0;FusionEquipmentType type=FusionEquipmentType::None;const char*path=nullptr;
 if((d->sourceFirstArmorType41==2||d->sourceFirstArmorType41==4||d->sourceFirstArmorType41==7||d->sourceFirstArmorType41==8)&&d->sourceFirstArmorPresent41){slot=0;raw=d->sourceFirstArmorType41;type=raw==2||raw==8?FusionEquipmentType::Bucket:FusionEquipmentType::Helmet;path=a->firstPath;}
 else if((d->sourceSecondArmorType41==1||d->sourceSecondArmorType41==3)&&d->sourceSecondArmorPresent41){slot=1;raw=d->sourceSecondArmorType41;type=raw==1?FusionEquipmentType::Door:FusionEquipmentType::Ladder;path=a->secondPath;}
 else {uint8_t u=0;if(!QueryNativeUniqueItemType41(z,u))return false;if(u>=1&&u<=5){slot=2;raw=u;const FusionEquipmentType kinds[]={FusionEquipmentType::None,FusionEquipmentType::Jackbox,FusionEquipmentType::Jumper,FusionEquipmentType::Pickaxe,FusionEquipmentType::IronHead,FusionEquipmentType::RedIronHead};type=kinds[u];path=a->uniquePath;}}
 if(slot<0)return More(key,z,consumed);
 std::vector<SourceMagnetIronCollectNative41::Item>plans;if(!SourceMagnetIronCollectNative41::AddPlan(z,slot,raw,type,path,plans))return false;const auto plan=plans.front();const int row=z->mRow;
 if(!CanCapture(key,type,plan.x,plan.y,row))return false;
 Coin*retained=nullptr;
 if(slot==0&&(raw==7||raw==8)){// Source beforeDying precedes the virtual returned Bucket factory.
  GetNativeSourceZombieData(z)->beforeDying=true;retained=DropNativeSourceNutArmorBucket41(z);if(!retained)return false;}
 // Ordinary armor/unique removal precedes AttrackItem; the returned Nut path
 // has its real Die0 after AttrackItem, including all lifetime barriers.
 if(!(slot==0&&(raw==7||raw==8))&&!SourceMagnetIronCollectNative41::Commit(z,plan))return false;
 if(!World(key))return true;if(!Capture(key,type,plan.x,plan.y,row,retained))return false;
 if(slot==0&&(raw==7||raw==8)){z=ResolveNativePoisonRecipient41(plan.victim);if(z&&!z->mDead&&!SourceMagnetIronCollectNative41::Commit(z,plan))return false;}
 consumed=true;return true;
}
bool Search(const NativePlant41Key&key,float radius,int rows)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;y-=.5f*float(GetNativeFusionPixelsY(key.board));
 const bool advanced=HasNativeTravelAdvanced369(key.board,27);unsigned captures=0;std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*z=key.board->mZombies.DataArrayTryToGet(uid);if(!z||z->mDead||z->mMindControlled||std::abs(z->mRow-p->mRow)>rows||!Touch(p,z,radius,x,y))continue;
  bool consumed=false;if(!TryZombie(key,z,consumed))return false;if(consumed&&(!advanced||++captures>=4))return true;}
 // The genuine Ladder grid carrier has its actual .98x2.09 root collider.
 p=ResolveNativeAttributePlant41(key);if(!p)return true;std::vector<uint32_t>ladders;GridItem*g=nullptr;while(key.board->IterateGridItems(g))if(!g->mDead&&g->mGridItemType==GRIDITEM_LADDER&&!g->mFusionCurseLadder41&&std::abs(g->mGridY-p->mRow)<=rows)ladders.push_back(key.board->mGridItems.DataArrayGetID(g));
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));for(auto uid:ladders){if(!ResolveNativeAttributePlant41(key))return true;g=key.board->mGridItems.DataArrayTryToGet(uid);if(!g||g->mDead)continue;
  const int row=g->mGridY;const float gx=key.board->GetCellCenterX(g->mGridX,row)+.3f*px,gy=key.board->GridToPixelY(g->mGridX,row)+50-.6f*py;
  const float dx=(std::max)(std::abs((gx-x)/px)-.98f*.7f*.5f,0.f),dy=(std::max)(std::abs((gy-y)/py)-2.09f*.7f*.5f,0.f);if(dx*dx+dy*dy>radius*radius)continue;
  if(!CanCapture(key,FusionEquipmentType::Ladder,gx,gy,row))return false;g->GridItemDie();if(!World(key))return true;if(!Capture(key,FusionEquipmentType::Ladder,gx,gy,row))return false;if(!advanced||++captures>=4)return true;}
 p=ResolveNativeAttributePlant41(key);return !p||!advanced||Countdown(p,GetNativeFireLightLevel(p)<=0?15.f:GetNativeFireLightLevel(p)==1?11.f:GetNativeFireLightLevel(p)==2?7.5f:5.f);
}
bool Shoot(const NativePlant41Key&key,SourceUltimateMagnet944Ref41 ref)
{
 auto*p=ResolveNativeAttributePlant41(key);auto*c=Item(key,ref);if(!p||!c)return false;int raw=0;float x=0,y=0;if(!GetNativeSourceAttackDamage41(p,raw)||!GetNativeSourcePlantNodePoint(p,"Shoot",x,y))return false;
 x+=10.f*float(kFusionBasePixelsX);float best=(std::numeric_limits<float>::max)();const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));std::vector<uint32_t>order;if(!GetNativeSourceZombieBirthOrder313(key.board,order))return false;
 for(auto uid:order){auto*z=key.board->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->beforeDying||z->mMindControlled||(!Land(z)&&GetNativeFusionZombieStatus(z)!=10))continue;
  std::array<MiasmaPoint41,8>v;uint8_t n=0;bool enabled=false;if(!QueryNativeSourceRawRootCollider41(z,v,n,enabled)||!enabled||!n)continue;float loX=v[0].x,hiX=loX,loY=v[0].y,hiY=loY;for(unsigned i=1;i<n;++i){loX=(std::min)(loX,v[i].x);hiX=(std::max)(hiX,v[i].x);loY=(std::min)(loY,v[i].y);hiY=(std::max)(hiY,v[i].y);}const float cx=(loX+hiX)*.5f,cy=(loY+hiY)*.5f,distance=std::hypot((cx-c->mPosX-20)/px,(cy-c->mPosY-20)/py);if(distance<best){best=distance;x=cx;y=cy;}}
 auto&v=GetNativeEquipmentData(c)->sourceUltimate944_41;v.mode=2;v.damage=raw;SourceXY(key.board,x,y,v.targetX,v.targetY);return true;
}
bool Buckets(const NativePlant41Key&key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;const auto original=State(p)->buckets;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(key.board));
 for(auto it=original.rbegin();it!=original.rend();++it){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=Item(key,*it);if(!c){std::erase(State(p)->buckets,*it);continue;}
  auto&v=GetNativeEquipmentData(c)->sourceUltimate944_41;v.angle+=.01f*tau/3.f;v.existTimer+=.01f;float cx=0,cy=0;if(!GetNativeSourcePlantNodePoint(p,"Shoot",cx,cy))return false;
  const float x=c->mPosX+20+(cx+std::cos(v.angle)*px-c->mPosX-20)*.1f,y=c->mPosY+20+(cy-std::sin(v.angle)*py-c->mPosY-20)*.1f;
  if(!SetNativeSourceUltimateMagnet944ItemPosition41(c,x,y))return false;
  if(v.existTimer>3.f){std::erase(State(p)->buckets,*it);State(p)->bullets.push_back(*it);if(!Shoot(key,*it))return false;}}
 p=ResolveNativeAttributePlant41(key);if(!p)return true;const auto shots=State(p)->bullets;
 for(auto it=shots.rbegin();it!=shots.rend();++it){p=ResolveNativeAttributePlant41(key);if(!p)return true;auto*c=Item(key,*it);if(!c){std::erase(State(p)->bullets,*it);continue;}
  const auto shot=GetNativeEquipmentData(c)->sourceUltimate944_41;float sx=0,sy=0;SourceXY(key.board,c->mPosX+20,c->mPosY+20,sx,sy);float dx=shot.targetX-sx,dy=shot.targetY-sy;const float distance=std::hypot(dx,dy);if(distance>1e-5f){dx/=distance;dy/=distance;}else dx=dy=0;
  float cosine=1,sine=0;if(!GetNativeSourceUltimateMagnet944ItemDirection41(c,cosine,sine))return false;
  const float nx=sx+(cosine*dx-sine*dy)*.2f,ny=sy+(sine*dx+cosine*dy)*.2f;
  const float x=key.board->GetCellCenterX(0,0)+(nx+4.8f)*px,y=key.board->GridToPixelY(0,0)+50+(2.3f-ny)*py;
  if(!SetNativeSourceUltimateMagnet944ItemPosition41(c,x,y))return false;
  if(std::hypot(shot.targetX-nx,shot.targetY-ny)<1.f){const int row=Row(key.board,x,y);if(!CanApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,5,944,shot.damage)||!ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,5,944,shot.damage))return false;
   p=ResolveNativeAttributePlant41(key);if(!p)return true;std::erase(State(p)->bullets,*it);if(auto*same=Item(key,*it))ConsumeNativeEquipment(same);}}
 return true;
}
}
bool IsNativeSourceUltimateMagnet944_41(const Plant*p){return UltimateMagnet944Native41::Owned(p);}
bool InitializeNativeSourceUltimateMagnet944_41(Plant*p)
{
 using namespace UltimateMagnet944Native41;if(!Owned(p)||!Host(p)||!NativeSourceDamage41WorldSupported(p->mBoard)||!EnsureNativePlantVisuals(p->mBoard,944))return false;
 auto*d=GetNativePlantData(p);SourcePlantAttack41State attack;if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,300,0,0,attack))return false;d->sourceAttack41=std::move(attack);d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
 auto*s=GetNativeEquipmentPlantState(p);if(!s)return false;*s={};s->sourceUltimate944_41.ready=true;d->sourceAttribute41={true,0,-1,0,false,0};d->sourceAttributeCount41=0;d->sourceFurnace41={};
 d->animationSpeed=RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.9f,1.1f);(void)RandRangeFloat(.2f,.8f);
 d->idleSeconds=0;d->shootSeconds=-1;d->batchMode=d->damageStage=0;d->batchShotCount=d->batchBagCount=d->batchRageTicks=0;d->productionTicks=d->pendingProductionTicks=0;
 p->mState=STATE_READY;p->mTargetX=p->mTargetY=p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;p->SetSleeping(false);p->mWakeUpCounter=0;RebuildNativeEquipmentGraph(p->mBoard);return NativePlantSourceAttack41Valid(*d)&&NativePlantSourceAttribute41Valid(*d);
}
bool UpdateNativeSourceUltimateMagnet944_41(Plant*p)
{
 using namespace UltimateMagnet944Native41;if(!Owned(p))return false;if(!Host(p)||p->mDead||p->mNetGhost||!p->mIsOnBoard)return true;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return true;
 const bool active=!NativePlantDisabled363(p)&&!p->mIsAsleep&&!p->mSquished;
 if(active){if(!(key.board->mMainCounter&1)){const int light=GetNativeFireLightLevel(p);auto*s=GetNativeEquipmentPlantState(p);if(light>0)s->retainedRowRange=uint8_t(light==1?3:light==2?4:5);float radius=light<=0?2.f:light==1?5.f:light==2?6.f:7.f;if(HasNativeTravelAdvanced369(key.board,26))radius*=2;if(GetNativePlantData(p)->sourceAttribute41.remaining==0)(void)Search(key,radius,s->retainedRowRange);}
  p=ResolveNativeAttributePlant41(key);if(!p)return true;(void)AdvanceNativeAttributeClock41(p,.01f,Noop);}
 if(!Buckets(key))return true;p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(active){GetNativePlantData(p)->idleSeconds+=.01f;(void)AdvanceNativeSourcePlantGraph41(key,Profile(),.01f,false,GraphEvent);}return true;
}
bool GetNativeSourceUltimateMagnet944Pose41(const Plant*p,SourceAttackTimelinePose41&out)
{
 using namespace UltimateMagnet944Native41;if(!Owned(p))return false;const auto*d=GetNativePlantData(p);const auto&t=d->sourceAttack41.timeline;if(!t.ready)return false;FusionSourceGraph313Parameters input;if(!ReadNativeSourcePlantGraph41Input(p,Profile(),t,d->animationSpeed,input))return false;out={};
 const auto sample=[&](SourceAttackPhase41 phase,uint32_t loops,float seconds,const char*&name,float&clock){const int i=SourcePlantGraph41Index(Profile(),phase);if(i<0)return false;const auto&s=Profile().graph->states[i];name=s.nativeTrack;const float rate=FusionSourceGraph313Rate(s,FusionSourceGraph313Multiplier(s,input));clock=rate>0?float((double(loops)*s.duration+seconds)/rate):0;return true;};
 if(!sample(t.phase,t.loops,t.seconds,out.state,out.seconds))return false;if(t.blending){if(!sample(t.outgoing,t.outgoingLoops,t.outgoingSeconds,out.outgoing,out.outgoingSeconds))return false;out.incomingWeight=t.fadeElapsed/t.fadeDuration;}return true;
}
void NativeSourceUltimateMagnet944CoinRemoving41(Coin*c)
{
 const auto*d=GetNativeEquipmentData(c);if(!d||!d->sourceUltimate944_41.mode)return;const SourceUltimateMagnet944Ref41 ref{c->mNetId,d->instanceToken};Plant*p=nullptr;while(c->mBoard->IteratePlants(p))if(IsNativeSourceUltimateMagnet944_41(p))if(auto*s=UltimateMagnet944Native41::State(p)){std::erase(s->buckets,ref);std::erase(s->bullets,ref);}
}
void NativeSourceUltimateMagnet944Removing41(Plant*p)
{
 if(!IsNativeSourceUltimateMagnet944_41(p)||!Current(p)||p->mNetGhost||p->mApp->NetIsClient())return;auto*app=p->mApp;auto*b=p->mBoard;const auto lifetime=GetNativeContextLifetimeSerial41(b);const auto*c=GetNativeContext(b);if(!c)return;const uint32_t epoch=c->epoch;const auto*d=GetNativePlantData(p);const uint16_t owner=p->mNetId;const uint32_t token=d->instanceToken;
 std::vector<SourceUltimateMagnet944Ref41>refs;Coin*coin=nullptr;while(b->IterateCoins(coin))if(const auto*v=GetNativeEquipmentData(coin);v&&v->sourceUltimate944_41.mode&&v->sourcePlantId==owner&&v->sourcePlantToken==token)refs.push_back({coin->mNetId,v->instanceToken});
 for(auto r:refs){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=lifetime)return;const auto*current=GetNativeContext(b);if(!current||current->epoch!=epoch)return;if(auto*q=ResolveNativeEquipment(b,r.id,r.token))RetireNativeEquipment(q,false);}
}
