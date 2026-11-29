#include "FusionNativeFlag41.h"
#include "FusionNative.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNative313SnapshotBridge.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include <algorithm>
#include <cmath>
#include <cstring>
namespace LawnFusion { namespace {
constexpr uint8_t Mask=2;
bool Reject(const char* why,std::string* error){if(error)*error=why;return false;}
bool Current(const Board* b)
{const auto* c=GetNativeContext(b);return b&&b->mApp&&b->mApp->mBoard==b&&IsNativeFusionBoard(b)&&c&&
 !c->adventureTeardown&&c->epoch&&c->epoch==b->mApp->mNativeFusionEpoch;}
uint32_t UID(const Zombie* z)
{if(!z||!Current(z->mBoard))return 0;auto& a=z->mBoard->mZombies;const auto id=a.DataArrayGetID(const_cast<Zombie*>(z));
 return id&&a.DataArrayTryToGet(id)==z?id:0;}
bool Typed(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return UID(z)&&d&&d->kind==1&&d->instanceToken&&FusionUsesSource41Zombie(1);}
bool Host(const Zombie* z){return Typed(z)&&!z->mDead&&!z->mNetGhost&&!z->mApp->NetIsClient();}
NativeSourceGraph313State* State(Zombie* z)
{return Typed(z)?EditNativeSourceGraph313(z,false):nullptr;}
Reanimation* Live(Zombie* z,uint32_t id)
{auto* fx=z&&z->mApp?z->mApp->mEffectSystem:nullptr;
 if(!fx||fx!=gEffectSystem||!fx->mReanimationHolder||!id)return nullptr;
 auto* r=fx->mReanimationHolder->mReanimations.DataArrayTryToGet(id);
 return r&&!r->mDead&&r->mReanimationHolder==fx->mReanimationHolder?r:nullptr;}
Reanimation* Clock(Zombie* z,uint8_t layer)
{const auto* s=State(z);return layer==1&&s?Live(z,s->auxiliaryUIDs[0]):nullptr;}
bool Params(Zombie* z,FusionSourceGraph313Parameters& p)
{float speed=0;if(!QueryNativeFlag41AnimatorSpeed(z,speed)||!std::isfinite(speed)||speed<0)return false;p.speed=speed;return true;}
void Failed(Board* b,const char* why)
{if(auto* c=GetNativeContext(b)){c->adventure.schedulerFailed=true;c->adventureScheduler.failed=true;}
 LawnNet::NetTrace("Fusion Flag41 layer stopped reason=%s",why);}
const NativeSourceGraph313Hooks& Hooks()
{static const NativeSourceGraph313Hooks h{State,Clock,Params,
 [](Zombie*,FusionSourceGraph313Event,std::string*){return false;},
 [](Zombie*,FusionSourceGraph313Event,int32_t){return false;},
 [](Zombie*,uint8_t,FusionSourceGraph313Cursor,FusionSourceGraph313Cursor,double& x){x=0;return true;},
 [](Zombie*,double x){return x==0;},[](Zombie*,uint8_t,uint8_t){return false;},Failed};return h;}
bool SnapshotClock(Reanimation* r,LawnNet::NetZombieAnimState& out)
{if(!r||r->mFrameStart<0||r->mFrameStart>65535||r->mFrameCount<=0||r->mFrameCount>65535)return false;
 LawnNet::NetZombieAnimState v;v.mPresent=true;v.mFrameStart=uint16_t(r->mFrameStart);v.mFrameCount=uint16_t(r->mFrameCount);
 v.mAnimTime=r->mAnimTime;v.mAnimRate=r->mAnimRate;v.mLoopType=uint8_t(r->mLoopType);v.mLoopCount=uint8_t((std::clamp)(r->mLoopCount,0,255));
 if(!Native313ClockTrackMatches(REANIM_ZOMBIE,"anim_walk",v))return false;out=v;return true;}
void Apply(Reanimation* r,const LawnNet::NetZombieAnimState& v)
{r->mFrameStart=v.mFrameStart;r->mFrameCount=v.mFrameCount;r->mAnimTime=r->mLastFrameTime=v.mAnimTime;
 r->mAnimRate=v.mAnimRate;r->mLoopType=ReanimLoopType(v.mLoopType);r->mLoopCount=v.mLoopCount;}
Reanimation* Allocate(Zombie* z,uint32_t& uid)
{auto* r=z->mApp->AddReanimation(0,0,0,REANIM_ZOMBIE);if(!r)return nullptr;uid=uint32_t(z->mApp->ReanimationGetID(r));
 r->PlayReanim("anim_walk",REANIM_LOOP,0,0);
 for(int i=0;i<r->mDefinition->mTracks.count;++i)r->mTrackInstances[i].mForceDontRender=true;
 return r; // Actual holder-owned R, deliberately not attached to or owning baseR.
}
}
bool EnsureNativeFlag41Resources(Board* b,std::string* error)
{if(!Current(b))return Reject("Flag41 current Fusion board unavailable",error);const auto* g=FindFusionSourceGraph313(1);
 if(!g||g->layerCount!=2||!g->layers[1].additive||g->layers[1].stateCount!=1||g->layers[1].anyCount||g->layers[1].defaultState>=g->stateCount)
  return Reject("Flag41 exact additive layer unavailable",error);
 const auto& state=g->states[g->layers[1].defaultState];
 if(std::strcmp(state.name,"New State")||std::strcmp(state.nativeTrack,"anim_walk")||!state.loop||state.speedParameter!=1||
    state.speed!=1||state.duration!=.6666667f||state.edgeCount||state.markerCount||state.exitEvent!=-1||state.entryEvent!=-1)
  return Reject("Flag41 source layer contract mismatch",error);
 ReanimatorEnsureDefinitionLoaded(REANIM_ZOMBIE,false);if(!gReanimatorDefArray||unsigned(REANIM_ZOMBIE)>=gReanimatorDefCount)return false;
 const auto& tracks=gReanimatorDefArray[int(REANIM_ZOMBIE)].mTracks;bool walk=false;
 if(!tracks.tracks||tracks.count<=0)return false;
 for(int i=0;i<tracks.count;++i){const auto* name=tracks.tracks[i].mName;
  if(name&&!_strnicmp(name,"attacher__",10))return Reject("Flag41 carrier has attacher",error);
  if(name&&!_stricmp(name,"anim_walk")&&tracks.tracks[i].mTransforms.count>0)walk=true;}
 if(error)error->clear();return walk;}
bool InitializeNativeFlag41(Zombie* z)
{if(!Host(z)||!EnsureNativeFlag41Resources(z->mBoard))return false;auto* s=EditNativeSourceGraph313(z,true);if(!s)return false;
 if(s->initialized)return !s->failed&&s->localUID==UID(z)&&s->initializedLayerMask343==Mask&&Clock(z,1);
 if(s->auxiliaryUIDs[0]||s->auxiliaryUIDs[1])return false;
 uint32_t id=0;if(!Allocate(z,id))return false;s->auxiliaryUIDs[0]=id;
 if(InitializeNativeSourceGraph313Masked(z,*s,Hooks(),Mask))return true;
 if(auto* r=Live(z,id))RegisterNativeSourceGraphClock313(r,false);z->mApp->RemoveReanimation(ReanimationID(id));
 if(auto* c=GetNativeContext(z->mBoard))c->sourceGraphs313.erase(UID(z));return false;}
bool UpdateNativeFlag41(Zombie* z)
{if(!Host(z))return false;auto* s=State(z);return s&&s->localUID==UID(z)&&s->initializedLayerMask343==Mask&&UpdateNativeSourceGraph313Masked(z,*s,Hooks(),Mask);}
bool UpdateNativeFlag41Rates(Zombie* z)
{if(!Host(z))return false;const auto* s=State(z);return s&&s->initialized&&!s->failed&&s->localUID==UID(z)&&
 s->initializedLayerMask343==Mask&&UpdateNativeSourceGraph313RatesMasked(z,*s,Hooks(),Mask);}
void RemoveNativeFlag41(Zombie* z)
{auto* s=State(z);if(!s)return;const uint32_t id=s->auxiliaryUIDs[0];
 ReleaseNativeSourceGraph313ClocksMasked(z,Hooks(),Mask);
 if(id)z->mApp->RemoveReanimation(ReanimationID(id));if(auto* c=GetNativeContext(z->mBoard))c->sourceGraphs313.erase(UID(z));}
bool CaptureNativeFlag41(const Zombie* z,NativeSourceGraph313Snapshot& out)
{if(!Typed(z))return false;const auto* s=GetNativeSourceGraph313(z);
 if(!s||!s->initialized||s->failed||s->localUID!=UID(z)||s->initializedLayerMask343!=Mask||s->auxiliaryUIDs[1])return false;
 NativeSourceGraph313Snapshot v;v.layerCount=2;v.layers[1]=s->layers[1];
 if(!SnapshotClock(Clock(const_cast<Zombie*>(z),1),v.auxiliary[0])||!Native313GraphViewValid(1,v))return false;out=v;return true;}
bool AdoptNativeFlag41(Zombie* z,const NativeSourceGraph313Snapshot& v,std::string* error)
{if(!Typed(z)||z->mDead||!z->mApp->NetIsClient()||!z->mNetGhost||!Native313GraphViewValid(1,v)||
    !EnsureNativeFlag41Resources(z->mBoard,error)||!Native313ClockTrackMatches(REANIM_ZOMBIE,"anim_walk",v.auxiliary[0]))return false;
 auto* old=State(z);if(old&&(old->localUID!=UID(z)||old->auxiliaryUIDs[1]))return Reject("Flag41 stale graph generation",error);
 uint32_t id=old?old->auxiliaryUIDs[0]:0;auto* r=Live(z,id);bool born=false;
 if(id&&!r)return Reject("Flag41 existing auxiliary unavailable",error);
 if(!id){r=Allocate(z,id);born=true;}if(!r)return Reject("Flag41 reserved auxiliary allocation failed",error);
 if(!RegisterNativeSourceGraphClock313(r,true)){if(born)z->mApp->RemoveReanimation(ReanimationID(id));return false;}
 Apply(r,v.auxiliary[0]);NativeSourceGraph313State next;next.localUID=UID(z);next.initialized=true;next.initializedLayerMask343=Mask;
 next.layers[1]=v.layers[1];next.auxiliaryUIDs[0]=id;GetNativeContext(z->mBoard)->sourceGraphs313[UID(z)]=std::move(next);
 if(error)error->clear();return true;}
bool GetNativeFlag41Presentation(const Zombie* z,const char*& in,float& t,const char*& out,float& before,float& weight)
{if(!Typed(z))return false;const auto* s=GetNativeSourceGraph313(z);return s&&s->initialized&&!s->failed&&s->localUID==UID(z)&&s->initializedLayerMask343==Mask&&
 GetNativeSourceGraph313Presentation(const_cast<Zombie*>(z),*s,1,Hooks(),in,t,out,before,weight);}
}
