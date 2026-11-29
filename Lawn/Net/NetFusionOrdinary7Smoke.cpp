#include "NetSeedChooserSmoke.h"
#include "../CursorObject.h"
#include "../Widget/AlmanacDialog.h"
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

#include "NetFusionOrdinary7Smoke.h"
#include "../Fusion/FusionNativeWorldActors269.h"
#include "../Fusion/FusionNativeProjectileMetadata.h"
#include "../Fusion/FusionNativeEquipment.h"
#include "../Fusion/FusionNativeEquipment268.h"
#include "../Fusion/FusionNativeLobber.h"
namespace Ordinary7 {
using namespace LawnFusion;
struct Recipe {uint16_t base,used,result,upgrade;int col,row,buyer,count;};
constexpr Recipe recipes[]={{25,28,1209,1211,2,1,1,1},{6,32,1280,0,2,2,1,3},{25,32,1314,1315,2,2,1,1},{25,26,1489,1490,2,3,1,1}};
struct Ref {uint16_t id=0;uint32_t token=0;};
struct Travel {float x=0,y=0;bool moved=false;};
struct State {
 int stage=0,recipe=0,waiting=0,intro=0,sun=0,itemStage=0,replacements=0,pauseTick=0;
 uint32_t chooseAt=0;int chooseRetries=0;
 uint32_t epoch=0,start=0,chat=0,wheel=0,introFirst=0,introLast=0,pickedSample=0,combatAt=0,pauseAt=0,pauseSample=0,finalSample=0;
 bool configured=false,preflight=false,picked=false,held=false,placed=false,born=false,itemBorn=false,itemClicked=false,used=false,pauseRequested=false,resume=false,cleaned=false;
 std::array<Ref,3> parents{},actors{},graph{};bool graphBorn=false,graphProof=false;std::set<int> graphDone;Ref item,target,beforeUpgrade;int itemSun=0,itemMoney=0;uint16_t packet=0;
 std::set<std::string> frames,logged;std::map<std::string,int> draws;std::set<std::pair<int,std::string>> messages;
 std::map<std::pair<uint16_t,uint32_t>,Travel> travel;std::set<uint16_t> shotKinds,travelKinds,hitKinds,effectKinds;
 std::string frozen,localFrozen;
} s;
const char* Role(LawnApp* a){return a->NetIsHost()?"host":"client";}
int Slot(LawnApp* a){return a->mNetManager->GetMySlot();}
uint32_t Samples(LawnApp* a){return a->NetIsHost()?a->mCoopSmokeSnapshotsSent:a->mCoopSmokeSnapshotsApplied;}
bool Require(LawnApp* a,bool ok,const char* why){if(!ok)a->CoopSmokeFail(why);return ok;}
bool Has(LawnApp* a,int slot,const std::string& text){for(const auto& line:a->mNetManager->mChatLines)if(line.mText.starts_with("ORDINARY7_"))s.messages.emplace(line.mSlot,line.mText);return s.messages.contains({slot,text});}
std::string Tag(const std::string& name){return "ORDINARY7_"+std::to_string(s.epoch)+"_"+std::to_string(s.recipe)+"_"+name;}
void Send(LawnApp* a,const std::string& text){if(Has(a,Slot(a),text)||(s.chat&&GetTickCount()-s.chat<400))return;s.chat=GetTickCount();a->mNetManager->SendChat(text);}
bool Barrier(LawnApp* a,const std::string& label){const auto tag=Tag(label);Send(a,tag);return Has(a,0,tag)&&Has(a,1,tag);}
bool Click(LawnApp* a,float x,float y){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;SDL_Event d{};d.type=SDL_EVENT_MOUSE_BUTTON_DOWN;d.button.windowID=m.motion.windowID;d.button.button=SDL_BUTTON_LEFT;d.button.clicks=1;d.button.down=true;d.button.x=x;d.button.y=y;SDL_Event u=d;u.type=SDL_EVENT_MOUSE_BUTTON_UP;u.button.down=false;return Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Ordinary7 SDL click failed");}
bool BoardClick(LawnApp* a,float x,float y){return Click(a,x+a->mBoard->mX+a->mDDInterface->mWideScreenOffsetX,y+a->mBoard->mY+a->mDDInterface->mWideScreenOffsetY);}
bool Escape(LawnApp* a){SDL_Event d{};d.type=SDL_EVENT_KEY_DOWN;d.key.windowID=SDL_GetWindowID(a->mSDLWindow);d.key.key=SDLK_ESCAPE;d.key.down=true;SDL_Event u=d;u.type=SDL_EVENT_KEY_UP;u.key.down=false;return Require(a,SDL_PushEvent(&d)&&SDL_PushEvent(&u),"Ordinary7 SDL Escape failed");}
bool Capture(LawnApp* a,const std::string& tag){const auto name="fusion_ordinary7_"+tag;if(s.frames.contains(name))return true;if(!s.draws.contains(name))s.draws[name]=a->mDrawCount;if(!a->CoopSmokeEnsureFreshFrameAfterDraw(s.draws[name]+2))return false;if(!Require(a,a->CoopSmokeCaptureFrame(name.c_str()),"Ordinary7 fresh renderer capture failed"))return false;s.frames.insert(name);LawnNet::NetTrace("SMOKE_ORDINARY7_FRAME role=%s tag=%s draw=%d",Role(a),tag.c_str(),a->mCoopSmokeFrameDrawCount);return true;}
Plant* Cell(Board* b,int row,uint16_t kind){Plant* p=nullptr;while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&p->mPlantCol==recipes[s.recipe].col&&p->mRow==row&&d&&d->kind==kind)return p;}return nullptr;}
Plant* FindPlant(Board* b,Ref ref){Plant* p=nullptr;while(b->IteratePlants(p)){const auto* d=GetNativePlantData(p);if(!p->mDead&&p->mNetId==ref.id&&d&&d->instanceToken==ref.token)return p;}return nullptr;}
Zombie* FindZombie(Board* b,Ref ref){Zombie* z=nullptr;while(b->IterateZombies(z)){const auto* d=GetNativeSourceZombieData(z);if(!z->mDead&&z->mNetId==ref.id&&d&&d->instanceToken==ref.token)return z;}return nullptr;}
SeedPacket* Card(Board* b,const Recipe& r){for(int i=0;i<b->mSeedBank->mNumPackets;++i){auto* p=&b->mSeedBank->mSeedPackets[i];const auto* d=GetNativePacketData(p);if(d&&!d->isExtra&&d->kind==r.used&&d->owner==r.buyer)return p;}return nullptr;}
bool Choice(LawnApp* a,SeedChooserScreen* c,int index){if(!LawnNet::NativeSeedChooserAtRest(a))return false;int x=0,y=0;c->GetSeedPositionInChooser(index,x,y);const float cy=float(y+35-int(c->mScrollbar->mScrollValue));if(cy<158||cy>493){if(s.wheel&&GetTickCount()-s.wheel<250)return false;s.wheel=GetTickCount();SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=float(c->mX+300);m.motion.y=float(c->mY+300);SDL_Event w{};w.type=SDL_EVENT_MOUSE_WHEEL;w.wheel.windowID=m.motion.windowID;w.wheel.y=cy<158?1.f:-1.f;Require(a,SDL_PushEvent(&m)&&SDL_PushEvent(&w),"Ordinary7 chooser wheel failed");return false;}return std::abs(c->mScrollAmount)<=.05f&&Click(a,float(c->mX+x+25),float(c->mY)+cy);}
bool DrawPlant(LawnApp* a,Plant* p,int i,int stage){Sexy::MemoryImage image(a);image.Create(320,320);image.Clear();Sexy::Graphics g(&image);g.mTransX=160;g.mTransY=160;if(!Require(a,DrawNativeFusionPlant(&g,p),"Ordinary7 source plant Draw refused"))return false;int alpha=0;const auto* bits=image.GetBits();if(bits)for(int n=0;n<320*320;++n)alpha+=bool(bits[n]&0xff000000);if(!Require(a,alpha>=16,"Ordinary7 source plant Draw blank"))return false;LawnNet::NetTrace("SMOKE_ORDINARY7_DRAW role=%s index=%d kind=%u id=%u token=%u stage=%d alpha=%d",Role(a),i,GetNativePlantData(p)->kind,p->mNetId,GetNativePlantData(p)->instanceToken,stage,alpha);return true;}

