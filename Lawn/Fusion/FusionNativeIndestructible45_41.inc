// Source NightPoolSub3 / Board.NewZombieUpdate / CheckZombieNum195.
bool NativeSourceIndestructible45World41(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&c->adventure.enabled&&!c->adventureTeardown&&
  c->sourceCampaign41Enabled&&c->sourceCampaign41Key==FusionCampaign41Key{10,45}&&
  c->adventure.sourceMode41==10&&c->adventure.run.level==45&&NativeSourceDamage41WorldSupported(b);
}
bool NativeSourceSetCoinSunNull41(const Board*b,bool freeSet)
{return !freeSet&&NativeSourceIndestructible45World41(b)&&!b->mApp->NetIsClient();}
bool NativeSourceSunCoinCanFit41(const Board*b,int count,bool freeSet)
{
 if(!b||count<0)return false;
 if(NativeSourceSetCoinSunNull41(b,freeSet))return true;
 return b->mCoins.mBlock&&b->mCoins.mSize<=b->mCoins.mMaxSize&&count<=b->mCoins.mMaxSize-b->mCoins.mSize;
}
int NativeSourceSetCoinSunPeak41(const Board*b,int count)
{return NativeSourceSetCoinSunNull41(b)?0:count;}
bool NativeSourceIndestructible45Rest41(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return NativeSourceIndestructible45World41(b)&&c->adventure.sourceIndestructible45Phase41!=SourceIndestructible45Running41&&c->adventureEnemyCount==0;
}
namespace {
Sexy::Rect Indestructible45Button41(const Board*b){return {b->mWidth-205,82,190,34};}
struct Indestructible45WorldKey41 {
 Board*b;LawnApp*app;uint64_t serial;uint32_t epoch;
 explicit Indestructible45WorldKey41(Board*p):b(p),app(p->mApp),serial(GetNativeContextLifetimeSerial41(p)),epoch(GetNativeContext(p)->epoch){}
 bool Same()const{return app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch;}
};
bool Indestructible45ButtonReady41(const Board*b)
{
 if(!NativeSourceIndestructible45World41(b))return false;const auto&v=GetNativeContext(b)->adventure;
 return !v.schedulerFailed&&!v.run.over&&(v.sourceIndestructible45Phase41==SourceIndestructible45Initial41||v.sourceIndestructible45Phase41==SourceIndestructible45Ready41);
}
bool StepIndestructible45_41(Board*b)
{
 if(!NativeSourceIndestructible45World41(b)||b->mApp->NetIsClient())return true;auto*c=GetNativeContext(b);
 if(c->adventure.sourceIndestructible45Phase41!=SourceIndestructible45Wait41||c->adventureEnemyCount>0)return true;
 // Coroutine195 starts after each nonfinal tenth wave. The entire native
 // capacity is available BEFORE the first birth; no partial-reward retry.
 FusionSourceDeathBudget319 peak;peak.coins=peak.reanimations=peak.attachments=60;
 if(!CanAllocateNativeSourceBudget319(b,peak,nullptr))return false;
 Indestructible45WorldKey41 key(b);const float x=float(b->GetCellCenterX(9,2));
 const float y=float(b->GridToPixelY(9,2)+50)-float(GetNativeFusionPixelsY(b)); // GetLandY +1.
 for(int i=0;i<60;++i){auto*coin=CreateNativeSourceSunItemAt41(b,0,x,y,0,true);if(!key.Same())return true;if(!coin)return false;}
 c=GetNativeContext(b);c->adventure.sourceIndestructible45Phase41=SourceIndestructible45Ready41;
 LawnNet::NetPlaySourceSound284(key.app,32,.5f,1.f);if(!key.Same())return true;
 b->DisplayAdvice(LawnModText::Text("fusion.source_more_zombies41"),MESSAGE_STYLE_HINT_FAST,ADVICE_NONE);return true;
}
}
bool HandleNativeSourceNextWave45Command41(Board*b,int slot)
{
 auto*c=GetNativeContext(b);if(!Indestructible45ButtonReady41(b)||!Playing(b)||b->mApp->NetIsClient()||!c||slot<0||slot>=4||
  !(c->selection.State().activeMask&(1u<<slot))||c->selection.State().phase!=FusionBankPhase::Playing)return false;
 c->adventure.sourceIndestructible45Phase41=SourceIndestructible45Running41;
 c->adventureScheduler.countdown=3.f;c->adventure.countdown=3.f;b->mZombieCountDown=300;return true;
}
bool HandleNativeSourceNextWave45Pointer41(Board*b,int button,int x,int y)
{
 if(button<=0||!Playing(b)||!Indestructible45ButtonReady41(b)||!Indestructible45Button41(b).Contains(x,y))return false;
 FusionCommand command;command.action=FusionCommandKind::SourceNextWave45_41;b->mApp->SubmitNativeFusionCommand(command);return true;
}
void DrawNativeSourceNextWave45_41(Board*b,Sexy::Graphics*g)
{
 if(!g||!b||!b->mApp||!Sexy::FONT_BRIANNETOD12||b->mApp->mGameScene!=SCENE_PLAYING||!Indestructible45ButtonReady41(b))return;
 const auto r=Indestructible45Button41(b);g->SetColor(Sexy::Color(75,50,25,220));g->FillRect(r);
 NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,LawnModText::Text("fusion.source_next_wave41"),r.mX+r.mWidth/2,r.mY+22,NetUi::Cream(),0);
}
