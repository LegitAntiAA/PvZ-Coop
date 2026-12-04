#include "FusionNativeShooterBatch.h"
#include "FusionNativeFleet5_41.h"
#include "FusionNativeRemaining6_41.h"
#include "FusionNativeUltimateSword24441.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "FusionSourceArmorBroken41Rules.h"
#include "FusionNativePortal41.h"
#include "FusionNativePlantDamage.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeProjection313.h"
#include "FusionNativeZombies.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeBasePlants.h"
#include "FusionPlantTags41.h"
#include "FusionDriver363Rules.h"
#include "FusionNativeFlag41.h"
#include "FusionNativeSourceDirect362.h"
#include "FusionQuickJackson367Rules.h"
#include "FusionNativeDryGround353.h"
#include "FusionNextZombie343Rules.h"
#include "FusionNativeRoof350.h"
#include "FusionNativeExtendedZombie347.h"
#include "FusionNativeHorse41.h"
#include "FusionNativeZombies.h"
#include "FusionNativeBoss361Bridge.h"
#include "FusionNativeRandomTravel369.h"
#include "FusionNative.h"
#include "FusionNativeCampaignRewards41.h"
#include "FusionNativeSourceLaunch41.h"
#include "FusionNativeSourceDamage315.h"
#include "FusionNativeAdventure273.h"
#include "FusionNativeDayZombie273Bridge.h"
#include "FusionNativeNightZombie291Bridge.h"
#include "FusionNativeJackbox309Bridge.h"
#include "FusionNativeSourceClock313.h"
#include "FusionNativeSourceLifecycle313.h"
#include "FusionNativeZombie313Dispatch.h"
#include "FusionNativeWaterZombie313Bridge.h"
#include "FusionNativeHeavyZombie313BBridge.h"
#include "FusionNativeExtendedZombie313Bridge.h"
#include "FusionNativeZombieVisual.h"
#include "FusionZombieMotion.h"
#include "FusionMiasmaCollision41.h"
#include "FusionFireActionBatchRules.h"
#include "FusionSourceChomper41Rules.h"
#include "FusionNativeDefender.h"
#include "FusionNativeBossRoom366.h"
#include "FusionSourceNpc41Birth.h"
#include "FusionSourceHypnoPot41Rules.h"
#include "FusionGarlicRules.h"
#include "FusionNativeBatchActions.h"
#include "FusionNativeFireActionBatch.h"
#include "FusionNativeSummon269.h"
#include "FusionSummon269Rules.h"
#include "FusionNativeWater268.h"
#include "FusionNativePoison.h"
#include "FusionSourceZombieDeps269.h"
#include "FusionNightZombie281Rules.h"
#include "NativeSpecialZombie269.h"
#include "FusionNativeEffects269.h"
#include "../Board.h"
#include "../Plant.h"
#include "../Zombie.h"
#include "../Net/NetCommon.h"
#include "../Net/NetPresentation.h"
#include "../../LawnApp.h"
#include "../../Sexy.TodLib/Reanimator.h"
#include "../../Sexy.TodLib/Attachment.h"
#include "../../Sexy.TodLib/EffectSystem.h"
#include "../../Sexy.TodLib/TodCommon.h"
#include "../../Sexy.TodLib/TodFoley.h"
#include <cstring>
#include <bit>

namespace LawnFusion
{
#include "FusionNativeAnimatorRoot41.inc"
bool FusionUsesSource41Zombie(int id); // Root-owned admission; never inferred from profile existence.
namespace
{
// Deliberate native projection, not a claim about Unity's unresolved builtin
// root-motion pass. The raw curve is scaled and reflected exactly once.
constexpr double kRootPixels = .31 * 72.0 / 1.35;

thread_local const Board* sourceBirthBoard=nullptr;
struct SourceBirthScope
{
    const Board* previous;
    explicit SourceBirthScope(const Board* board):previous(sourceBirthBoard){sourceBirthBoard=board;}
    ~SourceBirthScope(){sourceBirthBoard=previous;}
};

bool CurrentBoard(Board* board)
{
    if (!board || !board->mApp || board->mApp->mBoard != board || !IsNativeFusionBoard(board) ||
        !NativeFusionBackgroundValid(uint8_t(board->mBackground))) return false;
    for (int row=0; row<GetNativeFusionRowCount(board); ++row)
        if (board->mPlantRow[row] != PLANTROW_NORMAL&&board->mPlantRow[row]!=PLANTROW_POOL&&board->mPlantRow[row]!=PLANTROW_DIRT) return false;
    return true;
}
bool HostPlaying(Zombie* zombie)
{
    return zombie && CurrentBoard(zombie->mBoard) && zombie->mApp == zombie->mBoard->mApp &&
        !zombie->mApp->NetIsClient() && !zombie->mNetGhost && !zombie->mDead &&
        zombie->mApp->mGameScene == SCENE_PLAYING && !zombie->mBoard->mPaused;
}
bool FlatLive(Zombie* zombie)
{
    return HostPlaying(zombie) && !zombie->IsDeadOrDying() && zombie->mBodyHealth>0 &&
        zombie->mZombiePhase == PHASE_ZOMBIE_NORMAL && zombie->mZombieHeight == HEIGHT_ZOMBIE_NORMAL &&
        !zombie->mOnHighGround && zombie->mRow>=0 && zombie->mRow<GetNativeFusionRowCount(zombie->mBoard)&&
        !NativeWater268ZombieCaptured(zombie);
}
Reanimation* Body(const Zombie* zombie)
{ return zombie && zombie->mApp ? zombie->mApp->ReanimationTryToGet(zombie->mBodyReanimID) : nullptr; }
NativeSourceZombieCursor* Cursor(Zombie* zombie)
{
    auto* context=GetNativeContext(zombie->mBoard);
    return context ? &context->sourceZombieCursors[zombie->mBoard->mZombies.DataArrayGetID(zombie)] : nullptr;
}
bool ReadPosition(const Reanimation* body,float duration,FusionZombieClipPosition& output)
{
    if (!body || body->mDead || body->mFrameCount<=0 || body->mLoopCount<0 ||
        !std::isfinite(body->mAnimTime) || body->mAnimTime<0 || body->mAnimTime>1) return false;
    output={static_cast<uint32_t>(body->mLoopCount),body->mAnimTime*duration};
    return true;
}
bool SpeedFactor(Zombie* zombie,const NativeSourceZombieData& data,float& factor)
{
    const auto* garlic=GetNativeZombieGarlicData(zombie);
    const bool valid=TryGetNativeSourceZombieStatusSpeedFactor41(zombie,data.kind,zombie->mChilledCounter>0,
        zombie->mIceTrapCounter>0,zombie->mButteredCounter>0,
        garlic && !NativeSourceDeathIgnoresGarlic313(zombie) && FusionGarlicStopsWalking(*garlic),factor);
    if(valid)factor*=NativeSourcePortaled41(zombie)||NativeWater268ZombieMovementHeld(zombie)?0:GetNativeSourceKelpedSpeed41(zombie);return valid;
}
bool WalkCurve2(const NativeSourceZombieData& data)
{return (data.kind==120&&FusionUsesSource41Zombie(120))||(data.kind==1&&FusionUsesSource41Zombie(1))||data.kind==111||(!FusionSourcePickaxe41Kind(data.kind)&&!FusionSourceElephant41Kind(data.kind)&&!FusionSourceFootballClock41(data.kind)&&!FusionSourceIceZombie41Kind(data.kind)&&data.kind!=97&&data.kind!=98&&data.kind!=258&&data.originSpeed>kFusionZombieWalk2Threshold);}
float WalkDuration(uint16_t kind){if(kind==98)return 2.f;if(kind==258)return 2.5833333f;if(FusionSourceElephant41Kind(kind))return 3.f;if(FusionSourcePickaxe41Kind(kind))return 3.f;if(FusionSourceIceZombie41Kind(kind))return 3.3333333f;return kind==97?.5f:FusionSourceFootballClock41(kind)?2.f:kFusionZombieWalkClipSeconds;}
float AttackDuration(uint16_t kind){if(kind==98)return 1.f;if(kind==258)return 2.1666667f;if(FusionSourceElephant41Kind(kind))return kind==88?2.15f:.6666667f;if(FusionSourcePickaxe41Kind(kind))return 2.f;if(FusionSourceIceZombie41Kind(kind))return 2.25f;return kind==125&&FusionUsesSource41Zombie(125)?2.25f:kind==91&&FusionUsesSource41Zombie(kind)?2.9333334f:FusionDayZombie273Pole(kind)?2.25f:FusionSourceFootballClock41(kind)?2.9166667f:kFusionZombieAttackClipSeconds;}
uint16_t MotionKind(const NativeSourceZombieData& data)
{return FusionSourceElephant41Kind(data.kind)?88:FusionSourcePickaxe41Kind(data.kind)?58:(data.kind==1&&FusionUsesSource41Zombie(1))||data.kind==4||data.kind==111||FusionSourceTimedBlast41Kind(data.kind)||data.kind==87||IsFusionSnowZombie41Kind(data.kind)||FusionRandomZombie360Kind(data.kind)?0:FusionDayZombie273Doll(data.kind)?2:data.kind;}
bool EatingBlocked(Zombie* zombie)
{
    const auto* garlic=GetNativeZombieGarlicData(zombie);
    return zombie->IsImmobilizied() || (garlic && FusionGarlicPreventsEating(*garlic));
}
void ClearTarget(Zombie* zombie,NativeSourceZombieData& data,bool sourceClockOnly=false)
{
    if(data.kind==75||FusionSourcePickaxe41Kind(data.kind)||FusionPickaxeUnderground41Kind(data.kind))GetNativeContext(zombie->mBoard)->nextZombies343[data.instanceToken].pickaxeCharge41=0;
    data.targetEntity=NativeZombieTargetEntity::None; data.targetId=0; data.targetGeneration=0;
    if(!sourceClockOnly)if (auto* cursor=Cursor(zombie)) cursor->attackValid=false;
    if(sourceClockOnly)zombie->mIsEating=false;
    else if (zombie->mIsEating) zombie->StopEating();
}
Plant* LockedPlant(Zombie* zombie,const NativeSourceZombieData& data)
{
    if (data.targetEntity != NativeZombieTargetEntity::Plant || zombie->mMindControlled) return nullptr;
    auto* plant=zombie->mBoard->mPlants.DataArrayTryToGet(data.targetGeneration);
    if (!plant || plant->mNetId != data.targetId || plant->mBoard != zombie->mBoard || plant->mDead ||
        !plant->mIsOnBoard || plant->mSquished || plant->mPlantHealth<=0 || plant->mRow != zombie->mRow ||
        NativeNecroflame228_41(plant) || NativeBatchPlantUntargetable(plant) || NativeFireActionUntargetable(plant)) return nullptr;
    // Acquisition uses native layer priority. Continuation tests this original
    // collider, rather than letting a new cover layer steal a locked target.
    return GetRectOverlap(zombie->GetZombieAttackRect(),plant->GetPlantRect())>0 ? plant : nullptr;
}
Zombie* LockedZombie(Zombie* zombie,const NativeSourceZombieData& data)
{
    if (data.targetEntity != NativeZombieTargetEntity::Zombie) return nullptr;
    auto* target=zombie->mBoard->mZombies.DataArrayTryToGet(data.targetGeneration);
    if (!target || target == zombie || target->mNetId != data.targetId || target->mDead ||
        target->IsDeadOrDying() || target->mBodyHealth<=0 || target->mMindControlled == zombie->mMindControlled ||
        target->mRow != zombie->mRow || target->IsFlying()||NativeWater268ZombieCaptured(target)) return nullptr;
    return GetRectOverlap(zombie->GetZombieAttackRect(),target->GetZombieRect())>0 ? target : nullptr;
}
bool SourceClockPlantAllowed(Zombie* zombie,Plant* plant)
{
    bool caltrop=false,nut=false;int level=0;
    return plant&&GetNativeSpecialZombie269PlantTraits(plant,caltrop,nut,level)&&!caltrop&&
        !zombie->mBoard->GetLadderAt(plant->mPlantCol,plant->mRow);
}
bool Acquire(Zombie* zombie,NativeSourceZombieData& data,bool sourceClockOnly=false,bool assign=true)
{
    if(sourceClockOnly)
    {
        // Source contact before PointOver may trigger summon but must not bind
        // a target or switch the real native body clock. Keep the same locked
        // ID/full-generation and native collider eligibility when binding is allowed.
        auto picked=data;picked.targetEntity=NativeZombieTargetEntity::None;
        picked.targetId=0;picked.targetGeneration=0;
        if(auto* target=zombie->FindZombieTarget())
        {
            picked.targetEntity=NativeZombieTargetEntity::Zombie;picked.targetId=target->mNetId;
            picked.targetGeneration=zombie->mBoard->mZombies.DataArrayGetID(target);
            if(!target->mNetId||!LockedZombie(zombie,picked))picked.targetEntity=NativeZombieTargetEntity::None;
        }
        if(picked.targetEntity==NativeZombieTargetEntity::None&&!zombie->mMindControlled)
        {
            Plant* plant=nullptr;
            while(zombie->mBoard->IteratePlants(plant))
            {
                if(!plant->mNetId||plant->mRow!=zombie->mRow||!SourceClockPlantAllowed(zombie,plant)||
                    GetRectOverlap(zombie->GetZombieAttackRect(),plant->GetPlantRect())<20||
                    !zombie->CanTargetPlant(plant,ATTACKTYPE_CHEW))continue;
                picked.targetEntity=NativeZombieTargetEntity::Plant;picked.targetId=plant->mNetId;
                picked.targetGeneration=zombie->mBoard->mPlants.DataArrayGetID(plant);
                if(LockedPlant(zombie,picked))break;picked.targetEntity=NativeZombieTargetEntity::None;
            }
        }
        if(picked.targetEntity==NativeZombieTargetEntity::None)return false;
        if(assign)
        {
            data.targetEntity=picked.targetEntity;data.targetId=picked.targetId;data.targetGeneration=picked.targetGeneration;
            zombie->mIsEating=true; // Native bookkeeping only; Core owns the source phase.
        }
        return true;
    }
    if (auto* target=zombie->FindZombieTarget())
    {
        if (!target->mNetId) return false;
        data.targetEntity=NativeZombieTargetEntity::Zombie; data.targetId=target->mNetId;
        data.targetGeneration=zombie->mBoard->mZombies.DataArrayGetID(target);
    }
    else if (!zombie->mMindControlled)
    {
        auto* plant=zombie->FindPlantTarget(ATTACKTYPE_CHEW);
        if (!plant || !plant->mNetId) return false;
        data.targetEntity=NativeZombieTargetEntity::Plant; data.targetId=plant->mNetId;
        data.targetGeneration=zombie->mBoard->mPlants.DataArrayGetID(plant);
    }
    else return false;
    zombie->StartEating();
    auto* cursor=Cursor(zombie); auto* body=Body(zombie);
    if (!cursor || !ReadPosition(body,AttackDuration(data.kind),cursor->attack))
    { ClearTarget(zombie,data); return false; }
    cursor->attackFrameStart=body->mFrameStart; cursor->attackValid=true; cursor->motionValid=false;
    UpdateNativeSourceZombieAnimation(zombie);
    LawnNet::NetTrace("Fusion source Zombie target id=%u kind=%u entity=%u target=%u generation=%u tick=%d",
        zombie->mNetId,data.kind,static_cast<unsigned>(data.targetEntity),data.targetId,data.targetGeneration,zombie->mBoard->mMainCounter);
    return true;
}
#include "FusionSourceElephant41.inc"
}

namespace {
bool ClockOnlyKind313(uint16_t kind)
{return FusionJacksonFamily367Kind(kind)||FusionJackbox300Kind(kind)||(kind!=1&&FindFusionSourceGraph313(kind))||FusionWaterZombie313Kind(kind);}
}
void NativeClockOnlyZombieClear309(Zombie* zombie)
{
    auto* data=GetNativeSourceZombieData(zombie);
    if(data&&ClockOnlyKind313(data->kind)&&!zombie->mNetGhost&&!zombie->mApp->NetIsClient())ClearTarget(zombie,*data,true);
}
bool NativeClockOnlyZombieContact309(Zombie* zombie,bool canAttack)
{
    auto* data=GetNativeSourceZombieData(zombie);
    if(!data||!ClockOnlyKind313(data->kind)||!FlatLive(zombie)||!zombie->mHasHead||NativeJackbox309RowMoving(zombie))return false;
    if(!canAttack)return Acquire(zombie,*data,true,false);
    if(auto* plant=LockedPlant(zombie,*data);plant&&SourceClockPlantAllowed(zombie,plant))
    {zombie->mIsEating=true;return true;}
    if(LockedZombie(zombie,*data)){zombie->mIsEating=true;return true;}
    ClearTarget(zombie,*data,true);
    return Acquire(zombie,*data,true,true);
}
namespace
{
// Called only after the owning source controller consumed its actual event.
// The locked real target and native Eat callbacks remain a single mechanism.
void BiteLockedTarget313(Zombie* zombie,bool legacy,unsigned phase,FusionZombieClipPosition eventPosition)
{
    auto* data=GetNativeSourceZombieData(zombie);if(!data)return;
    auto* board=zombie->mBoard;auto* app=zombie->mApp;const auto uid=board->mZombies.DataArrayGetID(zombie);
    const auto kind=data->kind;
    const auto actorId=zombie->mNetId;const auto actorToken=data->instanceToken;
    const auto entity=data->targetEntity;const auto targetId=data->targetId;const auto targetGeneration=data->targetGeneration;
    if(kind==262){NativeSnowFootballDrownBite41(zombie,LockedPlant(zombie,*data),LockedZombie(zombie,*data));return;}
    int beforeHP=0,afterHP=0;bool afterKnown=false;
    if(auto* plant=LockedPlant(zombie,*data);plant&&SourceClockPlantAllowed(zombie,plant))
    {
        beforeHP=plant->mPlantHealth;
        if(!HandleNativeBatchPlantEaten(zombie,plant))zombie->EatPlant(plant);
        if(app->mBoard==board)if(auto* actual=board->mPlants.DataArrayTryToGet(targetGeneration);actual&&actual->mNetId==targetId)
        {afterKnown=true;afterHP=actual->mPlantHealth;}
    }
    else if(auto* target=LockedZombie(zombie,*data))
    {
        beforeHP=target->mBodyHealth;zombie->EatZombie(target);
        if(app->mBoard==board)if(auto* actual=board->mZombies.DataArrayTryToGet(targetGeneration);actual&&actual->mNetId==targetId)
        {afterKnown=true;afterHP=actual->mBodyHealth;}
    }
    else{ClearTarget(zombie,*data,true);return;}
    if(legacy)
    {
    if(afterKnown)
        LawnNet::NetTrace(FusionJacksonFamily367Kind(kind)?"Fusion Jackson291 bite id=%u token=%u entity=%u target=%u generation=%u phase=%u loop=%u sourceSeconds=%.9g beforeHP=%d afterHP=%d actualNativeCallback=1":"Fusion Jackbox309 bite id=%u token=%u entity=%u target=%u generation=%u phase=%u loop=%u sourceSeconds=%.9g beforeHP=%d afterHP=%d actualNativeCallback=1",actorId,actorToken,unsigned(entity),targetId,targetGeneration,unsigned(phase),eventPosition.loop,eventPosition.seconds,beforeHP,afterHP);
    else
        LawnNet::NetTrace(FusionJacksonFamily367Kind(kind)?"Fusion Jackson291 bite id=%u token=%u entity=%u target=%u generation=%u phase=%u loop=%u sourceSeconds=%.9g beforeHP=%d targetRetired=1 actualNativeCallback=1":"Fusion Jackbox309 bite id=%u token=%u entity=%u target=%u generation=%u phase=%u loop=%u sourceSeconds=%.9g beforeHP=%d targetRetired=1 actualNativeCallback=1",actorId,actorToken,unsigned(entity),targetId,targetGeneration,unsigned(phase),eventPosition.loop,eventPosition.seconds,beforeHP);
    }
    else LawnNet::NetTrace("Fusion SourceClock313 bite id=%u token=%u kind=%u entity=%u target=%u generation=%u beforeHP=%d afterKnown=%d afterHP=%d actualNativeCallback=1",
        actorId,actorToken,kind,unsigned(entity),targetId,targetGeneration,beforeHP,afterKnown?1:0,afterHP);
    // Root's typed10 StartEating/StopEating guards retain real native bite
    // effects/counters while consuming every stock animation-track switch.
    if(app->mBoard!=board)return;
    app->PlayFoley(FOLEY_CHOMP);
    zombie=board->mZombies.DataArrayTryToGet(uid);
    if(zombie&&!zombie->mDead)
    {
        data=GetNativeSourceZombieData(zombie);
        if(data&&!LockedPlant(zombie,*data)&&!LockedZombie(zombie,*data))ClearTarget(zombie,*data,true);
    }
}
}
bool GetNativeLockedTarget6_41(Zombie*z,Plant*&plant,Zombie*&target)
{
 plant=nullptr;target=nullptr;const auto*d=GetNativeSourceZombieData(z);
 if(!d||!HostPlaying(z)||!FusionUsesSource41Zombie(d->kind))return false;
 if(!z->mHasHead||z->IsDeadOrDying())return true;
 if(auto*p=LockedPlant(z,*d);p&&SourceClockPlantAllowed(z,p))plant=p;
 else target=LockedZombie(z,*d);return true;
}
void NativeClockOnlyZombieBite309(Zombie* zombie)
{
    auto* data=GetNativeSourceZombieData(zombie);const auto* controller=GetNativeJackson291(zombie);
    const auto* jackbox=GetNativeJackbox309(zombie);
    if(!data||(!FusionJacksonFamily367Kind(data->kind)&&!FusionJackbox300Kind(data->kind))||
        (FusionJacksonFamily367Kind(data->kind)?(!controller||!controller->canAttack):(!jackbox||!jackbox->initialized||jackbox->failed))||
        !FlatLive(zombie)||!zombie->mHasHead||EatingBlocked(zombie)||NativeJackbox309RowMoving(zombie))return;
    const unsigned phase=controller?unsigned(controller->phase):unsigned(jackbox->phase);
    const auto eventPosition=controller?controller->eventPosition:jackbox->incomingPosition;
    BiteLockedTarget313(zombie,true,phase,eventPosition);
}
void NativeClockOnlyZombieBite313(Zombie* zombie)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    if(!data||!ClockOnlyKind313(data->kind)||!FlatLive(zombie)||!zombie->mHasHead||
       EatingBlocked(zombie)||NativeJackbox309RowMoving(zombie))return;
    BiteLockedTarget313(zombie,false,0,{});
}