const Recipe& Spec(){return recipes[s.recipe];}
void Advance(LawnApp* a,int stage){s.stage=stage;LawnNet::NetTrace("SMOKE_ORDINARY7_STAGE role=%s group=%d stage=%d epoch=%u shots=%zu travel=%zu hits=%zu effects=%zu",Role(a),s.recipe,stage,s.epoch,s.shotKinds.size(),s.travelKinds.size(),s.hitKinds.size(),s.effectKinds.size());}
bool Wants(uint16_t kind,bool upgraded){switch(s.recipe){case 0:return upgraded?(kind==121||kind==122):(kind==117||kind==118);case 1:return kind==156;case 2:return kind==(upgraded?173:172);default:return kind==(upgraded?259:258);}}
std::vector<uint16_t> Expected(){switch(s.recipe){case 0:return s.used?std::vector<uint16_t>{121,122}:std::vector<uint16_t>{117,118};case 1:return {156};case 2:return {uint16_t(s.used?173:172)};default:return {uint16_t(s.used?259:258)};}}
bool PhaseReady(LawnApp* a){for(auto k:Expected())if(!s.shotKinds.contains(k)||!s.travelKinds.contains(k))return false;if(a->NetIsHost())for(auto k:Expected())if(!s.hitKinds.contains(k))return false;return true;}
bool Preflight(LawnApp* a)
{
 if(s.preflight)return true;std::string e;
 for(auto k:{1209,1211,1280,1314,1315,1489,1490}){
  if(!Require(a,FusionUsesSource41Plant(k),"Ordinary7 actor outside admitted cohort"))return false;
  const bool okay=EnsureNativePlantVisuals(a->mBoard,uint16_t(k),&e);
  if(!Require(a,okay,e.empty()?"Ordinary7 actor closure unavailable":e.c_str()))return false;
 }
 for(auto k:{117,118,121,122,156,172,173,258,259}){
  const bool okay=EnsureNativeProjectileVisuals(a->mBoard,uint16_t(k),&e);
  if(!Require(a,okay,e.empty()?"Ordinary7 projectile closure unavailable":e.c_str()))return false;
 }
 s.preflight=true;return true;
}
std::vector<Plant*> At(Board* b,uint16_t kind){std::vector<Plant*> v;Plant* p=nullptr;while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&p->mIsOnBoard&&p->mPlantCol==Spec().col&&p->mRow==Spec().row&&d&&d->kind==kind)v.push_back(p);}std::sort(v.begin(),v.end(),[](auto*a,auto*b){return a->mNetId<b->mNetId;});return v;}
bool Acquire(LawnApp* a){auto*b=a->mBoard;const auto&r=Spec();auto*card=Card(b,r);const auto*pd=GetNativePacketData(card);const auto*def=FusionFindPlant(r.used);const auto*child=FusionFindPlant(r.result);if(!card||!pd||!def||!child)return false;if(!s.sun)s.sun=b->mSunMoney;int price=def->sunCost,cd=int(std::lround(def->rechargeSeconds*100));if(!Require(a,pd->price==price&&pd->rechargeSeconds==def->rechargeSeconds&&s.sun==500&&s.sun>=price,"Ordinary7 canonical initial500/card price/CD mismatch"))return false;if(!Barrier(a,"BUDGET"))return false;
 if(Slot(a)==1&&!s.picked){if(!card->mActive||card->mRefreshing)return false;s.pickedSample=Samples(a);s.picked=BoardClick(a,float(b->mSeedBank->mX+card->mX+card->mOffsetX+25),float(b->mSeedBank->mY+card->mY+35));return false;}
 if(Slot(a)==1&&!s.held){const auto*c=b->mCursorObject;bool held=c&&c->mCursorType==CURSOR_TYPE_PLANT_FROM_BANK&&c->mSeedBankIndex>=0&&c->mSeedBankIndex<b->mSeedBank->mNumPackets&&b->mSeedBank->mSeedPackets[c->mSeedBankIndex].mNetId==card->mNetId;if(!held||(a->NetIsClient()&&Samples(a)<=s.pickedSample))return false;if(!Require(a,b->mSunMoney==s.sun,"Ordinary7 pickup charged early"))return false;s.held=true;LawnNet::NetTrace("SMOKE_ORDINARY7_HELD role=client group=%d packet=%u incoming=%u authoritativeEcho=1",s.recipe,card->mNetId,r.used);}
 if(Slot(a)==1&&s.held)Send(a,Tag("HELD"));if(!Has(a,1,Tag("HELD")))return false;
 if(a->NetIsHost()&&!s.born){for(int i=0;i<r.count;++i){NativePlantData input;input.kind=r.base;input.owner=1;auto*p=b->AddPlant(r.col,r.row,GetNativeSeedForPlant(r.base),SEED_NONE,&input);if(!Require(a,p&&GetNativePlantData(p),"Ordinary7 free prerequisite canonical factory failed"))return false;}s.born=true;}
 auto parent=At(b,r.base);if(!s.parents[0].id){if(parent.size()!=size_t(r.count))return false;for(int i=0;i<r.count;++i)s.parents[i]={parent[i]->mNetId,GetNativePlantData(parent[i])->instanceToken};LawnNet::NetTrace("SMOKE_ORDINARY7_PREREQ role=%s group=%d kind=%u count=%d freeFactory=1",Role(a),s.recipe,r.base,r.count);}
 if(!Barrier(a,"PREREQ"))return false;
 if(!s.logged.contains("placement_target")){Plant* selected=nullptr;const bool allowed=ResolveNativeFusionPlacementTarget(b,r.col,r.row,r.used,selected);const auto* data=GetNativePlantData(selected);LawnNet::NetTrace("SMOKE_ORDINARY7_PLACEMENT_TARGET role=%s group=%d allowed=%d id=%u token=%u",Role(a),s.recipe,allowed?1:0,selected?selected->mNetId:0,data?data->instanceToken:0);if(!Require(a,allowed&&selected&&data,"Ordinary7 shared paid placement plan rejected before SDL input"))return false;s.logged.insert("placement_target");}
 if(Slot(a)==1&&!s.placed){s.placed=BoardClick(a,float(b->GetCellCenterX(r.col,r.row)),float(b->GridToPixelY(r.col,r.row)+50));return false;}
 auto result=At(b,r.result);if(result.size()!=size_t(r.count))return false;if(!Require(a,At(b,r.base).empty()&&b->mSunMoney==s.sun-price&&card->mRefreshing&&!card->mActive&&card->mRefreshTime==cd,"Ordinary7 recipe cost/cooldown/parent retirement differs"))return false;
 for(int i=0;i<r.count;++i){auto*p=result[i];const auto*d=GetNativePlantData(p);bool fresh=true;for(const auto&old:s.parents)if(old.id==p->mNetId||old.token==d->instanceToken)fresh=false;if(!Require(a,fresh&&d->owner==1&&d->packetId==card->mNetId&&d->firstParent==r.base&&d->secondParent==r.used&&p->mPlantHealth==child->maxHealth&&p->mPlantMaxHealth==child->maxHealth,"Ordinary7 paid child lineage/owner/HP/fullUID differs"))return false;
  if(r.result==1280&&!Require(a,p->mSeedType==SEED_MELONPULT&&!p->mIsAsleep&&!p->mWakeUpCounter&&p->mBodyReanimID!=REANIMATIONID_NULL&&p->mHeadReanimID==REANIMATIONID_NULL&&p->mHeadReanimID2==REANIMATIONID_NULL&&p->mHeadReanimID3==REANIMATIONID_NULL&&p->mSleepingReanimID==REANIMATIONID_NULL,"Ordinary7 MelonPuff body-only awake factory differs"))return false;
  if(!s.actors[i].id){s.actors[i]={p->mNetId,d->instanceToken};s.packet=card->mNetId;LawnNet::NetTrace("SMOKE_ORDINARY7_ACQUIRE role=%s group=%d index=%d base=%u incoming=%u result=%u id=%u token=%u owner=%u packet=%u cost=%d sunBefore=%d sunAfter=%d cooldown=%d bodyOnly=%d awake=%d",Role(a),s.recipe,i,r.base,r.used,r.result,p->mNetId,d->instanceToken,d->owner,d->packetId,price,s.sun,b->mSunMoney,cd,r.result==1280?1:0,!p->mIsAsleep);}
  if(!s.logged.contains("draw_base"+std::to_string(i))){if(!DrawPlant(a,p,i,0))return false;s.logged.insert("draw_base"+std::to_string(i));}}
 return Capture(a,"acquired")&&Barrier(a,"ACQUIRED");}
