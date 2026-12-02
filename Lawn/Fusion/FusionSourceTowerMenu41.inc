// Native LawnDialog / GameButton presentation of actual TowerUpgradeMenu.
// Local selection is a Board-owned UI reference; only authenticated commands
// mutate the existing canonical source actor and native shared Sun balance.
namespace {
bool TowerMenuPlaying41(const Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&IsNativeFusionBoard(b)&&!b->mPaused&&!b->mTimeStopCounter&&b->mApp->mGameScene==SCENE_PLAYING&&
 !b->mApp->GetDialogCount()&&!b->mApp->mNetChatTyping&&GetNativeContext(b)&&GetNativeContext(b)->selection.State().phase==FusionBankPhase::Playing;}
void TowerMenuQuit41(Board*b)
{if(auto*c=GetNativeContext(b)){c->sourceTowerMenu41={};c->sourceTowerMenuEpoch41=0;for(auto&button:c->sourceTowerMenuButtons41)if(button)button->mBtnNoDraw=true;}}
Plant* TowerMenuPlant41(Board*b)
{
 auto*c=GetNativeContext(b);if(!c||!c->sourceTowerMenu41.id||c->sourceTowerMenuEpoch41!=c->epoch)return nullptr;Plant*p=nullptr;
 while(b->mPlants.IterateNext(p)){const auto*d=GetNativePlantData(p);if(d&&p->mNetId==c->sourceTowerMenu41.id&&d->instanceToken==c->sourceTowerMenu41.token&&
  !p->mDead&&p->mIsOnBoard&&IsNativeSourceTower41(p))return p;}return nullptr;
}
int TowerMenuSlot41(const Board*b)
{auto*net=b->mApp->mNetManager;return b->mApp->NetActive()&&net?net->GetMySlot():0;}
bool TowerMenuLocal41(Board*b)
{
 const int slot=TowerMenuSlot41(b);const auto*c=GetNativeContext(b);auto*net=b->mApp->mNetManager;
 if(!c||slot<0||slot>=int(kFusionBankPlayers)||!(c->selection.State().activeMask&(1U<<slot))||!b->CanUsePlantTools(slot)||!NativePlantInteractionSlotActive(b,slot))return false;
 return !b->mApp->NetActive()||(net&&!net->IsSpectator()&&net->GetPlayer(slot).mActive&&!net->GetPlayer(slot).mSpectator&&net->GetInputPhase()==LawnNet::NETINPUT_PLAYING&&
  (net->GetRawActingPlayerSlot()<0||net->GetRawActingPlayerSlot()==slot)&&(!b->mApp->NetIsClient()||!net->mRemotePaused));
}
SexyString TowerMenuUpgradeLabel41(const Plant*p,uint8_t type)
{
 const auto*d=GetNativePlantData(p);const auto*def=FusionFindPlant(d->kind);const int cost=type==1?(def->sunCost/25)*10:def->sunCost;
 auto text=StrFormat(LawnModText::Text(type==1?"fusion.tower.basic":type==2?"fusion.tower.branch_a":"fusion.tower.branch_b").c_str(),cost);
 if(d->sourceTower41.upgradeType==type)text+=_S(" ")+LawnModText::Text("fusion.tower.owned");return text;
}
}
bool IsNativeSourceTowerCommand41(FusionCommandKind a)
{return a==FusionCommandKind::TowerUpgradeBasic41||a==FusionCommandKind::TowerUpgradeBranchA41||a==FusionCommandKind::TowerUpgradeBranchB41||a==FusionCommandKind::TowerShoot41;}
bool ApplyNativeSourceTowerCommand41(Plant*p,FusionCommandKind action)
{
 if(!p||!IsNativeSourceTower41(p)||!IsNativeSourceTowerCommand41(action)||!TowerMenuPlaying41(p->mBoard)||p->mDead||p->mNetGhost||p->mApp->NetIsClient())return false;
 if(action==FusionCommandKind::TowerShoot41)return GetNativePlantData(p)->kind==360&&ShootNativeSourceTower41(p);
 const uint8_t type=action==FusionCommandKind::TowerUpgradeBasic41?1:action==FusionCommandKind::TowerUpgradeBranchA41?2:3;int price=0;
 if(!CanNativeSourceTower41Upgrade(p,type,price))return false;
 auto*b=p->mBoard;auto*app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);
 // Source checks the current Sun field, then Upgrade, then Board.UseSun.
 // Do not count uncollected native suns or spend the separate Money balance.
 if(b->mSunMoney<price)return false;
 if(!UpgradeNativeSourceTower41(p,type))return false;
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial)return true;
 (void)b->TakeSunMoney(price);return true;
}
void UpdateNativeTower41Menu(Board*b)
{
 auto*c=GetNativeContext(b);if(!c||!c->sourceTowerMenu41.id)return;auto*p=TowerMenuPlant41(b);
 if(!p||b->mApp->GetDialogCount()||b->mApp->mGameScene!=SCENE_PLAYING){TowerMenuQuit41(b);return;}
 const auto*d=GetNativePlantData(p);const bool shoot=d->kind==360;const int height=shoot?512:460;
 if(!c->sourceTowerMenuPanel41)c->sourceTowerMenuPanel41=std::make_shared<LawnDialog>(b->mApp,-1,false,LawnModText::Text("fusion.tower.title"),_S(""),_S(""),Sexy::Dialog::BUTTONS_NONE);
 c->sourceTowerMenuPanel41->mVerticalCenterText=false;
 c->sourceTowerMenuPanel41->mContentInsets=Sexy::Insets(36,20,46,36);
 c->sourceTowerMenuPanel41->mDialogLines=LawnModText::Text(("fusion.tower.info."+std::to_string(d->kind)).c_str());
 c->sourceTowerMenuPanel41->Resize(c->sourceTowerMenuX41,c->sourceTowerMenuY41,440,height);
 for(unsigned i=0;i<5;++i){auto&button=c->sourceTowerMenuButtons41[i];if(!button){button=std::make_unique<GameButton>(-1);button->mParentWidget=b;button->mDrawStoneButton=true;}
  button->mBtnNoDraw=i==3&&!shoot;const int row=i==4&&!shoot?3:int(i);button->Resize(c->sourceTowerMenuX41+45,c->sourceTowerMenuY41+208+52*row,350,46);
  button->SetLabel(i<3?TowerMenuUpgradeLabel41(p,uint8_t(i+1)):LawnModText::Text(i==3?"fusion.tower.shoot":"fusion.tower.close"));
  button->mDisabled=!TowerMenuPlaying41(b)||!TowerMenuLocal41(b);button->Update();}
}
void DrawNativeTower41Menu(Board*b,Sexy::Graphics*g)
{
 auto*c=GetNativeContext(b);if(!g||!c||!c->sourceTowerMenu41.id||!c->sourceTowerMenuPanel41)return;
 if(!TowerMenuPlant41(b))return;
 g->PushState();g->Translate(c->sourceTowerMenuX41,c->sourceTowerMenuY41);c->sourceTowerMenuPanel41->Draw(g);g->PopState();
 for(auto&button:c->sourceTowerMenuButtons41)if(button)button->Draw(g);
}
bool CloseNativeTower41MenuFromKey(Board*b)
{
 auto*c=GetNativeContext(b);if(!c||!c->sourceTowerMenu41.id||!TowerMenuLocal41(b))return false;TowerMenuQuit41(b);return true;
}
bool HandleNativeTower41Pointer(Board*b,int button,int x,int y)
{
 auto*c=GetNativeContext(b);if(!c||!button||!TowerMenuPlaying41(b)||!TowerMenuLocal41(b))return false;
 if(c->sourceTowerMenu41.id){auto*p=TowerMenuPlant41(b);if(!p){TowerMenuQuit41(b);return true;}
  if(button<0){TowerMenuQuit41(b);return true;}UpdateNativeTower41Menu(b);
  for(unsigned i=0;i<5;++i){auto&widget=c->sourceTowerMenuButtons41[i];if(!widget||widget->mBtnNoDraw||widget->mDisabled||!Sexy::Rect(widget->mX,widget->mY,widget->mWidth,widget->mHeight).Contains(x,y))continue;
   if(i==4){TowerMenuQuit41(b);return true;}
   const auto*d=GetNativePlantData(p);
   if(i<3){int price=0;if(!CanNativeSourceTower41Upgrade(p,uint8_t(i+1),price)||b->mSunMoney<price){
     const char*key=(i==0&&d->sourceTower41.upgradeType!=0)||d->sourceTower41.upgradeType==uint8_t(i+1)?"fusion.tower.already_owned":d->sourceTower41.upgradeType==0&&i>0?"fusion.tower.basic_first":
      d->sourceTower41.upgradeType>=2&&i>0?"fusion.tower.other_branch":"fusion.tower.funds";
     b->DisplayAdvice(LawnModText::Text(key),MESSAGE_STYLE_HINT_FAST,ADVICE_NONE);LawnNet::NetPlaySourceSound284(b->mApp,26,.5f,1.f);return true;}}
   FusionCommand command;command.action=i==0?FusionCommandKind::TowerUpgradeBasic41:i==1?FusionCommandKind::TowerUpgradeBranchA41:i==2?FusionCommandKind::TowerUpgradeBranchB41:FusionCommandKind::TowerShoot41;
   command.sourceId=p->mNetId;command.sourceToken=d->instanceToken;(void)b->mApp->SubmitNativeFusionCommand(command);
   if(i==3)TowerMenuQuit41(b);return true;
  }
  // Source Quit restores normal input after an outside click.
  const auto*panel=c->sourceTowerMenuPanel41.get();if(!Sexy::Rect(c->sourceTowerMenuX41,c->sourceTowerMenuY41,panel->mWidth,panel->mHeight).Contains(x,y))TowerMenuQuit41(b);return true;
 }
 // Native right-click opens the same actual Upgrade choices. The source
 // UpgradeArrow intermediary is presentation, not a second paid ability.
 if(button>=0||!b->mCursorObject||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
 auto*p=b->ToolHitTest(x,y);const auto*d=GetNativePlantData(p);if(!p||!d||!p->mNetId||!d->instanceToken||p->mDead||!IsNativeSourceTower41(p)||IsNativeGlovePlantReserved(b,p,-1))return false;
 c->sourceTowerMenu41={p->mNetId,d->instanceToken};c->sourceTowerMenuEpoch41=c->epoch;c->sourceTowerMenuX41=(std::clamp)(x-220,0,(std::max)(0,b->mWidth-440));
 c->sourceTowerMenuY41=(std::clamp)(y-80,0,(std::max)(0,b->mHeight-(d->kind==360?512:460)));
 UpdateNativeTower41Menu(b);return true;
}
