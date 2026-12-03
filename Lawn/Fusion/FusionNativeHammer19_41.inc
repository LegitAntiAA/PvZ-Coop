bool NativeSourceHammer19_41World(const Board*b)
{const auto*c=GetNativeContext(b);return Current(b)&&c&&c->adventure.enabled&&c->sourceCampaign41Key==FusionCampaign41Key{10,19};}
namespace {
Sexy::Rect Hammer19Button41(){return {10,95,68,32};}
int Hammer19Slot41(const Board*b){return b->mApp->mNetManager?b->mApp->mNetManager->GetMySlot():0;}
bool Hammer19Bounds41(Zombie*z,float&x,float&y)
{
 std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false;
 if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled)||!count)return false;
 float minX=points[0].x,maxX=minX,minY=points[0].y,maxY=minY;
 for(unsigned i=1;i<count;++i){minX=(std::min)(minX,points[i].x);maxX=(std::max)(maxX,points[i].x);minY=(std::min)(minY,points[i].y);maxY=(std::max)(maxY,points[i].y);}
 x=(minX+maxX)*.5f;y=(minY+maxY)*.5f;return std::isfinite(x+y);
}
Zombie* Hammer19Victim41(Board*b,float x,float y)
{
 std::vector<uint32_t> order;if(!GetNativeSourceZombieBirthOrder313(b,order))return nullptr;
 for(auto uid:order){auto*z=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(z);if(!z||z->mDead||z->mMindControlled||!d||d->collisionLayer41!=MiasmaSourceLayer41::Zombie)continue;
  std::array<MiasmaPoint41,8> points;uint8_t count=0;bool enabled=false,hit=false;
  if(!QueryNativeMiasmaRootCollider41(z,points,count,enabled)||!enabled||!count)continue;
  for(unsigned i=0;i<count;++i){points[i].x=(points[i].x-x)/float(kFusionBasePixelsX);points[i].y=(points[i].y-y)/float(GetNativeFusionPixelsY(b));}
  if(TryMiasmaCirclePolygon41(0,0,.5f,{points.data(),count},hit)&&hit)return z;
 }return nullptr;
}
bool ToggleHammer19_41(Board*b)
{
 if(!b->mCursorObject||!NativeSourceSwordTool24441Allowed(b,SourceHammer24441))return false;auto*cursor=b->mCursorObject;
 if(cursor->mCursorType==CURSOR_TYPE_HAMMER){cursor->mCursorType=CURSOR_TYPE_NORMAL;return true;}
 if(cursor->mCursorType!=CURSOR_TYPE_NORMAL)return false;
 if(!b->mApp->ReanimationTryToGet(cursor->mReanimCursorID)){
  ReanimatorEnsureDefinitionLoaded(REANIM_HAMMER,false);auto*r=b->mApp->AddReanimation(-25,16,0,REANIM_HAMMER);if(!r)return false;
  r->mIsAttachment=true;r->PlayReanim("anim_whack_zombie",REANIM_PLAY_ONCE_AND_HOLD,0,24);r->mAnimTime=1;cursor->mReanimCursorID=b->mApp->ReanimationGetID(r);
 }
 cursor->mCursorType=CURSOR_TYPE_HAMMER;return true;
}
}
bool PreflightNativeSourceHammer19Wave41(Board*b)
{
 if(!NativeSourceHammer19_41World(b)||b->mApp->NetIsClient()||!GraveGridPreviews41(b))return false;
 const auto*c=GetNativeContext(b);const int wave=c->adventureScheduler.wave+1;unsigned graves=0,unblocked=0;GridItem*g=nullptr;
 while(b->IterateGridItems(g))if(!g->mDead&&g->mFusionGraveItem41.ready){++graves;bool blocked=false;Plant*p=nullptr;
  while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&p->mPlantCol==g->mGridX&&p->mRow==g->mGridY&&d&&(d->kind==239||d->kind==361)){blocked=true;break;}}
  if(!blocked)++unblocked;
 }
 FusionCampaign41Settings settings;if(!QueryNativeSourceCampaignSettings41(b,settings))return false;
 int n=wave/2;if(settings.zombieCount>1)n=int(float(n)*settings.zombieCount);n=(std::max)(1,n);
 const unsigned selected=(std::min)(unblocked,(std::min)(graves,unsigned(n)));
 return GraveGridSpawnRoom41(b,selected+(wave==c->adventureScheduler.maximumWaves?unblocked:0));
}
bool SpawnNativeSourceHammer19Wave41(Board*b,int wave)
{
 if(!PreflightNativeSourceHammer19Wave41(b))return false;GraveGridWorldKey41 key(b);
 // NewZombieUpdate final-wave UI summons all graves before its Hammer branch.
 if(!NativeSourceGraveItemWave41(b,wave,wave==GetNativeContext(b)->adventureScheduler.maximumWaves))return false;if(!key.Same())return true;
 auto*c=GetNativeContext(b);c->adventureScheduler.latestWaveHealth=0;
 std::vector<uint32_t> graves;GridItem*g=nullptr;while(b->IterateGridItems(g))if(!g->mDead&&g->mFusionGraveItem41.ready)graves.push_back(b->mGridItems.DataArrayGetID(g));
 if(graves.empty())return SupplyNativeSourceGraveItem41(b);
 FusionCampaign41Settings settings;if(!QueryNativeSourceCampaignSettings41(b,settings))return false;
 int count=wave/2;if(settings.zombieCount>1)count=int(float(count)*settings.zombieCount);count=(std::max)(1,count);
 while(count--&&!graves.empty()){const int index=BoardRandomInteger(b,0,int(graves.size()));g=b->mGridItems.DataArrayTryToGet(graves[index]);
  if(g&&!g->mDead&&!SummonNativeSourceGraveItem41(g))return false;if(!key.Same())return true;graves.erase(graves.begin()+index);
 }return true;
}
void NativeSourceHammer19Born41(Zombie*z)
{
 if(!z||!NativeSourceHammer19_41World(z->mBoard)||z->mApp->NetIsClient())return;auto*b=z->mBoard;auto*c=GetNativeContext(b);auto*d=GetNativeSourceZombieData(z);if(!d)return;
 const float health=float(z->mBodyHealth)+float(z->mHelmHealth)+float(z->mShieldHealth)*.2f;
 c->adventureScheduler.latestWaveHealth+=BoardRandomReal(b,.4f,.65f)*health;
 const int quotient=c->adventureScheduler.maximumWaves?c->adventureScheduler.wave/c->adventureScheduler.maximumWaves:0;
 d->originSpeed*=BoardRandomReal(b,1,1.5f)*float(1+(std::max)(0,(std::min)(1,quotient)));
}
bool ApplyNativeSourceHammer19Drop41(Zombie*z)
{
 if(!z||!NativeSourceHammer19_41World(z->mBoard)||z->mMindControlled||z->mApp->NetIsClient())return true;
 auto*b=z->mBoard;auto*c=GetNativeContext(b);const auto uid=b->mZombies.DataArrayGetID(z);if(!uid||c->sourceHammerDrop19_41.contains(uid))return true;
 if(b->mCoins.mMaxSize-b->mCoins.mSize<3)return false;float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
 c->sourceHammerDrop19_41.insert(uid);if(BoardRandomInteger(b,0,10))return true;GraveGridWorldKey41 key(b);
 for(int i=0;i<3;++i){if(!CreateNativeSourceSunItemAt41(b,0,x,y-.5f*float(GetNativeFusionPixelsY(b)),0))return !key.Same();if(!key.Same())return true;}
 return true;
}
bool HandleNativeSourceHammer19Command41(Board*b,int slot,const FusionCommand&command)
{
 auto*c=GetNativeContext(b);if(!NativeSourceHammer19_41World(b)||!Playing(b)||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||!c||slot<0||slot>=4||
  !(c->selection.State().activeMask&(1u<<slot))||c->selection.State().phase!=FusionBankPhase::Playing||!NativeSourceSwordTool24441Allowed(b,SourceHammer24441))return false;
 if(command.action==FusionCommandKind::SourceHammerType19_41){
  if(!c->selection.PeekReadyPacket(c->epoch,slot,command.packetId))return false;const NativePacketData*card=nullptr;
  for(const auto&entry:c->packets)if(entry.second.selectionId==command.packetId){card=&entry.second;break;}
  if(!card||(card->kind!=2&&card->kind!=10&&card->kind!=16))return false;
  if(c->adventure.sourceHammerEffect19_41==card->kind)return true;if(!b->CanTakeSunMoney(card->price))return false;
  const int price=card->price;c->adventure.sourceHammerEffect19_41=uint8_t(card->kind);b->TakeSunMoney(price);return true; // No WasPlanted/CD reset.
 }
 if(command.action!=FusionCommandKind::SourceHammerHit19_41)return false;
 const float x=float(command.boardTargetX),y=float(command.boardTargetY);auto*z=Hammer19Victim41(b,x,y);
 GraveGridWorldKey41 world(b);NativePoisonRecipient41 victim;int raw=0;const uint8_t effect=c->adventure.sourceHammerEffect19_41;
 if(z){const auto*d=GetNativeSourceZombieData(z);if(!d||!CaptureNativePoisonRecipient41(z,victim))return false;
  // Actual GameObject armor presence, not equipment enum or currentHP inference.
  const int maximum=d->sourceSecondArmorPresent41?z->mShieldMaxHealth:d->sourceFirstArmorPresent41?z->mHelmMaxHealth:z->mBodyMaxHealth;
  raw=200+maximum/3;if(!CanApplyNativeSourceTypedDamage41(z,13,raw,-1,false))return false;
  float bx=0,by=0;if(effect==2&&(!Hammer19Bounds41(z,bx,by)||!CanApplyNativeSourceCherry269ExplosionAt(b,bx,by,z->mRow,2,-1,300,true)))return false;
 }
 // Real Hammer.Use starts its animation and sound even for an empty strike.
 LawnNet::NetPlaySourceSound284(b->mApp,93,.5f,1.f);if(!world.Same())return true;if(!z)return true;
 if(!ApplyNativeSourceTypedDamage41(z,13,raw,-1,false))return false;if(!world.Same())return true;
 z=ResolveNativePoisonRecipient41(victim);
 if(z&&effect==2){float bx=0,by=0;if(!Hammer19Bounds41(z,bx,by)||!ApplyNativeSourceCherry269ExplosionAt(b,bx,by,z->mRow,2,-1,300,true))return false;}
 else if(z&&effect==10){(void)ApplyNativeColdFreeze(z,1500);if(!world.Same())return true;if((z=ResolveNativePoisonRecipient41(victim)))(void)AddNativeColdLevel(z,50);}
 else if(z&&effect==16)(void)SetNativeSourceJalaedAllocated41(victim);
 if(!world.Same())return true;LawnNet::NetPlaySourceSound284(b->mApp,64,.5f,1.f);return true; // Source107 particle is cosmetic; no source cooldown reset here.
}
bool HandleNativeSourceHammer19Pointer41(Board*b,int button,int x,int y)
{
 if(!NativeSourceHammer19_41World(b)||!Playing(b)||!b->mCursorObject||!button)return false;
 auto*cursor=b->mCursorObject;if(button<0&&cursor->mCursorType==CURSOR_TYPE_HAMMER){b->ClearCursor();return true;}if(button<0)return false;
 if(Hammer19Button41().Contains(x,y))return ToggleHammer19_41(b);
 if(b->mSeedBank)for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto&packet=b->mSeedBank->mSeedPackets[i];
  if(!Sexy::Rect(b->mSeedBank->mX+packet.mX,b->mSeedBank->mY+packet.mY,50,70).Contains(x,y))continue;
  const auto*card=GetNativePacketData(&packet);if(card&&(card->kind==2||card->kind==10||card->kind==16)){
   FusionCommand c;c.action=FusionCommandKind::SourceHammerType19_41;c.packetId=card->selectionId;b->mApp->SubmitNativeFusionCommand(c);return true;
  }if(cursor->mCursorType==CURSOR_TYPE_HAMMER)b->ClearCursor();return false;
 }
 if(cursor->mCursorType!=CURSOR_TYPE_HAMMER)return false;
 FusionCommand c;c.action=FusionCommandKind::SourceHammerHit19_41;c.boardTargetX=int16_t(x);c.boardTargetY=int16_t(y);
 cursor->mCursorType=CURSOR_TYPE_NORMAL;if(auto*r=b->mApp->ReanimationTryToGet(cursor->mReanimCursorID))r->PlayReanim("anim_whack_zombie",REANIM_PLAY_ONCE_AND_HOLD,0,24);
 b->mApp->SubmitNativeFusionCommand(c);return true;
}
void DrawNativeSourceHammer19_41(Board*b,Sexy::Graphics*g)
{
 if(!g||!Sexy::FONT_BRIANNETOD12||!NativeSourceHammer19_41World(b)||b->mApp->mGameScene!=SCENE_PLAYING||!NativeSourceSwordTool24441Allowed(b,SourceHammer24441))return;
 const auto r=Hammer19Button41();g->SetColor(Sexy::Color(75,50,25,220));g->FillRect(r);
 const auto effect=GetNativeContext(b)->adventure.sourceHammerEffect19_41;const char*text=effect==10?"Лёд":effect==2?"Взрыв":effect==16?"Огонь":"Молот";
 NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,Sexy::StringToSexyString(text),r.mX+r.mWidth/2,r.mY+22,NetUi::Cream(),0);
}
bool FinishNativeSourceHammer19Gravebuster41(Plant*p,bool&handled)
{
 handled=false;if(!p||!NativeSourceHammer19_41World(p->mBoard))return true;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return false;auto*b=p->mBoard;auto*g=b->GetGraveStoneAt(p->mPlantCol,p->mRow);if(!g)return true;
 handled=true;int count=0;GridItem*item=nullptr;while(b->IterateGridItems(item))if(!item->mDead&&item->mGridItemType==GRIDITEM_GRAVESTONE)++count;
 GraveGridWorldKey41 world(b);
 if(count<=1){float x=0,y=0;if(!CanCreateNativeDroppedCard269(b,key.kind,0)||!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return false;
  if(!CreateNativeDroppedCard269(b,key.kind,0,x,y-float(GetNativeFusionPixelsY(b))))return false;if(!world.Same())return true;
  const auto*c=GetNativeContext(b);if(c->adventureScheduler.wave==c->adventureScheduler.maximumWaves){
   NativeSourceZombieSpawnRequest request;request.kind=0;request.row=0;request.positioned=true;request.shadowX=float(b->GetCellCenterX(b->GetColumnCount()-1,0))+2.6f*float(kFusionBasePixelsX);
   auto*z=SpawnNativeSourceZombie(b,request);if(!world.Same())return true;if(!z)return false;float rootX=0,rootY=0;if(!GetNativeSourceZombie269NodePoint(z,"",rootX,rootY))return false;z->mPosX+=request.shadowX-rootX;z->mX=int(z->mPosX);
  }
 }else g->GridItemDie(); // Source Hammer branch has no mission14 count.
 if(!world.Same())return true;if((p=ResolveNativeAttributePlant41(key)))p->Die(8);return true;
}