bool Target(LawnApp*a){auto*b=a->mBoard;if(a->NetIsHost()){auto*z=FindZombie(b,s.target);if(!z||z->IsDeadOrDying()){if(++s.replacements>24)return Require(a,false,"Ordinary7 target replacements24; natural shot/impact missing");NativeSourceZombieSpawnRequest req;req.kind=4;req.row=Spec().row;req.fromWave=0;req.positioned=true;req.shadowX=float(b->GetCellCenterX(7,req.row));z=SpawnNativeSourceZombie(b,req);const auto*d=GetNativeSourceZombieData(z);if(!Require(a,z&&d,"Ordinary7 typed Bucket4 target factory refused"))return false;s.target={z->mNetId,d->instanceToken};LawnNet::NetTrace("SMOKE_ORDINARY7_TARGET role=host group=%d id=%u token=%u kind=4 freeFactory=1 naturalStats=1",s.recipe,z->mNetId,d->instanceToken);}}return true;}
bool Observe(LawnApp*a){auto*b=a->mBoard;Projectile*p=nullptr;while(b->IterateProjectiles(p)){const auto*d=GetNativeProjectileData(p);if(p->mDead||!d||!Wants(d->kind,s.used))continue;if(!Require(a,NativeProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType)&&p->mNetGhost==a->NetIsClient(),"Ordinary7 actual projectile metadata/ghost invalid"))return false;const auto key=std::make_pair(p->mNetId,uint32_t(d->kind));auto[it,born]=s.travel.try_emplace(key);auto&t=it->second;const float x=a->NetIsClient()?p->mNetTargetX:p->mPosX,y=a->NetIsClient()?p->mNetTargetY:p->mPosY;
 if(born){t.x=x;t.y=y;s.shotKinds.insert(d->kind);LawnNet::NetTrace("SMOKE_ORDINARY7_SHOT role=%s group=%d phase=%d id=%u kind=%u damage=%d motion=%d ghost=%d",Role(a),s.recipe,s.used?1:0,p->mNetId,d->kind,d->damage,int(p->mMotionType),p->mNetGhost?1:0);Sexy::MemoryImage image(a);image.Create(256,256);image.Clear();Sexy::Graphics g(&image);g.mTransX=g.mTransY=96;if(!Require(a,DrawNativeFusionProjectile(&g,p),"Ordinary7 actual projectile Draw refused"))return false;int alpha=0;const auto*bits=image.GetBits();if(bits)for(int n=0;n<256*256;++n)alpha+=bool(bits[n]&0xff000000);if(!Require(a,alpha>=8,"Ordinary7 projectile Draw blank"))return false;LawnNet::NetTrace("SMOKE_ORDINARY7_PROJECTILE_DRAW role=%s group=%d kind=%u id=%u alpha=%d actualNativeDraw=1",Role(a),s.recipe,d->kind,p->mNetId,alpha);}
 else if(!t.moved&&std::abs(x-t.x)>4){t.moved=true;s.travelKinds.insert(d->kind);LawnNet::NetTrace("SMOKE_ORDINARY7_TRAVEL role=%s group=%d phase=%d id=%u kind=%u dx=%.9g canonicalPosition=1",Role(a),s.recipe,s.used?1:0,p->mNetId,d->kind,x-t.x);}}
 return true;}