void ClearNativeJackson291Target(Zombie* z){NativeClockOnlyZombieClear309(z);}
bool NativeJackson291Contact(Zombie* z,bool canAttack){return NativeClockOnlyZombieContact309(z,canAttack);}
void NativeJackson291Bite(Zombie* z){NativeClockOnlyZombieBite309(z);}

bool IsNativeSourceZombieBirth(const Board* board)
{return board&&sourceBirthBoard==board&&IsNativeFusionBoard(board);}

bool CanAllocateNativeSourceDayBatch274(Board* board,std::span<const uint16_t> kinds,std::string* error)
{
    if(error)error->clear();
    const auto reject=[&](const char* why){if(error)*error=why;return false;};
    if(!CurrentBoard(board)||board->mApp->NetIsClient()||!IsNativeSourceWorld313(board))
        return reject("Source grass allocation requires the host Day Board or actual source Night world.");
    for(int row=0;row<GetNativeFusionRowCount(board);++row)if(board->mPlantRow[row]!=PLANTROW_NORMAL&&board->mPlantRow[row]!=PLANTROW_POOL)
        return reject("Source grass allocation does not cover a pool or dirt initializer.");
    size_t reanimations=0,attachments=0;
    for(auto kind:kinds)
    {
        const int carrier=GetNativeSourceZombieCarrier(kind);
        if(carrier!=ZOMBIE_NORMAL&&carrier!=ZOMBIE_TRAFFIC_CONE&&carrier!=ZOMBIE_PAIL&&
            carrier!=ZOMBIE_DOOR&&carrier!=ZOMBIE_POLEVAULTER&&carrier!=ZOMBIE_NEWSPAPER&&carrier!=ZOMBIE_FOOTBALL)
            return reject("Source Day batch contains an uncovered native carrier initializer.");
        const bool head=FusionDayZombie273Shooter(kind)||kind==104||kind==242||SourceGatlingPaper41Kind(kind);
        const ReanimationType types[]={GetZombieDefinition(static_cast<ZombieType>(carrier)).mReanimationType,
            head?REANIM_PEASHOOTER:REANIM_NONE};
        for(auto type:types)if(type!=REANIM_NONE)
        {
            ReanimatorEnsureDefinitionLoaded(type,false);
            if(!gReanimatorDefArray||unsigned(type)>=gReanimatorDefCount)return reject("Source Day native definition is unavailable.");
            const auto& tracks=gReanimatorDefArray[int(type)].mTracks;
            if(!tracks.tracks||tracks.count<=0)return reject("Source Day native definition has no tracks.");
            for(int i=0;i<tracks.count;++i)if(tracks.tracks[i].mName&&strnicmp(tracks.tracks[i].mName,"attacher__",10)==0)
                return reject("Source Day native definition has an unbudgeted dynamic attacher.");
            ++reanimations;
        }
        if(head)++attachments;
    }
    // Loading is complete before reading availability. These synchronous host
    // factories do not pump messages or run gameplay between check and birth.
    auto* effects=board->mApp->mEffectSystem;
    if(!effects||effects!=gEffectSystem||!effects->mReanimationHolder||!effects->mAttachmentHolder)
        return reject("Source Day native effect pools are unavailable.");
    const auto& r=effects->mReanimationHolder->mReanimations;
    const auto& a=effects->mAttachmentHolder->mAttachments;
    if(!r.mBlock||!a.mBlock||r.mSize>r.mMaxSize||a.mSize>a.mMaxSize||
        reanimations>size_t(r.mMaxSize-r.mSize)||attachments>size_t(a.mMaxSize-a.mSize))
        return reject("Source Day whole-batch native animation capacity is unavailable.");
    if(board->mZombies.mSize>=board->mZombies.mMaxSize||
        kinds.size()>=size_t(board->mZombies.mMaxSize-board->mZombies.mSize))
        return reject("Source Day whole-batch native zombie capacity is unavailable.");
    return true;
}

bool QueryNativeFlag41AnimatorSpeed(const Zombie* zombie,float& out)
{
    const auto* data=GetNativeSourceZombieData(zombie);float factor=0;
    if(!data||data->kind!=1||!IsNativeSourceZombie(zombie)||!SpeedFactor(const_cast<Zombie*>(zombie),*data,factor))return false;
    const float speed=data->originSpeed*factor*GetNativeWater268GrapSpeedFactor(zombie);
    if(!std::isfinite(speed)||speed<0)return false;out=speed;return true;
}

bool QueryNativeSource41ArmorFacts(const Zombie* zombie,FusionSource41ArmorFacts& out)
{
    const auto* data=GetNativeSourceZombieData(zombie);FusionSource41ArmorFacts birth;
    if(!data||!TryGetFusionSource41ArmorBirth(data->kind,birth))return false;
    const FusionSource41ArmorFacts current{data->sourceFirstArmorType41,data->sourceSecondArmorType41,
        data->sourceFirstArmorPresent41,data->sourceSecondArmorPresent41};
    if(!FusionSource41ArmorFactsValid(current))return false;out=current;return true;
}
bool NativeSource41ZombieHasFirstArmor(const Zombie* zombie)
{FusionSource41ArmorFacts f;return QueryNativeSource41ArmorFacts(zombie,f)&&f.firstPresent;}
int NativeSource41ZombieFirstArmorType(const Zombie* zombie)
{FusionSource41ArmorFacts f;return QueryNativeSource41ArmorFacts(zombie,f)?f.firstType:-1;}
int NativeSource41ZombieSecondArmorType(const Zombie* zombie)
{FusionSource41ArmorFacts f;return QueryNativeSource41ArmorFacts(zombie,f)?f.secondType:-1;}
// Host genuine factory: after source kind terrain/remap is FINAL, before callbacks
// and first publication, copy the exact defaults. Hydration copies E2 wire fields.
bool InitializeNativeSource41ArmorFacts(Zombie* zombie)
{
    if(!zombie||!zombie->mApp||zombie->mNetGhost||zombie->mApp->NetIsClient())return false;
    auto* data=GetNativeSourceZombieData(zombie);FusionSource41ArmorFacts f;
    if(!data||!TryGetFusionSource41ArmorBirth(data->kind,f))return false;
    data->sourceFirstArmorType41=f.firstType;data->sourceSecondArmorType41=f.secondType;
    data->sourceFirstArmorPresent41=f.firstPresent;data->sourceSecondArmorPresent41=f.secondPresent;return true;
}
bool CommitNativeSource41ArmorEvent(Zombie* zombie,FusionSource41ArmorEvent event)
{
    if(!zombie||!zombie->mApp||zombie->mNetGhost||zombie->mApp->NetIsClient())return false;
    auto* data=GetNativeSourceZombieData(zombie);FusionSource41ArmorFacts before,next;
    if(!data||!QueryNativeSource41ArmorFacts(zombie,before)||!TryApplyFusionSource41ArmorEvent(data->kind,before,event,next))return false;
    data->sourceFirstArmorType41=next.firstType;data->sourceSecondArmorType41=next.secondType;
    data->sourceFirstArmorPresent41=next.firstPresent;data->sourceSecondArmorPresent41=next.secondPresent;return true;
}

bool IsNativeSourceZombie(const Zombie* zombie)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    return data && CurrentBoard(zombie->mBoard) && zombie->mApp == zombie->mBoard->mApp &&
        FindFusionZombieProfile(data->kind) &&
        int(zombie->mZombieType)==GetNativeSourceZombieCarrier(data->kind);
}

