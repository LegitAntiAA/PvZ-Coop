#include "../Net/NetPresentation.h"
#include <bit>
#include "FusionNativeAnimatorRoot41.h"
#include "FusionAnimation.h"
#include "FusionMiasmaCollision41.h"
#include "FusionSourceMine41Geometry.generated.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "FusionNativeZombies.h"
#include "FusionNativeNextZombie343State.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeProjection313.h"
#include "../Coin.h"
#include "FusionNativeCold.h"
#include "FusionNativePlantDisable363.h"
#include "NativeSpecialZombie269.h"
#include "FusionNextZombie343Rules.h"
#include "FusionNativeLadder355.h"
#include "FusionNativeDayZombie273.h"
#include "FusionNativeDayZombie273Bridge.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionBasePlantRules.h"
#include "FusionNative.h"
#include "FusionNativeZombieVisual.h"
#include "FusionNativeZombiePreflight280.h"
#include "FusionNativeVisual.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeEffects269.h"
#include "FusionNativeShooterBatch.h"
#include "FusionNativePortalPea114.h"
#include "FusionNativeNpcCherry41.h"
#include "FusionNativeDefender.h"
#include "FusionNativeWater268.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionShooterBatchRules.h"
#include "FusionHostileProjectileRules.h"
#include "../Board.h"
#include "../Zombie.h"
#include "../Plant.h"
#include "../Projectile.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/Attachment.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <algorithm>
#include <cmath>