bool Upgrade(LawnApp*a){auto*b=a->mBoard;if(!Spec().upgrade)return true;auto*old=FindPlant(b,s.actors[0]);if(!s.beforeUpgrade.id){auto*readyCard=Card(b,Spec());if(!old||!readyCard||!readyCard->mActive||readyCard->mRefreshing)return false;s.beforeUpgrade=s.actors[0];s.itemSun=b->mSunMoney;s.itemMoney=GetNativeContext(b)->money;}
 if(a->NetIsHost()&&!s.itemBorn){auto*coin=CreateNativeEquipment(b,FusionEquipmentType::Bucket,float(b->GetCellCenterX(1,4)),float(b->GridToPixelY(1,4)+50),false);if(!Require(a,coin&&GetNativeEquipmentData(coin),"Ordinary7 real Bucket0 factory refused"))return false;s.item={coin->mNetId,GetNativeEquipmentData(coin)->instanceToken};s.itemBorn=true;}
 if(a->NetIsHost()&&s.item.id)Send(a,Tag("ITEM_ID")+" "+std::to_string(s.item.id)+" "+std::to_string(s.item.token));
 if(a->NetIsClient()&&!s.item.id)for(const auto&line:a->mNetManager->mChatLines)if(line.mSlot==0&&line.mText.starts_with(Tag("ITEM_ID")+" ")){std::istringstream in(line.mText.substr((Tag("ITEM_ID")+" ").size()));unsigned id=0,token=0;if(!Require(a,bool(in>>id>>token)&&id&&id<=65535&&token,"Ordinary7 invalid authoritative item identity"))return false;s.item={uint16_t(id),token};break;}
 Coin*coin=nullptr;const NativeEquipmentData*item=nullptr;if(s.item.id){coin=ResolveNativeEquipment(b,s.item.id,s.item.token);item=GetNativeEquipmentData(coin);}
 if(!s.item.id)return false;if(!Barrier(a,"ITEM"))return false;
 if(Slot(a)==1&&s.itemStage==0&&item&&item->phase==NativeEquipmentPhase::World){if(BoardClick(a,coin->mPosX+20,coin->mPosY+20))s.itemStage=1;return false;}
 if(Slot(a)==1&&s.itemStage==1&&item&&item->phase==NativeEquipmentPhase::Cursor&&item->claimSlot==1){LawnNet::NetTrace("SMOKE_ORDINARY7_ITEM_HELD role=client group=%d id=%u token=%u claimSlot=1 authoritativeEcho=1",s.recipe,s.item.id,s.item.token);s.itemStage=2;}
 if(Slot(a)==1&&s.itemStage==2){if(BoardClick(a,float(b->GetCellCenterX(Spec().col,Spec().row)),float(b->GridToPixelY(Spec().col,Spec().row)+50)))s.itemStage=3;return false;}
 auto v=At(b,Spec().upgrade);if(v.size()!=1||coin)return false;auto*p=v[0];const auto*d=GetNativePlantData(p);auto*card=Card(b,Spec());if(!Require(a,!FindPlant(b,s.beforeUpgrade)&&p->mNetId!=s.beforeUpgrade.id&&d->instanceToken!=s.beforeUpgrade.token&&d->owner==LawnNet::NET_SHARED_OWNER&&!d->packetId&&!d->randomOrigin&&d->firstParent==kFusionNoPlant&&d->secondParent==kFusionNoPlant&&p->mPlantHealth==FusionFindPlant(d->kind)->maxHealth&&b->mSunMoney==s.itemSun&&GetNativeContext(b)->money==s.itemMoney&&card&&card->mNetId==s.packet&&card->mActive&&!card->mRefreshing,"Ordinary7 item replacement/consumption/default ancestry/owner/economy differs"))return false;
 if(!s.used){s.used=true;s.actors[0]={p->mNetId,d->instanceToken};LawnNet::NetTrace("SMOKE_ORDINARY7_UPGRADE role=%s group=%d from=%u to=%u old=%u oldToken=%u id=%u token=%u owner=%u packet=0 first=65535 second=65535 item=%u itemToken=%u consumed=1 sun=%d samePacket=%u packetReadyBefore=1 packetReadyAfter=1",Role(a),s.recipe,Spec().result,Spec().upgrade,s.beforeUpgrade.id,s.beforeUpgrade.token,p->mNetId,d->instanceToken,d->owner,s.item.id,s.item.token,b->mSunMoney,s.packet);if(!DrawPlant(a,p,0,1))return false;}
 return Capture(a,"upgraded")&&Barrier(a,"UPGRADED");}
