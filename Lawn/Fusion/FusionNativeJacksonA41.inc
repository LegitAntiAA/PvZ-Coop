namespace {
struct JacksonA41Slot {float x=0;int row=0,index=0;};
NativeNextZombie343State* JacksonA41State(Zombie*z)
{auto*c=GetNativeContext(z?z->mBoard:nullptr);const auto*d=GetNativeSourceZombieData(z);if(!c||!d)return nullptr;auto i=c->nextZombies343.find(d->instanceToken);return i==c->nextZombies343.end()?nullptr:&i->second;}
bool JacksonA41Slots(Zombie*z,std::vector<JacksonA41Slot>&out)
{
 float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;const int r=z->mRow;
 if(Kind(z)==309)out={{x,r+1,0},{x,r-1,1},{x+1,r+1,2},{x+1,r,3},{x+1,r-1,4},{x-1.5f,r+1,5},{x-1.5f,r,6},{x-1.5f,r-1,7}};
 else out={{x,r-1,0},{x+1,r,1},{x-1.5f,r,2},{x,r+1,3}};return true;
}
bool JacksonA41Missing(Zombie*z,const JacksonA41Slot&v)
{
 auto*s=JacksonA41State(z);if(!s||v.row<0||v.row>=GetNativeFusionRowCount(z->mBoard))return false;
 const int col=int((v.x+5.6f)/1.35f);if(z->mBoard->IsPoolSquare(col,v.row))return false;
 // Source checks a Unity object reference, not health/Alive/beforeDying.
 return !s->jacksonChildren41[v.index]||!z->mBoard->mZombies.DataArrayTryToGet(s->jacksonChildren41[v.index]);
}
bool JacksonA41Summon(Zombie*z,const NativeExtendedZombie313Hooks&h)
{
 if(GetNativeSourceZombieData(z)->beforeDying)return true;std::vector<JacksonA41Slot>slots;if(!JacksonA41Slots(z,slots))return false;
 std::vector<uint16_t>needed;for(const auto&v:slots)if(JacksonA41Missing(z,v))needed.push_back(217);
 if(!needed.empty()&&!CanAllocateNativeSourceZombieBatch280(z->mBoard,needed))return false;
 auto*s=EditNativeExtendedZombie313(z);if(!s)return false;if(s->sourceStatus==32){s->sourceStatus=0;h.sound(z,69,.5f);}
 Owner owner(z);auto*b=z->mBoard;auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 for(const auto&v:slots){z=owner.Get();if(!z)return true;if(!JacksonA41Missing(z,v))continue;float land=0;if(!NativeSourceRowLandY313(b,v.x,v.row,land))return false;
  auto*child=SpawnNativeExtendedZombieAtAxis313(b,217,v.row,v.x,land,z->mMindControlled);if(!child)return false;const auto childUID=b->mZombies.DataArrayGetID(child);
  if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
  z=owner.Get();if(!z)return true;auto*next=JacksonA41State(z);if(!next)return false;next->jacksonChildren41[v.index]=childUID;
 }
 return true;
}
bool JacksonA41Event(Zombie*z,FusionSourceGraph313Event ev,int angle,const NativeExtendedZombie313Hooks&h)
{
 if(ev==FusionSourceGraph313Event::JacksonTurn363){float x=0,y=0;if(!NativeSourcePoint313(z,"axis",x,y))return false;auto*s=EditNativeExtendedZombie313(z);if(!s||(angle!=0&&angle!=180))return false;s->rootFlip=z->mMindControlled^(angle==180);return SetNativeSourceAxis313(z,x,y);}
 if(ev==FusionSourceGraph313Event::JacksonSummon363)return JacksonA41Summon(z,h);
 if(ev==FusionSourceGraph313Event::Bite)return h.baseBite(z);
 if(ev==FusionSourceGraph313Event::FallSound){h.sound(z,7,.5f);return true;}
 if(ev==FusionSourceGraph313Event::Destroy){h.retire(z,2);return true;}return false;
}
bool UpdateJacksonA41(Zombie*z,NativeExtendedZombie313State&s,const NativeExtendedZombie313Hooks&h)
{
 if(s.sourceStatus==1||GetNativeSourceZombieData(z)->beforeDying)return true;auto*next=JacksonA41State(z);auto*g=h.graph.stateFor(z);if(!next||!g)return false;
 if(s.attributeCountdown>0){s.attributeCountdown=(std::max)(0.f,s.attributeCountdown-.01f);if(s.attributeCountdown==0){if(Kind(z)!=307)next->jacksonMoonWalkFinished41=true;g->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);}}
 const auto*graph=FindFusionSourceGraph313(Kind(z));const char*state=graph&&g->layers[0].state<graph->stateCount?graph->states[g->layers[0].state].name:"";
 if(Kind(z)!=307&&!next->jacksonMoonWalkFinished41&&std::string_view(state)=="walk"){
  NativeExtendedZombie313Input i;if(!h.input(z,i))return false;const float remaining=(std::max)(0.f,i.sourceShadowX),dx=(std::min)(remaining,i.sourceSpeed*.1f);
  if(dx>0&&!h.translateRoot(z,-dx,0))return false;
  if(remaining-dx<=.0001f){next=JacksonA41State(z);if(!next)return false;next->jacksonMoonWalkFinished41=true;h.graph.stateFor(z)->parameters.triggers|=FusionSourceGraph313Trigger(FusionSourceGraph313Param::Shoot);}}
 return true;
}
}
bool NativeJacksonA41NeedsDancer(Zombie*z)
{if(!z||!FusionJacksonA41Kind(Kind(z))||GetNativeSourceZombieData(z)->beforeDying)return false;std::vector<JacksonA41Slot>v;if(!JacksonA41Slots(z,v))return false;for(const auto&s:v)if(JacksonA41Missing(z,s))return true;return false;}
