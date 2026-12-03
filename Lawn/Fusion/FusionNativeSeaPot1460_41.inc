// Exact SeaPot:Pot, including independent per-owner TryAddUnique contributions.
namespace {
bool SeaPot1460World41(const Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&NativeSourcePlantDamage41WorldSupported(b);}
bool SeaPot1460Owned41(const Plant*p)
{const auto*d=GetNativePlantData(p);return p&&d&&d->kind==1460&&FusionUsesSource41Plant(1460)&&SeaPot1460World41(p->mBoard);}
NativeSeaPot1460State41* SeaPot1460State41(Plant*p)
{
 if(!SeaPot1460Owned41(p)||p->mApp->NetIsClient()||p->mNetGhost)return nullptr;
 auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);const auto uid=p->mBoard->mPlants.DataArrayGetID(p);
 if(!c||!uid||!d->instanceToken)return nullptr;auto&s=c->sourceSeaPot1460_41[(uint64_t(uid)<<32)|d->instanceToken];
 if(s.token!=d->instanceToken){s={};s.token=d->instanceToken;}s.column=p->mPlantCol;s.row=p->mRow;return &s;
}
bool SeaPot1460WetCell41(Board*b,int col,int row)
{for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy)if(b->IsValidGridCell(col+dx,row+dy)&&b->IsPoolSquare(col+dx,row+dy))return true;return false;}
void SeaPot1460Add41(Board*b,NativeSeaPot1460State41&s)
{
 for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy){const int col=s.column+dx,row=s.row+dy;
  if(!b->IsValidGridCell(col,row))continue;const std::pair<int,int>cell{col,row};
  if(std::find(s.affectedGrids.begin(),s.affectedGrids.end(),cell)==s.affectedGrids.end())s.affectedGrids.push_back(cell);
 }
}
}
bool NativeSourceSeaPot1460Moist41(const Plant*p)
{
 if(!SeaPot1460Owned41(p))return false;
 // CheckSurroundingWater uses Board.GetBoxType==1, NOT WaterLevel. A nearby
 // SeaPot cannot make another SeaPot wet and cannot propagate its own aura.
 for(int dx=-1;dx<=1;++dx)for(int dy=-1;dy<=1;++dy){const int col=p->mPlantCol+dx,row=p->mRow+dy;
  if(p->mBoard->IsValidGridCell(col,row)&&p->mBoard->IsPoolSquare(col,row))return true;}
 return false;
}
int GetNativeSourceGridWaterLevel41(const Board*board,int col,int row)
{
 auto*b=const_cast<Board*>(board);
 if(!SeaPot1460World41(b)||!b->IsValidGridCell(col,row))return 0;
 // Actual BoardGrid.get_WaterLevel: waterLevel + (boxType==Water ?10:0).
 int count=b->IsPoolSquare(col,row)?10:0;const auto*c=GetNativeContext(b);if(!c)return count;
 for(const auto&[key,s]:c->sourceSeaPot1460_41){
  if(std::find(s.affectedGrids.begin(),s.affectedGrids.end(),std::pair<int,int>{col,row})!=s.affectedGrids.end())++count;
 }return count;
}
void UpdateNativeSourceSeaPot1460_41(Plant*p)
{
 auto*s=SeaPot1460State41(p);if(!s||p->mDead)return;
 const bool water=NativeSourceSeaPot1460Moist41(p);
 if(water!=s->lastWaterState){if(water)SeaPot1460Add41(p->mBoard,*s);else s->affectedGrids.clear();s->lastWaterState=water;}
}
void NativeSourceSeaPot1460Moved41(Plant*p)
{if(auto*s=SeaPot1460State41(p))s->moveYields.push_back(p->mBoard->mMainCounter);}
void StepNativeSourceSeaPot1460Yields41(Board*b)
{
 if(!SeaPot1460World41(b)||b->mApp->NetIsClient())return;auto*c=GetNativeContext(b);if(!c)return;
 for(auto entry=c->sourceSeaPot1460_41.begin();entry!=c->sourceSeaPot1460_41.end();){auto&s=entry->second;
  for(auto i=s.moveYields.begin();i!=s.moveYields.end();){if(*i==b->mMainCounter){++i;continue;}
   // Source UniTask.Yield has no cancellation token or alive test. Retained
   // managed fields survive Die; don't turn native DataArrayFree into a cancel.
   s.affectedGrids.clear();if(SeaPot1460WetCell41(b,s.column,s.row))SeaPot1460Add41(b,s);i=s.moveYields.erase(i);}
  if(s.retired&&s.affectedGrids.empty()&&s.moveYields.empty())entry=c->sourceSeaPot1460_41.erase(entry);else ++entry;
 }
}
void RemoveNativeSourceSeaPot1460_41(Plant*p)
{
 if(!p||!p->mBoard||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient())return;
 auto*c=GetNativeContext(p->mBoard);const auto*d=GetNativePlantData(p);if(!c||!d||d->kind!=1460)return;
 const uint64_t key=(uint64_t(p->mBoard->mPlants.DataArrayGetID(p))<<32)|d->instanceToken;auto it=c->sourceSeaPot1460_41.find(key);if(it==c->sourceSeaPot1460_41.end())return;
 auto&s=it->second;s.affectedGrids.clear();s.retired=true;s.column=p->mPlantCol;s.row=p->mRow;
 if(s.moveYields.empty())c->sourceSeaPot1460_41.erase(it);
 // Owner-local removal leaves other contributors intact. A pending source
 // async continuation may genuinely re-add after Die; it belongs to this board.
}