bool GraphProbe(LawnApp*a,int phase){if(s.graphDone.contains(phase))return true;auto*b=a->mBoard;const uint16_t kind=phase?Spec().upgrade:Spec().result;const int expected=kind==1280?1:3;
 if(a->NetIsHost()&&!s.graphBorn){for(int i=0;i<3;++i){NativePlantData d;d.kind=i==1?kind:25;d.owner=LawnNet::NET_SHARED_OWNER;if(!Require(a,b->IsValidGridCell(6+i,4),"Ordinary7 actual isolated graph cells unavailable"))return false;auto*p=b->AddPlant(6+i,4,GetNativeSeedForPlant(d.kind),SEED_NONE,&d);if(!Require(a,p&&GetNativePlantData(p),"Ordinary7 graph factory refused"))return false;}s.graphBorn=true;}
 if(!s.graphProof){for(int i=0;i<3;++i){Plant*p=nullptr;while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!p->mDead&&d&&d->kind==(i==1?kind:25)&&p->mPlantCol==6+i&&p->mRow==4){s.graph[i]={p->mNetId,d->instanceToken};break;}}if(!s.graph[i].id)return false;}
  for(int i=0;i<3;++i){auto*p=FindPlant(b,s.graph[i]);const int count=GetNativeEquipmentGraphCount(p);if(!Require(a,p&&p->mNetGhost==a->NetIsClient()&&!FindFusionEquipmentProfile(kind)&&count==(i==1&&kind==1280?0:expected),"Ordinary7 real three-node graph component differs"))return false;}
  if(s.logged.insert("graph"+std::to_string(phase)).second)LawnNet::NetTrace("SMOKE_ORDINARY7_GRAPH role=%s group=%d phase=%d bridge=%u counts=%d,%d,%d bridgeOwnProfile=0 canonicalFactories=3 ids=%u:%u,%u:%u,%u:%u",Role(a),s.recipe,phase,kind,expected,kind==1280?0:expected,expected,s.graph[0].id,s.graph[0].token,s.graph[1].id,s.graph[1].token,s.graph[2].id,s.graph[2].token);
  if(!Barrier(a,"GRAPH_"+std::to_string(phase)))return false;s.graphProof=true;}
 if(a->NetIsHost())for(auto ref:s.graph)if(auto*p=FindPlant(b,ref))p->Die(255);for(auto ref:s.graph)if(FindPlant(b,ref))return false;s.graphDone.insert(phase);s.graph={};s.graphBorn=s.graphProof=false;return true;}
