namespace {
bool StarMissionWorld41(const Board*b)
{
 const auto*c=GetNativeContext(b);
 return b&&b->mApp&&b->mApp->mBoard==b&&c&&c->adventure.enabled&&!c->adventureTeardown&&
  c->adventure.sourceMode41==10&&c->sourceCampaign41Key==FusionCampaign41Key{10,c->adventure.run.level}&&
  SourceStarMission41HasTarget(c->adventure.run.level);
}
int StarMissionPlantCount41(Board*b,uint16_t kind)
{
 int count=0;Plant*p=nullptr;
 while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&d&&d->kind==kind)++count;}
 return count;
}
bool StarMissionHasSunflowerCard41(Board*b)
{
 for(const auto&packet:GetNativeContext(b)->selection.State().packets)if(packet.kind==1)return true;
 Coin*coin=nullptr;while(b->IterateCoins(coin))if(!coin->mDead)if(const auto*d=GetNativeDroppedCard269Data(coin);d&&d->kind==1)return true;
 return false;
}
uint8_t StarMissionTarget41(Board*b)
{
 auto*c=GetNativeContext(b);auto&m=c->adventure.sourceStarMission41;const int level=c->adventure.run.level;
 switch(level){
 case 1:return StarMissionPlantCount41(b,0)>=10?1:StarMissionPlantCount41(b,1030)>=5?2:0;
 case 2:if(b->mSunMoney<1500)return 0;b->TakeSunMoney(1500);return 1;
 case 3:{
  // Source Unity Time.time: use the existing application update clock, including
  // paused/menu intervals, rather than a second mission countdown.
  const float now=float(b->mApp->mUpdateCount)*.01f,sun=float(b->mSunMoney);
  if(m.timer<0||sun<m.previousSun||(m.timer>0&&now-m.timer>1)){m.timer=now;m.previousSun=sun;}
  return m.timer>0&&now-m.timer<=1&&sun-m.previousSun>=250?1:0;
 }
 case 4:return c->sourceStarDamage1004_41>9999?1:0;
 case 5:{
  if(c->adventure.wave!=10)return 0;Plant*p=nullptr;bool any=false;
  while(b->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard)if(const auto*d=GetNativePlantData(p)){
   any=true;if(!SourceStarMissionPlantShort41(d->kind))return 0;
  }
  return any?1:0;
 }
 case 6:{
  int n=0;for(uint16_t kind:{uint16_t(1011),uint16_t(1012),uint16_t(1014),uint16_t(1015),uint16_t(1016)})n+=StarMissionPlantCount41(b,kind);
  return n>4?1:m.count>=25?2:0;
 }
 case 13:if(StarMissionHasSunflowerCard41(b))m.endResult=0;return 0;
 case 14:case 16:{
  Plant*p=nullptr;while(b->IteratePlants(p))if(!p->mDead&&p->mIsOnBoard&&GetNativePlantData(p))
   if(level==14?p->mPlantCol>3:p->mPlantCol<3){m.endResult=0;break;}
  return level==14&&m.count>=12?2:0;
 }
 case 15:return m.count>9?1:0;
 case 17:{int n=0;Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&GetNativeSourceZombieData(z)&&z->mIceTrapCounter>0)++n;return n>49?1:0;}
 case 18:return m.count>99?1:0;
 }
 return 0;
}
void UpdateSourceStarMission41(Board*b,bool end)
{
 if(!StarMissionWorld41(b)||b->mApp->NetIsClient())return;
 auto&m=GetNativeContext(b)->adventure.sourceStarMission41;if(m.complete)return;
 if(end)m.end=true;
 if(!m.end)m.result=StarMissionTarget41(b);
 else if(m.endResult)m.result=m.endResult;
 if(m.result)m.complete=true;
 if(m.startEndResult&&!m.endResult)m.startEndResult=0; // Consumed source failure presentation witness.
}
}
void AddNativeSourceStarMissionCount41(Board*b,int level,int32_t value)
{
 if(!StarMissionWorld41(b)||b->mApp->NetIsClient()||GetNativeContext(b)->adventure.run.level!=level)return;
 auto&m=GetNativeContext(b)->adventure.sourceStarMission41;
 m.count=std::bit_cast<int32_t>(uint32_t(m.count)+uint32_t(value)); // Actual unchecked I32 counter.
}
void ReportNativeSourceStarMissionDamage41(Board*b,int report,int64_t damage,int type)
{
 if(!StarMissionWorld41(b)||b->mApp->NetIsClient()||GetNativeContext(b)->adventure.run.level!=4||report!=1004)return;
 auto&total=GetNativeContext(b)->sourceStarDamage1004_41;
 total=std::bit_cast<int64_t>(uint64_t(total)+uint64_t(type==14?5000:damage));
}
bool GetNativeSourceStarMissionResult41(const Board*b,int level,uint8_t result)
{
 const auto*c=GetNativeContext(b);
 return c&&c->adventure.enabled&&c->adventure.sourceMode41==10&&result>=1&&result<=2&&
  SourceStarMissionResult41(c->adventure.profile.sourceStarMissionResults41,level)==result;
}
void DrawNativeSourceStarMission41(Board*b,Sexy::Graphics*g)
{
 if(!g||!StarMissionWorld41(b)||!Sexy::FONT_BRIANNETOD12||b->mApp->mGameScene!=SCENE_PLAYING)return;
 const auto&session=GetNativeContext(b)->adventure;const auto&m=session.sourceStarMission41;
 const auto key="fusion.star_mission_"+std::to_string(session.run.level);
 const auto text=LawnModText::Text(key.c_str());SexyString status;
 if(m.complete)status=LawnModText::Text("fusion.star_mission_done")+(m.result==1?_S("A"):_S("B"));
 else if((session.run.level==13||session.run.level==14||session.run.level==16)&&!m.endResult)status=LawnModText::Text("fusion.star_mission_failed");
 else if(session.run.level==6||session.run.level==14||session.run.level==15||session.run.level==18)status=LawnModText::Text("fusion.star_mission_count")+Sexy::StringToSexyString(std::to_string(m.count));
 const int width=(std::min)(760,b->mWidth-40),x=(b->mWidth-width)/2;
 g->PushState();g->SetColor(Sexy::Color(30,24,17,210));g->FillRect(x,77,width,status.empty()?22:39);
 NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,NetUi::Fit(Sexy::FONT_BRIANNETOD12,text,width-16),b->mWidth/2,93,NetUi::Cream(),0);
 if(!status.empty())NetUi::Literal(g,Sexy::FONT_BRIANNETOD12,status,b->mWidth/2,109,m.complete?Sexy::Color(150,240,130):NetUi::Cream(),0);
 g->PopState();
}