bool ApplyNativeSourceZombie111Armor(Zombie* zombie,int damage,int& overkill)
{
    auto* data=GetNativeSourceZombieData(zombie);if(!data)return false;
    if((data->kind==230||data->kind==246||FusionPatrolDolphin41Kind(data->kind))&&FusionUsesSource41Zombie(data->kind))
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int before=zombie->mHelmHealth;
        if(damage>=before)
        {
            //61 inherits base destroy+FAF;134 clears its reference/type/HP
            // without destroying the retained first-armor GameObject.
            zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;
            CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-before;
        }
        else
        {zombie->mHelmHealth=before-damage;if(!RefreshNativeSourceFirstArmorBroken41(zombie))return true;}
        return true;
    }
    if(IsFusionSnowZombie41Kind(data->kind))
    {
        if(!FusionUsesSource41Zombie(data->kind))return false;
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying())return true;
        FusionSnowArmorStep41 next;
        if(!TryStepFusionSnowZombie41Armor(data->kind,zombie->mHelmHealth,zombie->mHelmMaxHealth,
            damage,data->firstArmorStage,next))return true;
        // Inherited Cone.FirstArmorFall scans for name=="LoseCone".
        // Approved Snow source prefabs contain no such target. The Root gate
        // must also close startup hierarchy mutation before enabling this no-op.
        zombie->mHelmHealth=next.health;data->firstArmorStage=next.appearance;
        if(next.fall){zombie->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);}
        overkill=next.excess;return true;
    }
    if(FusionSourcePickaxe41Kind(data->kind))
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int hp=zombie->mHelmHealth;const uint8_t tool=data->kind==58?data->firstArmorStage/3:0;
        if(damage>=hp)
        {zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-hp;}
        else
        {zombie->mHelmHealth=hp-damage;const float h=float(zombie->mHelmHealth),m=float(zombie->mHelmMaxHealth);
         data->firstArmorStage=uint8_t(tool*3+(h>(m+m)/3.f?0:h>m/3.f?1:2));}
        return true;
    }
    if(FusionSourceIceZombie41Kind(data->kind))
    {
        // Actual6961B0: for non55 IceZombie, clear reference/type after lethal
        // first damage, but do NOT destroy its retained first-armor GameObject.
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int hp=zombie->mHelmHealth;
        if(damage>=hp)
        {zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-hp;}
        else
        {zombie->mHelmHealth=hp-damage;const float h=float(zombie->mHelmHealth),m=float(zombie->mHelmMaxHealth);
         data->firstArmorStage=h>(m+m)/3.f?0:h>m/3.f?1:2;}
        return true;
    }
    if(FusionUsesSource41Zombie(data->kind)&&(data->kind==78||data->kind==79||data->kind==87||data->kind==82||FusionSourceBlackFootball41Kind(data->kind)))
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int hp=zombie->mHelmHealth;
        if(damage>=hp)
        {zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;
         CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-hp;}
        else
        {zombie->mHelmHealth=hp-damage;const float h=float(zombie->mHelmHealth),m=float(zombie->mHelmMaxHealth);
         data->firstArmorStage=h>(m+m)/3.f?0:h>m/3.f?1:2;}
        // Both source overrides call Lawnf.ChangeSprite (child stages).
        // Base FirstArmorFall's FAF is presentation-only; no equipment alias.
        return true;
    }
    if(FusionDayZombie273RollingFlag41(data->kind))
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int hp=zombie->mHelmHealth;
        if(damage>=hp){zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-hp;}
        else{zombie->mHelmHealth=hp-damage;const float h=float(zombie->mHelmHealth),m=float(zombie->mHelmMaxHealth);data->firstArmorStage=h>(m+m)/3.f?0:h>m/3.f?1:2;}
        return true;
    }
    if(data->kind==80&&FusionUsesSource41Zombie(80))
    {
        // Portal676560 clears first reference/type, without destroying its
        // retained head object or invoking DropArmor. Nonlethal674480 changes
        // the two actual children; lethal damage preserves the last stage.
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int hp=zombie->mHelmHealth;
        if(damage>=hp)
        {zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-hp;}
        else
        {zombie->mHelmHealth=hp-damage;const float h=float(zombie->mHelmHealth),m=float(zombie->mHelmMaxHealth);
         data->firstArmorStage=h>(m+m)/3.f?0:h>m/3.f?1:2;}
        return true;
    }
    if(data->kind==91&&FusionUsesSource41Zombie(91))
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0)return true;
        // Source676560 subtracts first armor; PolFootball.FirstArmorBroken is RET.
        const int hp=zombie->mHelmHealth;if(damage>=hp)
        {zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;
         CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);overkill=damage-hp;}
        else zombie->mHelmHealth=hp-damage;
        return true;
    }
    if(FusionUsesSource41Zombie(data->kind)&&(data->kind==2||data->kind==4||data->kind==9))
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying()||damage<0||zombie->mHelmHealth<=0)return true;
        const int before=zombie->mHelmHealth;
        if(damage>=before)
        {
            // Source FirstArmorFall occurs before reference/type clear, and
            // never synthesizes a final nonlethal Broken callback.
            if(!PlayNativeSourceZombieArmor284(zombie,true))return true;
            zombie->mHelmHealth=0;zombie->mHelmType=HELMTYPE_NONE;
            CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);
            overkill=damage-before;return true;
        }
        uint8_t stage=data->firstArmorStage;
        if(!TrySourceNpc41ArmorStage(before-damage,zombie->mHelmMaxHealth,stage,stage))return true;
        zombie->mHelmHealth=before-damage;data->firstArmorStage=stage;return true;
    }
    if(data->kind==9)
    {
        overkill=0;if(!HostPlaying(zombie)||zombie->IsDeadOrDying())return true;
        int after=0,excess=0;
        if(!TryStepFusionSourceZombie111Armor(zombie->mHelmHealth,damage,after,excess))return true;
        if(zombie->mHelmType!=HELMTYPE_NONE&&!after&&!PlayNativeSourceZombieArmor284(zombie,true))return true;
        uint8_t stage=data->firstArmorStage;int sprite=-1;
        if(after)TryGetFusionNightZombie281ArmorStage(9,after,zombie->mHelmMaxHealth,stage,stage,sprite);
        data->firstArmorStage=stage;zombie->mHelmHealth=after;
        if(!after){zombie->mHelmType=HELMTYPE_NONE;CommitNativeSource41ArmorEvent(zombie,FusionSource41ArmorEvent::FirstRemoved);}
        overkill=excess;return true; // Source FirstArmorFall, never stock DropHelm.
    }
    if(data->kind!=111&&data->kind!=109)return false;
    if(!TryApplyNativeSourceZombie111Armor(zombie,damage,overkill))return false;
    // Source lethal branch clears the armor reference without Broken(). Its
    // last head sprite therefore survives, even on a direct2200->0 hit.
    if(HostPlaying(zombie)&&zombie->mHelmHealth>0)
    {
        int stage=0,slot=-1;
        if(TryGetFusionSourceZombieDeps269ArmorStage(data->kind,zombie->mHelmHealth,zombie->mHelmMaxHealth,data->firstArmorStage,stage,slot))
            data->firstArmorStage=static_cast<uint8_t>(stage);
    }
    return true;
}
namespace {
// Only existing canonical appearance carriers are edited. Fresh ChangeSprite
// has no actor mutation: native HP-derived presentation can read it directly
// for controllers without a separate appearance byte (12/13,Drown_a).
uint8_t* RecoveryArmorStage41(Zombie* z)
{
 auto*d=GetNativeSourceZombieData(z);if(!d)return nullptr;const auto k=d->kind;
 if(FusionDayZombie273Doll(k)||FusionDayZombie273NutArmor(k))
 {auto*s=EditNativeDayZombie273(z);return s?&s->armorStage:nullptr;}
 if(k==34||k==209||FusionDrownCatapult343Kind(k)||FusionJackboxJump41Kind(k))
 {auto*s=EditNativeHeavyZombie313B(z);return s?&s->armorStage:nullptr;}
 if(k==230||k==246||k==250||k==61||k==134||k==29||k==119||k==43||k==48||k==114||k==118||k==202||k==204||k==212||k==218||
    k==220||k==253||k==262||k==319||k==320||k==121)
 {auto*s=EditNativeExtendedZombie313(z);return s?&s->firstArmorStage:nullptr;}
 if(k==2||k==4||k==9||k==30||k==109||k==111||IsFusionSnowZombie41Kind(k)||
    FusionSourcePickaxe41Kind(k)||FusionSourceIceZombie41Kind(k)||FusionSourceBlackFootball41Kind(k)||
    FusionDayZombie273RollingFlag41(k)||k==78||k==79||k==80||k==82||k==87||
    k==105||k==110||k==215)return &d->firstArmorStage;
 return nullptr;
}
bool PlanRecoveryArmorBroken41(Zombie*z,int hp,uint8_t*& carrier,uint8_t& next)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d)return false;
 const auto policy=SourceFirstArmorBrokenPolicy41(d->kind);carrier=nullptr;next=0;
 if(policy==SourceFirstArmorBroken41::Ret)return true;
 if(policy==SourceFirstArmorBroken41::Unsupported)return false;
 carrier=RecoveryArmorStage41(z);
 if(IsFusionSnowZombie41Kind(d->kind))
 {
  if(!carrier)return false;
  if(d->kind==84)return hp>=0&&hp<=z->mHelmMaxHealth; // No first armor at source birth.
  FusionSnowArmorStep41 p;
  if(!TryStepFusionSnowZombie41Armor(d->kind,hp,z->mHelmMaxHealth,0,*carrier,p))return false;
  next=p.appearance;return true; // Pure nonlethal stage only; never execute p.fall.
 }
 const uint8_t previous=carrier?*carrier:0;
 const uint8_t tool=d->kind==58?previous/3:0;
 const uint8_t stage=d->kind==58?previous%3:previous;
 if(!carrier&&policy!=SourceFirstArmorBroken41::FreshCrack)return false;
 if(!TrySourceFirstArmorBrokenStage41(policy,hp,z->mHelmMaxHealth,GetNativeFusionZombieStatus(z),stage,next))return false;
 if(d->kind==58)next=uint8_t(tool*3+next);
 return true;
}
}
bool RefreshNativeSourceFirstArmorBroken41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);FusionSource41ArmorFacts facts;
 if(!d||!FusionUsesSource41Zombie(d->kind)||!HostPlaying(z)||!NativeSourceDamage41WorldSupported(z->mBoard)||
    !QueryNativeSource41ArmorFacts(z,facts)||!facts.firstPresent)return false;
 uint8_t*carrier=nullptr;uint8_t next=0;
 if(!PlanRecoveryArmorBroken41(z,z->mHelmHealth,carrier,next))return false;
 if(carrier)*carrier=next;
 return true; // No HP debit, FirstArmorFall, flash, drops, spawn, or damage callback.
}
bool CanRecoverNativeSourceZombie41(const Zombie*z,float value)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||!FusionUsesSource41Zombie(d->kind)||!HostPlaying(const_cast<Zombie*>(z))||
  !NativeSourceDamage41WorldSupported(z->mBoard)||!std::isfinite(value)||value<0||double(value)>=2147483648.)return false;
 // Actual54/60 UpdateHealthText overrides are text presentation only.
 // Existing native HP display is the admitted UI receiver. Gameplay caller
 // eligibility (row,Alive,MC) remains separate from this recovery primitive.
 FusionSource41ArmorFacts facts;if(!QueryNativeSource41ArmorFacts(z,facts))return false;
 if(!facts.firstPresent)return z->mBodyMaxHealth>0;
 if(z->mHelmMaxHealth<0||z->mHelmHealth<0)return false;
 const int next=(std::min)(std::bit_cast<int32_t>(uint32_t(z->mHelmHealth)+uint32_t(int(value))),z->mHelmMaxHealth);
 uint8_t*carrier=nullptr;uint8_t stage=0;
 return PlanRecoveryArmorBroken41(const_cast<Zombie*>(z),next,carrier,stage);
}
bool RecoverNativeSourceZombie41(Zombie*z,float value)
{
 if(!CanRecoverNativeSourceZombie41(z,value))return false;
 auto*b=z->mBoard;auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const uint32_t epoch=GetNativeContext(b)->epoch,uid=b->mZombies.DataArrayGetID(z),token=GetNativeSourceZombieData(z)->instanceToken;
 const auto live=[&]()->Zombie*{if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return nullptr;auto*q=b->mZombies.DataArrayTryToGet(uid);const auto*d=GetNativeSourceZombieData(q);return q&&!q->mDead&&d&&d->instanceToken==token?q:nullptr;};
 const int amount=int(value);FusionSource41ArmorFacts facts;if(!QueryNativeSource41ArmorFacts(z,facts))return false;
 if(facts.firstPresent){
  // Source70F480 uses the real first-armor object, not HP>0/type inference.
  const uint32_t sum=uint32_t(z->mHelmHealth)+uint32_t(amount);const int32_t next=std::bit_cast<int32_t>(sum);
  z->mHelmHealth=(std::min)(int(next),z->mHelmMaxHealth);
  if(!RefreshNativeSourceFirstArmorBroken41(z))return false;
 }else{
  auto*d=GetNativeSourceZombieData(z);d->health=(std::min)(d->health+float(amount),float(z->mBodyMaxHealth));z->mBodyHealth=NativeSourceZombieLivenessHealth(d->health);
 }
 if(!live())return true;
 // Base UpdateHealthText is presentation; canonical native body/helm HP already
 // feeds the existing snapshot/UI. No damage, limb loss, or HP copy is emitted.
 return true;
}
Zombie* SpawnNativeSourceProjectile60(Board* b,int row,float x,float y,float vx,float vy,float ax,float ay)
{
    if(!b||!FusionUsesSource41Zombie(60)||!NativeSourceDamage41WorldSupported(b))return nullptr;
    for(float v:{x,y,vx,vy,ax,ay})if(!std::isfinite(v)||std::abs(v)>100000)return nullptr;
    NativeSourceZombieSpawnRequest q;q.kind=60;q.row=row;q.positioned=true;q.shadowX=x;q.withEffect=false;
    auto* z=SpawnNativeSourceZombie(b,q);if(!z)return nullptr;
    float rootX=0,rootY=0;
    if(!GetNativeSourceZombie269NodePoint(z,"",rootX,rootY)){RetireNativeSourceZombie313(z,2);return nullptr;}
    z->mPosX+=x-rootX;z->mAltitude+=rootY-y;z->mX=int(z->mPosX);z->mY=int(z->mPosY);
    auto* d=GetNativeSourceZombieData(z);d->health=1000;z->mBodyHealth=1000;
    d->projectileVx60=vx;d->projectileVy60=vy;d->projectileAx60=ax;d->projectileAy60=ay;
    auto& state=GetNativeContext(b)->nextZombies343[d->instanceToken];state={};state.initialized=true;
    state.projectileHeldVx60=vx;state.projectileHeldVy60=vy;return z;
}
bool UpdateNativeSourceProjectile60(Zombie* z)
{
    auto* d=GetNativeSourceZombieData(z);if(!d||d->kind!=60||!FusionUsesSource41Zombie(60))return false;
    if(!HostPlaying(z)||z->mBoard->mTimeStopCounter>0)return true;
    auto* b=z->mBoard;auto* app=z->mApp;auto& s=GetNativeContext(b)->nextZombies343[d->instanceToken];
    if(s.projectileTick60==b->mMainCounter)return true;s.projectileTick60=b->mMainCounter;
    if(!s.initialized){s.initialized=true;s.projectileHeldVx60=d->projectileVx60;s.projectileHeldVy60=d->projectileVy60;}
    // Source FixedUpdate publishes v to Rigidbody, then v += a*.02. Native's
    // existing100Hz actor pass splits that held50Hz velocity into two steps.
    if(!(b->mMainCounter%2))
    {
        s.projectileHeldVx60=d->projectileVx60;s.projectileHeldVy60=d->projectileVy60;
        d->projectileVx60+=d->projectileAx60*.02f;d->projectileVy60+=d->projectileAy60*.02f;
        d->projectileAngle60=float(-std::atan2(s.projectileHeldVy60,-s.projectileHeldVx60));
    }
    z->mPosX+=s.projectileHeldVx60*float(.01*kFusionBasePixelsX);
    z->mAltitude+=s.projectileHeldVy60*float(.01*GetNativeFusionPixelsY(b));z->mX=int(z->mPosX);z->mY=int(z->mPosY);
    float rootX=0,rootY=0,groundX=0,groundY=0;
    if(!GetNativeSourceZombie269NodePoint(z,"",rootX,rootY)||!NativeSourceGroundAnchor313(z,groundX,groundY))return true;
    if(s.projectileHeldVy60<=0&&rootY>=groundY-float(.7*GetNativeFusionPixelsY(b)))
    {
        NativeJackbox300Explosion e;e.sourceKind=60;e.ownerId=z->mNetId;e.ownerToken=d->instanceToken;e.row=z->mRow;e.fromWave=z->mFromWave;
        e.controlled=z->mMindControlled;e.renderOrder=z->mRenderOrder;e.centerX=e.shadowX=rootX;e.centerY=e.shadowY=rootY;
        if(!CanEmitNativeSourceZombieExplosion343(b,e)||!CanRetireNativeSourceZombie313(z,2))return true;
        const auto uid=b->mZombies.DataArrayGetID(z);const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
        EmitNativeSourceZombieExplosion343(b,e);
        if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)&&GetNativeContext(b)->epoch==epoch)
            if(auto* live=b->mZombies.DataArrayTryToGet(uid);live&&!live->mDead)RetireNativeSourceZombie313(live,2);
        return true;
    }
    // Source base bounds retire the real actor, never replace it with a bullet.
    const float sx=float((rootX-b->GetCellCenterX(0,z->mRow))/kFusionBasePixelsX-4.8);
    if(sx< -10||sx>1.35f*(b->GetColumnCount()-1)-4.8f+4)RetireNativeSourceZombie313(z,2);
    return true;
}
bool EmitNativeSpecialZombie269VehicleFx(Zombie* zombie,uint16_t kind,float x,float y)
{
    if(!IsNativeSpecialZombie269Vehicle(zombie)||(kind!=34&&kind!=35&&kind!=36)||
       !HostPlaying(zombie))return false;
    return SpawnNativeSourceEffect269(zombie->mBoard,kind,x,y,zombie->mRenderOrder+1,true)!=nullptr;
}
bool GetNativeSpecialZombie269PlantTraits(const Plant* plant,bool& caltrop,bool& nut,int& level)
{
    const auto* data=GetNativePlantData(plant);
    return data&&TryGetSpecialZombie269SourcePlantTraits(data->kind,caltrop,nut,level);
}
void RefreshNativeSpecialZombie269PaperArmor(Zombie* zombie)
{
    auto* data=GetNativeSourceZombieData(zombie);
    if(!data||!SpecialZombie269PaperKind(data->kind)||!HostPlaying(zombie)||
        zombie->mShieldHealth<=0||zombie->mShieldMaxHealth<=0)return;
    const int hp=zombie->mShieldHealth,maximum=zombie->mShieldMaxHealth;
    if((data->kind==81||data->kind==82)&&FusionUsesSource41Zombie(data->kind))
    {const float h=float(hp),m=float(maximum);data->sourcePaperShieldStage41=h>(m+m)/3.f?0:h>m/3.f?1:2;return;}
    if(data->kind==5)
    {
        int sprite=-1;uint8_t stage=data->firstArmorStage;
        if(TryGetFusionNightZombie281ArmorStage(5,hp,maximum,stage,stage,sprite))data->firstArmorStage=stage;
        return;
    }
    if(hp<int(int64_t(maximum)*2/3)&&data->firstArmorStage<1)data->firstArmorStage=1;
    if(hp<maximum/3&&data->firstArmorStage<2)data->firstArmorStage=2;
}
Zombie* SpawnNativeSourceZombie(Board* board,uint16_t kind,int row,int fromWave,int preset)
{
    NativeSourceZombieSpawnRequest request;request.kind=kind;request.row=row;request.fromWave=fromWave;request.sourcePreset=preset;
    return SpawnNativeSourceZombie(board,request);
}
Zombie* TrySpawnNativeAdventureWaveVariant(Board* board, int nativeType, int row, int wave, bool allowVehicle)
{
    if (!CurrentBoard(board) || board->mApp->NetIsClient() || !board->mApp->IsFusionAdventure() ||
        GetNativeContext(board)->validation || board->mApp->mGameScene != SCENE_PLAYING || board->mPaused ||
        board->mTutorialState != TUTORIAL_OFF || wave < 0 || wave >= board->mNumWaves ||
        !board->IsValidGridCell(0, row)) return nullptr;
    const auto terrain = board->mPlantRow[row];
    if (terrain != PLANTROW_NORMAL && terrain != PLANTROW_POOL) return nullptr;
    const bool water = terrain == PLANTROW_POOL;
    const bool vehicle = allowVehicle && board->StageHasPool() && board->IsFlagWave(wave);
    NativeSourceZombieSpawnRequest request;
    request.row = row;
    request.fromWave = wave;
    switch (nativeType)
    {
    case ZOMBIE_NORMAL: request.kind = water ? 11 : 0; break;
    case ZOMBIE_TRAFFIC_CONE: request.kind = water ? 12 : 2; break;
    case ZOMBIE_PAIL: request.kind = vehicle ? (water ? 14 : 18) : (water ? 13 : 4); break;
    case ZOMBIE_DOOR: if (water) return nullptr; request.kind = 8; break;
    case ZOMBIE_NEWSPAPER: if (water) return nullptr; request.kind = board->IsFlagWave(wave) ? 104 : 15; break;
    default: return nullptr;
    }
    auto* zombie = SpawnNativeSourceZombie(board, request);
    if (!zombie && vehicle && nativeType == ZOMBIE_PAIL)
        zombie = SpawnNativeSourceZombie(board, water ? 13 : 4, row, wave);
    if (const auto* data = GetNativeSourceZombieData(zombie))
        LawnNet::NetTrace("Fusion Adventure wave variant wave=%d row=%d native=%d kind=%u vehicleAllowed=%d vehicle=%d id=%u",
            wave,row,nativeType,data->kind,vehicle?1:0,(data->kind==14||data->kind==18)?1:0,zombie->mNetId);
    return zombie;
}

