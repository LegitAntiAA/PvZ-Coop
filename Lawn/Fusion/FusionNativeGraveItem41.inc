// Source normal Grave0..9 has no Collider2D. Start/SetLayer add none in this
// ordinary profile; do not invent a physical bullet receiver from its dead method.
namespace {
bool GraveGridWorld41(const Board*b)
{const auto*c=GetNativeContext(b);const auto*d=c?FindFusionCampaign41(c->sourceCampaign41Key):nullptr;
 return Current(b)&&c&&c->adventure.enabled&&d&&!d->registeredLevelData&&d->scene==1&&(d->key.mode==0||d->key.mode==10);}
struct GraveGridWorldKey41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit GraveGridWorldKey41(Board*p):b(p),app(p->mApp),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)->epoch){}
 bool Same()const{return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
};
std::vector<std::pair<int,int>> GraveGridCells41(Board*b,bool removeExisting)
{
 std::vector<std::pair<int,int>> out;for(int col=b->GetColumnCount()-5;col<b->GetColumnCount();++col)for(int row=0;row<GetNativeFusionRowCount(b);++row)
  if(!removeExisting||!b->GetGraveStoneAt(col,row))out.emplace_back(col,row);return out;
}
bool GraveGridPreviews41(Board*b)
{
 auto*c=GetNativeContext(b);if(!c||!c->zombieVisuals)return false;
 const auto*d=FindFusionCampaign41(c->sourceCampaign41Key);if(!d)return false;std::string why;
 const auto ensure=[&](uint16_t kind){return c->zombieVisuals->EnsurePreview(b->mApp,kind,why);};
 for(auto kind:{uint16_t(0),uint16_t(2),uint16_t(4)})if(!ensure(kind))return false;
 if(d->key.mode==10)for(auto kind:d->roster)if(!ensure(kind))return false;
 return true;
}
bool GraveGridSpawnRoom41(Board*b,unsigned extra)
{
 const auto*d=FindFusionCampaign41(GetNativeContext(b)->sourceCampaign41Key);if(!d)return false;
 std::vector<uint16_t> pool=d->key.mode==10?std::vector<uint16_t>(d->roster.begin(),d->roster.end()):std::vector<uint16_t>{0,2,4};if(pool.empty())return false;
 FusionSourceDeathBudget319 maximum;
 for(auto kind:pool){FusionSourceDeathBudget319 own;const uint16_t one[]={kind};if(!GetNativeSourceZombieBirthBudget319(b,one,own))return false;
#define GRAVE_MAX41(field) maximum.field=(std::max)(maximum.field,own.field)
  GRAVE_MAX41(zombies);GRAVE_MAX41(projectiles);GRAVE_MAX41(reanimations);GRAVE_MAX41(attachments);GRAVE_MAX41(coins);GRAVE_MAX41(droppedCards);GRAVE_MAX41(particleSystems);GRAVE_MAX41(emitters);
#undef GRAVE_MAX41
 }
 GridItem*g=nullptr;while(b->IterateGridItems(g))if(!g->mDead&&g->mFusionGraveItem41.ready)extra+=unsigned(g->mFusionGraveItem41.rises.size());
 FusionSourceDeathBudget319 total;for(unsigned i=0;i<extra;++i)if(!AddFusionSourceDeathBudget319(total,maximum,total))return false;
 return CanAllocateNativeSourceBudget319(b,total);
}
bool GraveGridAdvanceRise41(Board*b,uint32_t uid,size_t index)
{
 auto*g=b->mGridItems.DataArrayTryToGet(uid);if(!g||g->mDead||index>=g->mFusionGraveItem41.rises.size())return true;
 auto&r=g->mFusionGraveItem41.rises[index];
 // MoveNext first advances immediately; future yields use this same .01dt.
 // Grave root is GetBoxY+.1; target is Mouse.GetLandY=GetBoxY on Night.
 if(r.offsetY< -.1f){r.offsetY+=3.5f*.01f;return true;}
 const auto kind=r.kind;const int row=g->mGridY;const float rootX=g->mPosX;
 g->mFusionGraveItem41.rises.erase(g->mFusionGraveItem41.rises.begin()+index);
 auto*c=GetNativeContext(b);if(c->adventureEnemyCount>0)--c->adventureEnemyCount;
 GraveGridWorldKey41 key(b);NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=row;request.positioned=true;request.shadowX=rootX;if(NativeSourceHammer19_41World(b))request.fromWave=c->adventureScheduler.wave;
 auto*z=SpawnNativeSourceZombie(b,request);if(!key.Same())return true;if(!z)return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y))return false;z->mPosX+=rootX-x;z->mX=int(z->mPosX);if(NativeSourceHammer19_41World(b))NativeSourceHammer19Born41(z);
 return true;
}
}
GridItem* CreateNativeSourceGraveItem41(Board*b,int col,int row)
{
 if(!GraveGridWorld41(b)||b->mApp->NetIsClient()||!b->IsValidGridCell(col,row)||b->GetGraveStoneAt(col,row)||b->mGridItems.mSize>=b->mGridItems.mMaxSize||!EnsureNativeSourceGraveItemVisuals41(b))return nullptr;
 // Actual filtered Objects.gravePrefabs order is0..9 (LoadGraves746B40).
 const int variant=BoardRandomInteger(b,0,10);auto*g=b->mGridItems.DataArrayAlloc();if(!g)return nullptr;
 g->mBoard=b;g->mApp=b->mApp;g->mGridItemType=GRIDITEM_GRAVESTONE;g->mGridItemState=GRIDITEM_STATE_NORMAL;g->mGridX=col;g->mGridY=row;
 g->mPosX=float(b->GetCellCenterX(col,row));g->mPosY=float(b->GridToPixelY(col,row)+50)-.1f*float(GetNativeFusionPixelsY(b));
 g->mRenderOrder=Board::MakeRenderOrder(RENDER_LAYER_GRAVE_STONE,row,3);g->mNetId=b->NetAllocId();g->mGridItemCounter=0;g->mFusionGraveItem41={};g->mFusionGraveItem41.ready=true;g->mFusionGraveItem41.variant=uint8_t(variant);
 const uint32_t uid=b->mGridItems.DataArrayGetID(g);GraveGridWorldKey41 key(b);std::vector<NativePlant41Key> plants;
 if(!CaptureNativeSourcePlantListOrder41(b,plants,false))return nullptr;
 for(const auto&plant:plants){auto*p=ResolveNativeAttributePlant41(plant);if(!p||p->mPlantCol!=col||p->mRow!=row)continue;
  uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return nullptr;if(!(tags&1u))p->Die(0); // Actual Grave.Start calls Plant.Die slot35, not Crashed slot36.
  if(!key.Same())return nullptr;g=b->mGridItems.DataArrayTryToGet(uid);if(!g||g->mDead)return nullptr;
 }
 // Particle9 and119 remain explicit cosmetic tails, no legacy number alias.
 return g;
}
bool InitializeNativeSourceNightGraves41(Board*b,std::string*error)
{
 if(!GraveGridWorld41(b)||GetNativeContext(b)->adventure.run.cycle>1)return true;
 if(b->mApp->NetIsClient())return true;
 if(!EnsureNativeSourceGraveItemVisuals41(b,error)||!GraveGridPreviews41(b))return false;
 auto cells=GraveGridCells41(b,false);if(b->mGridItems.mMaxSize-b->mGridItems.mSize<cells.size()){if(error)*error="Source whole grave native peak unavailable.";return false;}
 const int difficulty=GetNativeContext(b)->adventure.sourceDifficulty;
 const int base=(GetNativeSourceStarMissionResult41(b,14,2)?1:2)*difficulty*2;
 GraveGridWorldKey41 key(b);
 for(int i=0;i<BoardRandomInteger(b,base+3,base+5);++i){if(cells.empty())break;
  const int index=BoardRandomInteger(b,0,int(cells.size()));const auto cell=cells[index];
  if(!CreateNativeSourceGraveItem41(b,cell.first,cell.second))return !key.Same();if(!key.Same())return true;cells.erase(cells.begin()+index);
 }
 return true;
}
bool SupplyNativeSourceGraveItem41(Board*b)
{
 if(!GraveGridWorld41(b)||b->mApp->NetIsClient())return false;auto cells=GraveGridCells41(b,true);if(cells.empty())return true;
 if(!EnsureNativeSourceGraveItemVisuals41(b)||b->mGridItems.mSize>=b->mGridItems.mMaxSize)return false;
 const auto cell=cells[BoardRandomInteger(b,0,int(cells.size()))];return CreateNativeSourceGraveItem41(b,cell.first,cell.second)!=nullptr;
}
bool SummonNativeSourceGraveItem41(GridItem*g)
{
 if(!g||g->mDead||!g->mFusionGraveItem41.ready||!GraveGridWorld41(g->mBoard)||g->mApp->NetIsClient())return false;
 Board*b=g->mBoard;Plant*p=nullptr;while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&p->mPlantCol==g->mGridX&&p->mRow==g->mGridY&&d&&(d->kind==239||d->kind==361))return true;}
 if(g->mFusionGraveItem41.rises.size()>=256||!GraveGridPreviews41(b)||!GraveGridSpawnRoom41(b,1))return false;
 const auto*d=FindFusionCampaign41(GetNativeContext(b)->sourceCampaign41Key);if(!d)return false;
 // Ordinary initial0/2/4 draw occurs even when Star's roster overwrites it.
 const uint16_t normal[]={0,2,4},bungi[]={0,2,4,33,9,32};uint16_t kind=NativeSourceHammer19_41World(b)?bungi[BoardRandomInteger(b,0,6)]:normal[BoardRandomInteger(b,0,3)];
 if(d->key.mode==10){if(d->roster.empty())return false;kind=d->roster[BoardRandomInteger(b,0,int(d->roster.size()))];}
 NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=g->mGridY;request.positioned=true;request.shadowX=g->mPosX;
 if(!CanSpawnNativeSourceZombie(b,request))return false;
 const auto uid=b->mGridItems.DataArrayGetID(g);g->mFusionGraveItem41.rises.push_back({kind,-3});++GetNativeContext(b)->adventureEnemyCount;
 return GraveGridAdvanceRise41(b,uid,g->mFusionGraveItem41.rises.size()-1);
}
bool NativeSourceGraveItemWave41(Board*b,int,bool final)
{
 if(!final||!GraveGridWorld41(b))return true;std::vector<uint32_t> ids;GridItem*g=nullptr;while(b->IterateGridItems(g))if(!g->mDead&&g->mFusionGraveItem41.ready)ids.push_back(b->mGridItems.DataArrayGetID(g));
 GraveGridWorldKey41 key(b);for(auto uid:ids){g=b->mGridItems.DataArrayTryToGet(uid);if(g&&!g->mDead&&!SummonNativeSourceGraveItem41(g))return false;if(!key.Same())return true;}return true;
}
bool StepNativeSourceNightGraves41(Board*b)
{
 if(!GraveGridWorld41(b)||b->mApp->NetIsClient())return true;std::vector<uint32_t> ids;GridItem*g=nullptr;while(b->IterateGridItems(g))if(!g->mDead&&g->mFusionGraveItem41.ready)ids.push_back(b->mGridItems.DataArrayGetID(g));
 GraveGridWorldKey41 key(b);for(auto uid:ids){g=b->mGridItems.DataArrayTryToGet(uid);if(!g||g->mDead)continue;
  const size_t count=g->mFusionGraveItem41.rises.size();for(size_t i=count;i-->0;){if(!GraveGridAdvanceRise41(b,uid,i))return false;if(!key.Same())return true;}
 }return true;
}
bool DamageNativeSourceGraveItem41(GridItem*g,int raw)
{
 if(!g||g->mDead||!g->mFusionGraveItem41.ready||!GraveGridWorld41(g->mBoard)||g->mApp->NetIsClient())return false;
 g->mFusionGraveItem41.health-=float(raw);if(g->mFusionGraveItem41.health<=0)g->GridItemDie();return true;
}
void UpdateNativeSourceGraveItem41(GridItem*g)
{
 if(!g||g->mDead||!g->mFusionGraveItem41.ready||g->mNetGhost||!g->mApp||g->mApp->NetIsClient()||g->mApp->mBoard!=g->mBoard||g->mBoard->mPaused)return;
 if(g->mGridItemCounter<100)++g->mGridItemCounter; // One existing native animation clock, canonical in raw body.
}
void NativeSourceGraveItemRemoving41(GridItem*g)
{
 // Source DieEvent only decrements the logical graveCount (native GetGraveStoneAt
 // derives current live items). Destroy cancels owned coroutine children; its
 // source iterator has no finally decrement of its temporary enemyCount lease.
 if(g&&g->mFusionGraveItem41.ready)g->mFusionGraveItem41.rises.clear();
}
