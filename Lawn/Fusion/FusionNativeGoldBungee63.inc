// Source4.1 Bungi67A6B0/679CD0 and GoldBungi691030/691050.
// Included in the Heavy313B bridge's anonymous namespace, using its host gates.
struct Bungee63Ref
{
 Board*b=nullptr;LawnApp*app=nullptr;uint64_t serial=0;uint32_t epoch=0,uid=0,token=0;uint16_t net=0,kind=0;
 explicit Bungee63Ref(Zombie*z):b(z->mBoard),app(z->mApp),serial(GetNativeContextLifetimeSerial41(b)),
  epoch(GetNativeContext(b)->epoch),uid(b->mZombies.DataArrayGetID(z)),token(GetNativeSourceZombieData(z)->instanceToken),net(z->mNetId),kind(Kind(z)){}
 bool Same()const{return app->mBoard==b&&serial&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
 Zombie* Get()const{if(!Same())return nullptr;auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);
  return z&&!z->mDead&&z->mNetId==net&&d&&d->kind==kind&&d->instanceToken==token?z:nullptr;}
};
bool Bungee63DeliveryReady(Zombie*z,uint16_t child,std::string*error)
{
 const auto kind=Kind(z);const bool ordinary=kind==45&&(child==0||child==2||child==4||child==33||child==9||child==32);
 if(!Host(z)||!FusionUsesSource41Zombie(kind)||!(ordinary||(kind==63&&child==121)))return false;
 const uint16_t children[]={child};return EnsureNativeSourceZombieClosure280(z->mBoard,children,error);
}
bool Bungee63StartDelivery(Zombie*z,NativeHeavyZombie313BState&s)
{
 if(!Bungee63DeliveryReady(z,s.deliveryKind,nullptr)||!s.bungee.setZombie||s.bungee.deliveryPlaced41)return false;
 auto*b=z->mBoard;const int columns=b->GetColumnCount(),rows=GetNativeFusionRowCount(b);
 if(columns<=3||rows<=0)return false;
 // GetZombiePlace draws column FIRST and row SECOND, then at most100 rerolls
 // while the actual source grid is Pool1. Do not select from a filtered list.
 int column=RandRangeInt(3,columns-1),row=RandRangeInt(0,rows-1),remaining=100;
 while(b->GetGridSquareTypeAt(column,row)==GRIDSQUARE_POOL&&remaining-->0)
 {column=RandRangeInt(3,columns-1);row=RandRangeInt(0,rows-1);}
 s.bungee.targetColumn=column;s.bungee.targetRow=row;s.bungee.targetX=-4.8f+column*1.35f;
 // Mouse.GetBoxYFromRow, deliberately not the roof-adjusted GetLandY.
 s.bungee.targetY=2.3f-row*((rows==6||b->StageHasRoof())?1.45f:1.67f);
 s.bungee.markerVisible=false;s.bungee.markerY=s.bungee.targetY;
 z->SetRow(row);z->mPhaseCounter=150;z->mSummonCounter=100;
 auto*g=EditNativeSourceGraph313(z,false);
 return g&&SetNativeSourceAxis313(z,s.bungee.targetX,14.f-row*1.5f)&&
  PlayNativeSourceGraph313(z,*g,0,"setzombie",0,GetNativeHeavyZombie313BGraphHooks());
}
bool Bungee63PutZombie(Zombie*z,NativeHeavyZombie313BState&s)
{
 if(!Bungee63DeliveryReady(z,s.deliveryKind,nullptr)||!s.bungee.setZombie||s.bungee.deliveryPlaced41)return false;
 const uint16_t children[]={s.deliveryKind};FusionSourceDeathBudget319 peak;
 if(!GetNativeSourceZombieBirthBudget319(z->mBoard,children,peak,nullptr)||!CanAllocateNativeSourceBudget319(z->mBoard,peak,nullptr))return false;
 Bungee63Ref owner(z);const int row=s.bungee.targetRow;const float x=s.bungee.targetX;const uint16_t child=s.deliveryKind;
 // AnimPutZombie destroys the real preview BEFORE SetZombie; the once-only
 // consumed branch cannot replay even if an accepted native allocation fails.
 s.bungee.deliveryPlaced41=true;
 NativeSourceZombieSpawnRequest request;request.kind=child;request.row=row;request.positioned=true;
 request.shadowX=float(z->mBoard->GetCellCenterX(0,row)+(x+4.8f)*kFusionBasePixelsX);
 // Source factory has no team argument here: it creates the actual hostile child kind.
 auto*born=SpawnNativeSourceZombie(owner.b,request);
 if(!owner.Same())return true;
 return born!=nullptr;
}
bool GoldBungee63Plan(Zombie*z,FusionSourceDeathBudget319&out,std::string*error)
{
 if(!Host(z)||Kind(z)!=63||!FusionUsesSource41Zombie(63))return false;
 const auto*s=GetNativeHeavyZombie313B(z);const auto*d=GetNativeSourceZombieData(z);if(!s||!d||!s->initialized||s->failed)return false;
 FusionSourceDeathBudget319 peak;
 // Exact source guard order. Delivery carriers never create another carrier.
 if(s->bungee.setZombie||s->bungeeSummoned41||z->mMindControlled){out=peak;return true;}
 if(s->bungeeBlocked41)
 {
  if(!Bungee63DeliveryReady(z,121,error))return false;
  const uint16_t continuation[]={63};if(!GetNativeSourceZombieBirthBudget319(z->mBoard,continuation,peak,error))return false;
 }
 else if(d->health<=0)peak.coins=NativeSourceSetCoinSunPeak41(z->mBoard,4)+3;
 out=peak;return true;
}
bool GoldBungee63Death(Zombie*z)
{
 FusionSourceDeathBudget319 peak;if(!GoldBungee63Plan(z,peak,nullptr)||!CanAllocateNativeSourceBudget319(z->mBoard,peak,nullptr))return false;
 auto*s=EditNativeHeavyZombie313B(z);const auto*d=GetNativeSourceZombieData(z);if(!s||!d)return false;
 if(s->bungee.setZombie||s->bungeeSummoned41||z->mMindControlled)return true;
 const bool blocked=s->bungeeBlocked41,split=s->bungeeSplited41,revived=s->bungeeRevived41;const float health=d->health;
 s->bungeeSummoned41=true;Bungee63Ref owner(z);
 if(blocked)
 {
  NativeSourceZombieSpawnRequest request;request.kind=63;request.row=z->mRow;request.positioned=true;
  // Exact source read-only float182A9CC78 =9.9, independent of corpse X.
  request.shadowX=float(owner.b->GetCellCenterX(0,request.row)+(9.9f+4.8f)*kFusionBasePixelsX);
  auto*child=SpawnNativeSourceZombie(owner.b,request);if(!owner.Same())return true;
  auto*state=EditNativeHeavyZombie313B(child);if(!child||!state||!ConfigureNativeBungee313BDelivery(child,*state,121))return false;
  state->bungeeSplited41=split;state->bungeeRevived41=revived;return true;
 }
 if(health>0)return true;
 float x=0,y=0;if(!Node(z,"",x,y))return false;
 // Four genuine source BigSun1(value50) followed by three DiamondCoin36.
 for(int i=0;i<NativeSourceSetCoinSunPeak41(owner.b,4);++i)
 {
  auto*coin=owner.b->AddCoin(int(x-20),int(y-20),COIN_LARGESUN,COIN_MOTION_FROM_PLANT,SEED_NONE,50);
  if(!owner.Same())return true;if(!coin||!AttachNativeCoinValue(owner.b,coin,50))return false;
 }
 for(int i=0;i<3;++i){if(!EmitNativeMoneyItem(owner.b,x,y,36))return false;if(!owner.Same())return true;}
 return true;
}