bool CanSpawnNativeSourceZombie(Board* board,const NativeSourceZombieSpawnRequest& request)
{
    const auto kind=request.kind;const int row=request.row,fromWave=request.fromWave,preset=request.sourcePreset;
    const bool sourceFriendly41=request.friendly&&FusionUsesSource41Zombie(kind);
    if(FusionUsesSource41Zombie(kind)&&!NativeSourceDamage41WorldSupported(board))return false;
    // Snow data declares waterForm=Nothing. Preserve the bounded dry/roof
    // carrier route; source/model/PS/part capability activation is Root-owned.
    if(IsFusionSnowZombie41Kind(kind)&&(!FusionUsesSource41Zombie(kind)||!CurrentBoard(board)||
        row<0||row>=GetNativeFusionRowCount(board)||board->mPlantRow[row]==PLANTROW_POOL))return false;
    const bool waterFamily=FusionWaterZombie313Kind(kind),heavyFamily=NativeHeavyZombie313BKind(kind);
    const bool extendedFamily=FindFusionExtendedZombie313Profile(kind)!=nullptr;
    const bool bossFamily=FusionBoss361Kind(kind);
    const bool typed313=waterFamily||heavyFamily||extendedFamily||bossFamily;
    const auto* profile=FindFusionZombieProfile(kind);
    if (!profile || preset != kFusionZombieSourcePreset || !CurrentBoard(board) || board->mApp->NetIsClient() ||
        board->mApp->mGameScene != SCENE_PLAYING || board->mPaused || row<0 || row>=GetNativeFusionRowCount(board) ||
        fromWave<0 || !board->RowCanHaveZombies(row) || board->mZombies.mSize>=board->mZombies.mMaxSize-1||
        (request.positioned&&!std::isfinite(request.shadowX))||bool(request.parentId)!=bool(request.parentToken)||
        (request.dieWithParent&&!request.parentId)||((IsFusionSummon269Money(kind)||kind==60)&&request.friendly&&!sourceFriendly41)||
        (profile->waterOnly&&board->mPlantRow[row]!=PLANTROW_POOL&&!UseNativeSourceDirect362(board)&&!request.friendly)||
        ((kind==8||IsFusionSummon269Money(kind))&&board->mPlantRow[row]==PLANTROW_POOL&&!sourceFriendly41)) return false;
    // Actual CreateZombie.SetZombie(ignoreTerrain=false): these five have
    // no Amphibious mapping, WaterZombie or AirZombie category.234 has a
    // genuine self waterForm mapping, and the friendly factory bypasses this.
    if(FusionUsesSource41Zombie(kind)&&SourceRemaining6Kind41(kind)&&kind!=234&&!request.friendly&&board->mPlantRow[row]==PLANTROW_POOL)return false;
    if(!CanApplyNativeSourceCampaignZombieData41(board,kind,request.friendly))return false;
    if(kind==313&&!FusionUsesSource41Zombie(60))return false;
    if(FusionUsesSource41Zombie(kind)&&IsFusionSummon269Money(kind)&&!EnsureNativeNpc41Effect(board,11))return false;
    if(request.parentId)
    {
        auto* parent=board->mPlants.DataArrayTryToGet(request.parentToken);const auto* identity=GetNativePlantData(parent);
        if(!parent||parent->mDead||parent->mNetId!=request.parentId||!identity||identity->instanceToken!=request.parentToken)return false;
    }
    if(kind==111&&((request.withEffect&&!sourceFriendly41)||board->mPlantRow[row]==PLANTROW_POOL))
    {
        LawnNet::NetTrace("Fusion source111 spawn bounded refusal row=%d effect=%d reason=onlyGroundWithEffectFalseAdmitted",row,request.withEffect?1:0);
        return false;
    }
    if(FusionRandomZombie360Kind(kind))
    {
        const uint16_t one[]={kind};FusionSourceDeathBudget319 peak;std::string error;
        if(!IsNativeSourceWorld313(board)||(!FusionUsesSource41Zombie(kind)&&board->mPlantRow[row]==PLANTROW_POOL)||
           !EnsureNativeRandom360Resources(board,kind,&error)||!GetNativeSourceZombieBirthBudget319(board,one,peak,&error)||
           !CanAllocateNativeSourceBudget319(board,peak,&error))return false;
    }
    if(waterFamily)
    {
        std::string error;
        if(!CanSpawnNativeWaterZombie313(board,kind,row,request.friendly,&error))
        {LawnNet::NetTrace("Fusion Water313 spawn gated kind=%u row=%d reason=%s",kind,row,error.c_str());return false;}
        // Controlled dry-row creation is an admitted no-effect constructor;
        // effectful MC uses the initialized live actor's source transaction.
        if(!sourceFriendly41&&request.friendly&&request.withEffect&&FusionWaterZombie313SourceInWater(kind)&&board->mPlantRow[row]!=PLANTROW_POOL)return false;
    }
    if(heavyFamily)
    {
        std::string error;
        if((board->mPlantRow[row]==PLANTROW_POOL&&!(FusionUsesSource41Zombie(kind)&&FusionBungeeShared41Kind(kind))&&!(sourceFriendly41&&kind==223))||!CanSpawnNativeHeavyZombie313B(board,kind,&error))
        {LawnNet::NetTrace("Fusion Heavy313 spawn gated kind=%u row=%d reason=%s",kind,row,error.c_str());return false;}
    }
    if((FusionDriver363Kind(kind)&&board->mPlantRow[row]==PLANTROW_POOL)||(kind==222&&request.friendly))return false;
    if(extendedFamily)
    {
        std::string error;
        if(!CanSpawnNativeExtendedZombie313(board,kind,&error))
        {LawnNet::NetTrace("Fusion Extended313 spawn gated kind=%u row=%d reason=%s",kind,row,error.c_str());return false;}
    }
    if(bossFamily){std::string why;if(!CanSpawnNativeBoss361Actor(board,kind,&why))return false;}
    if(FusionJackbox300Kind(kind))
    {
        std::string error;
        if(!CanSpawnNativeJackbox309(board,kind,&error))
        {LawnNet::NetTrace("Fusion Jackbox309 spawn gated kind=%u row=%d reason=%s",kind,row,error.c_str());return false;}
    }
    if(FusionJacksonFamily367Kind(kind))
    {
        std::string error;
        if(!CanSpawnNativeJackson291(board,kind,&error))
        {LawnNet::NetTrace("Fusion Jackson291 spawn gated row=%d reason=%s",row,error.c_str());return false;}
    }
    if((kind==5||kind==9||FusionJacksonFamily367Kind(kind)||kind==109||kind==18||FusionSourceDriverA41Kind(kind)||kind==211||FusionJackbox300Kind(kind))&&!NativeSourceDryRow353(board,row))return false;
    if(kind==5||kind==9||((kind==242||SourceGatlingPaper41Kind(kind))&&FusionUsesSource41Zombie(kind)))
    {
        std::string error;
        if(!CanSpawnNativeGrassZombie284(board,kind,&error))
        {LawnNet::NetTrace("Fusion source284 spawn gated kind=%u row=%d reason=%s",kind,row,error.c_str());return false;}
    }
    if(FindFusionDayZombie273Profile(kind))
    {
        // These are the bounded ground families. A copied profile does not
        // authorize a spawn, a new terrain or an incomplete transitive child.
        std::string error;
        if(board->mPlantRow[row]==PLANTROW_POOL||!CanSpawnNativeDayZombie273(board,kind,&error))
        {LawnNet::NetTrace("Fusion Day273 spawn gated kind=%u row=%d reason=%s",kind,row,error.c_str());return false;}
    }
    if((FusionSubmarine343Kind(kind)||FusionSourceDriverA41Kind(kind)||kind==18)&&!EnsureNativeSourceEffect269(board,FusionSubmarineA41Kind(kind)?34:FusionSubmarine343Kind(kind)?35:36))return false;
    std::string resourceError;
    if(kind==1&&!EnsureNativeFlag41Resources(board,&resourceError))return false;
    if (!EnsureNativeSourceZombieVisuals(board,kind,&resourceError))
    {
        LawnNet::NetTrace("Fusion source Zombie resource rejected kind=%u reason=%s",kind,resourceError.c_str());
        return false;
    }
    const int nativeCarrier=GetNativeSourceZombieCarrier(kind);
    if(typed313||kind==1||kind==200||kind==211||FusionSubmarineA41Kind(kind)||FusionSourceDriverA41Kind(kind))
    {
        FusionSourceDeathBudget319 peak;const uint16_t batch[]={kind};
        if(!GetNativeSourceZombieBirthBudget319(board,batch,peak,&resourceError))return false;
        if(typed313&&request.friendly&&request.withEffect&&!sourceFriendly41)
        {
            FusionSourceDeathBudget319 mc,combined;
            if(!NativeZombie313MindControlAllowed(kind,0,0)||!PrepareNativeSourceMindControl313(board,mc,&resourceError)||
               !AddFusionSourceDeathBudget319(peak,mc,combined))return false;
            peak=combined;
        }
        if(!CanAllocateNativeSourceBudget319(board,peak,&resourceError))
        {LawnNet::NetTrace("Fusion Source313 allocation deferred kind=%u reason=%s",kind,resourceError.c_str());return false;}
    }
    else if(IsNativeSourceWorld313(board)&&
        (nativeCarrier==ZOMBIE_NORMAL||nativeCarrier==ZOMBIE_TRAFFIC_CONE||nativeCarrier==ZOMBIE_PAIL||
         nativeCarrier==ZOMBIE_DOOR||nativeCarrier==ZOMBIE_POLEVAULTER||nativeCarrier==ZOMBIE_NEWSPAPER||nativeCarrier==ZOMBIE_FOOTBALL))
    {
        // Includes transitive births such as SilverDoll23 -> ordinary Cone2.
        // Source metadata is attached after the native initializer, so every
        // covered factory must guard its peak before that initializer can run.
        const uint16_t batch[]={kind};
        if(!CanAllocateNativeSourceDayBatch274(board,batch,&resourceError))
        {LawnNet::NetTrace("Fusion source Day allocation deferred kind=%u reason=%s",kind,resourceError.c_str());return false;}
    }
    if(sourceFriendly41&&request.withEffect)
    {
        // Actual constructor effect is cosmetic: no existing-victim MC,
        // DropItem, status policy, count retirement or additional loot Coin.
        FusionSourceDeathBudget319 birth,effect,combined;const uint16_t one[]={kind};
        effect.reanimations=1;
        if(!LawnNet::NetSourceSound284Ready(board->mApp,62)||!LawnNet::NetSourceSound284Ready(board->mApp,63)||
            !EnsureNativeSourceAnimatedEffect313(board,20,&resourceError)||
            !GetNativeSourceZombieBirthBudget319(board,one,birth,&resourceError)||
            !AddFusionSourceDeathBudget319(birth,effect,combined)||!CanAllocateNativeSourceBudget319(board,combined,&resourceError))return false;
    }
    return true;
}
Zombie* SpawnNativeSourceZombie(Board* board,const NativeSourceZombieSpawnRequest& request)
{
    if(!CanSpawnNativeSourceZombie(board,request))return nullptr;
    const auto kind=request.kind;const int row=request.row,fromWave=request.fromWave,preset=request.sourcePreset;
    const bool sourceFriendly41=request.friendly&&FusionUsesSource41Zombie(kind);
    const bool waterFamily=FusionWaterZombie313Kind(kind),heavyFamily=NativeHeavyZombie313BKind(kind);
    const bool extendedFamily=FindFusionExtendedZombie313Profile(kind)!=nullptr,bossFamily=FusionBoss361Kind(kind);
    const bool typed313=waterFamily||heavyFamily||extendedFamily||bossFamily;
    const auto* profile=FindFusionZombieProfile(kind);
    FusionZombieSpawn spawn;
    if (!TryPrepareFusionZombieSpawn(kind,preset,RandRangeFloat(kFusionZombieMinimumOriginSpeed,
        kFusionZombieMaximumOriginSpeed),spawn)) return nullptr;
    Zombie* zombie=nullptr;
    {
        // Source packages provide their complete character artwork. Native
        // roster avatars would be invisible extra allocations on this carrier.
        SourceBirthScope birth(board);
        zombie=board->AddZombieInRow(static_cast<ZombieType>(GetNativeSourceZombieCarrier(kind)),row,fromWave);
    }
    if (!zombie) return nullptr;
    if(sourceFriendly41)
    {
        // CreateZombie.GetZombieData458C50(...,true) applies the source data
        // asset and bypasses hostile BoardData/level multipliers. This is a
        // constructor; MC of an existing actor keeps its acquired health.
        zombie->SetMindControlled(true);
        if(!typed313||kind==223){zombie->mInPool=false;zombie->mZombieHeight=HEIGHT_ZOMBIE_NORMAL;}
        zombie->mBodyHealth=zombie->mBodyMaxHealth=spawn.maxHealth;
        zombie->mHelmHealth=zombie->mHelmMaxHealth=spawn.firstArmor;
        zombie->mShieldHealth=zombie->mShieldMaxHealth=spawn.secondArmor;
    }
    // Typed source factories need stable identities offline as well: source
    // targets and standalone loss events outlive the raw native allocation.
    if(!zombie->mNetId)zombie->mNetId=board->NetAllocId();
    if(!zombie->mNetId){zombie->DieNoLoot();return nullptr;}
    if(!sourceFriendly41&&kind!=0&&kind!=2)
    {
        // Allocation already applied native co-op/endless health scaling.
        // Zamboni's base body is1350; dividing every carrier by270 would
        // multiply both source vehicles byfive before their first Update.
        // The real Pole carrier initializes at500; only Normal/Cone/other
        // admitted body aliases initialize at270. Never scale its720 by500/270.
        const float carrierHealth=zombie->mZombieType==ZOMBIE_BOSS?float(zombie->mBodyMaxHealth):zombie->mZombieType==ZOMBIE_ZAMBONI?1350.f:
            zombie->mZombieType==ZOMBIE_POLEVAULTER?500.f:270.f;
        const float scale=float(zombie->mBodyMaxHealth)/carrierHealth;
        zombie->mBodyHealth=zombie->mBodyMaxHealth=int(spawn.maxHealth*scale);
        zombie->mHelmHealth=zombie->mHelmMaxHealth=int(spawn.firstArmor*scale);
        zombie->mShieldHealth=zombie->mShieldMaxHealth=int(spawn.secondArmor*scale);
    }
    // Normal carriers have no native helmet by default; source armor still
    // needs the existing TakeHelmDamage path before body subtraction.
    if(kind==258&&FusionUsesSource41Zombie(258)&&!NativeSourceDamage41WorldSupported(board)){zombie->DieNoLoot();return nullptr;}
    if(FusionSourcePickaxe41Kind(kind))zombie->mHelmType=HELMTYPE_TRAFFIC_CONE;
    if(FusionSourceIceZombie41Kind(kind))zombie->mHelmType=HELMTYPE_WALLNUT;
    if(FusionSourceBlackFootball41Kind(kind))zombie->mHelmType=HELMTYPE_FOOTBALL;
    if((kind==91||kind==79)&&FusionUsesSource41Zombie(kind))zombie->mHelmType=HELMTYPE_FOOTBALL;
    if(kind==87&&FusionUsesSource41Zombie(kind))zombie->mHelmType=HELMTYPE_TRAFFIC_CONE;
    if(kind==82&&FusionUsesSource41Zombie(kind))zombie->mHelmType=HELMTYPE_BUCKET;
    if(kind==78&&FusionUsesSource41Zombie(78))zombie->mHelmType=HELMTYPE_FOOTBALL;
    if(FusionDayZombie273RollingFlag41(kind))zombie->mHelmType=HELMTYPE_FOOTBALL;
    if(kind==80&&FusionUsesSource41Zombie(kind))zombie->mHelmType=HELMTYPE_WALLNUT;
    if(kind==106)zombie->mHelmType=HELMTYPE_BUCKET;
    if(kind==103||kind==107||FusionSourceNutExtra41Kind(kind)||(IsFusionSnowZombie41Kind(kind)&&profile->firstArmor))zombie->mHelmType=HELMTYPE_WALLNUT;
    if(FusionRandomZombie360Kind(kind))zombie->mHelmType=HELMTYPE_TRAFFIC_CONE;
    if(kind==30)zombie->mHelmType=HELMTYPE_TRAFFIC_CONE; // Covered armor damage path; all artwork/callbacks remain source.
    if(typed313&&profile->firstArmor)zombie->mHelmType=HELMTYPE_BUCKET;
    if(typed313&&profile->secondArmor)zombie->mShieldType=FusionLadder313BKind(kind)?SHIELDTYPE_LADDER:SHIELDTYPE_DOOR;
    NativeSourceZombieData data;
    data.kind=kind; data.instanceToken=board->mZombies.DataArrayGetID(zombie);
    data.collisionLayer41=request.friendly?MiasmaSourceLayer41::Plant:MiasmaSourceLayer41::Zombie;
    if(sourceFriendly41)data.sourceLevel41=1;
    data.originSpeed=spawn.originSpeed;
    if(kind==58&&FusionUsesSource41Zombie(kind))data.firstArmorStage=uint8_t(RandRangeInt(0,2)*3);
    data.sourceParentId=request.parentId;data.sourceParentToken=request.parentToken;data.dieWithParent=request.dieWithParent;
    // Source friendly constructors already applied raw GetZombieData(true).
    // Enemy/legacy actors retain AddZombieInRow co-op/endless scaling.
    data.health=static_cast<float>(zombie->mBodyHealth);
    if(!ApplyNativeSourceCampaignZombieData41(board,zombie,request.friendly,data)){zombie->DieNoLoot();return nullptr;}
    if (!AttachNativeSourceZombieData(board,zombie,data))
    { zombie->DieNoLoot(); return nullptr; }
    if(!InitializeNativeSource41ArmorFacts(zombie)||!InitializeNativeSource41DamageFacts(zombie)){zombie->DieNoLoot();return nullptr;}
    NativeSourceZombieInitialization313 sourceInitialization(zombie);
    if(kind==314&&FusionUsesSource41Zombie(314))
    {auto& timer=GetNativeContext(board)->nextZombies343[data.instanceToken];timer={};timer.initialized=true;timer.attributeCountdown=.3f;}
    if(kind==78&&FusionUsesSource41Zombie(78))
    {auto& timer=GetNativeContext(board)->nextZombies343[data.instanceToken];timer={};timer.initialized=true;timer.attributeCountdown=15.f;}
    if(kind==65&&FusionUsesSource41Zombie(65))
    {auto& timer=GetNativeContext(board)->nextZombies343[data.instanceToken];timer={};timer.initialized=true;timer.attributeCountdown=15.f;}
    if(FusionSourceTimedBlast41Kind(kind))
    {
        auto& timer=GetNativeContext(board)->nextZombies343[data.instanceToken];timer={};timer.initialized=true;
        if(kind==74){(void)RandRangeFloat(13.22f,22.68f);timer.attributeCountdown=RandRangeFloat(4.4f,7.54f);}
        else {const bool quick=RandRangeInt(0,99)<5;timer.attributeCountdown=RandRangeFloat(quick?4.4f:13.22f,quick?7.54f:22.68f);}
    }
    // Actual BlackElephant Start/DieEvent only mutate the leader set under
    // TravelDebuff30/31. This finite profile binds both false; never synthesize
    // their clone/status43 or leader100 mechanics in a different world.
    if(FusionDrownCatapultA41Kind(kind)&&!NativeSourceDamage41WorldSupported(board)){zombie->DieNoLoot();return nullptr;}
    if(kind==254&&!NativeSourceDamage41WorldSupported(board)){zombie->DieNoLoot();return nullptr;}
    if((kind==304||kind==305)&&FusionUsesSource41Zombie(kind))
    {auto& state=GetNativeContext(board)->nextZombies343[data.instanceToken];state={};state.initialized=true;state.attributeCountdown=3.f;}
    if(kind==1&&!InitializeNativeFlag41(zombie))return nullptr;
    if(board->StageHasRoof())
    {
        if(request.positioned)
        {
            float x=0,y=0;if(!zombie->GetShadowCenter(x,y))return nullptr;
            zombie->mPosX+=request.shadowX-x;zombie->mX=int(zombie->mPosX);
        }
        if(!ReconcileNativeRoofZombie350(zombie))return nullptr;
    }
    if(FindSpecialZombie269Profile(kind))
    {
        if(!InitializeNativeSpecialZombie269(zombie)||
           ((kind==104||kind==242||SourceGatlingPaper41Kind(kind))&&!InitializeNativeSpecialZombie269PaperAddon(zombie)))
        {zombie->DieNoLoot();return nullptr;}
    }
    if(FindFusionDayZombie273Profile(kind)&&!InitializeNativeDayZombie273(zombie))
    {zombie->DieNoLoot();return nullptr;}
    if(request.positioned&&!typed313)
    {
        float x=0,y=0;if(!zombie->GetShadowCenter(x,y)){zombie->DieNoLoot();return nullptr;}
        zombie->mPosX+=request.shadowX-x;zombie->mX=int(zombie->mPosX);
        if(sourceFriendly41){zombie->mInPool=false;zombie->mZombieHeight=HEIGHT_ZOMBIE_NORMAL;}
        else if(FusionSubmarine343Kind(kind)){zombie->mInPool=board->mPlantRow[row]==PLANTROW_POOL;zombie->mZombieHeight=HEIGHT_ZOMBIE_NORMAL;}
        else {zombie->CheckForPool();zombie->CompletePoolEntry();}
        if(profile->waterOnly&&!zombie->mInPool&&!UseNativeSourceDirect362(board)&&!request.friendly){zombie->DieNoLoot();return nullptr;}
    }
    if(request.friendly&&!sourceFriendly41&&(!typed313||!request.withEffect))
    {if(request.withEffect)zombie->StartMindControlled();else{zombie->SetMindControlled(true);zombie->mLastPortalX=-1;}}
    if(typed313&&request.positioned)
    {
        float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(zombie,"Shadow",x,y)){LawnNet::NetTrace("Fusion source factory initialization rejected kind=%u stage=position-shadow",kind);return nullptr;}
        zombie->mPosX+=request.shadowX-x;zombie->mX=int(zombie->mPosX);
    }
    if(!ReconcileNativeRoofZombie350(zombie))return nullptr;
    if(bossFamily&&!InitializeNativeBoss361Actor(zombie))return nullptr;
    if(waterFamily&&!InitializeNativeWaterZombie313Actor(zombie))return nullptr;
    if(heavyFamily&&!InitializeNativeHeavyZombie313BActor(zombie))return nullptr;
    if(extendedFamily&&!InitializeNativeExtendedZombie313Bridge(zombie)){LawnNet::NetTrace("Fusion source factory initialization rejected kind=%u stage=extended-init",kind);return nullptr;}
    if(typed313&&request.friendly&&request.withEffect&&!sourceFriendly41)
    {
        auto* app=board->mApp;zombie->StartMindControlled();
        if(app->mBoard!=board||board->mZombies.DataArrayTryToGet(data.instanceToken)!=zombie||
           zombie->mDead||!zombie->mMindControlled)return nullptr;
    }
    if(FusionJackbox300Kind(kind)&&!InitializeNativeJackbox309(zombie))
    {zombie->DieNoLoot();return nullptr;}
    if(FusionJacksonFamily367Kind(kind)&&!InitializeNativeJackson291(zombie))
    {zombie->DieNoLoot();return nullptr;}
    if(sourceFriendly41)
    {
        if(!SetNativeSourceFacing41(zombie,true)){zombie->DieNoLoot();return nullptr;}
        zombie->mLastPortalX=-1;
        if(request.withEffect)
        {
            float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(zombie,"Shadow",x,y)){zombie->DieNoLoot();return nullptr;}
            LawnNet::NetPlaySourceSound284(board->mApp,62,.5f,1.f);LawnNet::NetPlaySourceSound284(board->mApp,63,.5f,1.f);
            if(!PlayNativeSourceAnimatedEffect313(zombie,20,x,y-1.5f*float(GetNativeFusionPixelsY(board)))){zombie->DieNoLoot();return nullptr;}
        }
    }
    if(!typed313){if(profile->nativeLocomotion)zombie->StartWalkAnim(0);else StartNativeSourceZombieWalk(zombie,0);}
    if(extendedFamily&&!CommitNativeExtended347Factory(zombie)){LawnNet::NetTrace("Fusion source factory initialization rejected kind=%u stage=family-commit",kind);return nullptr;}
    sourceInitialization.Commit();
    RegisterNativeSourceAdventureEnemy273(zombie);
    LawnNet::NetTrace("Fusion source Zombie spawn id=%u token=%u kind=%u preset=%d speed=%.9g body=%d max=%d helm=%d walk2=%d tick=%d",
        zombie->mNetId,data.instanceToken,kind,preset,data.originSpeed,zombie->mBodyHealth,zombie->mBodyMaxHealth,
        zombie->mHelmHealth,spawn.walk2?1:0,board->mMainCounter);
    if(kind!=0&&kind!=2)LawnNet::NetTrace("Fusion Summon269 controller id=%u kind=%u locomotion=%s sourceRootCurveParity=%s",zombie->mNetId,kind,IsFusionSummon269Money(kind)?"source-stationary":profile->nativeLocomotion?"native":"source-root",IsFusionSummon269Money(kind)?"no-root-curve":profile->nativeLocomotion?"NotClaimed":"shared-controller");
    return zombie;
}

