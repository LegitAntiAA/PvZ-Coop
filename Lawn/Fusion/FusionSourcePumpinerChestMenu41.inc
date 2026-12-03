// Native LawnDialog / GameButton frontend of the real PumpkinChestMenu.
// Canonical pause/open owner+requester replicate; widgets are local presentation.
namespace PumpinerChestMenuNative41 {
SexyString Text(const char*english,const char*russian){return Sexy::StringToSexyString(LawnModText::Locale()=="en"?english:russian);}
int Local(Board*b){auto*n=b->mApp->mNetManager;return b->mApp->NetActive()&&n?n->GetMySlot():0;}
Plant* Resolve(Board*b,FusionWorld269Reference ref){if(!b||!ref.id||!ref.token)return nullptr;Plant*p=nullptr;while(b->mPlants.IterateNext(p)){const auto*d=GetNativePlantData(p);if(p->mNetId==ref.id&&d&&d->instanceToken==ref.token&&PumpinerChestNative41::Owned(p)&&!p->mDead)return p;}return nullptr;}
bool Control(Board*b,int slot){const auto*c=GetNativeContext(b);return c&&NativePlantInteractionSlotActive(b,slot)&&(c->sourcePumpinerChestOpen41.slot==slot||!NativePlantInteractionSlotActive(b,c->sourcePumpinerChestOpen41.slot));}
void Prune(Board*b){if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient())return;auto*c=GetNativeContext(b);if(!c||!c->sourcePumpinerChestOpen41.owner.id)return;if(c->adventureTeardown||c->selection.State().phase!=FusionBankPhase::Playing||b->mApp->mGameScene!=SCENE_PLAYING||!Resolve(b,c->sourcePumpinerChestOpen41.owner)||!NativePlantInteractionSlotActive(b,c->sourcePumpinerChestOpen41.slot))PumpinerChestNative41::Close(b);}
void Submit(Board*b,FusionCommandKind action,FusionPlantId kind=kFusionNoPlant){const auto*c=GetNativeContext(b);if(!c)return;FusionCommand q;q.action=action;q.sourceId=c->sourcePumpinerChestOpen41.owner.id;q.sourceToken=c->sourcePumpinerChestOpen41.owner.token;q.kind=kind;(void)b->mApp->SubmitNativeFusionCommand(q);}
std::vector<SourcePumpinerEntry41> Entries(Plant*p){std::vector<SourcePumpinerEntry41>out;if(const auto*d=PumpinerChestNative41::Dictionary(p))for(const auto&e:d->slots)if(e.kind!=0xffff)out.push_back(e);return out;}
void Panel(Board*b){auto*c=GetNativeContext(b);if(!c||!c->sourcePumpinerChestOpen41.owner.id)return;auto*p=Resolve(b,c->sourcePumpinerChestOpen41.owner);if(!p)return;
 const auto entries=Entries(p);constexpr int width=744,height=550;const int x=(std::max)(0,(b->mWidth-width)/2),y=(std::max)(0,(b->mHeight-height)/2);c->sourcePumpinerChestPanelX41=x;c->sourcePumpinerChestPanelY41=y;
 if(!c->sourcePumpinerChestPanel41)c->sourcePumpinerChestPanel41=std::make_shared<LawnDialog>(b->mApp,-1,false,Text("Plant storage","Хранилище растений"),_S(""),_S(""),Sexy::Dialog::BUTTONS_NONE);
 c->sourcePumpinerChestPanel41->mVerticalCenterText=false;c->sourcePumpinerChestPanel41->mContentInsets=Sexy::Insets(30,14,30,20);
 c->sourcePumpinerChestPanel41->mDialogLines=Control(b,Local(b))?Text("Choose a card to withdraw one. The game is paused.","Выберите карту, чтобы достать один экземпляр. Игра приостановлена."):Text("Another player is using this chest. The game is paused.","Другой игрок открыл этот сундук. Игра приостановлена.");
 c->sourcePumpinerChestPanel41->Resize(x,y,width,height);if(c->sourcePumpinerChestButtons41.size()<55)c->sourcePumpinerChestButtons41.resize(55);
 for(unsigned i=0;i<55;++i){auto&button=c->sourcePumpinerChestButtons41[i];if(!button){button=std::make_unique<GameButton>(-1);button->mParentWidget=b;button->mDrawStoneButton=true;}
  button->mBtnNoDraw=i<54&&i>=entries.size();button->mDisabled=!Control(b,Local(b));
  if(i==54){button->Resize(x+252,y+488,240,42);button->SetLabel(Text("Close","Закрыть"));}
  else{button->Resize(x+30+int(i%9)*76,y+80+int(i/9)*66,72,62);button->SetLabel(_S(""));}
  button->Update();}
}
}
bool HandleNativeSourcePumpinerChestCommand41(Board*b,int slot,const FusionCommand&q){
 if(!PumpinerChestNative41::Host(b)||!NativePlantInteractionSlotActive(b,slot))return false;auto*c=GetNativeContext(b);if(!c||q.epoch!=c->epoch||c->selection.State().phase!=FusionBankPhase::Playing)return false;
 const FusionWorld269Reference ref{q.sourceId,q.sourceToken};
 if(q.action==FusionCommandKind::SourceChestOpen41){if(c->sourcePumpinerChestOpen41.owner.id||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING)return false;auto*p=PumpinerChestMenuNative41::Resolve(b,ref);
  if(!p||!p->mIsOnBoard)return false;const auto*dict=PumpinerChestNative41::Dictionary(p);if(!dict)return false;
  if(!SourcePumpinerDictionaryCount41(*dict)){b->DisplayAdvice(PumpinerChestMenuNative41::Text("The chest is empty.","Сундук пуст."),MESSAGE_STYLE_HINT_FAST,ADVICE_NONE);return true;}
  c->sourcePumpinerChestOpen41={ref,uint8_t(slot)};b->mPaused=true;if(b->mApp->mNetManager&&b->mApp->mNetManager->IsHosting())b->mApp->mNetManager->SendPauseState(true);return true;
 }
 if(!c->sourcePumpinerChestOpen41.owner.id||c->sourcePumpinerChestOpen41.owner.id!=ref.id||c->sourcePumpinerChestOpen41.owner.token!=ref.token||!PumpinerChestMenuNative41::Control(b,slot))return false;
 if(q.action==FusionCommandKind::SourceChestClose41){PumpinerChestNative41::Close(b);return true;}
 if(q.action!=FusionCommandKind::SourceChestTake41)return false;auto*p=PumpinerChestMenuNative41::Resolve(b,ref);if(!p){PumpinerChestNative41::Close(b);return true;}
 return PumpinerChestNative41::Take(p,uint16_t(q.kind));
}
bool HandleNativeSourcePumpinerChestPointer41(Board*b,int button,int x,int y){if(!b||!b->mApp||!IsNativeFusionBoard(b)||!button||!b->mCursorObject)return false;auto*c=GetNativeContext(b);if(!c)return false;const int slot=PumpinerChestMenuNative41::Local(b);
 if(c->sourcePumpinerChestOpen41.owner.id){if(!PumpinerChestMenuNative41::Control(b,slot))return true;if(button<0){PumpinerChestMenuNative41::Submit(b,FusionCommandKind::SourceChestClose41);return true;}
  auto*p=PumpinerChestMenuNative41::Resolve(b,c->sourcePumpinerChestOpen41.owner);if(!p){PumpinerChestMenuNative41::Submit(b,FusionCommandKind::SourceChestClose41);return true;}PumpinerChestMenuNative41::Panel(b);const auto entries=PumpinerChestMenuNative41::Entries(p);
  for(unsigned i=0;i<55;++i){const auto&widget=c->sourcePumpinerChestButtons41[i];if(!widget||widget->mBtnNoDraw||widget->mDisabled||!Sexy::Rect(widget->mX,widget->mY,widget->mWidth,widget->mHeight).Contains(x,y))continue;
   if(i==54)PumpinerChestMenuNative41::Submit(b,FusionCommandKind::SourceChestClose41);else if(i<entries.size())PumpinerChestMenuNative41::Submit(b,FusionCommandKind::SourceChestTake41,entries[i].kind);return true;}return true;
 }
 if(button<0||b->mPaused||b->mApp->mGameScene!=SCENE_PLAYING||!NativePlantInteractionSlotActive(b,slot)||b->mCursorObject->mCursorType!=CURSOR_TYPE_NORMAL)return false;
 HitResult hit;b->MouseHitTest(x,y,&hit);if(hit.mObjectType!=OBJECT_TYPE_PLANT)return false;auto*p=static_cast<Plant*>(hit.mObject);if(!PumpinerChestNative41::Owned(p))return false;const auto*d=GetNativePlantData(p);
 FusionCommand q;q.action=FusionCommandKind::SourceChestOpen41;q.sourceId=p->mNetId;q.sourceToken=d->instanceToken;(void)b->mApp->SubmitNativeFusionCommand(q);return true;
}
bool CloseNativeSourcePumpinerChestFromKey41(Board*b){const auto*c=GetNativeContext(b);if(!c||!c->sourcePumpinerChestOpen41.owner.id)return false;if(PumpinerChestMenuNative41::Control(b,PumpinerChestMenuNative41::Local(b)))PumpinerChestMenuNative41::Submit(b,FusionCommandKind::SourceChestClose41);return true;}
void ReconcileNativeSourcePumpinerChestMenu41(Board*b){PumpinerChestMenuNative41::Prune(b);}
void DrawNativeSourcePumpinerChest41(Board*b,Sexy::Graphics*g){if(!b||!g||!GetNativeContext(b))return;auto*c=GetNativeContext(b);if(!c->sourcePumpinerChestOpen41.owner.id)return;auto*p=PumpinerChestMenuNative41::Resolve(b,c->sourcePumpinerChestOpen41.owner);if(!p)return;
 PumpinerChestMenuNative41::Panel(b);const auto entries=PumpinerChestMenuNative41::Entries(p);g->PushState();g->Translate(c->sourcePumpinerChestPanelX41,c->sourcePumpinerChestPanelY41);c->sourcePumpinerChestPanel41->Draw(g);g->PopState();
 g->PushState();for(unsigned i=0;i<55;++i){const auto&button=c->sourcePumpinerChestButtons41[i];if(!button||button->mBtnNoDraw)continue;button->Draw(g);if(i>=entries.size()||i>=54)continue;
  if(EnsureNativePortraitVisuals(b,entries[i].kind)&&c->visuals)(void)c->visuals->DrawPortrait(g,entries[i].kind,Sexy::Rect(button->mX+7,button->mY+3,58,40),255,true);
  g->SetFont(FONT_DWARVENTODCRAFT15);g->SetColor(Sexy::Color(255,255,255));g->DrawString(StrFormat(_S("%d"),entries[i].count),button->mX+23,button->mY+56);
 }g->PopState();
}
