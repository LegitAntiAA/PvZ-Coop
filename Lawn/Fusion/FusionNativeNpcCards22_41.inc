namespace {
bool NpcCards22World41(const Board*b)
{const auto*c=GetNativeContext(b);return Current(b)&&c&&c->adventure.enabled&&c->sourceCampaign41Key==FusionCampaign41Key{10,22};}
int NpcCards22Slot41(const Board*b)
{return b->mApp->mNetManager?b->mApp->mNetManager->GetMySlot():0;}
Sexy::Rect NpcCards22Rect41(Board*b,int index)
{return {b->mSeedBank->mX+b->GetSeedPacketPositionX(4+index),b->mSeedBank->mY+8,50,70};}
int NpcCards22Cost41(const Board*b,int index)
{return sourceNpcCards22_41[index].cost-(index<6&&GetNativeSourceStarMissionResult41(b,49,1)?5:0);}
void StepNpcCards22_41(Board*b)
{
 if(!NpcCards22World41(b))return;
 auto*c=GetNativeContext(b);const float dt=!c->adventure.wave&&GetNativeSourceStarMissionResult41(b,50,1)?.03f:.01f;
 // IZECard.Awake sets CD0, real ZombieCard.prefab fullCD7.5; its inherited
 // CardUI.CDUpdate owns this same elapsed clock, including saved50.First.
 for(auto&t:c->adventure.sourceNpcCards22_41.elapsed)t=(std::min)(7.5f,t+dt);
}
}
bool NativeSourceNpcCardBank22_41(const Board*b)
{
 if(!b||!b->mApp||!b->mApp->IsFusionSourceAdventure())return false;
 const auto*c=GetNativeContext(b);const auto&s=c?c->adventure:b->mApp->mSourceAdventure;
 return s.enabled&&s.sourceMode41==10&&s.run.level==22;
}
bool HandleNativeSourceNpcCardCommand22_41(Board*b,int slot,const FusionCommand&command)
{
 auto*c=GetNativeContext(b);const int index=int(command.packetId)-1;
 if(!NpcCards22World41(b)||!Playing(b)||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||!c||
    slot<0||slot>=4||!(c->selection.State().activeMask&(1u<<slot))||c->selection.State().phase!=FusionBankPhase::Playing||
    index<0||index>=7||c->adventure.sourceNpcCards22_41.elapsed[index]<7.5f||
    !b->IsValidGridCell(command.column,command.row)||!b->CanTakeSunMoney(NpcCards22Cost41(b,index)))return false;
 NativeSourceZombieSpawnRequest request;request.kind=sourceNpcCards22_41[index].kind;request.row=command.row;
 request.positioned=true;request.friendly=true;request.shadowX=float(b->GetCellCenterX(command.column,command.row));
 if(!CanSpawnNativeSourceZombie(b,request))return false;
 auto*app=b->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;const int price=NpcCards22Cost41(b,index);
 const auto same=[&](){return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;};
 auto*z=SpawnNativeSourceZombie(b,request);if(!same())return true;if(!z)return false;
 float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"",x,y)){Failed(b,"Source22 actual friendly root unavailable");return true;}
 z->mPosX+=request.shadowX-x;z->mX=int(z->mPosX);
 // Mouse.TryToSetZombieByCard ordinary branch: actual22/23 land sound,
 // UseSun once, then CardUI.CD0. It does not create EndoFlame254.
 LawnNet::NetPlaySourceSound284(app,uint16_t(BoardRandomInteger(b,22,24)),.5f,1.f);
 if(!same())return true;b->TakeSunMoney(price);if(!same())return true;
 GetNativeContext(b)->adventure.sourceNpcCards22_41.elapsed[index]=0;return true;
}
bool HandleNativeSourceNpcCardPointer22_41(Board*b,int button,int x,int y)
{
 if(!NpcCards22World41(b)||!Playing(b)||!b->mSeedBank)return false;
 auto*c=GetNativeContext(b);const int slot=NpcCards22Slot41(b);if(slot<0||slot>=4)return false;
 auto&selected=c->sourceNpcCardCursor22_41[slot];
 if(button<0&&selected>=0){selected=-1;return true;}if(button<=0)return false;
 for(int i=0;i<7;++i)if(NpcCards22Rect41(b,i).Contains(x,y)){
  const bool ready=c->adventure.sourceNpcCards22_41.elapsed[i]>=7.5f&&b->CanTakeSunMoney(NpcCards22Cost41(b,i));
  b->ClearCursor();selected=ready?(selected==i?-1:int8_t(i)):-1;return true;
 }
 if(selected<0)return false;
 const int col=b->PixelToGridX(x,y),row=b->PixelToGridY(x,y);
 if(!b->IsValidGridCell(col,row)){selected=-1;return false;}
 FusionCommand command;command.action=FusionCommandKind::SourceNpcCard22_41;command.packetId=uint16_t(selected+1);
 command.column=uint8_t(col);command.row=uint8_t(row);b->mApp->SubmitNativeFusionCommand(command);selected=-1;return true;
}
void DrawNativeSourceNpcCards22_41(Board*b,Sexy::Graphics*g)
{
 if(!g||!Sexy::FONT_BRIANNETOD12||!NpcCards22World41(b)||!b->mSeedBank||b->mApp->mGameScene!=SCENE_PLAYING)return;
 const auto*c=GetNativeContext(b);const int slot=NpcCards22Slot41(b);
 for(int i=0;i<7;++i){const auto r=NpcCards22Rect41(b,i);const float elapsed=c->adventure.sourceNpcCards22_41.elapsed[i];
  const bool selected=slot>=0&&slot<4&&c->sourceNpcCardCursor22_41[slot]==i;
  g->SetColor(selected?Sexy::Color(165,195,90):Sexy::Color(214,192,132));g->FillRect(r);
  DrawNativeSourceZombiePreview(b,g,sourceNpcCards22_41[i].kind,{r.mX+3,r.mY+3,44,48},0);
  if(elapsed<7.5f){g->SetColor(Sexy::Color(20,25,30,150));g->FillRect(r.mX,r.mY,r.mWidth,int(float(r.mHeight)*(1-elapsed/7.5f)));}
  NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,Sexy::StringToSexyString(std::to_string(NpcCards22Cost41(b,i))),r.mX+r.mWidth/2,r.mY+65,NetUi::Cream(),0);
 }
}