std::string Canonical(LawnApp*a,bool local){auto*b=a->mBoard;std::vector<std::string>v;Plant*p=nullptr;while(b->IteratePlants(p)){const auto*d=GetNativePlantData(p);if(!d||p->mDead)continue;std::ostringstream o;o<<p->mNetId<<':'<<d->instanceToken<<':'<<d->kind<<':'<<d->owner<<':'<<d->packetId<<':'<<d->firstParent<<':'<<d->secondParent<<':'<<p->mPlantHealth;if(local)o<<':'<<p->mLaunchCounter<<':'<<p->mShootingCounter;v.push_back(o.str());}Zombie*z=nullptr;while(b->IterateZombies(z)){const auto*d=GetNativeSourceZombieData(z);if(z->mDead||!d)continue;std::ostringstream o;o.precision(9);o<<"z:"<<z->mNetId<<':'<<d->instanceToken<<':'<<d->kind<<':'<<d->health<<':'<<z->mRow;v.push_back(o.str());}
 Projectile*q=nullptr;while(b->IterateProjectiles(q)){const auto*d=GetNativeProjectileData(q);if(q->mDead||!d)continue;std::ostringstream o;o.precision(9);o<<"q:"<<q->mNetId<<':'<<d->kind<<':'<<d->damage;if(local)o<<':'<<q->mProjectileAge<<':'<<q->mPosX<<':'<<q->mPosY<<':'<<q->mPosZ;v.push_back(o.str());}
 std::sort(v.begin(),v.end());std::ostringstream out;out<<b->mSunMoney<<':';for(const auto&x:v)out<<x<<';';return out.str();}
