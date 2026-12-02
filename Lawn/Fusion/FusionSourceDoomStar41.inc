// Included inside Reactive41's existing private source callback namespace.
bool DoomStarAttribute41(const NativePlant41Key& key)
{
 auto*p=ResolveNativeAttributePlant41(key);if(!p)return true;
 if(!CanCreateNativeSourceDoomMeteorite41(key.board))return false;
 World world(key.board);const int order=p->mRenderOrder;
 p->Die(0);if(!world.Same())return true;
 (void)CreateNativeSourceDoomMeteorite41(key);if(!world.Same())return true;
 p=key.board->mPlants.DataArrayTryToGet(key.fullUid);float x=0,y=0;
 if(p&&GetNativePlantData(p)&&GetNativePlantData(p)->instanceToken==key.instanceToken&&RootPoint(p,x,y))
  SpawnNativeSourceEffect269(key.board,11,x,y-.5f*float(GetNativeFusionPixelsY(key.board)),order,true);
 return true;
}