bool UpdateNativeHypnoPickaxe75Progress41(Zombie*z)
{
 auto*d=GetNativeSourceZombieData(z);const auto*actor=GetNativeExtendedZombie313(z);if(!d||d->kind!=75||!HostPlaying(z)||!actor||actor->uniqueType!=3)return false;
 auto&progress=GetNativeContext(z->mBoard)->nextZombies343[d->instanceToken];if(progress.pickaxeTick41==z->mBoard->mMainCounter)return true;progress.pickaxeTick41=z->mBoard->mMainCounter;
 auto*p=LockedPlant(z,*d);const auto*pd=GetNativePlantData(p);if(!p||!pd)return true;uint32_t tags=0;if(!TryGetNativeSourcePlantTags41(p,tags))return false;
 const bool nut=(tags&Source41Generated::Tag41_nutPlant)!=0;const float next=pd->kind==308?0:progress.pickaxeCharge41+5.f; // source digSpeed10 *50 *dt.01
 if(nut&&next<=p->mPlantHealth){progress.pickaxeCharge41=next;return true;}
 auto*b=z->mBoard;auto*app=z->mApp;const auto owner=b->mZombies.DataArrayGetID(z),ownerToken=d->instanceToken;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const int row=p->mRow;float x=0,y=0;constexpr uint16_t kinds[]={104,114,102,118,109};
 if(!nut){if(!GetNativeBasePlantGroundAnchor(p,x,y))return false;FusionSourceDeathBudget319 peak;
  for(auto kind:kinds){FusionSourceDeathBudget319 one;if(!GetNativeSourceZombieBirthBudget319(b,std::span(&kind,1),one))return false;
#define HP75_MAX(field) peak.field=(std::max)(peak.field,one.field)
   HP75_MAX(zombies);HP75_MAX(projectiles);HP75_MAX(reanimations);HP75_MAX(attachments);HP75_MAX(coins);HP75_MAX(droppedCards);HP75_MAX(particleSystems);HP75_MAX(emitters);
#undef HP75_MAX
  }if(!CanAllocateNativeSourceBudget319(b,peak))return false;}
 progress.pickaxeCharge41=next;p->Die(0);
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 z=b->mZombies.DataArrayTryToGet(owner);d=GetNativeSourceZombieData(z);if(z&&!z->mDead&&d&&d->instanceToken==ownerToken)ClearTarget(z,*d);
 if(!nut){NativeSourceZombieSpawnRequest request;request.kind=kinds[RandRangeInt(0,4)];request.row=row;request.positioned=true;request.shadowX=x;request.friendly=true;return SpawnNativeSourceZombie(b,request)!=nullptr;}
 return true;
}

