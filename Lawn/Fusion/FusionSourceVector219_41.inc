// Source VectorPlant5B6BC0..5B7CF0, Corner65AB40..65AF70.
namespace Vector219Native41 {
bool World(Board*b){const auto*c=GetNativeContext(b);return b&&b->mApp&&b->mApp->mBoard==b&&c&&!c->adventureTeardown&&!b->mApp->NetIsClient()&&NativeSourceDamage41WorldSupported(b);}
Projectile* Managed(Board*b,SourceCorner219Ref41 ref){auto*c=GetNativeContext(b);if(!c||!ref.id||!ref.token)return nullptr;for(auto&[uid,s]:c->worldRemainder269Aux)if(s.family==NativeWorldRemainder269Family::Corner219_41&&s.instanceToken==ref.token){auto*q=b->mProjectiles.DataArrayTryToGet(uid);if(q&&!q->mDead&&q->mNetId==ref.id)return q;}return nullptr;}
Projectile* Unity(Board*b,SourceCorner219Ref41 ref){auto*q=Managed(b,ref);const auto*s=GetNativeWorldRemainder269AuxState(q);return s&&!s->corner219_41.disposed?q:nullptr;}
SourceCorner219Ref41 Ref(Projectile*p){const auto*s=GetNativeWorldRemainder269AuxState(p);return p&&s?SourceCorner219Ref41{p->mNetId,s->instanceToken}:SourceCorner219Ref41{};}
SourceCorner219Ref41 Grid(Board*b,int col,int row){const auto*c=GetNativeContext(b);if(!c||!b->IsValidGridCell(col,row))return {};const auto cell=uint8_t(row*10+col);for(auto&r:c->sourceCornerGrid219_41)if(r.cell==cell)return r.corner;return {};}
void PutGrid(Board*b,int col,int row,SourceCorner219Ref41 ref){auto&v=GetNativeContext(b)->sourceCornerGrid219_41;const auto cell=uint8_t(row*10+col);auto i=std::lower_bound(v.begin(),v.end(),cell,[](const auto&r,uint8_t n){return r.cell<n;});if(i==v.end()||i->cell!=cell)v.insert(i,{cell,ref});else i->corner=ref;}
void Dispose(Board*b,SourceCorner219Ref41 ref){if(auto*q=Unity(b,ref))EditNativeWorldRemainder269AuxState(q)->corner219_41.disposed=true;}
void Facing(Plant*p,uint8_t facing){if(auto*d=GetNativePlantData(p))d->sourceVector219_41.facing=facing;}
uint8_t Direction(Board*b,Projectile*from,Projectile*to){const auto*a=GetNativeWorldRemainder269AuxState(from);const auto*c=GetNativeWorldRemainder269AuxState(to);return a&&c?SourceCorner219Direction41(a->corner219_41.column,from->mRow,c->corner219_41.column,to->mRow):0;}
bool Find(Plant*p){auto&v=GetNativePlantData(p)->sourceVector219_41;auto ref=Grid(p->mBoard,p->mPlantCol,p->mRow);if(!Unity(p->mBoard,ref))ref=CreateNativeSourceCorner219_41(p->mBoard,p->mPlantCol,p->mRow);auto*q=Managed(p->mBoard,ref);if(!q)return false;v.corner=ref;const auto next=GetNativeWorldRemainder269AuxState(q)->corner219_41.next;Facing(p,Unity(p->mBoard,next)?Direction(p->mBoard,q,Unity(p->mBoard,next)):0);return true;}
void Load(Board*b,SourceCorner219Ref41 owner,int32_t packed,Plant*p){auto*q=Managed(b,owner);if(!q)return;auto*s=EditNativeWorldRemainder269AuxState(q);if(!packed){s->corner219_41.next={};return;}const int col=uint16_t(uint32_t(packed)),row=int16_t(uint32_t(packed)>>16);auto next=Grid(b,col,row);auto*target=Unity(b,next);if(!target)return;s->corner219_41.next=next;if(p)Facing(p,Direction(b,q,target));}
void Save(Plant*p){auto*d=GetNativePlantData(p);auto*q=Managed(p->mBoard,d->sourceVector219_41.corner);const auto*s=GetNativeWorldRemainder269AuxState(q);auto*next=s?Unity(p->mBoard,s->corner219_41.next):nullptr;if(!next){d->sourceAttributeCount41=0;return;}const auto*n=GetNativeWorldRemainder269AuxState(next);const uint32_t packed=uint16_t(n->corner219_41.column)|(uint32_t(uint16_t(next->mRow))<<16);d->sourceAttributeCount41=int32_t(packed);}
// Source GetActive, preserving the independent current SpriteRenderer color.
bool Active(Plant*p){return NativeSourcePlantActiveOrdinary41(p);}
void Collect(Board*b){auto*c=GetNativeContext(b);if(!c)return;std::vector<uint32_t>marked,queue;
 const auto mark=[&](SourceCorner219Ref41 ref){if(auto*q=Managed(b,ref)){const uint32_t uid=b->mProjectiles.DataArrayGetID(q);if(std::find(marked.begin(),marked.end(),uid)==marked.end()){marked.push_back(uid);queue.push_back(uid);}}};
 for(auto&[uid,s]:c->worldRemainder269Aux)if(s.family==NativeWorldRemainder269Family::Corner219_41&&!s.corner219_41.disposed)if(auto*q=b->mProjectiles.DataArrayTryToGet(uid))mark(Ref(q)); // Live Unity GameObjects are rooted by Board.background.
 for(auto&r:c->sourceCornerGrid219_41)mark(r.corner);
 for(auto&[uid,d]:c->plants)if(d.kind==219&&b->mPlants.DataArrayTryToGet(uid))mark(d.sourceVector219_41.corner);
 for(auto&[uid,d]:c->sourceZombies)if(b->mZombies.DataArrayTryToGet(uid))mark(d.sourceTargetCorner219_41);
 for(auto&v:c->sourceVector219Yields41)mark(v.corner);
 while(!queue.empty()){const auto uid=queue.back();queue.pop_back();auto i=c->worldRemainder269Aux.find(uid);if(i!=c->worldRemainder269Aux.end())mark(i->second.corner219_41.next);}
 std::vector<uint32_t>dead;for(auto&[uid,s]:c->worldRemainder269Aux)if(s.family==NativeWorldRemainder269Family::Corner219_41&&std::find(marked.begin(),marked.end(),uid)==marked.end())dead.push_back(uid);
 for(auto uid:dead)if(auto*q=b->mProjectiles.DataArrayTryToGet(uid))q->Die();
}
void Physics(Projectile*p){auto*s=EditNativeWorldRemainder269AuxState(p);if(!s||s->corner219_41.disposed)return;auto&corner=s->corner219_41;if(!Unity(p->mBoard,corner.next))return;auto*c=GetNativeContext(p->mBoard);if(!c||!c->zombieVisuals)return;
 const float x=p->mPosX+20,y=p->mPosY+20,px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));std::vector<std::pair<uint32_t,uint32_t>>list;
 for(auto&[uid,d]:c->sourceZombies)if(auto*z=p->mBoard->mZombies.DataArrayTryToGet(uid))if(!z->mDead&&FusionUsesSource41Zombie(d.kind))list.emplace_back(uid,d.instanceToken);
 const auto app=p->mApp;const auto board=p->mBoard;const auto life=GetNativeContextLifetimeSerial41(board);const auto epoch=c->epoch;const auto ownerUid=board->mProjectiles.DataArrayGetID(p),ownerToken=s->instanceToken;
 for(auto[uid,token]:list){if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=life)return;c=GetNativeContext(board);if(!c||c->epoch!=epoch||c->adventureTeardown)return;
  p=board->mProjectiles.DataArrayTryToGet(ownerUid);s=EditNativeWorldRemainder269AuxState(p);if(!p||!s||s->instanceToken!=ownerToken||s->corner219_41.disposed)return;
  auto*z=board->mZombies.DataArrayTryToGet(uid);auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->instanceToken!=token||z->mMindControlled||d->collisionLayer41!=MiasmaSourceLayer41::Zombie||z->mRow!=p->mRow||Unity(board,d->sourceTargetCorner219_41))continue;
  std::array<MiasmaPoint41,8>poly{};uint8_t count=0;bool enabled=false;if(!c->zombieVisuals->MiasmaRootCollider41(z,poly,count,enabled,true)||!enabled)continue;
  for(size_t n=0;n<count;++n){poly[n].x=float((poly[n].x-x)/px);poly[n].y=float((poly[n].y-y)/py);}bool touches=false;if(!TryMiasmaCirclePolygon41(0,0,.5,std::span<const MiasmaPoint41>(poly.data(),count),touches)||!touches)continue;
  float ax=0,ay=0;if(!NativeSourcePoint313(z,"axis",ax,ay))continue;const float cx=(x-board->GetCellCenterX(0,p->mRow))/px-4.8f;
  // Native simulation timeScale is one; pause is handled before this 50Hz step.
  if(std::abs(ax-cx)>=.1f)continue;const auto next=s->corner219_41.next;if(!Unity(board,next))continue;
  if(s->corner219_41.jump&&FusionDayZombie273Pole(d->kind)){const int status=GetNativeFusionZombieStatus(z);if(status==2)(void)StartNativeSourceCornerPoleJump219_41(z);else if(status==0)d->sourceTargetCorner219_41=next;}
  else d->sourceTargetCorner219_41=next;
  // Source turn is a desired horizontal facing, not a toggle on every Stay.
  const bool right=s->corner219_41.turn;if(NativeSourceFacingRight41(z)!=right){if(SetNativeSourceFacing41(z,right))(void)AdjustNativeSourceAxis313(z,ax,ay);}
 }
}
}
bool IsNativeSourceVector219_41(const Plant*p){const auto*d=GetNativePlantData(p);return d&&d->kind==219&&FusionUsesSource41Plant(219);}
SourceCorner219Ref41 CreateNativeSourceCorner219_41(Board*b,int col,int row,bool jump,bool turn,int road){if(!Vector219Native41::World(b)||!b->IsValidGridCell(col,row))return {};if(!road)road=GetNativeFusionRowCount(b)==6?6:5;if(road!=5&&road!=6)return {};
 const float sx=-4.8f+1.35f*col,sy=2.3f-row*(road==6?1.45f:1.67f)+.5f;auto*p=CreateNativeAuxiliary269Carrier(b,row,BoardX(b,sx),BoardY(b,sy));if(!p)return {};auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return {};}*s={};s->family=NativeWorldRemainder269Family::Corner219_41;s->instanceToken=b->mProjectiles.DataArrayGetID(p);s->corner219_41={true,false,col,{},jump,turn,road};const auto ref=Vector219Native41::Ref(p);Vector219Native41::PutGrid(b,col,row,ref);return ref;
}
bool SetNativeSourceCorner219Next41(Board*b,SourceCorner219Ref41 owner,SourceCorner219Ref41 next){if(!Vector219Native41::World(b)||!SourceCorner219RefShape41(next))return false;auto*q=Vector219Native41::Managed(b,owner);if(!q||(next.id&&!Vector219Native41::Managed(b,next)))return false;EditNativeWorldRemainder269AuxState(q)->corner219_41.next=next;return true;}
bool InitializeNativeSourceVector219_41(Plant*p){if(!IsNativeSourceVector219_41(p))return false;auto*d=GetNativePlantData(p);(void)RandRangeFloat(.9f,1.1f); // Actual independent SetPlant348 draw; zero intervals perform no other draws.
 d->sourceVector219_41={};d->sourceAttribute41={};d->sourceFurnace41={};d->sourceAttack41.timeline={};d->sourceAttack41.timeline.ready=true;d->sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;d->batchShotCount=d->batchMode=d->batchBagCount=d->batchRageTicks=d->damageStage=d->productionTicks=d->pendingProductionTicks=0;d->idleSeconds=0;d->shootSeconds=-1;p->mState=STATE_READY;p->mLaunchCounter=p->mShootingCounter=p->mStateCountdown=p->mDoSpecialCountdown=0;return true;
}
bool UpdateNativeSourceVector219_41(Plant*p){if(!IsNativeSourceVector219_41(p))return false;if(!Vector219Native41::World(p->mBoard)||p->mDead||p->mNetGhost||p->mBoard->mPaused)return true;auto*d=GetNativePlantData(p);auto&s=d->sourceVector219_41;
 if(!s.startPhase){if(!Vector219Native41::Find(p))return true;s.startPhase=1;GetNativeContext(p->mBoard)->sourceVector219Yields41.push_back({p->mBoard->mPlants.DataArrayGetID(p),d->instanceToken,s.corner,d->sourceAttributeCount41,p->mBoard->mMainCounter,false});}
 if(Vector219Native41::Active(p)){NativePlant41Key key;if(TryBindNativePlant41(p,key))(void)AdvanceNativeSourcePlantGraph41(key,SourceVector219Graph41::profile,.01f,false,[](Plant*,FusionSourceGraph313Event,int32_t){return false;});auto*q=Vector219Native41::Managed(p->mBoard,s.corner);const auto*c=GetNativeWorldRemainder269AuxState(q);s.green=c&&Vector219Native41::Unity(p->mBoard,c->corner219_41.next);}
 // Actual ordinary supported source world has no customEdit/SuperRandom tag.
 // Those advanced scene tags are not inferred from the native random bank UI.
 return true;
}
bool CanAimNativeSourceVector219_41(const Plant*p){if(!IsNativeSourceVector219_41(p)||!p||p->mDead||!p->mIsOnBoard)return false;const auto*d=GetNativePlantData(p);const auto*c=GetNativeContext(p->mBoard);if(!c||!NativeSourceDamage41WorldSupported(p->mBoard)||!d->sourceVector219_41.startPhase)return false;
 // OrdinaryAdventureDefault binds customEdit=false/isIZ=false. Raised25 remains
 // the real external status field and is the ordinary source click alternative.
 return d->batchMode==25;
}
bool AimNativeSourceVector219_41(Plant*p,int col,int row){if(!CanAimNativeSourceVector219_41(p)||!Vector219Native41::World(p->mBoard)||!p->mBoard->IsValidGridCell(col,row))return false;auto*d=GetNativePlantData(p);auto*q=Vector219Native41::Managed(p->mBoard,d->sourceVector219_41.corner);if(!q)return false;
 std::vector<NativePlant41Key>cell;if(!CaptureNativeSourcePlantGridCellOrder41(p->mBoard,col,row,cell))return false;Plant*target=nullptr;for(auto&key:cell)if(key.kind==219){target=ResolveNativeAttributePlant41(key);break;}
 if(!target){EditNativeWorldRemainder269AuxState(q)->corner219_41.next={};Vector219Native41::Facing(p,0);return true;} // Source intentionally does not Save here.
 if(target==p||(target->mPlantCol!=p->mPlantCol&&target->mRow!=p->mRow)){const bool self=target==p;LawnNet::NetPlaySourceSound284(p->mApp,26,.5f,1.f);auto*b=p->mBoard;b->DisplayAdvice(self?_S("The Arrow cannot point to itself!"):_S("The Target must be on the same lane or same column!"),MESSAGE_STYLE_HINT_LONG,ADVICE_NONE);if(b->mAdvice){b->mAdvice->mDuration=b->mAdvice->mDisplayTime=self?300:700;}return true;}
 const auto ref=GetNativePlantData(target)->sourceVector219_41.corner;auto*next=Vector219Native41::Managed(p->mBoard,ref);if(!next)return false;auto&s=EditNativeWorldRemainder269AuxState(q)->corner219_41;s.next=ref;const auto facing=Vector219Native41::Direction(p->mBoard,q,next);s.turn=facing==1;Vector219Native41::Facing(p,facing);Vector219Native41::Save(p);return true;
}
void RemoveNativeSourceVector219_41(Plant*p){if(!IsNativeSourceVector219_41(p)||!Vector219Native41::World(p->mBoard)||p->mNetGhost)return;auto*d=GetNativePlantData(p);auto*c=GetNativeContext(p->mBoard);const auto uid=p->mBoard->mPlants.DataArrayGetID(p);for(auto&task:c->sourceVector219Yields41)if(task.fullUid==uid&&task.token==d->instanceToken){task.retired=true;task.target=d->sourceAttributeCount41;task.corner=d->sourceVector219_41.corner;}Vector219Native41::Dispose(p->mBoard,d->sourceVector219_41.corner);}
void StepNativeSourceVector219_41(Board*b){if(!Vector219Native41::World(b)||b->mPaused||!CanApplyNativeFusionGameplay(b))return;auto*c=GetNativeContext(b);auto&tasks=c->sourceVector219Yields41;
 for(size_t i=0;i<tasks.size();){const auto task=tasks[i];if(task.startingTick==b->mMainCounter){++i;continue;}tasks.erase(tasks.begin()+i);auto*p=b->mPlants.DataArrayTryToGet(task.fullUid);auto*d=GetNativePlantData(p);if(!d||d->instanceToken!=task.token||d->kind!=219)p=nullptr;
  const auto ref=p?d->sourceVector219_41.corner:task.corner;const auto saved=p?d->sourceAttributeCount41:task.target;Vector219Native41::Load(b,ref,saved,p);if(p)d->sourceVector219_41.startPhase=2;
 }
 if((b->mMainCounter&1)==0&&c->sourceCorner219LastPhysicsTick41!=b->mMainCounter){c->sourceCorner219LastPhysicsTick41=b->mMainCounter;std::vector<uint32_t>ids;for(auto&[uid,s]:c->worldRemainder269Aux)if(s.family==NativeWorldRemainder269Family::Corner219_41)ids.push_back(uid);
  auto*app=b->mApp;const auto life=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;for(auto uid:ids){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=life)return;const auto*now=GetNativeContext(b);if(!now||now->epoch!=epoch||now->adventureTeardown)return;if(auto*q=b->mProjectiles.DataArrayTryToGet(uid))Vector219Native41::Physics(q);}
 }
 Vector219Native41::Collect(b);
}
bool NativeSourceCorner219Moving41(const Zombie*z){const auto*d=GetNativeSourceZombieData(z);if(!z||!d||!FusionUsesSource41Zombie(d->kind))return false;auto*q=Vector219Native41::Unity(z->mBoard,d->sourceTargetCorner219_41);return q&&q->mRow!=z->mRow;}
NativeSourceCorner219MoveScope41::NativeSourceCorner219MoveScope41(Zombie*value):z(value){if(!z||!Vector219Native41::World(z->mBoard)||z->mDead||z->mNetGhost)return;auto*d=GetNativeSourceZombieData(z);if(!d||!d->sourceTargetCorner219_41.id)return;auto*q=Vector219Native41::Unity(z->mBoard,d->sourceTargetCorner219_41);if(!q||q->mRow==z->mRow){d->sourceTargetCorner219_41={};return;}if(!NativeSourcePoint313(z,"axis",x,y))return;board=z->mBoard;app=z->mApp;lifetime=GetNativeContextLifetimeSerial41(board);epoch=GetNativeContext(board)->epoch;uid=board->mZombies.DataArrayGetID(z);token=d->instanceToken;pixelX=z->mPosX;active=true;}
NativeSourceCorner219MoveScope41::~NativeSourceCorner219MoveScope41(){if(!active||!app||app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=lifetime)return;const auto*c=GetNativeContext(board);if(!c||c->epoch!=epoch||c->adventureTeardown)return;z=board->mZombies.DataArrayTryToGet(uid);auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||!d||d->instanceToken!=token)return;auto*q=Vector219Native41::Unity(board,d->sourceTargetCorner219_41);if(!q){d->sourceTargetCorner219_41={};return;}const float delta=z->mPosX-pixelX;if(!std::isfinite(delta)||!delta)return;
 const int sign=z->mRow>q->mRow?1:-1;const float nextY=y+sign*.8f*std::abs(delta/float(kFusionBasePixelsX));float targetY=0;if(!NativeSourceRowLandY313(board,x,q->mRow,targetY))return;
 const bool arrived=(nextY-targetY)*sign>=0;int nextRow=z->mRow;if(arrived){nextRow=q->mRow;}else{float distance=100000;for(int row=0;row<GetNativeFusionRowCount(board);++row){float land=0;if(!NativeSourceRowLandY313(board,x,row,land))continue;const float a=std::abs(nextY-land);if(a<distance){distance=a;nextRow=row;}}}
 const int oldRow=z->mRow;z->mRow=nextRow;if(!AdjustNativeSourceAxis313(z,x,nextY)){z->mRow=oldRow;z->mPosX=pixelX;z->mX=int(pixelX);return;}if(arrived)d->sourceTargetCorner219_41={};z->mRenderOrder+=Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,nextRow,0)-Board::MakeRenderOrder(RENDER_LAYER_ZOMBIE,oldRow,0);
}
