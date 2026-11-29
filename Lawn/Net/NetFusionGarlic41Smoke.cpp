#include "NetSeedChooserSmoke.h"
#include "../CursorObject.h"
#include "../Widget/AlmanacDialog.h"
#include "../Widget/GameSelector.h"
#include "../Fusion/FusionAlmanacText.h"
#include "../Fusion/FusionPortraitCache.h"
#include "../ModText.h"
#include <filesystem>
#include "../Fusion/FusionNativeZombies.h"
#include "../Fusion/FusionNativeVisual.h"
#include "../../SexyAppFramework/MemoryImage.h"
#include "../../SexyAppFramework/Graphics.h"
#include "../../SexyAppFramework/ScrollbarWidget.h"
#include <array>
#include "../../LawnApp.h"
#include "NetManager.h"
#include "NetSmokeCoinClick.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Projectile.h"
#include "../Coin.h"
#include "../SeedPacket.h"
#include "../Cutscene.h"
#include "../System/PlayerInfo.h"
#include "../Widget/SeedChooserScreen.h"
#include "../Widget/GameButton.h"
#include "../Fusion/FusionNative.h"
#include "../Fusion/FusionNativeWire.h"
#include "../Fusion/FusionRecipe.h"
#include "../Fusion/FusionDefenderRules.h"
#include "../Fusion/FusionNativeDefender.h"
#include "../Fusion/FusionMoneyRules.h"
#include "../Fusion/FusionNativeBatchActions.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../SexyAppFramework/DDInterface.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <map>
#include <iterator>
#include <initializer_list>
#include <set>
#include <sstream>
#include <string>
#include <vector>