bool RetireAndEmitNativeHypnoFireRow41(Zombie*z)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||(d->kind!=74&&d->kind!=75)||!HostPlaying(z)||d->beforeDying)return false;if(z->mMindControlled)return true;
 auto*b=z->mBoard;auto*app=z->mApp;const int row=z->mRow;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 std::vector<uint32_t> birthOrder;if(!GetNativeSourceZombieBirthOrder313(b,birthOrder))return false;struct Target{uint32_t uid,token;uint16_t id;};std::vector<Target>victims;
 for(auto uid:birthOrder){auto*q=b->mZombies.DataArrayTryToGet(uid);const auto*qd=GetNativeSourceZombieData(q);if(!q||q->mDead||!qd||!q->mMindControlled||q->mRow!=row)continue;if(!CanApplyNativeSourceCharred315(q,1800,nullptr,-1))return false;victims.push_back({uid,qd->instanceToken,q->mNetId});}
 if(!CanRetireNativeSourceZombie313(z,2))return false;if(d->kind==74)GetNativeContext(b)->nextZombies343[d->instanceToken].deathConsumed=true;
 if(!RetireNativeSourceZombie313(z,2))return false;
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 b->DoFwoosh(row);LawnNet::NetBroadcastFwoosh(app,row);
 for(auto i=victims.rbegin();i!=victims.rend();++i){if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;auto*q=b->mZombies.DataArrayTryToGet(i->uid);const auto*qd=GetNativeSourceZombieData(q);if(q&&!q->mDead&&q->mNetId==i->id&&qd&&qd->instanceToken==i->token&&!ApplyNativeSourceCharred315(q,1800,-1))return false;}
 return true;
}

bool UpdateNativeSourceZombieHealth(Zombie* zombie)
{
    if (!IsNativeSourceZombie(zombie) || !HostPlaying(zombie) || zombie->IsDeadOrDying()) return false;
    if(!PrepareNativeSword244BeforeHealth41(zombie)){if(auto*s=EditNativeExtendedZombie313(zombie))s->failed=true;return true;}
    if(const auto*d=GetNativeSourceZombieData(zombie);d&&(d->kind==229||d->kind==231)&&FusionUsesSource41Zombie(d->kind))return false; // Actual Zombie.Update checks HP after the attribute-heal timer; own owner does that tail.
    if(UpdateNativeDayZombie273PendingHeadLoss(zombie))return true;
    auto* data=GetNativeSourceZombieData(zombie);
    // UpdateGameObjects runs before Board::UpdateGame increments mMainCounter.
    // This persistent global phase survives actor births and gameplay pauses.
    const int64_t nativeTick=zombie->mBoard->mMainCounter;
    FusionZombieHealthStep step;
    if (!TryStepFusionZombieHealth(data->kind,data->health,zombie->mBodyMaxHealth,data->beforeDying,
        nativeTick,nativeTick+1,step)) return false;
    data->health=step.health;
    if (step.deathDue)
    {
        if(data->kind==60&&FusionUsesSource41Zombie(60)){RetireNativeSourceZombie313(zombie,2);return true;}
        if(IsNativeSpecialZombie269Vehicle(zombie))
        {DieNativeSpecialZombie269Vehicle(zombie,EmitNativeSpecialZombie269VehicleFx);return true;}
        ClearTarget(zombie,*data);
        zombie->mBodyHealth=0;
        if(IsFusionSummon269Money(data->kind)){NativeSummon269MoneyDied(zombie);zombie->DieNoLoot();return true;}
        // Explicit native death/loot adaptation; source drop table is not enabled.
        auto* board=zombie->mBoard;auto* app=zombie->mApp;
        const auto uid=board->mZombies.DataArrayGetID(zombie);const auto id=zombie->mNetId;
        const auto kind=data->kind;const float health=data->health;const int tick=board->mMainCounter;
        zombie->PlayDeathAnim(0U);
        // Source30's real death callback can recursively retire this exact
        // actor before PlayDeathAnim returns. Never use the old pointer/token.
        if(app->mBoard==board)
            if(auto* live=board->mZombies.DataArrayTryToGet(uid);live&&!live->mDead&&!NativeSourceHorseRiderDefersBase41(live))live->DropLoot();
        LawnNet::NetTrace("Fusion source Zombie death id=%u kind=%u health=%.9g tick=%d",
            id,kind,health,tick);
        return true;
    }
    if(IsFusionSummon269Money(data->kind))
    {
        if(FusionUsesSource41Zombie(data->kind))
        {
            // Money.Update6A9DA0 calls base Update first, then latches at>15.
            // FixedUpdate owns integer bleed on subsequent global50Hz callbacks.
            // ZombieAge is the actual HOST native age; ghosts never run this.
            if(float(zombie->mZombieAge)*.01f>15.f)data->beforeDying=true;
        }
        else TryStepFusionMoney269Health(data->kind,data->health,zombie->mBodyMaxHealth,float(zombie->mZombieAge)*.01f,.01f,data->health);
    }
    if((data->kind==304||data->kind==305)&&FusionUsesSource41Zombie(data->kind))
    {
        // Actual BlackFootball_b.AttributeEvent676400: Recover5percent first
        // max only while the referenced first-armor object still exists.
        auto& state=GetNativeContext(zombie->mBoard)->nextZombies343[data->instanceToken];
        if(state.initialized&&state.attributeTick!=zombie->mBoard->mMainCounter)
        {
            state.attributeTick=zombie->mBoard->mMainCounter;
            if(state.attributeCountdown>0)
            {
                state.attributeCountdown-=.01f;
                if(state.attributeCountdown<=0)
                {
                    state.attributeCountdown=0;
                    if(NativeSource41ZombieHasFirstArmor(zombie))
                    {
                        const int gain=int(float(zombie->mHelmMaxHealth)*.05f);
                        zombie->mHelmHealth=int((std::min)(int64_t(zombie->mHelmMaxHealth),int64_t(zombie->mHelmHealth)+gain));
                        const float h=float(zombie->mHelmHealth),m=float(zombie->mHelmMaxHealth);
                        data->firstArmorStage=h>(m+m)/3.f?0:h>m/3.f?1:2;
                        state.attributeCountdown=3.f;
                    }
                }
            }
        }
    }
    if(data->kind==78&&FusionUsesSource41Zombie(78))
    {
        auto& timer=GetNativeContext(zombie->mBoard)->nextZombies343[data->instanceToken];
        if(timer.initialized&&timer.attributeTick!=zombie->mBoard->mMainCounter)
        {
            timer.attributeTick=zombie->mBoard->mMainCounter;
            if(timer.attributeCountdown>0)timer.attributeCountdown-=.01f;
            if(timer.attributeCountdown<=0)
            {const uint16_t child=NativeSource41ZombieHasFirstArmor(zombie)?79:9;ConvertNativeSourceWhite78(zombie,child);return true;}
        }
    }
    if(data->kind==65&&FusionUsesSource41Zombie(65)&&!zombie->mMindControlled)
    {
        auto& timer=GetNativeContext(zombie->mBoard)->nextZombies343[data->instanceToken];
        if(timer.initialized&&!timer.deathConsumed&&timer.attributeTick!=zombie->mBoard->mMainCounter)
        {
            timer.attributeTick=zombie->mBoard->mMainCounter;
            if(timer.attributeCountdown>0)timer.attributeCountdown-=.01f;
            if(timer.attributeCountdown<=0)
            {
                float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(zombie,"Shadow",x,y)||!CanSpawnNativeJackson291(zombie->mBoard,64)||!CanRetireNativeSourceZombie313(zombie,2))return false;
                auto* app=zombie->mApp;auto* board=zombie->mBoard;const auto uid=board->mZombies.DataArrayGetID(zombie);
                const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
                const float health=data->health;NativeSourceZombieSpawnRequest q;q.kind=64;q.row=zombie->mRow;q.fromWave=zombie->mFromWave;
                q.positioned=true;q.shadowX=x;q.withEffect=false;
                auto* child=SpawnNativeSourceZombie(board,q);if(!child)return false;
                if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
                auto* cd=GetNativeSourceZombieData(child);if(!cd)return false;
                child->mBodyMaxHealth=int(health);cd->health=health;child->mBodyHealth=NativeSourceZombieLivenessHealth(health);
                auto* live=board->mZombies.DataArrayTryToGet(uid);if(!live||live->mDead)return true;
                GetNativeContext(board)->nextZombies343[uid].deathConsumed=true;
                NativeSummon269MoneyDied(live);RetireNativeSourceZombie313(live,2);return true;
            }
        }
    }
    if(FusionSourceTimedBlast41Kind(data->kind))
    {
        auto& timer=GetNativeContext(zombie->mBoard)->nextZombies343[data->instanceToken];
        if(timer.initialized&&!timer.deathConsumed&&timer.attributeTick!=zombie->mBoard->mMainCounter)
        {
            timer.attributeTick=zombie->mBoard->mMainCounter;
            if(timer.attributeCountdown>0)
            {
                timer.attributeCountdown-=.01f;
                if(timer.attributeCountdown<=0&&!data->beforeDying&&(data->kind!=74||!zombie->mMindControlled))
                {
                    auto* b=zombie->mBoard;auto* app=zombie->mApp;const int row=zombie->mRow;const auto kind=data->kind;
                    if(kind==74)return RetireAndEmitNativeHypnoFireRow41(zombie);
                    const bool friendly=zombie->mMindControlled;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
                    float x=0,y=0;std::vector<std::pair<uint32_t,uint16_t>> hypno;
                    if(kind==120)
                    {if(!GetNativeSourceZombie269NodePoint(zombie,"",x,y)||!CanApplyNativeSourceSmallDoom41(b,x,y-.8f*float(GetNativeFusionPixelsY(b)),row,friendly,1800))return false;}
                    else
                    {Zombie* q=nullptr;while(b->IterateZombies(q))if(!q->mDead&&q->mMindControlled&&q->mRow==row)
                     {if(!CanApplyNativeSourceCharred315(q,1800,nullptr,-1))return false;hypno.push_back({b->mZombies.DataArrayGetID(q),q->mNetId});}}
                    if(!CanRetireNativeSourceZombie313(zombie,2))return false;timer.deathConsumed=true;
                    if(!RetireNativeSourceZombie313(zombie,2))return false;
                    if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
                    if(kind==120)ApplyNativeSourceSmallDoom41(b,x,y-.8f*float(GetNativeFusionPixelsY(b)),row,friendly,1800);
                    else
                    {
                        // Actual74 calls CreateFireLineVision487EF0 only.
                        b->DoFwoosh(row);LawnNet::NetBroadcastFwoosh(app,row);
                        for(auto i=hypno.rbegin();i!=hypno.rend();++i)
                        {if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
                         auto* q=b->mZombies.DataArrayTryToGet(i->first);if(q&&!q->mDead&&q->mNetId==i->second)ApplyNativeSourceCharred315(q,1800,-1);}
                    }
                    return true;
                }
            }
        }
    }
    zombie->mBodyHealth=NativeSourceZombieLivenessHealth(data->health);
    return false;
}

bool ApplyNativeSourceNoLimbBody41(Zombie* z,int damage)
{
 auto* d=GetNativeSourceZombieData(z);if(!d||(!FusionSourceElephant41Kind(d->kind)&&!((d->kind==98||d->kind==60)&&FusionUsesSource41Zombie(d->kind))))return false;
 if(!HostPlaying(z)||z->IsDeadOrDying()||damage<0)return true;
 float after=0;int projected=0;if(!TryApplyFusionZombieBodyDamage(d->kind,d->health,damage,after,projected))return true;
 d->health=after;z->mBodyHealth=NativeSourceZombieLivenessHealth(after);
 if(d->kind==60)return true;
 const float maximum=float(z->mBodyMaxHealth);d->firstArmorStage=after>(maximum+maximum)/3.f?0:after>maximum/3.f?1:2;
 return true; // Actual6881D0/6B8ED0 has no base head/arm/beforeDying callback.
}
bool ApplyNativeSourceZombieBodyDamage(Zombie* zombie,int damage)
{
    if (!IsNativeSourceZombie(zombie)) return false;
    if (!HostPlaying(zombie) || zombie->IsDeadOrDying()) return true;
    auto* data=GetNativeSourceZombieData(zombie);
    // Actual ElitePaper.BodyTakeDamage688ED0 is RET until Paper_angry6.
    if((data->kind==15||data->kind==242||SourceGatlingPaper41Kind(data->kind))&&FusionUsesSource41Zombie(data->kind)&&zombie->mZombiePhase!=PHASE_NEWSPAPER_MAD)return true;
    float remaining=0; int projection=0;
    if (!TryApplyFusionZombieBodyDamage(data->kind,data->health,damage,remaining,projection)) return true;
    data->health=remaining;
    if(remaining<float(zombie->mBodyMaxHealth)/3.f)data->beforeDying=true;
    if(data->kind==1&&FusionUsesSource41Zombie(1))
    {
        uint8_t dropped=data->firstArmorStage;
        if(SourceNpc41FlagDropAfterBody(remaining,zombie->mBodyMaxHealth,zombie->mHasHead,data->beforeDying,dropped,dropped))
            data->firstArmorStage=dropped;
    }
    if(data->kind==125&&FusionUsesSource41Zombie(125)&&!data->firstArmorStage&&
        remaining<float((int64_t(zombie->mBodyMaxHealth)*2)/3))
    {
        // Actual728B90: one-way script bool after base BodyTakeDamage. Store
        // the body phase in the existing canonical appearance byte; healing
        // must not multiply speed again after a later threshold crossing.
        data->originSpeed*=3.f;data->firstArmorStage=1;zombie->UpdateAnimSpeed();
        // Inherited virtual FirstArmorFall has no gameplay item for this
        // zero-armor prefab; its source particle presentation stays deferred.
    }
    zombie->mBodyHealth=NativeSourceZombieLivenessHealth(remaining);
    return true; // Existing native damage-state callbacks continue after subtraction.
}

int GetNativeSourceZombieBiteDamage(const Zombie* zombie,int nativeDamage)
{
    const auto* data=GetNativeSourceZombieData(zombie);
    const auto* profile=IsNativeSourceZombie(zombie) ? FindFusionZombieProfile(data->kind) : nullptr;
    return profile ? NativeExtended347AttackDamage(zombie,FusionUsesSource41Zombie(data->kind)?data->sourceBaseAttackDamage41:profile->biteDamage) : nativeDamage;
}

bool ApplyNativeSourceZombieDeathClock284(Zombie* zombie)
{
    if(UpdateNativeJackbox309Animation(zombie))return true;
    if(UpdateNativeJackson291Animation(zombie))return true;
    if(!IsNativeSourceZombie(zombie)||!HostPlaying(zombie)||zombie->mZombiePhase!=PHASE_ZOMBIE_DYING)return false;
    const auto* data=GetNativeSourceZombieData(zombie);auto* body=Body(zombie);
    if(!body||body->mFrameCount<=0)return false;
    float seconds=0,multiplier=0;
    if(data->kind==5||(FusionUsesSource41Zombie(data->kind)&&SpecialZombie269PaperKind(data->kind))){seconds=.8333333f;multiplier=.5f;}
    else if((data->kind==78&&FusionUsesSource41Zombie(78))||FusionDayZombie273RollingFlag41(data->kind)||data->kind==9||(data->kind==79&&FusionUsesSource41Zombie(79))||FusionSourceBlackFootball41Kind(data->kind)){seconds=1.4166666f;multiplier=1.2f;}
    else if((data->kind==98||data->kind==258)&&FusionUsesSource41Zombie(data->kind)){seconds=data->kind==98?.33333334f:1.5833334f;multiplier=1.f;}
    else if(data->kind==97&&FusionUsesSource41Zombie(97)){seconds=.5833333f;multiplier=1.f;}
    else if(FusionSourcePickaxe41Kind(data->kind)){seconds=3.4166667f;multiplier=2.f;}
    else if(FusionSourceElephant41Kind(data->kind)){seconds=1.1666666f;multiplier=1.f;}
    else if(FusionSourceIceZombie41Kind(data->kind)){seconds=2.1666667f;multiplier=1.f;}
    else if(data->kind==6||data->kind==7||(FusionUsesSource41Zombie(data->kind)&&(FusionDayZombie273Pole(data->kind)||data->kind==125)))
    {FusionDayZombie273Clip clip;if(!TryGetFusionDayZombie273Clip(data->kind,1,false,clip))return false;
     seconds=clip.seconds;multiplier=clip.multiplier;}
    else return false;
    const float rate=body->mFrameCount*multiplier*data->originSpeed*(data->sourcePaperReturning59?4.f:1.f)/seconds;
    if(!std::isfinite(rate)||rate<=0)return false;
    zombie->mOriginalAnimRate=rate;body->mAnimRate=rate;return true;
}

