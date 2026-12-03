// Actual CreatePlant.SetPuffTransform: live current-grid fields, never UID order.
bool AssignNativeSourcePuffPlace41(Plant*p,bool existing)
{
 auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!IsFusionSourcePuffKind(d->kind))return true;
 if(!p||!p->mApp||p->mApp->mBoard!=p->mBoard||p->mApp->NetIsClient()||p->mNetGhost||p->mDead)return false;
 auto*c=GetNativeContext(p->mBoard);if(!c||c->adventureTeardown)return false;bool used[3]={};const auto own=p->mBoard->mPlants.DataArrayGetID(p);
 for(auto uid:c->sourceGridPlantOrder41){if(uid==own&&!existing)continue;auto*other=p->mBoard->mPlants.DataArrayTryToGet(uid);const auto*data=GetNativePlantData(other);
  if(!other||other->mDead||!data||data->instanceToken!=uid||!FusionUsesSource41Plant(data->kind)||!IsFusionSourcePuffKind(data->kind)||other->mPlantCol!=p->mPlantCol||other->mRow!=p->mRow)continue;
  if(data->sourcePuffPlace41>2)return false;used[data->sourcePuffPlace41]=true;}
 d->sourcePuffPlace41=0;unsigned slot=0;while(slot<3&&used[slot])++slot;
 if(slot<3){d->sourcePuffPlace41=uint8_t(slot);const float dx=slot==1?.25f:slot==2?-.25f:0.f,dy=slot?-.1f:.35f;
  p->mX+=int(std::lround(dx*float(kFusionBasePixelsX)));p->mY-=int(std::lround(dy*float(GetNativeFusionPixelsY(p->mBoard))));}
 // Fresh source SetTransform precedes AddToList; existing source SetPlant stays in the list and includes its oldslot.
 // All occupied after actual freeSet leaves byte0 and the unshifted native root.
 NativeSourcePuffSquash1370Projected41(p);return true;
}
