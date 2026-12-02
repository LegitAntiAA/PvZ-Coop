namespace {
bool XXSPot226Host41(const Plant*p)
{
 const auto*d=GetNativePlantData(p);return d&&d->kind==226&&FusionUsesSource41Plant(226)&&Host(p)&&
  NativeSourcePlantDamage41WorldSupported(p->mBoard);
}
void XXSPot226Cell41(const NativePlant41Key&owner,int column,int row,float value)
{
 std::vector<NativePlant41Key> plants;
 if(!CaptureNativeSourcePlantGridCellOrder41(owner.board,column,row,plants))return;
 for(const auto&key:plants){
  if(!ResolveNativeAttributePlant41(owner))return;
  if(auto*p=ResolveNativeAttributePlant41(key))(void)ModifyNativeSourcePlantDamage41(p,19,value,false);
 }
}
}
void NativeSourceXXSPotCreated41(Plant*p)
{
 if(!XXSPot226Host41(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 XXSPot226Cell41(key,p->mPlantCol,p->mRow,.1f);
}
void NativeSourceXXSPotMoved41(Plant*p,int oldColumn,int oldRow)
{
 if(!XXSPot226Host41(p))return;NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;
 const int column=p->mPlantCol,row=p->mRow;
 // Exact OnMove writes the old cell first, then the new one. Key replacement
 // avoids stacking; dictionary order and each recipient's original HP survive.
 XXSPot226Cell41(key,oldColumn,oldRow,0.f);
 if(ResolveNativeAttributePlant41(key))XXSPot226Cell41(key,column,row,.1f);
}