namespace LawnFusion
{
namespace
{
bool Host(const GameObject* o)
{
    return o&&o->mApp&&o->mBoard&&o->mApp->mBoard==o->mBoard&&!o->mNetGhost&&!o->mApp->NetIsClient()&&
        !o->mBoard->mPaused&&o->mApp->mGameScene==SCENE_PLAYING&&IsNativeFusionBoard(o->mBoard)&&
        NativeFusionBackgroundValid(uint8_t(o->mBoard->mBackground));
}
uint16_t Kind(const Zombie* z)
{const auto* d=GetNativeSourceZombieData(z);return d?d->kind:0xffff;}
Reanimation* Body(const Zombie* z)
{return z&&z->mApp?z->mApp->ReanimationTryToGet(z->mBodyReanimID):nullptr;}
NativeSourceZombieCursor* Cursor(Zombie* z)
{
    auto* context=GetNativeContext(z?z->mBoard:nullptr);
    const auto generation=context?z->mBoard->mZombies.DataArrayGetID(z):0;
    return generation?&context->sourceZombieCursors[generation]:nullptr;
}
// External ChangeStatus2 changes the real field, not the current Animator
// state. Read the already serialized native body span to retain that state.
int DayPresentationStatus41(const Zombie*z,int logical)
{
 if(logical!=2||!FusionUsesSource41Zombie(Kind(z)))return logical;const auto*body=Body(z);
 for(int status:{2,3,34,0}){FusionDayZombie273Clip clip;if(!body||!TryGetFusionDayZombie273Clip(Kind(z),status,z->mIsEating,clip)||!const_cast<Reanimation*>(body)->TrackExists(clip.nativeTrack))continue;
  int first=0,count=0;const_cast<Reanimation*>(body)->GetFramesForLayer(clip.nativeTrack,first,count);if(count>0&&body->mFrameStart==first&&body->mFrameCount==count)return status;}
 // The remaining non-Pole/non-Rolling families had only active status0; their
 // body may be between native eating tracks during this synchronous boundary.
 return FusionDayZombie273Pole(Kind(z))||FusionDayZombie273RollingFlag41(Kind(z))?logical:0;
}
bool Read(const Reanimation* r,float duration,FusionZombieClipPosition& out)
{
    if(!r||r->mDead||r->mFrameCount<=0||r->mLoopCount<0||!std::isfinite(r->mAnimTime)||r->mAnimTime<0||r->mAnimTime>1)return false;
    out={uint32_t(r->mLoopCount),r->mAnimTime*duration};return true;
}
bool Factor(Zombie* z,float& factor)
{
    const auto* garlic=GetNativeZombieGarlicData(z);
    if(!TryGetNativeSourceZombieStatusSpeedFactor41(z,0,z->mChilledCounter>0,z->mIceTrapCounter>0,z->mButteredCounter>0,
        garlic&&FusionGarlicStopsWalking(*garlic),factor))return false;
    factor*=GetNativeWater268GrapSpeedFactor(z);return true;
}
bool ChangingRow(const Zombie* z)
{const auto* g=GetNativeZombieGarlicData(z);return g&&g->phase==GarlicActionPhase::Moving;}
bool PlantLive(const Plant* p)
{return p&&!p->mDead&&p->mIsOnBoard&&!p->mSquished&&p->mPlantHealth>0&&GetNativePlantData(p);}
bool Touches(float left,float top,float width,float height,const Sexy::Rect& b)
{return left<=b.mX+b.mWidth&&left+width>=b.mX&&top<=b.mY+b.mHeight&&top+height>=b.mY;}
bool SourceDayQuad41(Projectile*p,std::array<MiasmaPoint41,4>&quad)
{
 FusionAnimationBoxCollider303 box;if(!GetNativeSourceProjectileBox41(p,box)||!box.enabled||!box.nodeActive)return false;
 const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 for(size_t i=0;i<4;++i)quad[i]={p->mPosX+20+box.corners[i][0]*px,p->mPosY+p->mPosZ+20-box.corners[i][1]*py};
 return true;
}
bool SourceDayTouchesPlant41(Projectile*p,Plant*target)
{
 std::array<MiasmaPoint41,4>shot;if(!SourceDayQuad41(p,shot))return false;
 std::vector<FusionAnimationBoxCollider303>boxes;if(!GetNativeSourcePlantRootBoxes41(target,boxes))return false;
 for(const auto&box:boxes){if(!box.enabled||!box.nodeActive)continue;std::array<MiasmaPoint41,4>body;
  for(size_t i=0;i<4;++i)body[i]={box.corners[i][0],box.corners[i][1]};if(SourceMine41PolygonsTouch(shot,body))return true;}
 return false;
}
bool SourceDayTouchesZombie41(Projectile*p,Zombie*z)
{
 std::array<MiasmaPoint41,4>shot;std::array<MiasmaPoint41,8>body;uint8_t count=0;bool enabled=false;
 return SourceDayQuad41(p,shot)&&QueryNativeSourceRawRootCollider41(z,body,count,enabled)&&enabled&&
  SourceMine41PolygonsTouch(shot,{body.data(),count});
}
bool Head(Zombie* z)
{
    if(auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID))return head->mReanimationType==REANIM_PEASHOOTER;
    auto* body=Body(z);if(!body||!body->TrackExists("anim_head1"))return false;
    auto* effects=z->mApp->mEffectSystem;
    if(!effects||effects!=gEffectSystem||!effects->mReanimationHolder||!effects->mAttachmentHolder)return false;
    auto& reanimations=effects->mReanimationHolder->mReanimations;
    auto& attachments=effects->mAttachmentHolder->mAttachments;
    auto* track=body->GetTrackInstanceByName("anim_head1");
    const auto attachmentReady=[&]()
    {
        if(!attachments.mBlock)return false;
        const auto* attachment=attachments.DataArrayTryToGet(unsigned(track->mAttachmentID));
        return attachment&&!attachment->mDead?
            attachment->mNumEffects>=0&&attachment->mNumEffects<MAX_EFFECTS_PER_ATTACHMENT:
            attachments.mSize<attachments.mMaxSize;
    };
    // Both native allocators assert on exhaustion; their return-value checks
    // alone are too late. A dead attachment still occupies its pool slot.
    if(!reanimations.mBlock||reanimations.mSize>=reanimations.mMaxSize||!attachmentReady())return false;
    auto* head=z->mApp->AddReanimation(0,0,0,REANIM_PEASHOOTER);if(!head)return false;
    head->PlayReanim("anim_shooting",REANIM_PLAY_ONCE_AND_HOLD,0,0);
    head->mAnimTime=head->mLastFrameTime=1;head->mLoopCount=1;
    z->mSpecialHeadReanimID=z->mApp->ReanimationGetID(head);
    if(!attachmentReady()||!AttachReanim(track->mAttachmentID,head,0,0))
    {z->mApp->RemoveReanimation(z->mSpecialHeadReanimID);z->mSpecialHeadReanimID=REANIMATIONID_NULL;return false;}
    return true;
}
bool StartPoleJump(Zombie* z,NativeDayZombie273State& state)
{
    auto* body=Body(z);if(!body||!body->TrackExists("anim_jump"))return false;
    z->StopEating();state.status=3;state.shadowEnabled=false;z->mVelX=0;
    z->PlayZombieReanim("anim_jump",REANIM_PLAY_ONCE_AND_HOLD,0,0);
    state.poleEvent={};state.poleEventFrame=body->mFrameStart;state.poleEventValid=true;
    if(auto* cursor=Cursor(z)){cursor->motion={};cursor->motionFrameStart=body->mFrameStart;cursor->motionValid=true;cursor->attackValid=false;}
    UpdateNativeDayZombie273Animation(z);return true;
}
bool UpdateRollingFlag41(Zombie* z,NativeDayZombie273State& state)
{
    if(!FusionDayZombie273RollingFlag41(Kind(z)))return false;
    auto* body=Body(z);if(!body)return true;
    if(state.status==34&&z->mZombieAge%2==0&&z->mIsEating)
    {
        float factor=0;if(!Factor(z,factor)||factor<=0)return true;
        z->StopEating();state.status=3;state.shadowEnabled=true;
        z->PlayZombieReanim("anim_jump",REANIM_PLAY_ONCE_AND_HOLD,0,0);
        state.poleEvent={};state.poleEventFrame=body->mFrameStart;state.poleEventValid=true;
        if(auto* cursor=Cursor(z)){cursor->motion={};cursor->motionFrameStart=body->mFrameStart;cursor->motionValid=true;cursor->attackValid=false;}
        UpdateNativeDayZombie273Animation(z);
    }
    if(state.status!=3)return true;
    FusionZombieClipPosition now;if(!Read(body,1.0833334f,now))return true;
    const auto before=state.poleEvent;const bool due=state.poleEventValid&&state.poleEventFrame==body->mFrameStart&&
        uint64_t(now.loop)+(now.seconds>=.5f)>uint64_t(before.loop)+(before.seconds>=.5f);
    if(due&&Kind(z)==257&&!z->mMindControlled)
    {
        std::vector<uint16_t> children(size_t(GetNativeFusionRowCount(z->mBoard)),256);
        if(!CanAllocateNativeSourceZombieBatch280(z->mBoard,children))return true;
        auto* app=z->mApp;auto* board=z->mBoard;const auto uid=board->mZombies.DataArrayGetID(z);
        const auto token=GetNativeSourceZombieData(z)->instanceToken,epoch=GetNativeContext(board)->epoch;
        const auto serial=GetNativeContextLifetimeSerial41(board);
        state.poleEvent=now;state.poleEventFrame=body->mFrameStart;state.poleEventValid=true;
        for(int row=0;row<GetNativeFusionRowCount(board);++row)
        {
            NativeSourceZombieSpawnRequest request;request.kind=256;request.row=row;request.fromWave=z->mFromWave;
            request.positioned=true;request.shadowX=float(board->GetCellCenterX(0,row)+(9.9+4.8)*kFusionBasePixelsX);request.withEffect=false;
            if(!SpawnNativeSourceZombie(board,request))return true;
            if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
            auto* live=board->mZombies.DataArrayTryToGet(uid);const auto* d=GetNativeSourceZombieData(live);
            if(!live||live->mDead||!d||d->instanceToken!=token)return true;z=live;
        }
    }
    state.poleEvent=now;state.poleEventFrame=body->mFrameStart;state.poleEventValid=true;
    if(body->mLoopCount>0)
    {state.status=0;state.poleEventValid=false;StartNativeDayZombie273Walk(z);}
    return true;
}
void LandPole(Zombie* z,NativeDayZombie273State& state)
{state.shadowEnabled=true;state.status=0;state.poleEventValid=false;StartNativeDayZombie273Walk(z);}
void Pole(Zombie* z,NativeDayZombie273State& state,const NativeDayZombie273Hooks& hooks)
{
    if(!hooks.plantTraits||!hooks.poleContact||!hooks.poleEvent)return; // Admission MUST require these.
    const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(z->mBoard));
    float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return;
    if(state.status==2&&!z->mMindControlled)
    {
        Plant* p=nullptr;
        while(z->mBoard->mPlants.IterateNext(p))
        {
            if(!PlantLive(p)||p->mRow!=z->mRow||!NativeSourcePlantColliderEnabled(p))continue;
            const auto rect=p->GetPlantRect();
            if(GetRectOverlap(z->GetZombieAttackRect(),rect)>0)hooks.poleContact(z,p);
            if(z->mDead||z->IsDeadOrDying())return;
            FusionDayZombie273PlantTraits traits;
            if(!hooks.plantTraits(p,traits)||!Touches(x-1.05f*px,y-2*py,.7f*px,2*py,rect)||
                !FusionDayZombie273PoleCanStart(state.status,z->mMindControlled,z->mIceTrapCounter>0,
                    true,traits.shadowX<x,traits))continue;
            StartPoleJump(z,state);break;
        }
    }
    if(state.status!=3)return;
    auto* body=Body(z);FusionZombieClipPosition now;uint8_t events=0;
    FusionDayZombie273Clip jumpClip;if(!TryGetFusionDayZombie273Clip(Kind(z),3,false,jumpClip)||!Read(body,jumpClip.seconds,now))return;
    if(state.poleEventValid&&state.poleEventFrame==body->mFrameStart)
        TryGetFusionDayZombie273PoleEvents(Kind(z),state.poleEvent,now,events);
    state.poleEvent=now;state.poleEventFrame=body->mFrameStart;state.poleEventValid=true;
    if(events&Day273JumpSound1)hooks.poleEvent(z,Day273JumpSound1);
    if(events&Day273JumpSound2)
    {
        auto* app=z->mApp;auto* board=z->mBoard;const auto uid=board->mZombies.DataArrayGetID(z);
        const auto token=GetNativeSourceZombieData(z)->instanceToken;
        const auto epoch=GetNativeContext(board)->epoch;const auto serial=GetNativeContextLifetimeSerial41(board);
        hooks.poleEvent(z,Day273JumpSound2);
        if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return;
        auto* live=board->mZombies.DataArrayTryToGet(uid);const auto* d=GetNativeSourceZombieData(live);
        if(live!=z||!live||live->mDead||!d||d->instanceToken!=token)return;
        // Portal80 may have changed both axis and row inside the callback.
        if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return;
    }
    if((events&Day273JumpFail)&&!(Kind(z)==77&&FusionUsesSource41Zombie(77)&&state.sourcePoleAcceleration41>=.8f))
    {
        Plant* p=nullptr;
        while(z->mBoard->mPlants.IterateNext(p))
        {
            FusionDayZombie273PlantTraits traits;
            if(!PlantLive(p)||!NativeSourcePlantColliderEnabled(p)||!hooks.plantTraits(p,traits)||
                !FusionDayZombie273PoleBlocksLanding(p->mRow==z->mRow,traits)||
                !Touches(x-.5f*px,y-py,px,2*py,p->GetPlantRect()))continue;
            // Source AdjustPosition moves the REAL root so Shadow lands plantX+.5.
            z->mPosX+=traits.shadowX+.5f*px-x;z->mX=int(z->mPosX);
            LandPole(z,state);hooks.poleEvent(z,Day273JumpFail);break;
        }
    }
    if(state.status==3&&(events&Day273JumpOver))
    {
        LandPole(z,state);
        // DancePole6 override calls base JumpOver first, then births real kind7.
        if((Kind(z)==6||(FusionUsesSource41Zombie(Kind(z))&&FusionDancePole343Kind(Kind(z))))&&!z->IsDeadOrDying()&&z->mHasHead)hooks.poleEvent(z,Day273JumpOver);
    }
}
}
#include "FusionNativeNutExtra41.inc"
bool IsNativeDayZombie273(const Zombie* z)
{return z&&z->mBoard&&IsNativeFusionBoard(z->mBoard)&&FindFusionDayZombie273Profile(Kind(z));}
bool StartNativeSourceCornerPoleJump219_41(Zombie*z){if(!z||z->mDead||z->mNetGhost||!z->mApp||z->mApp->mBoard!=z->mBoard||z->mApp->NetIsClient()||!FusionUsesSource41Zombie(Kind(z))||!FusionDayZombie273Pole(Kind(z)))return false;auto*s=EditNativeDayZombie273(z);return s&&s->status==2&&StartPoleJump(z,*s);}
bool InitializeNativeDayZombie273(Zombie* z)
{
    if(!IsNativeDayZombie273(z))return false;if(!Host(z))return true;
    auto* s=EditNativeDayZombie273(z,true);if(!s)return false;
    *s=NativeDayZombie273State{};s->status=FusionDayZombie273RollingFlag41(Kind(z))?34:FusionDayZombie273Pole(Kind(z))?2:0;
    z->mZombiePhase=PHASE_ZOMBIE_NORMAL;
    if(FusionSourceNutExtra41Kind(Kind(z))){auto&v=GetNativeContext(z->mBoard)->nextZombies343[GetNativeSourceZombieData(z)->instanceToken];v={};v.initialized=true;v.attributeCountdown=Kind(z)==126?1.f:Kind(z)==127?0.f:15.f;}
    if(FusionDayZombie273Shooter(Kind(z))&&!Head(z))return false;
    if(FusionSourceRapidFootball41Kind(Kind(z))){s->shootCountdown=.1f;return StartNativeSourceZombieWalk(z,0);}
    if(!FusionDayZombie273Doll(Kind(z)))return StartNativeDayZombie273Walk(z);
    return true;
}
bool EnsureNativeDayZombie273ShooterHead(Zombie* z)
{return IsNativeDayZombie273(z)&&FusionDayZombie273Shooter(Kind(z))&&Head(z);}
bool UpdateNativeDayZombie273Animation(Zombie* z)
{
    if(FusionSourceRapidFootball41Kind(Kind(z)))return false; // Existing Black body/root/attack clocks own this actor.
    if(!IsNativeDayZombie273(z)||FusionDayZombie273Doll(Kind(z)))return false;
    if(!Host(z)||z->mDead)return true;
    const auto* s=GetNativeDayZombie273(z);auto* body=Body(z);FusionDayZombie273Clip clip;float factor=1;
    const bool dying=z->IsDeadOrDying();
    if(!s||!body||!TryGetFusionDayZombie273Clip(Kind(z),DayPresentationStatus41(z,dying?1:s->status),z->mIsEating,clip)||(!dying&&!Factor(z,factor)))return true;
    // Pole jump disables Animator's Speed parameter; origin/chill/freeze only
    // affect the run/walk/eat states. Native Board pause still stops its clock.
    const float speed=(FusionDayZombie273Pole(Kind(z))||FusionDayZombie273RollingFlag41(Kind(z)))&&s->status==3&&!dying?1.f:
        GetNativeSourceZombieData(z)->originSpeed*factor*
        (Kind(z)==77&&FusionUsesSource41Zombie(77)&&s->status==2?1.f+s->sourcePoleAcceleration41:1.f);
    z->mOriginalAnimRate=body->mFrameCount*clip.multiplier*speed/clip.seconds;
    body->mAnimRate=z->mOriginalAnimRate;return true;
}
bool StartNativeDayZombie273Walk(Zombie* z,int blend)
{
    if(FusionSourceRapidFootball41Kind(Kind(z)))return false; // Existing Black body/root/attack clocks own this actor.
    if(!IsNativeDayZombie273(z)||FusionDayZombie273Doll(Kind(z)))return false;
    if(!Host(z)||z->IsDeadOrDying())return true;
    const auto* s=GetNativeDayZombie273(z);auto* body=Body(z);FusionDayZombie273Clip clip;
    if(!s||!body||!TryGetFusionDayZombie273Clip(Kind(z),DayPresentationStatus41(z,s->status),false,clip)||!body->TrackExists(clip.nativeTrack))return true;
    z->PlayZombieReanim(clip.nativeTrack,clip.loop?REANIM_LOOP:REANIM_PLAY_ONCE_AND_HOLD,blend,0);
    if(auto* cursor=Cursor(z)){cursor->motionFrameStart=body->mFrameStart;cursor->motionValid=Read(body,clip.seconds,cursor->motion);cursor->attackValid=false;}
    z->mVelX=0;UpdateNativeDayZombie273Animation(z);return true;
}
bool MoveNativeDayZombie273(Zombie* z)
{
    if(FusionSourceRapidFootball41Kind(Kind(z)))return false; // Existing Black body/root/attack clocks own this actor.
    if(!IsNativeDayZombie273(z)||FusionDayZombie273Doll(Kind(z)))return false;
    if(!Host(z))return true;if(z->IsDeadOrDying()){PublishNativeAnimatorRootPixels41(z,0,false);return true;}
    const auto* s=GetNativeDayZombie273(z);auto* body=Body(z);auto* cursor=Cursor(z);FusionDayZombie273Clip clip;FusionZombieClipPosition now;
    if(!s||!body||!cursor||!TryGetFusionDayZombie273Clip(Kind(z),DayPresentationStatus41(z,s->status),false,clip)||!Read(body,clip.seconds,now))return true;
    double animatorDelta=0;const bool curveSampled=cursor->motionFrameStart==body->mFrameStart&&
        std::isfinite(z->mScaleZombie)&&z->mScaleZombie>0&&TryGetFusionDayZombie273RootDelta(Kind(z),DayPresentationStatus41(z,s->status),cursor->motion,now,NativeSourceFacingRight41(z),
            ((FusionDayZombie273Pole(Kind(z))||Kind(z)==125)?1.25:.31)*kFusionBasePixelsX*z->mScaleZombie,animatorDelta);
    PublishNativeAnimatorRootPixels41(z,animatorDelta,curveSampled&&NativeAnimatorRoot41TrackMatches(z,clip.nativeTrack));
    if(MoveNativeDayLadder355(z))
    {
        cursor->motion=now;cursor->motionFrameStart=body->mFrameStart;cursor->motionValid=false;return true;
    }
    if(z->mZombieAge%2==0&&FusionUsesSource41Zombie(Kind(z))&&s->status==3)
    {
        // Source Coach.AddCoachPush takes the strongest same-row value;
        // Pole.OnFixedUpdate adds it to world-X accumulated root motion.
        if(auto* mutableState=EditNativeDayZombie273(z);mutableState&&mutableState->coachLastNativeAge41!=z->mZombieAge)
        {z->mPosX+=NativeSourceCoachPush41(z)*.02f*float(kFusionBasePixelsX);mutableState->coachLastNativeAge41=z->mZombieAge;}
    }
    const bool moving=!z->mIsEating&&z->mZombieHeight==HEIGHT_ZOMBIE_NORMAL&&!z->mOnHighGround&&!NativeWater268ZombieMovementHeld(z);
    if(moving&&cursor->motionValid&&curveSampled&&std::isfinite(z->mPosX+animatorDelta))z->mPosX+=float(animatorDelta);
    cursor->motion=now;cursor->motionFrameStart=body->mFrameStart;cursor->motionValid=moving;
    RecoverNativeDayLadder355(z);return true;
}
bool UpdateNativeDayZombie273(Zombie* z,const NativeDayZombie273Hooks& hooks)
{
    if(!IsNativeDayZombie273(z))return false;if(!Host(z)||z->mDead)return true;
    auto* s=EditNativeDayZombie273(z);if(!s)return true;
    if(z->IsDeadOrDying()){s->danceSpawnPending=false;return true;}
    if((Kind(z)==6||(FusionUsesSource41Zombie(Kind(z))&&FusionDancePole343Kind(Kind(z))))&&s->danceSpawnPending)RetryNativeDancePole284(z);
    if(UpdateRollingFlag41(z,*s))return true;
    if(FusionDayZombie273Pole(Kind(z)))
    {
        if(Kind(z)==77&&FusionUsesSource41Zombie(77)&&s->status==2)
        {float factor=0;if(Factor(z,factor)&&factor!=0)
            {s->sourcePoleAcceleration41=(std::min)(1.f,s->sourcePoleAcceleration41+.01f*.1f);UpdateNativeDayZombie273Animation(z);}}
        Pole(z,*s,hooks);return true;
    }
    if(FusionSourceNutExtra41Kind(Kind(z)))return UpdateNativeNutExtra41(z);
    if(!FusionDayZombie273Shooter(Kind(z)))return true;
    auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID);float factor=0;
    if(!head||!Factor(z,factor))return true;
    head->mAnimRate=head->mFrameCount*FusionDayZombie273HeadRate(Kind(z))*GetNativeSourceZombieData(z)->originSpeed*factor; // Actual1s source head clip/controller speed.
    const float shootInterval=FusionSourceRapidFootball41Kind(Kind(z))?.1f/(.2f+.8f*(std::clamp)(GetNativeSourceZombieData(z)->originSpeed*factor,0.f,1.f)):
        FusionDayZombie273ShootInterval(Kind(z));
    float after=s->shootCountdown;bool play=false;
    if(TryStepFusionDayZombie273Shoot(Kind(z),s->shootCountdown,shootInterval,.01f,0,z->mBoard->mTimeStopCounter>0,!z->mHasHead||(FusionSourceRapidFootball41Kind(Kind(z))&&GetNativeSourceZombieData(z)->beforeDying),0,after,play))
    {
        if(play)after=FusionSourceRapidFootball41Kind(Kind(z))?shootInterval:shootInterval+RandRangeFloat(-.1f,.1f);
        s->shootCountdown=after;
        if(play){head->PlayReanim("anim_shooting",REANIM_PLAY_ONCE_AND_HOLD,0,head->mAnimRate);s->shootEvent=1;}
    }
    const auto events=FusionDayZombie273ShotEvents(Kind(z));
    while(s->shootEvent&&s->shootEvent<=events.size()&&head->mAnimTime>=events[s->shootEvent-1])
    {++s->shootEvent;CreateNativeDayZombie273Shot(z);}
    if(head->mLoopCount>0)s->shootEvent=0;
    return true;
}
bool GetNativeDayZombie273Status(const Zombie* z,int& status)
{
    if(!IsNativeDayZombie273(z))return false;
    const auto* s=GetNativeDayZombie273(z);if(!s)return false;
    status=z->mDead||const_cast<Zombie*>(z)->IsDeadOrDying()?1:s->status;return true;
}
bool GetNativeDayZombie273Presentation(const Zombie* z,const char*& clip,float& phase)
{
    if(FusionSourceRapidFootball41Kind(Kind(z)))return false; // Existing Black body/root/attack clocks own this actor.
    if(!IsNativeDayZombie273(z)||FusionDayZombie273Doll(Kind(z)))return false;
    const auto* s=GetNativeDayZombie273(z);const auto* body=Body(z);FusionDayZombie273Clip c;
    if(!s||!body||!TryGetFusionDayZombie273Clip(Kind(z),DayPresentationStatus41(z,const_cast<Zombie*>(z)->IsDeadOrDying()?1:s->status),z->mIsEating,c)||
        !std::isfinite(body->mAnimTime)||body->mAnimTime<0||body->mAnimTime>1)return false;
    clip=c.sourceName;phase=body->mAnimTime;return true;
}
bool GetNativeDayZombie273HeadPose(const Zombie* z,const char*& clip,float& phase)
{
    const auto* s=GetNativeDayZombie273(z);if(!IsNativeDayZombie273(z)||!FusionDayZombie273Shooter(Kind(z))||!s||!s->shootEvent)return false;
    const auto* head=z->mApp->ReanimationTryToGet(z->mSpecialHeadReanimID);
    if(!head||!std::isfinite(head->mAnimTime)||head->mAnimTime<0||head->mAnimTime>1)return false;
    clip="shoot";phase=head->mAnimTime;return true;
}
bool NativeDayZombie273CanUseSharedBite(const Zombie* z)
{const auto* s=GetNativeDayZombie273(z);if(FusionDayZombie273RollingFlag41(Kind(z)))return s&&s->status!=3;return !FusionDayZombie273Pole(Kind(z))||(s&&s->status==0);}
bool ApplyNativeDayZombie273Armor(Zombie* z,int damage,int& overkill,const NativeDayZombie273Hooks& hooks)
{
    const auto kind=Kind(z);if(!IsNativeDayZombie273(z)||(!FusionDayZombie273Doll(kind)&&!FusionDayZombie273NutArmor(kind)))return false;
    overkill=0;
    if(!Host(z)||z->mDead||z->IsDeadOrDying())return true;
    auto* s=EditNativeDayZombie273(z);int after=0,excess=0;
    if(!s||s->dollFalling||!TryStepFusionDayZombie273Armor(kind,z->mHelmHealth,damage,after,excess))return true;
    if(FusionDayZombie273Doll(kind)&&z->mHelmHealth>0&&!after)
    {
        const bool source41=FusionUsesSource41Zombie(kind);
        if(source41&&!NativeSourceDamage41WorldSupported(z->mBoard))return true;
        uint16_t childKind=0;float x=0,y=0;
        if(!hooks.prepareDollFall||!hooks.finishDollFall||!hooks.prepareDollFall(z)||
            !TryGetFusionDayZombie273DollChild(kind,childKind)||
            !FusionDayZombie273DollCanFall(z->mBoard->mZombies.mSize,z->mBoard->mZombies.mMaxSize)||
            !GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||
            !(source41?EnsureNativeNpc41Effect(z->mBoard,11):EnsureNativeSourceEffect269(z->mBoard,11)))return true;
        NativeSourceZombieSpawnRequest request;request.kind=childKind;request.row=z->mRow;request.fromWave=z->mFromWave;
        request.positioned=true;request.shadowX=x;request.friendly=z->mMindControlled;
        // Capture before the real child factory; source callbacks may retire an owner.
        auto* app=z->mApp;auto* board=z->mBoard;const auto uid=board->mZombies.DataArrayGetID(z);
        const auto epoch=GetNativeContext(board)->epoch;const auto serial=GetNativeContextLifetimeSerial41(board);
        const auto token=GetNativeSourceZombieData(z)->instanceToken;
        const auto current=[&]() -> Zombie* {if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial)return nullptr;
            const auto* c=GetNativeContext(board);if(!c||c->epoch!=epoch)return nullptr;auto* p=board->mZombies.DataArrayTryToGet(uid);
            const auto* d=GetNativeSourceZombieData(p);return p&&!p->mDead&&d&&d->kind==kind&&d->instanceToken==token?p:nullptr;};
        s->dollFalling=true;auto* child=SpawnNativeSourceZombie(z->mBoard,request);
        if(source41)
        {
            z=current();if(!z)return true;
            if(!child){if(auto* state=EditNativeDayZombie273(z))state->dollFalling=false;return true;}
            const auto childUid=board->mZombies.DataArrayGetID(child);const auto* childData=GetNativeSourceZombieData(child);
            if(!childData||childData->kind!=childKind||child->mDead)return true;
            const auto childToken=childData->instanceToken;
            z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;
            CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);
            // SummonZombie6802A0 uses Entity.axis (Shadow), not the visual root.
            float axisX=x,axisY=y;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",axisX,axisY))return true;
            SpawnNativeNpc41Effect(board,11,axisX,axisY-float(GetNativeFusionPixelsY(board)),z->mRenderOrder,true);
            z=current();if(!z)return true;
            child=board->mZombies.DataArrayTryToGet(childUid);childData=GetNativeSourceZombieData(child);
            if(!child||child->mDead||!childData||childData->instanceToken!=childToken||childData->kind!=childKind)return true;
            // Source67FF40: SummonZombie -> Cone.FirstArmorFall -> virtual Die(2).
            // The finite ownerDestroyedBeforeRender proof accounts for Cone's PS.
            hooks.finishDollFall(z,child);overkill=0;return true;
        }
        if(!child){s->dollFalling=false;return true;}
        z->mHelmHealth=0;z->mHelmType=HELMTYPE_NONE;
        float rootX=x,rootY=y;GetNativeSourceZombie269NodePoint(z,"",rootX,rootY);
        SpawnNativeSourceEffect269(z->mBoard,11,rootX,rootY-float(GetNativeFusionPixelsY(z->mBoard)),z->mRenderOrder,true);
        hooks.finishDollFall(z,child);CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);overkill=0;return true; // Never forward parent's remainder into the fresh child.
    }
    uint8_t stage=s->armorStage;int sprite=-1;
    if(after)TryGetFusionDayZombie273ArmorStage(kind,after,z->mHelmMaxHealth,stage,stage,sprite);
    s->armorStage=stage;z->mHelmHealth=after;if(!after){z->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(z,FusionSource41ArmorEvent::FirstRemoved);}
    overkill=excess;return true;
}
bool ConvertNativeSourceWhite78(Zombie* z,uint16_t childKind)
{
    if(!Host(z)||Kind(z)!=78||!FusionUsesSource41Zombie(78)||(childKind!=9&&childKind!=79&&childKind!=303))return false;
    auto* board=z->mBoard;auto* app=z->mApp;float x=0,y=0;
    const uint16_t child[]={childKind};
    if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||!CanAllocateNativeSourceZombieBatch280(board,child)||!CanRetireNativeSourceZombie313(z,2))return false;
    const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
    NativeSourceZombieSpawnRequest request;request.kind=childKind;request.row=z->mRow;request.fromWave=z->mFromWave;
    request.friendly=z->mMindControlled;request.positioned=true;request.shadowX=x;request.withEffect=false;
    // Actual702320/7025B0 calls virtualDie2 before creating the new source
    // actor. All birth arguments and armor presence were captured beforehand.
    if(!RetireNativeSourceZombie313(z,2))return false;
    if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
    return SpawnNativeSourceZombie(board,request)!=nullptr;
}
Coin* DropNativeDayZombie273Bucket(Zombie* z)
{
    if(!Host(z)||(Kind(z)!=106&&Kind(z)!=108)||!CanCreateNativeEquipment(z->mBoard,FusionEquipmentType::Bucket))return nullptr;
    float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return nullptr;
    return CreateNativeEquipment(z->mBoard,FusionEquipmentType::Bucket,x,y-float(GetNativeFusionPixelsY(z->mBoard)),true);
}
bool PrepareNativeDayZombie273HeadLoss(Zombie* z,uint32_t flags)
{
    if(Kind(z)==78&&FusionUsesSource41Zombie(78)&&Host(z))
    {
        auto* state=EditNativeDayZombie273(z);if(!state)return false;
        const auto uid=z->mBoard->mZombies.DataArrayGetID(z);
        const auto it=GetNativeContext(z->mBoard)->nextZombies343.find(uid);
        if(state->headDropPending||(it!=GetNativeContext(z->mBoard)->nextZombies343.end()&&it->second.attributeCountdown>12.f))
        {
            state->headDropPending=true;state->headDropDamageFlags=flags;
            ConvertNativeSourceWhite78(z,303);return false; // Parent retired or exact conversion pending; never continue old pointer.
        }
    }
    if(Kind(z)==80&&FusionUsesSource41Zombie(80)&&Host(z))
    {
        auto* s=EditNativeDayZombie273(z);if(!s)return false;
        // Source679050 invokes virtual DropArmor even after armor depletion.
        // The MC branch deliberately returns null, without blocking head loss.
        if(!z->mMindControlled)
        {
            float x=0,y=0;
            if(!CanCreateNativeEquipment(z->mBoard,FusionEquipmentType::PortalHeart)||
               !GetNativeSourceZombie269NodePoint(z,"Shadow",x,y)||
               !CreateNativeEquipment(z->mBoard,FusionEquipmentType::PortalHeart,x,y-float(GetNativeFusionPixelsY(z->mBoard)),true))
            {s->headDropPending=true;s->headDropDamageFlags=flags;return false;}
        }
        s->headDropPending=false;s->headDropDamageFlags=0;return true;
    }
    if((Kind(z)!=106&&Kind(z)!=108)||!Host(z))return true;
    auto* s=EditNativeDayZombie273(z);if(!s)return false;
    if(!DropNativeDayZombie273Bucket(z))
    {s->headDropPending=true;s->headDropDamageFlags=flags;return false;}
    s->headDropPending=false;s->headDropDamageFlags=0;return true;
}
bool UpdateNativeDayZombie273PendingHeadLoss(Zombie* z)
{
    if(!IsNativeDayZombie273(z)||!Host(z))return false;
    auto* s=EditNativeDayZombie273(z);if(!s||!s->headDropPending)return false;
    if(!z->mHasHead){s->headDropPending=false;s->headDropDamageFlags=0;return false;}
    auto* board=z->mBoard;auto* app=z->mApp;const auto uid=board->mZombies.DataArrayGetID(z);
    const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
    const auto token=GetNativeSourceZombieData(z)->instanceToken;
    z->DropHead(s->headDropDamageFlags);
    if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
    auto* live=board->mZombies.DataArrayTryToGet(uid);const auto* data=GetNativeSourceZombieData(live);
    if(!live||live->mDead||!data||data->instanceToken!=token)return true;
    const auto* state=GetNativeDayZombie273(live);return state&&state->headDropPending;
}
bool NativeDayZombie273ProjectileMetadataValid(const NativeProjectileData& d,ProjectileType type,ProjectileMotion motion)
{
    return NativeDay273ProjectileMetadataValid(d,type,motion);
}
bool SetNativeSourceHypnoPea41(Zombie* z,bool enabled)
{
    if(!IsNativeDayZombie273(z)||!Host(z)||z->mDead||z->IsDeadOrDying()||
       (Kind(z)!=100&&Kind(z)!=130)||!FusionUsesSource41Zombie(Kind(z)))return false;
    auto* s=EditNativeDayZombie273(z);if(!s||!NativeDayZombie273ControllerValid(Kind(z),*s))return false;
    if(enabled)
    {
        // Source153 hostile HitPlant is a distinct virtual callback and is
        // intentionally not substituted with normal pea damage here.
        if(!z->mMindControlled)return false;
        NativeProjectileData d;d.kind=153;d.damage=20;
        if(!PrepareNativeProjectileSource41(d,-1,0))return false;d.sourceShootByZombie41=true;
        if(!NativeProjectileMetadataValid(d,PROJECTILE_PEA,MOTION_STRAIGHT)||!EnsureNativeProjectileVisuals(z->mBoard,153))return false;
    }
    s->sourceHypnoPea41=enabled;return true;
}
Projectile* CreateNativeDayZombie273Shot(Zombie* z)
{
    if(!IsNativeDayZombie273(z)||!Host(z))return nullptr;
    const auto* s=GetNativeDayZombie273(z);FusionDayZombie273Shot shot;
    if(!s||!TryMakeFusionDayZombie273Shot(Kind(z),z->IsDeadOrDying()?1:s->status,GetNativeSourceZombieData(z)->beforeDying||z->IsDeadOrDying(),ChangingRow(z),
        NativeSourceFacingRight41(z)?1:0,z->mMindControlled,shot))return nullptr;
    if(s->sourceHypnoPea41)
    {if(!z->mMindControlled)return nullptr;shot.kind=153;shot.damage=20;shot.way=0;shot.hostile=false;}
    // Actual source100 serialized shoot Transform4397768327470545 remains
    // NormalHead/Shoot even after Bullet_hypnoPea toggles the two head objects.
    float x=0,y=0;const char* muzzle=FusionSourceRapidFootball41Kind(Kind(z))?"Zombie_football_head/HeadPos/GatlingPea_head/paokou3_mid/Shoot":(Kind(z)==130||Kind(z)==131)?"Zombie_head/GatlingPea_head/Shoot":
        Kind(z)==100&&FusionUsesSource41Zombie(100)?"Zombie_head/NormalHead/Shoot":"Zombie_head/Shoot";
    if(!GetNativeSourceZombie269NodePoint(z,muzzle,x,y))return nullptr;
    NativeProjectileData d;d.kind=shot.kind;d.damage=shot.damage;d.specialType=shot.way;d.isZombieBullet=shot.hostile;
    if((FusionUsesSource41Zombie(Kind(z))&&!FusionSourceRapidFootball41Kind(Kind(z)))||s->sourceHypnoPea41)
    {if(!PrepareNativeProjectileSource41(d,-1,shot.way==9?6:0))return nullptr;d.sourceShootByZombie41=true;if(d.kind==1||d.kind==3)d.specialType=0;}
    if(FusionSourceRapidFootball41Kind(Kind(z))&&!PrepareNativeProjectileSource41(d,268,shot.way==9?6:0))return nullptr;
    const auto motion=d.sourceRevision41&&d.kind==3?MOTION_STRAIGHT:shot.way==9?MOTION_BACKWARDS:MOTION_STRAIGHT;
    if(!NativeProjectileMetadataValid(d,PROJECTILE_PEA,motion)||!EnsureNativeProjectileVisuals(z->mBoard,d.kind)||
        z->mBoard->mProjectiles.mSize>=z->mBoard->mProjectiles.mMaxSize)return nullptr;
    x+=shot.offsetX*float(kFusionBasePixelsX);
    auto* p=z->mBoard->AddProjectile(int(x-20),int(y-20),z->mRenderOrder-1,z->mRow,PROJECTILE_PEA);if(!p)return nullptr;
    p->mMotionType=motion;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=0;p->mShadowY=y;
    p->mVelX=float((shot.way==9?-1:1)*.06*kFusionBasePixelsX);p->mVelY=p->mVelZ=p->mAccZ=0;
    p->mRotation=p->mRotationSpeed=0;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    if(!AttachNativeProjectile(z->mBoard,p,d)){p->Die();return nullptr;}
    z->mApp->PlayFoley(FOLEY_THROW);return p;
}
bool IsNativeDayZombie273HostileProjectile(const Projectile* p)
{
    const auto* d=GetNativeProjectileData(p);
    return d&&(d->isZombieBullet||(((d->kind==0||d->kind==1||d->kind==11||d->kind==15)&&d->sourceRevision41&&(d->sourceShootByZombie41||NativeSourceWaterPea343Tuple41(*d))&&d->sourceFromType41==-1)||(d->kind==11&&d->sourceRevision41&&d->sourceFromType41==268&&!d->sourceShootByZombie41)))&&NativeDayZombie273ProjectileMetadataValid(*d,p->mProjectileType,p->mMotionType);
}
namespace {
struct SourceSimplePlantHit41 {
 LawnApp*app;Board*b;uint64_t lifetime;uint32_t epoch,uid,targetUid,token;uint16_t net,targetNet,kind;int raw,row,targetRow;float x,y;
 SourceSimplePlantHit41(Projectile*p,Plant*t):app(p->mApp),b(p->mBoard),lifetime(GetNativeContextLifetimeSerial41(b)),epoch(GetNativeContext(b)->epoch),uid(b->mProjectiles.DataArrayGetID(p)),targetUid(b->mPlants.DataArrayGetID(t)),token(GetNativePlantData(t)->instanceToken),net(p->mNetId),targetNet(t->mNetId),kind(GetNativeProjectileData(p)->kind),raw(GetNativeProjectileData(p)->damage),row(p->mRow),targetRow(t->mRow),x(p->mPosX+20),y(p->mPosY+p->mPosZ+20){}
 bool World()const{const auto*c=app&&app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==lifetime?GetNativeContext(b):nullptr;return lifetime&&c&&c->epoch==epoch&&!c->adventureTeardown;}
 Projectile*P()const{if(!World())return nullptr;auto*p=b->mProjectiles.DataArrayTryToGet(uid);const auto*d=GetNativeProjectileData(p);return p&&!p->mDead&&p->mNetId==net&&d&&d->kind==kind?p:nullptr;}
 Plant*T()const{if(!World())return nullptr;auto*t=b->mPlants.DataArrayTryToGet(targetUid);const auto*d=GetNativePlantData(t);return t&&t->mNetId==targetNet&&d&&d->instanceToken==token?t:nullptr;}
 void Sound()const{if(World())LawnNet::NetPlaySourceSound284(app,uint16_t(RandRangeInt(0,2)),.5f,1.f);}
 void Fx(uint16_t fx,int r)const{if(World())(void)SpawnNativeSourceEffect269(b,fx,x,y,Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,r,1),true);}
};
}
bool ApplyNativeSourceSimpleBulletPlantHit41(Projectile*p,Plant*target)
{
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||!target||!GetNativePlantData(target))return false;
 const auto method=SourceBulletHitPlantClass41(d->kind);
 if(method!=SourceBulletHitPlant41::Pea&&method!=SourceBulletHitPlant41::Iron&&method!=SourceBulletHitPlant41::Snow&&method!=SourceBulletHitPlant41::Star&&method!=SourceBulletHitPlant41::Portal&&method!=SourceBulletHitPlant41::Cherry&&method!=SourceBulletHitPlant41::Hypno&&method!=SourceBulletHitPlant41::IceSword&&method!=SourceBulletHitPlant41::Red)return false;
 if(!Host(p)||p->mDead||!NativeSourcePlantDamage41WorldSupported(p->mBoard))return true;
 SourceSimplePlantHit41 key(p,target);
 const bool snow=method==SourceBulletHitPlant41::Snow;
 const bool deferred=method==SourceBulletHitPlant41::Portal||method==SourceBulletHitPlant41::Hypno||method==SourceBulletHitPlant41::Iron||method==SourceBulletHitPlant41::Cherry;
 const int fx=method==SourceBulletHitPlant41::Pea?0:method==SourceBulletHitPlant41::Red?116:snow?24:method==SourceBulletHitPlant41::Star?44:-1;
 if(fx>=0&&!EnsureNativeSourceEffect269(key.b,uint16_t(fx)))return true;
 for(uint16_t sound:{0,1,2})if(!LawnNet::NetSourceSound284Ready(key.app,sound))return true;
 if(snow){
  //42BB00: particle/sound/Die precede Plant.TakeDamage and its10% disable roll.
  key.Fx(24,target->mRow);key.Sound();if(auto*q=key.P())q->Die();if(!key.World())return true;target=key.T();if(!target)return true;
  const int raw=std::bit_cast<int32_t>(uint32_t(key.raw)*(NativePlantDisabled363(target)?4U:1U));if(raw<0)return true;
  ApplyNativeSourcePlantDamage(target,raw,0);if(!key.World())return true;
  const bool disable=RandRangeInt(0,9)==0;if((target=key.T())&&disable)(void)DisableNativePlant363(target,500);return true;
 }
 // B0E0F0's own PM114 is before damage; exact pure visual is deferred, not remapped.
 ApplyNativeSourcePlantDamage(target,key.raw,method==SourceBulletHitPlant41::Cherry?15:0);
 if(!key.World())return true;target=key.T();
 if(method==SourceBulletHitPlant41::IceSword){if(target)(void)DisableNativePlant363(target,500);}
 else if(!deferred&&fx>=0)key.Fx(uint16_t(fx),method==SourceBulletHitPlant41::Star?key.row:target?target->mRow:key.targetRow);
 // Actual CreateParticle109/10 and PM114/18 are cosmetic tails, never old-number aliases.
 key.Sound();if(auto*q=key.P())q->Die();return true;
}
bool UpdateNativeDayZombie273HostileProjectile(Projectile* p,const NativeDayZombie273Hooks& hooks)
{
    if(!IsNativeDayZombie273HostileProjectile(p))return false;if(!Host(p)||p->mDead)return true;
    auto* d=GetNativeProjectileData(p);auto* b=p->mBoard;
    const float py=float(GetNativeFusionPixelsY(b)),px=float(kFusionBasePixelsX);
    const float sourceX=(p->mPosX+20-b->GetCellCenterX(0,0))/px-4.8f;
    const float sourceY=2.3f-(p->mPosY+20-(b->GridToPixelY(0,0)+50))/py;
    const float maxX=1.35f*(b->GetColumnCount()-1)-4.8f+1.85f;
    const float minY=2.3f-(b->GridToPixelY(0,GetNativeFusionRowCount(b)-1)-b->GridToPixelY(0,0))/py-.6f;
    if(!std::isfinite(sourceX)||!std::isfinite(sourceY)||sourceX< -12||sourceX>maxX+1||sourceY<minY||sourceY>6.5f){p->Die();return true;}
    p->mPosX+=p->mVelX;p->mPosY+=p->mVelY;p->mX=int(p->mPosX);p->mY=int(p->mPosY);
    auto rect=p->GetProjectileRect();FusionRecipientRect sourceRect;
    if(d->kind==11&&TryMakeFusionShooterBatchProjectileRect(11,p->mPosX+20,p->mPosY+20,sourceRect))
        rect=Sexy::Rect(int(sourceRect.x),int(p->mPosY+20+(sourceRect.y-p->mPosY-20)*py/kFusionBasePixelsY),
            int(std::ceil(sourceRect.width)),int(std::ceil(sourceRect.height*py/kFusionBasePixelsY)));
    if(d->hitLatched)return true;
    Plant* plant=nullptr;
    while(d->isZombieBullet&&b->mPlants.IterateNext(plant))
    {
        const auto* pd=GetNativePlantData(plant);
        if(!PlantLive(plant)||!pd||!FusionSuperCherryPlantCollides(pd->kind,p->mRow,plant->mRow,NativeSourcePlantColliderEnabled(plant))||
            (d->sourceRevision41?!SourceDayTouchesPlant41(p,plant):GetRectOverlap(rect,plant->GetPlantRect())<=0))continue;
        if(TryReflectNativeSourceShieldProjectile41(p,plant))return true;
        // Source CheckPlant latches even when the target's Animator speed is0.
        d->hitLatched=true;
        int ignored=0;
        if(TryPlanFusionSuperCherryRebound(pd->kind,!plant->mIsAsleep&&!plant->mWakeUpCounter,false,ignored))
        {
            if(d->sourceRevision41&&!ChangeNativeProjectileSourceMovingWay41(p,0))return true;
            d->specialType=0;d->isZombieBullet=false;d->hitLatched=false;
            if(GetNativeDefenderPotKind(plant)==1133)d->damage*=2;
            p->mMotionType=MOTION_STRAIGHT;p->mVelX=float(.06*kFusionBasePixelsX);
            if(pd->kind==1131)
                if(auto* state=GetNativePlantData(plant))state->batchShotCount=uint32_t((std::min)(uint64_t(1000000),uint64_t(state->batchShotCount)+uint32_t(d->damage)));
            return true;
        }
        Plant* selected=SelectNativeSuperCherryPlantTarget(p,plant);if(!selected)return true;
        if(d->sourceRevision41&&ApplyNativeSourceSimpleBulletPlantHit41(p,selected))return true;
        const uint16_t fx=d->kind==15?24:d->kind==0?0:d->kind==1?10:18;
        // Admission requires this actual effect resource, no missing-FX alias.
        if(!EnsureNativeSourceEffect269(b,fx))return true;
        if(d->kind==15)
        {
            if(!CanDisableNativePlant363(selected))return true;
            const int raw=d->damage*(NativePlantDisabled363(selected)?4:1);const auto uid=b->mPlants.DataArrayGetID(selected);
            const auto token=GetNativePlantData(selected)->instanceToken;auto* app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
            const float x=p->mPosX+20,y=p->mPosY+20;const int order=p->mRenderOrder;
            SpawnNativeSourceEffect269(b,24,x,y,order,true);app->PlayFoley(FOLEY_SPLAT);p->Die();
            ApplyNativeSourcePlantDamage(selected,raw,0);
            if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
            // Source42BB00 consumes Random.Range(0,10) AFTER damage/Flash.
            selected=b->mPlants.DataArrayTryToGet(uid);
            const auto* identity=GetNativePlantData(selected);
            if(selected&&identity&&identity->instanceToken==token&&!selected->mDead)selected->mEatenFlashCountdown=25;
            const bool disable=RandRangeInt(0,9)==0;
            if(selected&&identity&&identity->instanceToken==token&&!selected->mDead)
            {if(disable)(void)DisableNativePlant363(selected,500);}
            return true;
        }
        ApplyNativeSourcePlantDamage(selected,d->damage,0);
        SpawnNativeSourceEffect269(b,fx,p->mPosX+20,p->mPosY+20,p->mRenderOrder,true);
        selected->mEatenFlashCountdown=25;p->mApp->PlayFoley(FOLEY_SPLAT);p->Die();return true;
    }
    Zombie* z=nullptr;
    while(b->mZombies.IterateNext(z))
    {
        if(z->mMindControlled!=d->isZombieBullet||z->mDead||z->IsDeadOrDying()||GetNativeFusionZombieHealth(z)<=0||(z->mRow!=p->mRow&&(!d->sourceRevision41||(GetNativeFusionZombieKind(z)!=44&&GetNativeFusionZombieKind(z)!=46)))||
            (d->sourceRevision41?!GeneratedKernel41GroundStatus(GetNativeFusionZombieStatus(z)):!FusionDayZombie273ProjectileCanHit(GetNativeFusionZombieStatus(z)))||
            NativeWater268ZombieCaptured(z)||(d->sourceRevision41?!SourceDayTouchesZombie41(p,z):GetRectOverlap(rect,z->GetZombieRect())<=0))continue;
        if(d->sourceRevision41&&(d->sourceShootByZombie41||NativeSourceWaterPea343Tuple41(*d))&&d->sourceFromType41==-1){
            if(d->kind==0||d->kind==15)return ApplyNativeSourceDayPea41Impact(p,z);
            if(d->kind==1)return ApplyNativeSourceNpcCherry1Hit41(p,z);
            if(d->kind==11)return ApplyNativeSourceIronPea11Hit41(p,z);
        }
        if(d->kind==15)
        {
            if(!EnsureNativeSourceEffect269(b,24)||!CanApplyNativeSourceTypedDamage41(z,2,d->damage,-1,false))return true;
            const auto uid=b->mZombies.DataArrayGetID(z);const float x=p->mPosX+20,y=p->mPosY+20;const int order=p->mRenderOrder;
            auto* app=p->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
            int damage=d->damage;FusionColdDamageContext cold;
            if(!PrepareNativeColdHit(p,z,damage,cold,0,0))return true;
            if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
            z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead&&!ApplyNativeSourceTypedDamage41(z,2,damage,-1,false))return true;
            if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
            SpawnNativeSourceEffect269(b,24,x,y,order,true);app->PlayFoley(FOLEY_SPLAT);p->Die();return true;
        }
        if(d->kind==11&&d->sourceRevision41&&d->sourceFromType41==268)
        {
            FusionDayZombie273ZombieHit hit;
            if(!hooks.projectileHitZombie||!TryPlanFusionDayZombie273ZombieHit(11,d->specialType,d->damage,z->mShieldHealth,z->mMindControlled,hit)||
               !CanApplyNativeSourceTypedDamage41(z,hit.sourceDamageType,hit.damage,268,false)||!EnsureNativeSourceEffect269(b,18))return true;
            const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
            auto* app=p->mApp;const auto uid=b->mProjectiles.DataArrayGetID(p);const float x=p->mPosX+20,y=p->mPosY+20;const int order=p->mRenderOrder;
            if(!hooks.projectileHitZombie(p,z,hit.sourceDamageType,hit.damage,hit.knockback))return true;
            if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
            p=b->mProjectiles.DataArrayTryToGet(uid);if(!p||p->mDead)return true;
            SpawnNativeSourceEffect269(b,18,x,y,order,true);app->PlayFoley(FOLEY_SPLAT);p->Die();return true;
        }
        FusionDayZombie273ZombieHit hit;
        if(!hooks.projectileHitZombie||!TryPlanFusionDayZombie273ZombieHit(d->kind,d->specialType,d->damage,
            z->mShieldHealth,z->mMindControlled,hit)||!EnsureNativeSourceEffect269(b,d->kind==0?0:d->kind==1?10:18))return true;
        if(!hooks.projectileHitZombie(p,z,hit.sourceDamageType,hit.damage,hit.knockback))return true;
        SpawnNativeSourceEffect269(b,d->kind==0?0:d->kind==1?10:18,p->mPosX+20,p->mPosY+20,p->mRenderOrder,true);
        p->mApp->PlayFoley(FOLEY_SPLAT);p->Die();return true;
    }
    return true;
}
void NativeDayZombie273Removing(Zombie* z)
{
    if(!IsNativeDayZombie273(z)||!FusionDayZombie273Shooter(Kind(z)))return;
    z->mApp->RemoveReanimation(z->mSpecialHeadReanimID);z->mSpecialHeadReanimID=REANIMATIONID_NULL;
    if(auto* s=EditNativeDayZombie273(z)){s->shootEvent=0;s->head.Reset();}
}
}
