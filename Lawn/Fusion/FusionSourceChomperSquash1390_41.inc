// Genuine ChomperSquash overrides on the shared native Source Squash parent.
bool SourceChomperSquashAction1390_41(const NativePlant41Key&owner,Zombie*z,int raw)
{
 auto*p=ResolveNativeAttributePlant41(owner);const auto*zd=GetNativeSourceZombieData(z);if(!p||!zd||!z||z->mDead)return true;
 if(GetNativePlantData(p)->batchMode!=25&&!SourceZombieBossOrGarg41(zd->kind)){
  if(!RetireNativeSourceZombie313(z,2))return false;
  if(!SourceSquashBoardCurrent41(owner))return true;
  LawnNet::NetPlaySourceSound284(owner.app,49,.5f,1.f);
  if((p=ResolveNativeAttributePlant41(owner)))GetNativePlantData(p)->batchMode=25;
  return true;
 }
 return ApplyNativeSourceTypedDamage41(z,11,raw,1390,false);
}
bool SourceChomperSquashDie1390_41(Plant*p,int reason)
{
 const auto*d=GetNativePlantData(p);if(!d||d->kind!=1390||!FusionUsesSource41Plant(1390))return false;
 if(reason<0||reason==7||reason==9||reason==10||reason==13||reason==255||p->mNetGhost||!p->mDead||p->mApp->NetIsClient()||d->batchMode!=25||p->mPlantCol>=p->mBoard->GetColumnCount()-1)return true;
 NativePlant41Key owner;float x=0,y=0;if(!TryBindNativePlant41(p,owner)||!SourceSquashBoardCurrent41(owner)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return true;
 const int col=owner.board->PixelToGridX(int(x),int(y));Plant*made=nullptr;
 (void)TryCreateNativeSourceSetPlant41(owner.board,col,p->mRow,1390,made);return true;
}