std::string Hash(const std::string&t){uint32_t h=2166136261u;for(unsigned char c:t){h^=c;h*=16777619u;}return std::to_string(h);}
bool Update(LawnApp*a){if(a->mCoopSmokeResultWritten)return true;if(!s.start){s.start=GetTickCount();const auto*g=std::getenv("PVZ_COOP_SMOKE_FUSION_ORDINARY7_GROUP");s.recipe=g?std::atoi(g):0;if(!Require(a,s.recipe>=0&&s.recipe<4,"Ordinary7 bad group"))return true;}if(GetTickCount()-s.start>245000){a->CoopSmokeFail("Ordinary7 bounded245s: inspect last STAGE plus missing shot/impact/effect/item; no forced callback fallback");return true;}if(!a->mNetManager||!a->mNetManager->IsActive())return true;a->mCoopSmokePeerReady=true;
 if(s.stage==0){if(a->NetIsHost()&&!s.configured){a->mNetManager->SetDifficulty(1);s.configured=true;}if(a->mNetManager->GetPlayerCount()!=2||(a->NetIsClient()&&!a->mNetManager->IsConnectedToHost()))return true;if(a->NetIsClient()){Advance(a,1);Send(a,"ORDINARY7_BEGIN");}else if(Has(a,1,"ORDINARY7_BEGIN")){Advance(a,1);std::string e;if(!a->StartFusionValidation(&e))a->CoopSmokeFail(e.c_str());}return true;}
 auto*b=a->mBoard;if(!b||!IsNativeFusionBoard(b)){if(s.stage==1&&a->NetIsClient())Send(a,"ORDINARY7_BEGIN");return true;}const auto*c=GetNativeContext(b);if(!s.epoch)s.epoch=c->epoch;if(!Require(a,c->validation&&c->epoch==s.epoch&&b->mBackground==BACKGROUND_1_DAY&&!a->mFusionRuntime,"Ordinary7 actual validation Day world required"))return true;auto*chooser=a->mSeedChooserScreen;const auto&bank=c->selection.State();
 if(s.stage==1){if(!chooser||!LawnNet::NativeSeedChooserAtRest(a)||!b->mCutScene->mSeedChoosing)return true;const uint16_t wanted[2][5]={{0,1,2,3,4},{Spec().used,6,7,8,9}};int own=0;for(const auto&p:bank.packets)if(p.owner==Slot(a)){if(!Require(a,own<5&&p.kind==wanted[Slot(a)][own]&&!p.isExtra,"Ordinary7 wrong chooser own card"))return true;++own;}if(own<s.waiting){if(GetTickCount()-s.chooseAt<3000)return true;if(++s.chooseRetries>3){a->CoopSmokeFail("Ordinary7 chooser authoritative echo missing after3 samewanted retries");return true;}s.waiting=own;LawnNet::NetTrace("SMOKE_ORDINARY7_CHOOSE_RETRY role=%s wanted=%u own=%d epoch=%u retry=%d",Role(a),wanted[Slot(a)][own],own,s.epoch,s.chooseRetries);}else if(s.waiting){s.waiting=0;s.chooseRetries=0;}if(own<5){int dense=-1;for(size_t i=0;i<c->eligible.size();++i)if(c->eligible[i].kind==wanted[Slot(a)][own]&&!c->eligible[i].isExtra)dense=int(i);if(!Require(a,dense>=0,"Ordinary7 actual ingredient unavailable"))return true;if(Choice(a,chooser,dense)){s.waiting=own+1;s.chooseAt=GetTickCount();}return true;}if(bank.packets.size()==10)Advance(a,2);}
 else if(s.stage==2){if(bank.phase!=FusionBankPhase::Choosing){Advance(a,3);return true;}auto*button=chooser?chooser->mStartButton:nullptr;if(!button||button->mDisabled||button->mBtnNoDraw||chooser->mSeedsInFlight)return true;const float x=button->mX+button->mWidth*.5f,y=button->mY+button->mHeight*.5f;if(!button->IsMouseOver()){SDL_Event m{};m.type=SDL_EVENT_MOUSE_MOTION;m.motion.windowID=SDL_GetWindowID(a->mSDLWindow);m.motion.x=x;m.motion.y=y;Require(a,SDL_PushEvent(&m),"Ordinary7 Ready hover failed");}else if(Click(a,x,y))Advance(a,3);}
 else if(s.stage==3){if(bank.phase==FusionBankPhase::Intro){if(!s.introFirst)s.introFirst=GetTickCount();s.introLast=GetTickCount();++s.intro;return true;}if(bank.phase!=FusionBankPhase::Playing||a->mGameScene!=SCENE_PLAYING||chooser)return true;if(!Require(a,s.intro>=10&&s.introLast-s.introFirst>=1000&&b->mSunMoney==500,"Ordinary7 full intro/initialsun500 missing"))return true;Advance(a,4);}
 else if(s.stage==4){if(!Preflight(a)||!GraphProbe(a,0)||!Acquire(a))return true;s.combatAt=GetTickCount();Advance(a,5);}
 else if(s.stage==5){if(!Target(a)||!Observe(a))return true;if(!PhaseReady(a))return true;if(!Barrier(a,s.used?"IRON_HITS":"BASE_HITS"))return true;if(!Spec().upgrade||s.used){if(!Capture(a,"combat")||!Barrier(a,"PREPAUSE"))return true;if(a->NetIsHost()&&!s.pauseRequested)s.pauseRequested=Escape(a);if(b->mPaused)Advance(a,7);}else Advance(a,6);}
 else if(s.stage==6){if(!Observe(a)||!Upgrade(a)||!GraphProbe(a,1))return true;Advance(a,5);}
 else if(s.stage==7){if(!b->mPaused)return true;if(!s.pauseAt){s.pauseAt=GetTickCount();s.pauseSample=Samples(a);return true;}if(s.frozen.empty()){if(Samples(a)-s.pauseSample<5||GetTickCount()-s.pauseAt<500)return true;s.pauseTick=b->mMainCounter;s.frozen=Canonical(a,false);s.localFrozen=Canonical(a,true);s.pauseAt=GetTickCount();s.pauseSample=Samples(a);return true;}if(Samples(a)-s.pauseSample<5||GetTickCount()-s.pauseAt<500)return true;if(!Require(a,b->mMainCounter==s.pauseTick&&Canonical(a,true)==s.localFrozen,"Ordinary7 local pause clocks/actors advanced"))return true;if(!Barrier(a,"PAUSE_"+Hash(s.frozen))||!Capture(a,"pause"))return true;LawnNet::NetTrace("SMOKE_ORDINARY7_PAUSE role=%s group=%d hash=%s localRawFrozen=1 canonicalShared=1",Role(a),s.recipe,Hash(s.frozen).c_str());Advance(a,8);}
 else if(s.stage==8){if(a->NetIsHost()&&!s.cleaned){for(auto ref:s.actors)if(auto*p=FindPlant(b,ref))p->Die(255);Projectile*q=nullptr;while(b->IterateProjectiles(q))if(!q->mDead&&GetNativeProjectileData(q))q->Die();Zombie*z=nullptr;while(b->IterateZombies(z))if(!z->mDead&&GetNativeSourceZombieData(z))z->DieNoLoot();Coin*coin=nullptr;while(b->IterateCoins(coin))if(!coin->mDead&&GetNativeEquipmentData(coin))RetireNativeEquipment(coin,false);s.cleaned=true;}
 if(!At(b,Spec().upgrade?Spec().upgrade:Spec().result).empty())return true;if(!s.finalSample){s.finalSample=Samples(a);LawnNet::NetTrace("SMOKE_ORDINARY7_CLEAN role=%s group=%d fixtureOwnedRetirement=1",Role(a),s.recipe);return true;}if(Samples(a)-s.finalSample<8||!Capture(a,"complete")||!Barrier(a,"CLEAN"))return true;LawnNet::NetTrace("SMOKE_ORDINARY7_COMPLETE role=%s group=%d paidIncoming=1 results=%d upgrade=%d HPWrites=0 timerWrites=0 speedWrites=0 RNGWrites=0 cleanup=fixtureOwnedRetirement Night=NotExecuted Exhaustion=NotExecuted OptionalTravel=NotExecuted",Role(a),s.recipe,Spec().count,Spec().upgrade?1:0);a->CoopSmokeWriteResult(true,nullptr);}
 return true;}
}
namespace LawnNet {
bool NetSmokeOrdinary7Enabled(LawnApp*a){const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_ORDINARY7");return a&&f&&!std::strcmp(f,"1")&&a->CoopSmokeActive()&&a->mCoopSmokeManifest.mScenario==NETSMOKE_SCENARIO_FUSION_VALIDATION;}
bool NetSmokeUpdateFusionOrdinary7(LawnApp*a){const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_ORDINARY7");const auto*n=std::getenv("PVZ_COOP_SMOKE_FUSION_NATIVE");if(!a||!f||std::strcmp(f,"1")||!n||std::strcmp(n,"1")||!a->CoopSmokeActive()||a->mCoopSmokeManifest.mScenario!=NETSMOKE_SCENARIO_FUSION_VALIDATION)return false;return Ordinary7::Update(a);}
void NetSmokeObserveOrdinary7Damage(Projectile*p,uint16_t target,uint32_t token,int damage,uint32_t nativeFlags,float before,float after){using namespace Ordinary7;const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_ORDINARY7");if(!f||std::strcmp(f,"1")||!p||!p->mApp||!p->mApp->NetIsHost()||!p->mApp->CoopSmokeActive()||p->mApp->mCoopSmokeResultWritten)return;const auto*d=GetNativeProjectileData(p);if(!d||!Wants(d->kind,s.used)||(s.stage!=5&&s.stage!=6))return;if(!Require(p->mApp,damage>0&&std::isfinite(before)&&std::isfinite(after)&&before>after&&nativeFlags==uint32_t(d->kind==172||d->kind==173?2:1),"Ordinary7 actual damage callback type/delta mismatch"))return;s.hitKinds.insert(d->kind);NetTrace("SMOKE_ORDINARY7_DAMAGE role=host group=%d kind=%u projectile=%u target=%u targetToken=%u damage=%d nativeFlags=%u before=%.9g after=%.9g actualCall=1",s.recipe,d->kind,p->mNetId,target,token,damage,nativeFlags,before,after);}
void NetSmokeObserveOrdinary7Effect(Board*b,uint16_t source,uint32_t system,float x,float y,int order){using namespace Ordinary7;const auto*f=std::getenv("PVZ_COOP_SMOKE_FUSION_ORDINARY7");if(!f||std::strcmp(f,"1")||!b||!b->mApp||!b->mApp->CoopSmokeActive()||b->mApp->mCoopSmokeResultWritten)return;if(s.stage!=5&&s.stage!=6)return;if(source!=18&&source!=44&&source!=46&&source!=111&&source!=123&&source!=124)return;if(!Require(b->mApp,system!=0,"Ordinary7 effect receipt lacks actual system UID"))return;s.effectKinds.insert(source);NetTrace("SMOKE_ORDINARY7_EFFECT role=%s group=%d source=%u system=%u x=%.9g y=%.9g order=%d realAllocation=1",Role(b->mApp),s.recipe,source,system,x,y,order);}
}