#include "NetFusionGarlic41Smoke.h"
#include "../Fusion/FusionNativeWorldActors269.h"
#include "../Fusion/FusionNativeProjectileMetadata.h"
namespace Garlic41 {
using namespace LawnFusion;
struct Recipe {uint16_t base,used,result;int col,row,buyer;};
constexpr Recipe recipes[]={{0,29,1385,3,0,1},{1030,29,1386,3,1,1},{1090,29,1387,7,2,1},{1032,29,1388,3,3,1},{14,29,1328,5,1,1}};
constexpr uint16_t wanted[2][5]={{6,7,8,9,14},{29,0,1,2,3}};
struct Ref {uint16_t id=0;uint32_t token=0;};
struct Track {Ref plant;int hp=0;};
struct Cloud {Ref ref;float maxLife=0;int maxAge=0;bool retired=false;};
struct Shot {uint8_t phases=0,travel=0;std::array<float,5> x{},y{};};
struct State {
 int stage=0,recipe=0,waiting=0,intro=0,initialSun=0,sun=0,pauseTick=0,tap=0,ghostHolds=0,ghostApp=0;
 uint32_t epoch=0,start=0,chat=0,wheel=0,introFirst=0,introLast=0,pickedSample=0,pauseAt=0,pauseSample=0,finalSample=0,ghostSample=0,combatAt=0,tapClickedAt=0;
 bool configured=false,picked=false,held=false,placed=false,born=false,targets=false,setupPaused=false,resume=false,paused=false,tapClicked=false,waitSeen=false,moveSeen=false,easeSeen=false;
 std::array<Track,5> actors{};std::array<Ref,4> zombies{};std::map<std::pair<uint16_t,uint32_t>,Cloud> clouds;
 std::map<uint16_t,Shot> shots;uint8_t phases=0,travelPhases=0;bool returned=false,poison=false;
 std::set<uint32_t> contacts;std::map<std::pair<uint16_t,uint32_t>,unsigned> targetHits;bool sixHits=false;
 std::set<std::string> frames,logged;std::map<std::string,int> draws;std::set<std::pair<int,std::string>> messages;
 Ref parent,tapBefore;NativePlantData tapData;int tapSun=0,tapMoney=0;float easeStart=0,easeTarget=0;
 std::string frozen;std::map<std::string,std::string> ghostFields;
} s;
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool ok,const char* why){if(!ok)a->CoopSmokeFail(why);return ok;}
bool Has(LawnApp* a,int slot,const std::string& text){for(const auto& line:a->mNetManager->mChatLines)if(line.mText.starts_with("GARLIC41_"))s.messages.emplace(line.mSlot,line.mText);return s.messages.contains({slot,text});}
std::string Tag(const std::string& name){return "GARLIC41_"+std::to_string(s.epoch)+"_"+std::to_string(s.recipe)+"_"+name;}
void Send(LawnApp* a,const std::string& text){if(Has(a,Slot(a),text)||(s.chat&&GetTickCount()-s.chat<400))return;s.chat=GetTickCount();a->mNetManager->SendChat(text);}
bool Barrier(LawnApp* a,const std::string& label){const auto tag=Tag(label);Send(a,tag);return Has(a,0,tag)&&Has(a,1,tag);}
bool Click(LawnApp* a,float x,float y){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Garlic41 SDL click failed");}
bool BoardClick(LawnApp* a,float x,float y){return Click(a,x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX,y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);}
bool Escape(LawnApp* a){SDL_Event d{};d.type=SDL_EVENT_KEY_DOWN;d.key.windowID=SDL_GetWindowID(a->mSDLWindow);d.key.key=SDLK_ESCAPE;d.key.down=true;SDL_Event u=d;u.type=SDL_EVENT_KEY_UP;u.key.down=false;return Require(a,SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Garlic41 SDL Escape failed");}
bool Capture(LawnApp* a,const std::string& tag){const auto name="fusion_garlic41_"+tag;if(s.frames.contains(name))return true;if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;if(!a->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2))return false;if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Garlic41 fresh renderer capture failed"))return false;s.frames.insert(name);LawnNet::NetTrace("SMOKE_GARLIC41_FRAME role=%s tag=%s draw=%d",Role(a),tag.c_str(),a->mCoopSmokeFrameDrawCount);return true;}
Plant* Cell(Board* b,int row,uint16_t kind){Plant* p=nullptr;while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&p->mPlantCol==recipes[s.recipe].col&&p->mRow==row&&d&&d->kind==kind)return p;}return nullptr;}
Plant* FindPlant(Board* b,Ref ref){Plant* p=nullptr;while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(!p->mDead&&p->mNetId==ref.id&&d&&d->instanceToken==ref.token)return p;}return nullptr;}
Zombie* FindZombie(Board* b,Ref ref){Zombie* z=nullptr;while(b->IterateZombies(z)){const auto* d=GetNativeSourceZombieData(z);if(!z->mDead&&z->mNetId==ref.id&&d&&d->instanceToken==ref.token)return z;}return nullptr;}
SeedPacket* Card(Board* b,const Recipe& r){for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto* p=&b->mSeedBank->mSeedPackets[i];const auto* d=GetNativePacketData(p);if(d&&!d->isExtra&&d->kind==r.used&&d->owner==r.buyer)return p;}return nullptr;}
bool Choice(LawnApp* a,SeedChooserScreen* c,int index){if(!LawnNet::NativeSeedChooserAtRest(a))return false;int x=0,y=0;c->GetSeedPositionInChooser(index,x,y);const float cy=float(y+35-int(c->mScrollbar->mScrollValue));if(cy<158||cy>493){if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(c->mX+300);m.motion.y=float(c->mY+300);SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Garlic41 chooser wheel failed");return false;}return std::abs(c->mScrollAmount)<=.05f&&Click(a,float(c->mX+x+25),float(c->mY)+cy);}
bool DrawPlant(LawnApp* a,Plant* p,int i,int stage){Sexy::MemoryImage image(a);image.Create(320,320);image.Clear();Sexy::Graphics g(&image);g.mTransX=160;g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Garlic41 source plant Draw refused"))return false;int alpha=0;const auto* bits=image.GetBits();if(bits)for(int n=0;n<320*320;++n)alpha+=bool(bits[n]&0xff000000);if(!Require(a,alpha>=16,"Garlic41 source plant Draw blank"))return false;LawnNet::NetTrace("SMOKE_GARLIC41_DRAW role=%s index=%d kind=%u id=%u token=%u stage=%d alpha=%d",Role(a),i,GetNativePlantData(p)->kind,p->mNetId,GetNativePlantData(p)->instanceToken,stage,alpha);return true;}
bool Acquire(LawnApp* a)
{
    auto* b=a->mBoard;const auto& r=recipes[s.recipe];auto* card=Card(b,r);const auto* pd=GetNativePacketData(card);const auto* def=FusionFindPlant(r.used);const auto* child=FusionFindPlant(r.result);
    if(!card||!pd||!def||!child)return false;
    if(!s.sun)s.sun=b->mSunMoney;const int price=def->sunCost,cd=int(std::lround(def->rechargeSeconds*100));
    if(!Require(a,pd->price==price&&pd->rechargeSeconds==def->rechargeSeconds&&s.sun>=price,"Garlic41 canonical card cost/CD/budget mismatch"))return false;
    if(!Barrier(a,"BUDGET"))return false;
    if(Slot(a)==r.buyer&&!s.picked){if(!card->mActive||card->mRefreshing)return false;s.pickedSample=Samples(a);s.picked=BoardClick(a,float(b->mSeedBank->mX+card->mX+card->mOffsetX+25),float(b->mSeedBank->mY+card->mY+35));return false;}
    if(Slot(a)==r.buyer&&!s.held){const auto* c=b->mCursorObject;const bool held=c&&c->mCursorType==CURSOR_TYPE_PLANT_FROM_BANK&&c->mSeedBankIndex>=0&&c->mSeedBankIndex<b->mSeedBank->mNumPackets&&b->mSeedBank->mSeedPackets[c->mSeedBankIndex].mNetId==card->mNetId;if(!held||(a->NetIsClient()&&Samples(a)<=s.pickedSample))return false;if(!Require(a,b->mSunMoney==s.sun,"Garlic41 pickup charged before placement"))return false;s.held=true;LawnNet::NetTrace("SMOKE_GARLIC41_HELD role=%s index=%d packet=%u incoming=%u authoritativeEcho=1",Role(a),s.recipe,card->mNetId,r.used);}
    if(Slot(a)==r.buyer&&s.held)Send(a,Tag("HELD"));if(!Has(a,r.buyer,Tag("HELD")))return false;
    if(a->NetIsHost()&&!s.born){NativePlantData input;input.kind=r.base;input.owner=uint8_t(r.buyer);auto* p=b->AddPlant(r.col,r.row,GetNativeSeedForPlant(r.base),SEED_NONE,&input);if(!Require(a,p&&GetNativePlantData(p),"Garlic41 prerequisite factory failed"))return false;s.born=true;}
    if(!s.parent.id){auto* p=Cell(b,r.row,r.base);const auto* d=GetNativePlantData(p);if(!p||!d)return false;s.parent={p->mNetId,d->instanceToken};LawnNet::NetTrace("SMOKE_GARLIC41_PREREQ role=%s index=%d kind=%u id=%u token=%u freeFactory=1",Role(a),s.recipe,r.base,p->mNetId,d->instanceToken);}
    if(!Barrier(a,"PREREQ"))return false;
    if(Slot(a)==r.buyer&&!s.placed){s.placed=BoardClick(a,float(b->GetCellCenterX(r.col,r.row)),float(b->GridToPixelY(r.col,r.row)+50));return false;}
    auto* p=Cell(b,r.row,r.result);const auto* d=GetNativePlantData(p);if(!p||!d)return false;
    if(!Require(a,d->owner==r.buyer&&d->packetId==card->mNetId&&d->firstParent==r.base&&d->secondParent==r.used&&d->instanceToken&&d->instanceToken!=s.parent.token&&p->mNetId!=s.parent.id&&!Cell(b,r.row,r.base)&&p->mPlantHealth==child->maxHealth&&p->mPlantMaxHealth==child->maxHealth&&b->mSunMoney==s.sun-price&&card->mRefreshing&&!card->mActive&&card->mRefreshTime==cd,"Garlic41 paid recipe lineage/owner/HP/sun/cooldown differs"))return false;
    if(!s.actors[s.recipe].plant.id){s.actors[s.recipe].plant={p->mNetId,d->instanceToken};s.actors[s.recipe].hp=p->mPlantHealth;LawnNet::NetTrace("SMOKE_GARLIC41_ACQUIRE role=%s index=%d epoch=%u base=%u incoming=%u result=%u id=%u token=%u owner=%u packet=%u cost=%d sunBefore=%d sunAfter=%d cooldown=%d",Role(a),s.recipe,s.epoch,r.base,r.used,r.result,p->mNetId,d->instanceToken,d->owner,d->packetId,price,s.sun,b->mSunMoney,cd);}
    if(!Barrier(a,"ACQUIRED"))return false;++s.recipe;s.sun=0;s.picked=s.held=s.placed=s.born=false;s.parent={};return true;
}
std::string Hash(const std::string& text){uint32_t h=2166136261u;for(unsigned char c:text){h^=c;h*=16777619u;}return std::to_string(h);}
std::string Canonical(LawnApp* a,bool full)
{
 auto* b=a->mBoard;const auto* c=GetNativeContext(b);std::vector<std::string> rows;
 const auto add=[&](const auto& f){std::ostringstream o;o.precision(9);f(o);rows.push_back(o.str());};
 if(full){add([&](auto& o){o<<"sun:"<<b->mSunMoney;});for(const auto& t:s.actors){auto* p=FindPlant(b,t.plant);if(p)add([&](auto& o){o<<"p:"<<p->mNetId<<':'<<t.plant.token<<':'<<GetNativePlantData(p)->kind<<':'<<p->mPlantHealth<<':'<<p->mStateCountdown;});}}
 Zombie* z=nullptr;while(b->IterateZombies(z))if(!z->mDead){const auto* d=GetNativeSourceZombieData(z);const auto* action=GetNativeZombieActionData(z);const auto* g=GetNativeZombieGarlicData(z);if(!d)continue;
  add([&](auto& o){o<<"z:"<<z->mNetId<<':'<<d->instanceToken<<':'<<d->health;if(action)o<<':'<<action->poisonSource41<<':'<<action->poisonLevel<<':'<<action->poisonRemaining41<<':'<<action->poisonPulseRemaining41;if(full){o<<':'<<z->mRow<<':'<<z->mHelmHealth;if(g)o<<':'<<int(g->policy)<<':'<<int(g->phase)<<':'<<g->waitTicks<<':'<<int(g->targetRow)<<':'<<g->targetY;}});}
 for(const auto& [uid,d]:c->worldMiasmas41){auto* p=b->mProjectiles.DataArrayTryToGet(uid);if(p&&!p->mDead)add([&](auto& o){o<<"m:"<<p->mNetId<<':'<<d.instanceToken<<':'<<d.ageTicks<<':'<<d.pulseRemaining<<':'<<d.lifeSeconds;});}
 std::sort(rows.begin(),rows.end());std::ostringstream out;for(const auto& row:rows)out<<row<<';';return out.str();
}
bool Setup(LawnApp* a)
{
 auto* b=a->mBoard;constexpr int targetRows[]={0,1,2,3};
 if(a->NetIsHost()&&!s.targets){for(int row:targetRows){NativePlantData input;input.kind=1027;input.owner=LawnNet::NET_SHARED_OWNER;auto* p=b->AddPlant(0,row,GetNativeSeedForPlant(1027),SEED_NONE,&input);if(!Require(a,p&&GetNativePlantData(p),"Garlic41 genuine1027 barrier failed"))return false;
  NativeSourceZombieSpawnRequest req;req.kind=4;req.row=row;req.fromWave=0;req.positioned=true;req.shadowX=row==0?float(b->GetCellCenterX(3,0)+55):float(b->GetCellCenterX(9,row)+70);
  auto* z=SpawnNativeSourceZombie(b,req);if(!Require(a,z&&GetNativeSourceZombieData(z),"Garlic41 genuineBucket4 factory failed"))return false;}
  s.targets=true;LawnNet::NetTrace("SMOKE_GARLIC41_SETUP sourceKind=4 count=4 barriers=1027x4 canonicalFactories=1 statWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0");}
 for(int i=0;i<4;++i)if(!s.zombies[i].id){Zombie* z=nullptr;while(b->IterateZombies(z)){const auto* d=GetNativeSourceZombieData(z);if(z->mDead||!d||d->kind!=4||z->mRow!=i)continue;
  const auto* p=FindFusionZombieProfile(4);if(!Require(a,p&&d->health==p->maxHealth&&z->mHelmHealth==p->firstArmor&&d->instanceToken&&z->mNetId&&z->mNetGhost==a->NetIsClient(),"Garlic41 initialBucket4 facts/ghost mismatch"))return false;
  s.zombies[i]={z->mNetId,d->instanceToken};LawnNet::NetTrace("SMOKE_GARLIC41_TARGET role=%s index=%d kind=4 id=%u token=%u row=%d health=%.9g armor=%d ghost=%d",Role(a),i,z->mNetId,d->instanceToken,z->mRow,d->health,z->mHelmHealth,z->mNetGhost?1:0);break;}if(!s.zombies[i].id)return false;}
 return true;
}
bool Observe(LawnApp* a)
{
 auto* b=a->mBoard;const auto* c=GetNativeContext(b);
 if(a->NetIsClient()){
  std::map<std::string,std::string> now;Zombie* target=nullptr;
  while(b->IterateZombies(target)){const auto* d=GetNativeSourceZombieData(target);const auto* action=GetNativeZombieActionData(target);if(target->mDead||!d||!action||!action->poisonSource41||action->poisonRemaining41<=0)continue;std::ostringstream v;v.precision(9);v<<action->poisonRemaining41<<':'<<action->poisonPulseRemaining41<<':'<<action->poisonTicks<<':'<<action->poisonDamageTicks;now["z:"+std::to_string(target->mNetId)+":"+std::to_string(d->instanceToken)]=v.str();}
  for(const auto& [uid,d]:c->worldMiasmas41){auto* cloud=b->mProjectiles.DataArrayTryToGet(uid);if(!cloud||cloud->mDead)continue;std::ostringstream v;v.precision(9);v<<d.ageTicks<<':'<<d.pulseRemaining<<':'<<d.lifeSeconds;now["m:"+std::to_string(cloud->mNetId)+":"+std::to_string(d.instanceToken)]=v.str();}
  Plant* actor=nullptr;
  while(b->IteratePlants(actor)){const auto* d=GetNativePlantData(actor);if(actor->mDead||!d||!NativePlantHasSourceAbilityCooldown41(d->kind))continue;
   if(!Require(a,actor->mStateCountdown==d->sourceAbilityCooldown41,"Garlic41 client native cooldown differs from canonical metadata mirror"))return false;
   now["p:"+std::to_string(actor->mNetId)+":"+std::to_string(d->instanceToken)]=std::to_string(actor->mStateCountdown);
   const auto key="cooldown:"+std::to_string(actor->mNetId)+":"+std::to_string(d->instanceToken);
   if(actor->mStateCountdown>0&&s.logged.insert(key).second)LawnNet::NetTrace("SMOKE_GARLIC41_COOLDOWN role=client kind=%u id=%u token=%u countdown=%d canonicalMirror=1 localClockWrites=0",d->kind,actor->mNetId,d->instanceToken,actor->mStateCountdown);
  }
  const auto sample=Samples(a);
  if(sample==s.ghostSample&&a->mAppCounter>s.ghostApp+1){int shared=0;for(const auto& [key,before]:s.ghostFields)if(const auto found=now.find(key);found!=now.end()){++shared;if(!Require(a,found->second==before,"Garlic41 client advanced live canonical poison/Miasma/ability clocks between applied snapshots"))return false;}if(shared&&++s.ghostHolds==10)LawnNet::NetTrace("SMOKE_GARLIC41_GHOST role=client holds=10 sameAppliedSnapshot=1 stillLiveFullIdentities=1 clockWrites=0");s.ghostApp=a->mAppCounter;}
  // Reliable births/removals can occur between snapshots. They do not imply a
  // private clock tick: only clocks on the same still-live full identities join.
  if(sample!=s.ghostSample||s.ghostFields.empty()){s.ghostSample=sample;s.ghostApp=a->mAppCounter;s.ghostFields=std::move(now);}
 }
 Projectile* p=nullptr;while(b->IterateProjectiles(p))if(!p->mDead){const auto* d=GetNativeProjectileData(p);if(!d||d->kind!=177)continue;
  if(!Require(a,d->specialType<=4&&NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType)&&p->mNetGhost==a->NetIsClient(),"Garlic41 actual177 phase/motion/ghost invalid"))return false;
  auto& track=s.shots[p->mNetId];const auto bit=uint8_t(1u<<d->specialType);const float x=(a->NetIsClient()?p->mNetTargetX:p->mPosX)+20,y=(a->NetIsClient()?p->mNetTargetY:p->mPosY)+20;
  if(!(track.phases&bit)){track.phases|=bit;s.phases|=bit;track.x[d->specialType]=x;track.y[d->specialType]=y;
   LawnNet::NetTrace("SMOKE_GARLIC41_PROJECTILE role=%s id=%u kind=177 phase=%u motion=%d row=%d sourceX=%.9g ghost=%d velocityWitness=%s",Role(a),p->mNetId,d->specialType,int(p->mMotionType),p->mRow,(x-b->GetCellCenterX(0,0))/kFusionBasePixelsX-4.8,p->mNetGhost?1:0,a->NetIsHost()?"hostOnly":"NotSerialized");}
  const float dx=x-track.x[d->specialType],dy=y-track.y[d->specialType];
  if(!(track.travel&bit)&&(d->specialType==1?dx< -4:dx>4)&&(d->specialType==3?dy< -1:d->specialType==4?dy>1:std::abs(dy)<=.25f)){
   track.travel|=bit;s.travelPhases|=bit;LawnNet::NetTrace("SMOKE_GARLIC41_TRAVEL role=%s id=%u phase=%u dx=%.9g dy=%.9g canonicalPositions=1",Role(a),p->mNetId,d->specialType,dx,dy);}
  if((track.phases&6)==6)s.returned=true;
 }
 Zombie* z=nullptr;while(b->IterateZombies(z))if(!z->mDead){const auto* d=GetNativeSourceZombieData(z);const auto* action=GetNativeZombieActionData(z);if(!d)continue;
  if(action&&action->poisonSource41&&action->poisonRemaining41>0){s.poison=true;if(s.logged.insert("poison_"+std::to_string(z->mNetId)+"_"+std::to_string(d->instanceToken)).second)LawnNet::NetTrace("SMOKE_GARLIC41_POISON role=%s id=%u token=%u level=%d remaining=%.9g pulse=%.9g ticks=%d ghost=%d",Role(a),z->mNetId,d->instanceToken,action->poisonLevel,action->poisonRemaining41,action->poisonPulseRemaining41,action->poisonTicks,z->mNetGhost?1:0);}
 }
 if(auto* bite=FindZombie(b,s.zombies[0])){const auto* g=GetNativeZombieGarlicData(bite);auto* plant=FindPlant(b,s.actors[0].plant);
  if(g&&g->policy==FusionGarlicPolicy::Source41&&g->waitTicks>0&&!s.waitSeen){if(!Require(a,plant&&plant->mPlantHealth==s.actors[0].hp-15&&g->waitTicks<=100,"Garlic41 naturalGarlic bite must cost15HP and begin1swait"))return false;s.waitSeen=true;
   LawnNet::NetTrace("SMOKE_GARLIC41_BITE role=%s plant=%u plantToken=%u biter=%u token=%u hpBefore=%d hpAfter=%d wait=%u policy=1",Role(a),plant->mNetId,s.actors[0].plant.token,bite->mNetId,s.zombies[0].token,s.actors[0].hp,plant->mPlantHealth,g->waitTicks);}
  if(g&&g->policy==FusionGarlicPolicy::Source41&&g->waitTicks==0&&g->targetRow>=0&&!s.moveSeen){if(!Require(a,s.waitSeen&&bite->mRow==g->targetRow&&g->originRow==0&&g->targetRow==1,"Garlic41 source logical row didn't switch after naturalwait"))return false;s.moveSeen=true;s.easeStart=a->NetIsClient()?bite->mNetTargetY:bite->mPosY;s.easeTarget=g->targetY;
   LawnNet::NetTrace("SMOKE_GARLIC41_ROW role=%s id=%u token=%u from=0 target=1 row=%d wait=0",Role(a),bite->mNetId,s.zombies[0].token,bite->mRow);}
  const float y=a->NetIsClient()?bite->mNetTargetY:bite->mPosY;
  if(s.moveSeen&&!s.easeSeen&&std::abs(y-s.easeTarget)+1<std::abs(s.easeStart-s.easeTarget)){s.easeSeen=true;LawnNet::NetTrace("SMOKE_GARLIC41_EASE role=%s id=%u token=%u closer=1 naturalPosition=1",Role(a),bite->mNetId,s.zombies[0].token);}
 }
 std::set<std::pair<uint16_t,uint32_t>> live;
 for(const auto& [uid,d]:c->worldMiasmas41){auto* cloud=b->mProjectiles.DataArrayTryToGet(uid);if(!cloud||cloud->mDead)continue;const auto key=std::make_pair(cloud->mNetId,d.instanceToken);live.insert(key);auto [it,born]=s.clouds.try_emplace(key);auto& t=it->second;
  if(born){t.ref={cloud->mNetId,d.instanceToken};LawnNet::NetTrace("SMOKE_GARLIC41_CLOUD role=%s id=%u token=%u row=%d ghost=%d realAUX=1",Role(a),cloud->mNetId,d.instanceToken,cloud->mRow,cloud->mNetGhost?1:0);}
  if(!Require(a,cloud->mNetGhost==a->NetIsClient()&&d.lifeSeconds>=0&&d.lifeSeconds<=6&&d.ageTicks>=0,"Garlic41 cloud canonicalstate/ghost invalid"))return false;t.maxLife=(std::max)(t.maxLife,d.lifeSeconds);t.maxAge=(std::max)(t.maxAge,d.ageTicks);
 }
 for(auto& [key,t]:s.clouds)if(!t.retired&&!live.contains(key)){if(!Require(a,t.maxLife>=5.8f&&t.maxAge>=580,"Garlic41 cloud vanished before its natural6slifetime"))return false;t.retired=true;
  LawnNet::NetTrace("SMOKE_GARLIC41_CLOUD_RETIRED role=%s id=%u token=%u maxLife=%.9g maxAge=%d naturalTTL=1",Role(a),t.ref.id,t.ref.token,t.maxLife,t.maxAge);}
 if(a->NetIsHost()&&s.sixHits)Send(a,Tag("HITS6"));return true;
}
bool Tap(LawnApp* a)
{
 if(s.tap==2)return true;auto* b=a->mBoard;auto* p=FindPlant(b,s.actors[1].plant);if(!p)return false;const auto* d=GetNativePlantData(p);const uint16_t from=s.tap?1387:1386,to=uint16_t(from+1);auto* card=Card(b,recipes[0]);
 if(d->kind==from){if(p->mStateCountdown>0||!card||!card->mActive||card->mRefreshing)return false;
  if(!s.tapBefore.id){s.tapBefore=s.actors[1].plant;s.tapData=*d;s.tapSun=b->mSunMoney;s.tapMoney=GetNativeContext(b)->money;LawnNet::NetTrace("SMOKE_GARLIC41_TAP_READY role=%s index=%d kind=%u id=%u token=%u counter=0 naturalCooldown=1",Role(a),s.tap,from,p->mNetId,d->instanceToken);}
  if(!Barrier(a,"TAP_READY_"+std::to_string(s.tap)))return false;
  if(Slot(a)==1&&!s.tapClicked){const int x=b->GetCellCenterX(3,1),y=b->GridToPixelY(3,1)+50;HitResult hit{};b->MouseHitTest(x,y,&hit);
   if(!Require(a,hit.mObjectType==OBJECT_TYPE_PLANT&&hit.mObject==p&&b->PixelToGridX(x,y)==3&&b->PixelToGridY(x,y)==1,"Garlic41 legal SDL tap does not hit its expected live full plant identity"))return false;
   LawnNet::NetTrace("SMOKE_GARLIC41_TAP_HIT role=client index=%d id=%u token=%u x=%d y=%d col=3 row=1 actualMouseHitTest=1 directCommand=0",s.tap,p->mNetId,d->instanceToken,x,y);
   s.tapClicked=BoardClick(a,float(x),float(y));if(s.tapClicked)s.tapClickedAt=GetTickCount();}
  if(Slot(a)==1&&s.tapClicked&&GetTickCount()-s.tapClickedAt>5000)Require(a,false,"Garlic41 verified SDL tap produced no authoritative replacement within5s; inspect ActivatePlant command route");return false;
 }
 return false;
}
bool TapResult(LawnApp* a)
{
 if(s.tap==2||!s.tapBefore.id)return s.tap==2;auto* b=a->mBoard;Plant* p=nullptr;const uint16_t kind=s.tap?1388:1387;
 while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(p->mDead||!d||d->kind!=kind||p->mPlantCol!=3||p->mRow!=1)continue;
  auto* card=Card(b,recipes[0]);
  const bool valid=!FindPlant(b,s.tapBefore)&&d->owner==1&&d->packetId==s.tapData.packetId&&d->randomOrigin==s.tapData.randomOrigin&&d->firstParent==kind-1&&d->secondParent==0&&b->mSunMoney==s.tapSun&&GetNativeContext(b)->money==s.tapMoney&&card&&card->mActive&&!card->mRefreshing&&p->mStateCountdown>0&&p->mStateCountdown<=1500;
  if(!valid)LawnNet::NetTrace("SMOKE_GARLIC41_TAP_STATE role=%s index=%d oldAlive=%d owner=%u packet=%u expectedPacket=%u random=%u expectedRandom=%u first=%u second=%u sun=%d expectedSun=%d coins=%d expectedCoins=%d card=%d active=%d refreshing=%d countdown=%d id=%u token=%u",Role(a),s.tap,FindPlant(b,s.tapBefore)!=nullptr,d->owner,d->packetId,s.tapData.packetId,d->randomOrigin,s.tapData.randomOrigin,d->firstParent,d->secondParent,b->mSunMoney,s.tapSun,GetNativeContext(b)->money,s.tapMoney,card!=nullptr,card?card->mActive:0,card?card->mRefreshing:0,p->mStateCountdown,p->mNetId,d->instanceToken);
  if(!Require(a,valid,"Garlic41 tap cost/ownership/provenance/CD/cooldown differs"))return false;
  s.actors[1].plant={p->mNetId,d->instanceToken};const auto tag="tap_"+std::to_string(s.tap+1);if(!Capture(a,tag)||!Barrier(a,tag))return false;
  LawnNet::NetTrace("SMOKE_GARLIC41_TAP role=%s index=%d from=%u to=%u oldId=%u oldToken=%u id=%u token=%u owner=%u packet=%u first=%u second=%u sunBefore=%d sunAfter=%d coinsBefore=%d coinsAfter=%d cost=0 packetCDReset=0 naturalCooldown=1",Role(a),s.tap,kind-1,kind,s.tapBefore.id,s.tapBefore.token,p->mNetId,d->instanceToken,d->owner,d->packetId,d->firstParent,d->secondParent,s.tapSun,b->mSunMoney,s.tapMoney,GetNativeContext(b)->money);
  ++s.tap;s.tapBefore={};s.tapClicked=false;s.tapClickedAt=0;return s.tap==2;
 }
 return false;
}

// Private opt-in UI proof; never enters the gameplay fixture below.
bool BookOnly(LawnApp* a)
{
    struct BookState {uint32_t start=0;size_t index=0;int draw=-1;bool prepared=false,plants=true;std::vector<uint16_t> ids;FusionAlmanacTextProvider text;} ;
    static BookState bookState;auto& q=bookState;
    if(a->mCoopSmokeResultWritten)return true;
    if(!q.start)q.start=GetTickCount();
    if(!Require(a,GetTickCount()-q.start<75000U,"Garlic41 book-only75s deadline"))return true;
    if(!Require(a,a->mCoopSmokeManifest.IsHost()&&!a->mBoard&&!a->mSeedChooserScreen&&!a->mFusionRuntime,"Garlic41 book-only requires solo host native menu, no Board"))return true;
    if(!a->mNetManager||!a->mNetManager->IsActive()||!a->NetIsHost())return true;
    if(!Require(a,a->mNetManager->GetPlayerCount()==1,"Book-only fixture requires exactly one owned solo host"))return true;
    if(!a->mGameSelector||a->mGameScene!=SCENE_MENU||a->mGameSelector->mLoading)return true;
    if(a->GetContentMode()!=ContentMode::Fusion)
    {std::string error;if(!a->SetContentMode(ContentMode::Fusion,&error))a->CoopSmokeFail(error.c_str());return true;}
    if(!q.prepared)
    {
        const auto* group=std::getenv("PVZ_COOP_SMOKE_GARLIC41_BOOK_GROUP");
        if(!Require(a,!group||!std::strcmp(group,"plants")||!std::strcmp(group,"zombies"),"Book group must be plants or zombies"))return true;
        q.plants=!group||!std::strcmp(group,"plants");
        const auto* raw=std::getenv("PVZ_COOP_SMOKE_GARLIC41_BOOK_IDS");
        if(!raw){if(q.plants)q.ids={1328,1385,1386,1387,1388};else q.ids={38,39,41,42};}
        else
        {
            if(!Require(a,*raw&&std::strlen(raw)<=47,"Book target list empty/too long"))return true;
            while(*raw)
            {
                if(!Require(a,*raw>='0'&&*raw<='9'&&q.ids.size()<8,"Book IDs require1..8 decimal source IDs"))return true;
                char* end=nullptr;const auto id=std::strtoul(raw,&end,10);
                if(!Require(a,end!=raw&&id<65535&&(*end==0||*end==',')&&std::find(q.ids.begin(),q.ids.end(),uint16_t(id))==q.ids.end(),"Book ID invalid/duplicate"))return true;
                q.ids.push_back(uint16_t(id));if(!*end)break;raw=end+1;
                if(!Require(a,*raw!=0,"Book ID list has trailing comma"))return true;
            }
        }
        for(auto id:q.ids)if(!Require(a,(q.plants?(FusionUsesSource41Plant(id)&&FusionFindPlantAlmanac(id)):(FusionUsesSource41Zombie(id)&&FusionFindZombieAlmanac(id))),"Book target outside admitted source41 group cohort"))return true;
        std::wstring executable(32768,L'\0');const auto length=GetModuleFileNameW(nullptr,executable.data(),DWORD(executable.size()));
        if(!Require(a,length&&length<executable.size(),"Book-only runtime root unavailable"))return true;executable.resize(length);
        std::string error;
        if(!q.text.LoadLocalized((std::filesystem::path(executable).parent_path()/"fusion"/"catalog").string(),LawnModText::Locale(),LawnModText::EnglishAlmanacPath().string(),error))
        {a->CoopSmokeFail(error.c_str());return true;}
        LawnNet::NetTrace("SMOKE_SOURCE41_BOOK_GROUP group=%s capacity=%u admittedOnly=1",q.plants?"plants":"zombies",q.plants?40U:25U);
        q.prepared=true;
    }
    if(q.index==q.ids.size())
    {
        LawnNet::NetTrace("SMOKE_GARLIC41_BOOK_COMPLETE entries=%zu plants=%zu zombies=%zu noBoard=1 freshNativeFrames=1 actualBakedPortraits=1 publicApi=1",q.ids.size(),FusionPlantAlmanacCount(),FusionZombieAlmanacCount());
        a->CoopSmokeWriteResult(true,nullptr);return true;
    }
    const auto id=q.ids[q.index];auto* book=dynamic_cast<AlmanacDialog*>(a->GetDialog(DIALOG_ALMANAC));
    if(!book){if(!a->mGameSelector->MainMenuIconsVisible())return true;book=a->DoAlmanacDialog();if(!Require(a,book&&(q.plants?book->ShowFusionPlant(id):book->ShowFusionZombie(id)),"Book-only public source selection failed"))return true;q.draw=a->mDrawCount;return true;}
    uint16_t selected=65535;size_t page=0;bool plants=false,russian=false,portrait=false,model=false,translated=false;
    if(!Require(a,book->GetFusionUiSelection(selected,page,plants)&&plants==q.plants&&selected==id&&!book->mPlant&&!book->mZombie,"Book-only selected wrong entry or gameplay actor"))return true;
    if(!a->CoopSmokeEnsureFreshFrameAfterDraw(q.draw+2))return true;
    if(!book->GetFusionRenderedEntryStatus(russian,portrait,model,&translated)||!portrait)return true;
    const bool english=LawnModText::Locale()=="en";
    if(!Require(a,translated&&russian!=english&&(!q.plants||!model),"Book-only locale/real baked selected portrait differs"))return true;
    auto* cache=a->mFusionAlmanacPortraits.get();
    if(!Require(a,cache&&cache->HasBakedPages377(),"Book-only did not load native baked pages"))return true;
    const auto group=q.plants?FusionPortraitGroup::Plants:FusionPortraitGroup::Zombies;
    const size_t capacity=q.plants?40:25,count=q.plants?FusionPlantAlmanacCount():FusionZombieAlmanacCount();
    size_t visible=0,ready=0;
    for(size_t i=page*capacity;i<(std::min)((page+1)*capacity,count);++i)
    {const auto* entry=q.plants?FusionPlantAlmanacAt(i):FusionZombieAlmanacAt(i);++visible;if(entry&&cache->Has(group,entry->id)&&!cache->IsPending(group,entry->id))++ready;}
    if(visible!=ready)return true;
    int font=0,required=0,height=0;if(!book->GetFusionNameLayout(font,required,height))return true;
    bool expectedEnglish=false;const auto* expected=q.text.Find(group,id,&expectedEnglish);
    if(!Require(a,visible&&expected&&!expected->nameUtf8.empty()&&expectedEnglish==english&&required<=height,"Book-only name/provider/page layout mismatch"))return true;
    if(!Capture(a,"book_"+std::to_string(id)))return true;
    LawnNet::NetTrace("SMOKE_GARLIC41_BOOK_ENTRY kind=%u page=%zu actualSelection=1 baked=1 portrait=1 visible=%zu ready=%zu noBoard=1 requestedDraw=%d capturedDraw=%d locale=%s translated=1 nameFits=1 expectedName=\"%s\"",id,page,visible,ready,q.draw+2,a->mCoopSmokeFrameDrawCount,LawnModText::Locale().c_str(),expected->nameUtf8.c_str());
    a->KillDialog(DIALOG_ALMANAC);++q.index;q.draw=-1;return true;
}

bool Update(LawnApp* a)
{
    if(a->mCoopSmokeResultWritten)return true;if(!s.start)s.start=GetTickCount();if(GetTickCount()-s.start>275000){a->CoopSmokeFail("Garlic41 bounded275s; absent stage/effect proof remains unverified");return true;}if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
    if(s.stage==0){if(a->NetIsHost()&&!s.configured){a->mNetManager->SetDifficulty(1);s.configured=true;}if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost()))return true;if(a->NetIsClient()){s.stage=1;Send(a,"GARLIC41_BEGIN");}else if(Has(a,1,"GARLIC41_BEGIN")){s.stage=1;std::string error;if(!a->StartFusionValidation(&error))a->CoopSmokeFail(error.c_str());}return true;}
    auto* b=a->mBoard;if(!b||!IsNativeFusionBoard(b)){if(s.stage==1&&a->NetIsClient())Send(a,"GARLIC41_BEGIN");return true;}const auto* ctx=GetNativeContext(b);if(!s.epoch)s.epoch=ctx->epoch;if(!Require(a,ctx->validation&&ctx->epoch==s.epoch&&b->mBackground==BACKGROUND_1_DAY&&!a->mFusionRuntime,"Garlic41 real Day world missing"))return true;
    auto* chooser=a->mSeedChooserScreen;const auto& bank=ctx->selection.State();
    if(s.stage==1){if(!chooser||!LawnNet::NativeSeedChooserAtRest(a)||!b->mCutScene->mSeedChoosing)return true;int own=0;for(const auto& p:bank.packets)if(p.owner==Slot(a)){if(!Require(a,own<5&&p.kind==wanted[Slot(a)][own]&&!p.isExtra,"Garlic41 SDL chose wrong own card"))return true;++own;}if(own<s.waiting)return true;if(own<5){int dense=-1;for(size_t i=0;i<ctx->eligible.size();++i)if(ctx->eligible[i].kind==wanted[Slot(a)][own]&&!ctx->eligible[i].isExtra)dense=int(i);if(!Require(a,dense>=0,"Garlic41 plain ingredient unavailable"))return true;if(Choice(a,chooser,dense))s.waiting=own+1;return true;}if(bank.packets.size()==10)s.stage=2;}
    else if(s.stage==2){if(bank.phase!=FusionBankPhase::Choosing){s.stage=3;return true;}auto* button=chooser?chooser->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||chooser->mSeedsInFlight)return true;const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Garlic41 Ready hover failed");}else if(Click(a,x,y))s.stage=3;}
    else if(s.stage==3){if(bank.phase==FusionBankPhase::Intro){if(!s.introFirst)s.introFirst=GetTickCount();s.introLast=GetTickCount();++s.intro;return true;}if(bank.phase!=FusionBankPhase::Playing||a->mGameScene!=SCENE_PLAYING||chooser)return true;if(!Require(a,s.intro>=10&&s.introLast-s.introFirst>=1000&&b->mSunMoney==500,"Garlic41 full intro/initialsun missing"))return true;s.initialSun=b->mSunMoney;s.stage=4;}
    else if(s.stage==4){
      if(s.recipe<5){Acquire(a);return true;}
      for(int i=0;i<5;++i)if(!s.logged.contains("draw_"+std::to_string(i))){auto* p=FindPlant(b,s.actors[i].plant);if(!p||!DrawPlant(a,p,i,0))return true;s.logged.insert("draw_"+std::to_string(i));}
      if(!Capture(a,"acquired")||!Barrier(a,"ALL_ACQUIRED"))return true;
      if(a->NetIsHost()&&!s.setupPaused){if(!Setup(a))return true;s.setupPaused=Escape(a);return true;}
      if(!b->mPaused||!Setup(a)||!Capture(a,"birth")||!Barrier(a,"TARGETS"))return true;
      s.stage=5;
    }
    else if(s.stage==5){if(a->NetIsHost()&&!s.resume){s.resume=Escape(a);return true;}if(b->mPaused||a->GetDialogCount())return true;s.combatAt=GetTickCount();s.stage=6;}
    else if(s.stage==6){
      if(!Observe(a))return true;
      const bool contacts=Has(a,0,Tag("HITS6"));
      if(s.phases==31&&s.travelPhases==31&&s.returned&&s.poison&&s.waitSeen&&s.moveSeen&&s.easeSeen&&!s.clouds.empty()&&contacts&&!s.paused){
        if(!Capture(a,"combat")||!Barrier(a,"PREPAUSE"))return true;
        if(a->NetIsHost()&&s.resume){s.resume=false;Escape(a);}if(b->mPaused)s.stage=7;return true;
      }
      if(!s.paused)return true;
      if(s.tap<2){if(!TapResult(a))Tap(a);return true;}
      bool retired=false;for(const auto& [key,t]:s.clouds)retired|=t.retired;
      if(!retired||(a->NetIsClient()&&s.ghostHolds<10))return true;
      if(!s.finalSample){s.finalSample=Samples(a);return true;}if(Samples(a)-s.finalSample<8||!Capture(a,"complete")||!Barrier(a,"COMPLETE"))return true;
      LawnNet::NetTrace("SMOKE_GARLIC41_COMPLETE role=%s recipes=5 paidIncoming=5 freePrerequisites=5 phases=31 splitReturn=1 poison=1 naturalCloudTTL=1 bite15=1 rowEase=1 taps=2 tapCost=0 ghostHolds=%d HPWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0 HitLand=NotExecuted campaign=NotExecuted",Role(a),s.ghostHolds);
      a->CoopSmokeWriteResult(true,nullptr);return true;
    }
    else if(s.stage==7){
      if(!b->mPaused){if(s.paused&&a->GetDialogCount()==0){s.stage=6;}return true;}
      if(!s.pauseAt){s.pauseAt=GetTickCount();s.pauseSample=Samples(a);return true;}
      if(s.frozen.empty()){if(Samples(a)-s.pauseSample<5)return true;s.pauseTick=b->mMainCounter;s.frozen=Canonical(a,true);s.pauseAt=GetTickCount();s.pauseSample=Samples(a);return true;}
      if(GetTickCount()-s.pauseAt<500||Samples(a)-s.pauseSample<5)return true;
      if(!Require(a,b->mMainCounter==s.pauseTick&&Canonical(a,true)==s.frozen,"Garlic41 settledpause advanced canonical actors/poison/Miasma/ability clock"))return true;
      const auto hash=Hash(s.frozen);if(!Barrier(a,"PAUSE_"+hash)||!Capture(a,"pause"))return true;
      if(s.logged.insert("pause").second)LawnNet::NetTrace("SMOKE_GARLIC41_PAUSE role=%s hash=%s localClockFrozen=1 canonicalFieldsFrozen=1",Role(a),hash.c_str());
      s.paused=true;if(a->NetIsHost()&&!s.resume){s.resume=Escape(a);return true;}
    }
    return true;
}
}
namespace LawnNet {
bool NetSmokeUpdateFusionGarlic41(LawnApp* a){const auto* flag=std::getenv("PVZ_COOP_SMOKE_FUSION_GARLIC41");const auto* native=std::getenv("PVZ_COOP_SMOKE_FUSION_NATIVE");
 if(!a||!flag||std::strcmp(flag,"1")||!native||std::strcmp(native,"1")||!a->CoopSmokeActive()||a->mCoopSmokeManifest.mScenario!=NETSMOKE_SCENARIO_FUSION_VALIDATION)return false;const auto* book=std::getenv("PVZ_COOP_SMOKE_FUSION_GARLIC41_BOOK_ONLY");if(book&&!std::strcmp(book,"1"))return Garlic41::BookOnly(a);return Garlic41::Update(a);}
void NetSmokeObserveGarlic41Impact(Projectile* p,Zombie* target){
 using namespace Garlic41;const auto* flag=std::getenv("PVZ_COOP_SMOKE_FUSION_GARLIC41");if(!flag||std::strcmp(flag,"1")||!p||!p->mApp||!p->mApp->NetIsHost()||!p->mApp->CoopSmokeActive())return;
 auto* a=p->mApp;if(a->mCoopSmokeResultWritten)return;const auto* bullet=GetNativeProjectileData(p);if(!bullet||bullet->kind!=177)return;
 const auto uid=p->mBoard->mProjectiles.DataArrayGetID(p);if(!Require(a,uid&&s.contacts.insert(uid).second,"Garlic41 same real177 projectile dispatched acceptedimpact twice"))return;
 if(!target){NetTrace("SMOKE_GARLIC41_LAND role=host projectile=%u generation=%u authenticCaller=1",p->mNetId,uid);return;}
 const auto* d=GetNativeSourceZombieData(target);const auto* poison=GetNativeZombieActionData(target);
 const bool tracked=d&&std::any_of(s.zombies.begin(),s.zombies.end(),[&](const auto& r){return r.id==target->mNetId&&r.token==d->instanceToken;});
 if(!Require(a,tracked&&poison&&poison->poisonSource41,"Garlic41 real177 contact lacks tracked canonicalSource41poison state"))return;
 const auto key=std::make_pair(target->mNetId,d->instanceToken);const auto hits=++s.targetHits[key];s.sixHits|=hits>=6;
 NetTrace("SMOKE_GARLIC41_HIT role=host projectile=%u generation=%u phase=%u target=%u token=%u hits=%u level=%d remaining=%.9g health=%.9g x=%.9g y=%.9g order=%d actualCallback=1",p->mNetId,uid,bullet->specialType,target->mNetId,d->instanceToken,hits,poison->poisonLevel,poison->poisonRemaining41,d->health,p->mPosX+20,p->mPosY+p->mPosZ+20,Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,target->mRow,0));
}
}