bool UpdateNativeSourceZombieDeath284(Zombie* zombie)
{
    if(UpdateNativeJackbox309(zombie))return true;
    if(UpdateNativeJackson291(zombie))return true;
    if(!IsNativeSourceZombie(zombie))return false;
    const auto* data=GetNativeSourceZombieData(zombie);
    if(data->kind!=5&&data->kind!=6&&data->kind!=7&&data->kind!=9&&!(FusionUsesSource41Zombie(data->kind)&&(FusionDayZombie273Pole(data->kind)||SpecialZombie269PaperKind(data->kind)||data->kind==79||data->kind==97||FusionSourceElephant41Kind(data->kind)||FusionSourcePickaxe41Kind(data->kind)||FusionSourceBlackFootball41Kind(data->kind)||FusionSourceIceZombie41Kind(data->kind))))return false;
    if(zombie->mZombiePhase!=PHASE_ZOMBIE_DYING)return false;
    if(!HostPlaying(zombie))return true;
    auto* body=Body(zombie);if(!body){zombie->DieNoLoot();return true;}
    if((data->kind==98||data->kind==258)&&FusionUsesSource41Zombie(data->kind)){if(body->mLoopCount>0)zombie->DieNoLoot();return true;}
    if(FusionSourcePickaxe41Kind(data->kind)){if(body->mLoopCount>0)zombie->DieNoLoot();return true;}
    if(FusionSourceElephant41Kind(data->kind)){if(body->ShouldTriggerTimedEvent(.5833333f/1.1666666f))zombie->mApp->PlayFoley(FOLEY_ZOMBIE_FALLING);if(body->mLoopCount>0)zombie->DieNoLoot();return true;}
    const float fall=(data->kind==5||(FusionUsesSource41Zombie(data->kind)&&SpecialZombie269PaperKind(data->kind)))?.43333334f/.8333333f:data->kind==97?.25f/.5833333f:((data->kind==78&&FusionUsesSource41Zombie(78))||FusionDayZombie273RollingFlag41(data->kind)||data->kind==9||data->kind==79||FusionSourceBlackFootball41Kind(data->kind))?
        1.0833334f/1.4166666f:data->kind==91?1.0833334f/1.4166666f:1.5f/2.1666667f;
    if(body->ShouldTriggerTimedEvent(fall))zombie->mApp->PlayFoley(FOLEY_ZOMBIE_FALLING);
    if(body->mLoopCount>0)zombie->DieNoLoot(); // Source DestoryZombie at actual clip end.
    return true;
}

bool TryShrinkNativeSourceZombie(Zombie* zombie)
{
    if(const auto* d=GetNativeSourceZombieData(zombie);d&&(d->kind==258||d->kind==60)&&FusionUsesSource41Zombie(d->kind))return true; // Actual BeSmall674960 RET.
    if (!IsNativeSourceZombie(zombie) || !FlatLive(zombie)) return false;
    auto* data=GetNativeSourceZombieData(zombie);
    FusionZombieShrinkHealth next;
    const float scale=zombie->mScaleZombie*.5f;
    if (!NativeSourceZombieDataValid(*data,zombie->mBodyMaxHealth) || !std::isfinite(scale) || scale<=0 ||
        !TryShrinkFusionZombieHealth(data->kind,data->health,zombie->mBodyMaxHealth,next)) return false;
    // Prepare all values before the first mutation. Armor max>0 is the source
    // gate, including broken armor whose current HP is already zero.
    const int helm=zombie->mHelmMaxHealth>0 ? zombie->mHelmHealth/2 : zombie->mHelmHealth;
    const int helmMax=zombie->mHelmMaxHealth>0 ? zombie->mHelmMaxHealth/2 : zombie->mHelmMaxHealth;
    const int shield=zombie->mShieldMaxHealth>0 ? zombie->mShieldHealth/2 : zombie->mShieldHealth;
    const int shieldMax=zombie->mShieldMaxHealth>0 ? zombie->mShieldMaxHealth/2 : zombie->mShieldMaxHealth;
    data->health=next.health;
    zombie->mBodyMaxHealth=next.maximumHealth; zombie->mBodyHealth=next.livenessHealth;
    zombie->mHelmHealth=helm; zombie->mHelmMaxHealth=helmMax;
    zombie->mShieldHealth=shield; zombie->mShieldMaxHealth=shieldMax;
    zombie->mScaleZombie=scale;
    zombie->UpdateAnimSpeed();
    LawnNet::NetTrace("Fusion source Zombie shrink id=%u token=%u kind=%u health=%.9g body=%d max=%d helm=%d/%d shield=%d/%d scale=%.9g tick=%d",
        zombie->mNetId,data->instanceToken,data->kind,data->health,zombie->mBodyHealth,zombie->mBodyMaxHealth,
        helm,helmMax,shield,shieldMax,scale,zombie->mBoard->mMainCounter);
    return true;
}

bool UpdateNativeSourceZombieAnimation(Zombie* zombie)
{
    if(const auto* d=GetNativeSourceZombieData(zombie);d&&d->kind==1&&FusionUsesSource41Zombie(1)&&
       !zombie->mNetGhost&&!zombie->mApp->NetIsClient())
        if(const auto* g=GetNativeSourceGraph313(zombie);g&&g->initialized&&!UpdateNativeFlag41Rates(zombie))return true;
    if(UpdateNativeJackbox309Animation(zombie))return true;
    if(UpdateNativeJackson291Animation(zombie))return true;
    if(UpdateNativeDayZombie273Animation(zombie))return true;
    if(UpdateNativeSpecialZombie269VehicleAnimation(zombie))return true;
    if(UpdateNativeSpecialZombie269Animation(zombie))return true;
    if (!IsNativeSourceZombie(zombie)) return false;
    const auto* profile=FindFusionZombieProfile(GetNativeSourceZombieData(zombie)->kind);
    const bool money=IsFusionSummon269Money(profile->kind);
    if(profile->nativeLocomotion&&!zombie->mIsEating&&!money)return false;
    if (zombie->mZombiePhase == PHASE_ZOMBIE_DYING)
    {
        // PlayDeathAnim supplies and stores its positive native rate before
        // calling UpdateAnimSpeed. Retained live-status metadata (notably
        // Garlic Waiting) must not freeze that accepted death animation.
        // Do not clear cold/garlic state or choose another death/loot clock.
        if (auto* body=Body(zombie))
            if (std::isfinite(zombie->mOriginalAnimRate) && zombie->mOriginalAnimRate>0)
                body->mAnimRate=zombie->mOriginalAnimRate;
        return true;
    }
    if (zombie->IsDeadOrDying()) return false;
    if (!HostPlaying(zombie)) return true;
    auto* body=Body(zombie); const auto* data=GetNativeSourceZombieData(zombie);
    float factor=0,rate=0;
    if (!body || body->mFrameCount<=0 || !SpeedFactor(zombie,*data,factor)) return true;
    if(money)
    {
        // Source Money walk1s is a visual loop with no root curve and
        // applyRootMotion=false. Keep the actor stationary, not a NORMAL AI.
        zombie->mOriginalAnimRate=body->mFrameCount*data->originSpeed*factor*GetNativeWater268GrapSpeedFactor(zombie);
        body->mAnimRate=zombie->mOriginalAnimRate;return true;
    }
    float duration=zombie->mIsEating ? AttackDuration(data->kind) : WalkDuration(data->kind);
    if(data->kind==1&&FusionUsesSource41Zombie(1))
    {if(!SourceNpc41FlagAnimationRate(zombie->mIsEating,data->sourceSpeedAura41?1.f:data->originSpeed,factor,rate))return true;if(data->sourceSpeedAura41)rate*=data->originSpeed;}
    else if(data->kind==98||data->kind==258)rate=(zombie->mIsEating?(data->kind==258?2.f:1.f):(data->kind==258?1.5f:1.f))*data->originSpeed*factor;
    else if(FusionSourcePickaxe41Kind(data->kind))rate=(zombie->mIsEating?1.8f:.5f)*data->originSpeed*factor;
    else if(FusionSourceElephant41Kind(data->kind))
    {const bool slow=data->kind==88||GetNativeContext(zombie->mBoard)->nextZombies343[data->instanceToken].elephantAttack241;duration=zombie->mIsEating?(slow?2.15f:.6666667f):3.f;rate=(zombie->mIsEating?1.f:.5f)*data->originSpeed*factor;}
    else if(FusionSourceIceZombie41Kind(data->kind))rate=data->originSpeed*factor;
    else if(FusionSourceFootballClock41(data->kind))rate=(zombie->mIsEating?2.f:(data->kind==304||data->kind==305)?2.5f:1.7f)*data->originSpeed*factor;
    else if (zombie->mIsEating) rate=data->originSpeed*factor;
    else if (!TryGetFusionZombieWalkRate(MotionKind(*data),WalkCurve2(*data),data->sourceSpeedAura41?1.f:data->originSpeed,factor,rate)) return true;
    else if(data->sourceSpeedAura41)rate*=data->originSpeed;
    // ApplyAnimRate would halve chill a second time. This rate already includes
    // the typed source status factor and consumes the same native animation.
    zombie->mOriginalAnimRate=body->mFrameCount*rate/duration;
    body->mAnimRate=zombie->mOriginalAnimRate;
    return true;
}

bool StartNativeSourceZombieWalk(Zombie* zombie,int blendTime)
{
    if(StartNativeJackbox309Walk(zombie))return true;
    if(StartNativeJackson291Walk(zombie))return true;
    if(StartNativeDayZombie273Walk(zombie,blendTime))return true;
    if(StartNativeSpecialZombie269Vehicle(zombie))return true;
    if(StartNativeSpecialZombie269Walk(zombie,blendTime))return true;
    if (!IsNativeSourceZombie(zombie) || zombie->IsDeadOrDying()) return false;
    const bool money=IsFusionSummon269Money(GetNativeSourceZombieData(zombie)->kind);
    if(!money&&FindFusionZombieProfile(GetNativeSourceZombieData(zombie)->kind)->nativeLocomotion)return false;
    if (!HostPlaying(zombie)) return true;
    const auto* data=GetNativeSourceZombieData(zombie); auto* body=Body(zombie);
    if(money)
    {if(body&&body->TrackExists("anim_walk")){zombie->mVelX=0;zombie->PlayZombieReanim("anim_walk",REANIM_LOOP,blendTime,0);UpdateNativeSourceZombieAnimation(zombie);}return true;}
    const char* track=WalkCurve2(*data) ? "anim_walk2" : "anim_walk";
    if (!body || !body->TrackExists(track)) return true;
    zombie->PlayZombieReanim(track,REANIM_LOOP,blendTime,0);
    if (auto* cursor=Cursor(zombie))
    {
        cursor->motionFrameStart=body->mFrameStart;
        cursor->motionValid=ReadPosition(body,WalkDuration(data->kind),cursor->motion);
        cursor->attackValid=false;
    }
    UpdateNativeSourceZombieAnimation(zombie);
    return true;
}

static bool UpdateNativeSourceZombieWalkingCore41(Zombie* zombie)
{
    if(MoveNativeJackbox309(zombie))return true;
    if(MoveNativeJackson291(zombie))return true;
    if(MoveNativeDayZombie273(zombie))return true;
    if(IsNativeSpecialZombie269Vehicle(zombie))return true; // Exact source position callback is outside the stock action gate.
    if(MoveNativeSpecialZombie269Paper(zombie))return true;
    if (!IsNativeSourceZombie(zombie)) return false;
    if(IsFusionSummon269Money(GetNativeSourceZombieData(zombie)->kind))return true;
    if(FindFusionZombieProfile(GetNativeSourceZombieData(zombie)->kind)->nativeLocomotion)return false;
    if (!HostPlaying(zombie)) return true;
    auto* cursor=Cursor(zombie); auto* body=Body(zombie);
    const auto* data=GetNativeSourceZombieData(zombie);
    FusionZombieClipPosition current;
    if (!cursor || !ReadPosition(body,WalkDuration(data->kind),current)) return true;
    const bool walking=FlatLive(zombie) && !zombie->mIsEating && !zombie->ZombieNotWalking();
    const bool motor=walking&&cursor->motionValid;
    const bool authoredTrack=NativeAnimatorRoot41TrackMatches(zombie,"anim_walk")||NativeAnimatorRoot41TrackMatches(zombie,"anim_walk2")||NativeAnimatorRoot41TrackMatches(zombie,"anim_run");
    double delta=0;bool sampled=false;
    if((motor||authoredTrack)&&cursor->motionFrameStart==body->mFrameStart&&std::isfinite(zombie->mScaleZombie)&&zombie->mScaleZombie>0)
    {
        if(FusionSourceIceZombie41Kind(data->kind))
            sampled=TryGetFusionDayZombie273RootDelta(3,0,cursor->motion,current,NativeSourceFacingRight41(zombie),
                (1.25*72.0/1.35)*zombie->mScaleZombie,delta);
        else if(FusionSourceFootballClock41(data->kind))
        {
            if(current.loop>=cursor->motion.loop)
            {
                const double time=double(current.loop-cursor->motion.loop)*2+current.seconds-cursor->motion.seconds;
                delta=time*double(6.2499995f-6.73f)/2*1.2*(72.0/1.35)*zombie->mScaleZombie;
                if(NativeSourceFacingRight41(zombie))delta=-delta;
                sampled=time>=0&&std::isfinite(delta);
            }
        }
        else sampled=TryGetFusionZombieRootDelta(MotionKind(*data),WalkCurve2(*data),
            cursor->motion,current,NativeSourceFacingRight41(zombie),delta,(data->kind==98?.35*72.0/1.35:data->kind==258?.37*72.0/1.35:FusionSourceElephant41Kind(data->kind)?.25*72.0/1.35:FusionSourcePickaxe41Kind(data->kind)?1.25*72.0/1.35:(data->kind==4||data->kind==97)?.30*72.0/1.35:kRootPixels)*zombie->mScaleZombie);
        if(motor&&sampled&&std::isfinite(zombie->mPosX+delta))zombie->mPosX+=static_cast<float>(delta);
    }
    PublishNativeAnimatorRootPixels41(zombie,delta,sampled);
    // Consume even stopped spans: restoring movement cannot replay frozen or
    // eating motion. UpdateZombiePosition retains native row/Y/edge handling.
    cursor->motion=current; cursor->motionFrameStart=body->mFrameStart; cursor->motionValid=walking;
    return true;
}

bool UpdateNativeSourceZombieWalking(Zombie* zombie)
{
    if(!NativeSourceLaunch41BlocksHorizontal(zombie)&&!NativeSourceBlown41BlocksHorizontal(zombie))return UpdateNativeSourceZombieWalkingCore41(zombie);
    auto* app=zombie->mApp;auto* board=zombie->mBoard;const auto serial=GetNativeContextLifetimeSerial41(board);
    const auto uid=board->mZombies.DataArrayGetID(zombie);const float x=zombie->mPosX;
    (void)UpdateNativeSourceZombieWalkingCore41(zombie); // Consume animation spans while horizontal motion is blocked.
    if(app->mBoard==board&&GetNativeContextLifetimeSerial41(board)==serial&&board->mZombies.DataArrayTryToGet(uid)==zombie&&!zombie->mDead)
    {zombie->mPosX=x;zombie->mX=int(x);}
    return true;
}
bool UpdateNativeSourceZombieAttack(Zombie* zombie)
{
    if(UpdateNativeJackbox309(zombie))return true;
    if(UpdateNativeJackson291(zombie))return true;
    if(UpdateNativeSpecialZombie269PaperAttack(zombie))return true;
    if (!IsNativeSourceZombie(zombie)) return false;
    if (!HostPlaying(zombie)) return true;
    auto* data=GetNativeSourceZombieData(zombie); auto* cursor=Cursor(zombie); auto* body=Body(zombie);
    if (!cursor || !body) return true;
    if(FusionSourceElephant41Kind(data->kind))return UpdateSourceElephant41(zombie,*data);
    if(!NativeDayZombie273CanUseSharedBite(zombie)){ClearTarget(zombie,*data);return true;}
    if(FindFusionZombieProfile(data->kind)->noAttack){ClearTarget(zombie,*data);return true;}
    const bool source41=FusionUsesSource41Zombie(data->kind);
    if (!FlatLive(zombie) || (!source41&&!zombie->mHasHead))
    { ClearTarget(zombie,*data); return true; }
    if (data->targetEntity==NativeZombieTargetEntity::None)
    {
        if (!EatingBlocked(zombie)) Acquire(zombie,*data);
        return true;
    }
    if (!LockedPlant(zombie,*data) && !LockedZombie(zombie,*data))
    { ClearTarget(zombie,*data); return true; } // No retarget within this exit/event.
    if(FusionSourcePickaxe41Kind(data->kind)&&!UpdateNativeSourcePickaxeProgress41(zombie,40.f))return true;
    FusionZombieClipPosition current;
    if (!ReadPosition(body,AttackDuration(data->kind),current)) return true;
    uint32_t events=0;
    if (cursor->attackValid && cursor->attackFrameStart==body->mFrameStart)
        TryCountFusionZombieAttackEvents(data->kind,cursor->attack,current,events);
    cursor->attack=current; cursor->attackFrameStart=body->mFrameStart; cursor->attackValid=true;
    // Garlic Moving may allow walking animation but still forbids eating.
    if (EatingBlocked(zombie)) return true;
    for (uint32_t i=0;i<events;++i)
    {
        if (!FlatLive(zombie) || !zombie->mHasHead || (source41&&data->beforeDying) || EatingBlocked(zombie)) break;
        if(FusionSourcePickaxe41Kind(data->kind))
        {
            // Actual Zombie.PlayEatSound2 uses IDamageable.TakeDamage type4,
            // then Plant.Flash. It does not invoke ordinary Eat/AttackEffect.
            auto* b=zombie->mBoard;auto* app=zombie->mApp;
            const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
            const auto uid=b->mZombies.DataArrayGetID(zombie);const auto id=zombie->mNetId;
            const int raw=GetNativeSourceZombieBiteDamage(zombie,50);
            uint32_t plantUID=0;uint16_t plantId=0;
            if(auto* p=LockedPlant(zombie,*data))
            {plantUID=b->mPlants.DataArrayGetID(p);plantId=p->mNetId;ApplyNativeSourcePlantDamage(p,raw,4,zombie);}
            else if(auto* target=LockedZombie(zombie,*data))
            {if(!CanApplyNativeSourceTypedDamage41(target,4,raw,-1,false)||!ApplyNativeSourceTypedDamage41(target,4,raw,-1,false))return true;}
            else{ClearTarget(zombie,*data);break;}
            if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||GetNativeContext(b)->epoch!=epoch)return true;
            if(plantUID)if(auto* p=b->mPlants.DataArrayTryToGet(plantUID);p&&!p->mDead&&p->mNetId==plantId)p->mEatenFlashCountdown=25;
            zombie=b->mZombies.DataArrayTryToGet(uid);
            if(!zombie||zombie->mDead||zombie->mNetId!=id)return true;
            data=GetNativeSourceZombieData(zombie);if(!data)return true;
            app->PlayFoley(FOLEY_CHOMP); // Existing native presentation adapter.
            if(!LockedPlant(zombie,*data)&&!LockedZombie(zombie,*data))ClearTarget(zombie,*data);
            continue;
        }
        if (auto* plant=LockedPlant(zombie,*data))
        {
            const bool curseBite=(data->kind==256||data->kind==257)&&source41;
            const int curseAttack=GetNativeSourceZombieBiteDamage(zombie,0);
            const bool blackDebuff=data->kind==305&&source41;
            auto* board=zombie->mBoard;auto* app=zombie->mApp;
            const auto serial=GetNativeContextLifetimeSerial41(board);const auto epoch=GetNativeContext(board)->epoch;
            const auto plantUID=board->mPlants.DataArrayGetID(plant);const auto plantId=plant->mNetId;
            const auto zombieUID=board->mZombies.DataArrayGetID(zombie);
            if(blackDebuff&&(!CanSetNativeSourcePlantTimer41(plant,0)||!CanSetNativeSourcePlantTimer41(plant,1)))
            {LawnNet::NetTrace("Fusion Source305 debuff refused unbound plant id=%u",plantId);return true;}
            if (!HandleNativeBatchPlantEaten(zombie,plant)) zombie->EatPlant(plant);
            if(curseBite)
            {
                if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||!GetNativeContext(board)||GetNativeContext(board)->epoch!=epoch)return true;
                if(auto* target=board->mPlants.DataArrayTryToGet(plantUID);target&&!target->mDead&&target->mIsOnBoard&&target->mNetId==plantId)
                {const bool prior=HasNativeSourcePlantCurse41(target);SetNativeSourcePlantCurse41(target,prior?float(curseAttack):1.f,prior);}
                if(board->mZombies.DataArrayTryToGet(zombieUID)!=zombie||zombie->mDead)return true;
            }
            if(blackDebuff)
            {
                if(app->mBoard!=board||GetNativeContextLifetimeSerial41(board)!=serial||GetNativeContext(board)->epoch!=epoch)return true;
                if(auto* target=board->mPlants.DataArrayTryToGet(plantUID);target&&!target->mDead&&target->mIsOnBoard&&target->mNetId==plantId)
                {SetNativeSourcePlantTimer41(target,0,1.f);SetNativeSourcePlantTimer41(target,1,1.f);}
                // Plant reactions can retire the last hostile actor. Its
                // accepted secondary effect still commits before we stop.
                if(board->mZombies.DataArrayTryToGet(zombieUID)!=zombie||zombie->mDead)return true;
            }
        }
        else if (auto* target=LockedZombie(zombie,*data)) zombie->EatZombie(target);
        else { ClearTarget(zombie,*data); break; }
        zombie->mApp->PlayFoley(FOLEY_CHOMP);
        LawnNet::NetTrace("Fusion source Zombie bite id=%u kind=%u entity=%u target=%u generation=%u loop=%u seconds=%.9g tick=%d",
            zombie->mNetId,data->kind,static_cast<unsigned>(data->targetEntity),data->targetId,
            data->targetGeneration,current.loop,current.seconds,zombie->mBoard->mMainCounter);
        if (!zombie->mIsEating) { ClearTarget(zombie,*data); break; }
    }
    return true;
}

bool UpdateNativeSourcePickaxeProgress41(Zombie* zombie,float sourceDigSpeed)
{
    auto*data=GetNativeSourceZombieData(zombie);if(!data||!HostPlaying(zombie))return false;
    {
        // Actual6AE2D0/6AE890 is ZombieUpdate, independent of the Animator's
        // status multiplier. The native100Hz host step supplies deltaTime.
        auto& s=GetNativeContext(zombie->mBoard)->nextZombies343[data->instanceToken];
        if(s.pickaxeTick41!=zombie->mBoard->mMainCounter)
        {
            s.pickaxeTick41=zombie->mBoard->mMainCounter;
            if(auto* p=LockedPlant(zombie,*data))
            {
                const auto* pd=GetNativePlantData(p);uint32_t tags=0;
                const bool eligible=data->kind==318||FusionPickaxeUnderground41Kind(data->kind)||(TryGetNativeSourcePlantTags41(p,tags)&&(tags&(1u<<8)));
                if(eligible&&pd)
                {
                    if(pd->kind==308)s.pickaxeCharge41=0;
                    else
                    {const uint8_t tool=data->firstArmorStage/3;
                     const int threshold=tool==0?16000:tool==1?4000:32000;
                     const float multiplier=FusionPickaxeUnderground41Kind(data->kind)?sourceDigSpeed:data->kind==318?40.f:tool==0?5.f:tool==1?15.f:10.f;
                     const float rate=FusionPickaxeUnderground41Kind(data->kind)||data->kind==318||p->mPlantMaxHealth<=threshold?50.f:10.f;
                     s.pickaxeCharge41+=rate*multiplier*.01f;}
                    if(s.pickaxeCharge41>p->mPlantHealth)
                    {
                        auto* b=zombie->mBoard;auto* app=zombie->mApp;
                        const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
                        const auto uid=b->mZombies.DataArrayGetID(zombie);const auto id=zombie->mNetId;
                        p->Die(0); // Default retirement invokes the real existing plant callbacks.
                        if(app->mBoard==b&&GetNativeContextLifetimeSerial41(b)==serial&&GetNativeContext(b)->epoch==epoch)
                          if(auto* live=b->mZombies.DataArrayTryToGet(uid);live&&!live->mDead&&live->mNetId==id)
                            if(auto* d=GetNativeSourceZombieData(live))ClearTarget(live,*d);
                        return true;
                    }
                }
            }
        }
    }
    return true;
}
bool NativeSourcePickaxeBite41(Zombie*z)
{
 auto*d=GetNativeSourceZombieData(z);if(!d||!HostPlaying(z)||d->beforeDying||GetNativeFusionZombieStatus(z)!=0||EatingBlocked(z))return true;
 auto*b=z->mBoard;auto*app=z->mApp;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=GetNativeContext(b)->epoch;
 const auto uid=b->mZombies.DataArrayGetID(z);const int raw=GetNativeSourceZombieBiteDamage(z,50);uint32_t target=0;
 if(auto*p=LockedPlant(z,*d)){target=b->mPlants.DataArrayGetID(p);ApplyNativeSourcePlantDamage(p,raw,4);}
 else if(auto*q=LockedZombie(z,*d)){if(!ApplyNativeSourceTypedDamage41(q,4,raw,-1,false))return false;}
 else{ClearTarget(z,*d,true);return true;}
 if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 if(target)if(auto*p=b->mPlants.DataArrayTryToGet(target);p&&!p->mDead)p->mEatenFlashCountdown=25;
 z=b->mZombies.DataArrayTryToGet(uid);if(z&&!z->mDead){app->PlayFoley(FOLEY_CHOMP);d=GetNativeSourceZombieData(z);if(d&&!LockedPlant(z,*d)&&!LockedZombie(z,*d))ClearTarget(z,*d,true);}return true;
}

bool TryGetNativeSourceFacing41(const Zombie* z,bool& right)
{
    const auto* d=GetNativeSourceZombieData(z);
    if(!d)return false;
    if(const auto* s=GetNativeExtendedZombie313(z))right=s->rootFlip;
    else if(const auto* s=GetNativeWaterZombie313State(z))right=s->facingRight;
    else if(const auto* s=GetNativeHeavyZombie313B(z))right=z->mMindControlled!=s->lookBack;
    else if(const auto* s=GetNativeJackson291(z))right=z->mMindControlled!=s->lookBack;
    else if(!FusionUsesSource41Zombie(d->kind))return false;
    else if(d->sourceTowards41<=1)right=d->sourceTowards41==1;
    else right=z->mMindControlled||d->sourcePaperReturning59;
    return true;
}
bool NativeSourceFacingRight41(const Zombie* z)
{bool right=false;return TryGetNativeSourceFacing41(z,right)?right:z&&z->mMindControlled;}
bool SetNativeSourceFacing41(Zombie* z,bool right)
{
    auto* d=GetNativeSourceZombieData(z);auto* c=GetNativeContext(z?z->mBoard:nullptr);
    if(!z||!d||!FusionUsesSource41Zombie(d->kind)||!CurrentBoard(z->mBoard)||!z->mApp||z->mApp!=z->mBoard->mApp||!c||c->adventureTeardown||
       !c->epoch||c->epoch!=z->mApp->mNativeFusionEpoch||z->mNetGhost||z->mApp->NetIsClient()||z->mDead||
       !GetNativeContextLifetimeSerial41(z->mBoard))return false;
    const auto uid=z->mBoard->mZombies.DataArrayGetID(z);
    if(!uid||z->mBoard->mZombies.DataArrayTryToGet(uid)!=z||d->instanceToken!=uid)return false;
    if(auto* s=EditNativeExtendedZombie313(z)){s->rootFlip=right;d->sourceTowards41=255;}
    else if(auto* s=EditNativeWaterZombie313(z)){s->facingRight=right;d->sourceTowards41=255;}
    else if(auto* s=EditNativeHeavyZombie313B(z)){s->lookBack=z->mMindControlled!=right;d->sourceTowards41=255;}
    else if(auto* s=EditNativeJackson291(z)){s->lookBack=z->mMindControlled!=right;d->sourceTowards41=255;}
    else if(FindFusionExtendedZombie313Profile(d->kind)||FusionWaterZombie313Kind(d->kind)||NativeHeavyZombie313BKind(d->kind)||FusionJacksonFamily367Kind(d->kind))return false;
    else d->sourceTowards41=right?1:0;
    return true;
}
bool SetNativeSourceScared41(Zombie* z,float speeder)
{
    const auto* before=GetNativeSourceZombieData(z);
    if(!before||!std::isfinite(speeder)||speeder<=0||
       !std::isfinite(before->originSpeed)||before->originSpeed<kFusionZombieMinimumOriginSpeed)return false;
    const float speed=before->originSpeed<3.f?before->originSpeed*speeder:before->originSpeed;
    if(!std::isfinite(speed)||speed<kFusionZombieMinimumOriginSpeed||!SetNativeSourceFacing41(z,true))return false;
    // Actual70F8D0 writes originSpeed110, Towards.Right7C and Y-axis PI.
    // It owns no current-speed override, team change, status or target callback.
    GetNativeSourceZombieData(z)->originSpeed=speed;
    return true;
}

bool GetNativeSourceZombiePresentation(const Zombie* zombie,const char*& stateName,float& normalizedPhase)
{
    if(const auto* data=GetNativeSourceZombieData(zombie);data&&FusionJackbox300Kind(data->kind))
        return GetNativeJackbox309Presentation(zombie,stateName,normalizedPhase);
    if(const auto* data=GetNativeSourceZombieData(zombie);data&&FusionJacksonFamily367Kind(data->kind))
        return GetNativeJackson291Presentation(zombie,stateName,normalizedPhase);
    if(GetNativeDayZombie273Presentation(zombie,stateName,normalizedPhase))return true;
    if(GetNativeSpecialZombie269Presentation(zombie,stateName,normalizedPhase))return true;
    if (!IsNativeSourceZombie(zombie)) return false;
    const auto* data=GetNativeSourceZombieData(zombie); const auto* body=Body(zombie);
    if(data->kind==98&&FusionUsesSource41Zombie(98))
    {stateName=const_cast<Zombie*>(zombie)->IsDeadOrDying()?"die":zombie->mIsEating?"shoot":"walk";normalizedPhase=body?body->mAnimTime:0;return body!=nullptr;}
    if (!body || !std::isfinite(body->mAnimTime) || body->mAnimTime<0 || body->mAnimTime>1) return false;
    const char* state=const_cast<Zombie*>(zombie)->IsDeadOrDying() ? "die" : zombie->mIsEating ?
        (data->kind==9?"eat":FindFusionZombieProfile(data->kind)->waterOnly?"attackinwater":"attack") : zombie->mInPool ? "swim" :
        data->kind==111||FusionSourceElephant41Kind(data->kind)||(data->kind==120&&FusionUsesSource41Zombie(120))||FusionSourcePickaxe41Kind(data->kind)||FusionSourceFootballClock41(data->kind)||FusionSourceIceZombie41Kind(data->kind)||data->kind==97?"walk":data->originSpeed>kFusionZombieWalk2Threshold ? "walk2" : "walk";
    if(FusionUsesSource41Zombie(data->kind)&&data->kind==1&&!const_cast<Zombie*>(zombie)->IsDeadOrDying())
        state=zombie->mIsEating?(data->beforeDying?"attack2":"attack"):(data->firstArmorStage?"walk_":"walk");
    if(FusionSourcePickaxe41Kind(data->kind)&&const_cast<Zombie*>(zombie)->IsDeadOrDying())state="death";
    if(FusionSourceElephant41Kind(data->kind)&&zombie->mIsEating)
    {auto* actual=const_cast<Reanimation*>(body);if(actual->TrackExists("anim_eat2")){int first=0,count=0;actual->GetFramesForLayer("anim_eat2",first,count);if(body->mFrameStart==first&&body->mFrameCount==count)state="attack2";}}
    if(IsFusionSummon269Money(data->kind))state="walk";
    stateName=state; normalizedPhase=body->mAnimTime;
    return true;
}
}
