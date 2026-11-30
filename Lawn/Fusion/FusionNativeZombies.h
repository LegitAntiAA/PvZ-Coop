#ifndef LAWN_FUSION_NATIVE_ZOMBIES_H
#define LAWN_FUSION_NATIVE_ZOMBIES_H

#include "FusionZombieRules.h"
#include "SpecialZombie269Rules.h"
#include "FusionSourceBlow41Rules.h"
#include <vector>
#include "FusionCatalog.h"
#include "FusionSourceDamage41Rules.h"
#include "FusionSource41ArmorFacts.h"
#include "../Net/NetCommon.h"
#include <cmath>
#include <cstdint>
#include <limits>
#include <span>
#include <string>

class Board;
class Zombie;
class Plant;

namespace LawnFusion
{
enum class NativeZombieTargetEntity : uint8_t { None=0, Plant=1, Zombie=2 };

// Persistent source identity/float truth, keyed by the real local DataArray UID.
// Received tokens remain opaque host identities; clients do not resolve targets.
bool QueryNativeSource41ArmorFacts(const Zombie*,FusionSource41ArmorFacts&);
bool NativeSource41ZombieHasFirstArmor(const Zombie*);
int NativeSource41ZombieFirstArmorType(const Zombie*);
int NativeSource41ZombieSecondArmorType(const Zombie*);
bool InitializeNativeSource41ArmorFacts(Zombie*);
bool CommitNativeSource41ArmorEvent(Zombie*,FusionSource41ArmorEvent);
struct NativeSourceZombieData
{
    std::vector<SourceBlow41State> sourceBlows41;
    int32_t sourceKelpTimes41=0;
    float sourceKelpRemaining41=0;
    uint16_t kind=0xffff;
    uint32_t instanceToken=0;
    float originSpeed=1.0f;
    int32_t sourceLevel41=1; // Source Zombie.level(D4), .ctor=1; independentofstatusLevel.
    float health=270.0f;
    NativeZombieTargetEntity targetEntity=NativeZombieTargetEntity::None;
    uint16_t targetId=0;
    uint32_t targetGeneration=0;
    uint16_t sourceParentId=0;
    uint32_t sourceParentToken=0;
    bool dieWithParent=false;
    uint8_t firstArmorStage=0; // Persistent appearance; Snow85=stage+3*outerHidden(0..5),55=0..2,84=0.
    // Day273 status/armor/head variants live in their separately validated
    // full-UID state; they must not overload these legacy Paper/vehicle fields.
    uint8_t sourcePaperArmor41=0,sourcePaperShieldStage41=0; // ArmorBonus11:0/50/100; independent shield child stage.
    uint8_t paperShootTicks=0,paperShootEvent=0;
    LawnNet::NetZombieAnimState paperHead; // Actual attached native Reanimation, never a client clock.
    bool vehicleStopped=false; // Actual source18 beforeDying/collider-off presentation.
    bool beforeDying=false; // Source base BodyTakeDamage latch, independent of deferred limb presentation.
    int32_t sourceStatusLevel=0; // Source Zombie.statusLevel(E0), distinct from current status(2C).
    MiasmaSourceLayer41 collisionLayer41=MiasmaSourceLayer41::Zombie; // Actual source root layer, never inferred from MC.
    float sourceTakeDamageMultiplier41=1,sourceFragileValue41=1,sourceArmor41=0;
    bool sourceFragile41=false; // Actual mutable source fields; not native armor or HP deductions.
    uint8_t sourceFirstArmorType41=0,sourceSecondArmorType41=0; // Mutable source enums, independent of HP/native armor.
    bool sourceFirstArmorPresent41=false,sourceSecondArmorPresent41=false; // Actual source GameObject reference presence.
};

// Host-only consumed positions of the existing body Reanimation. No timer,
// independently advanced phase, actor array or animation evaluator is owned here.
struct NativeSourceZombieCursor
{
    int motionFrameStart=-1,attackFrameStart=-1;
    FusionZombieClipPosition motion{},attack{};
    bool motionValid=false,attackValid=false;
};

inline bool NativeSourceZombieDataValid(const NativeSourceZombieData& data,int maximumHealth)
{
    if(!LawnFusionGenerated41::SourceDamage41MutableFactsValid({data.sourceTakeDamageMultiplier41,data.sourceFragileValue41,data.sourceArmor41,data.sourceFragile41})||
        (!FusionUsesSource41Zombie(data.kind)&&(data.sourceTakeDamageMultiplier41!=1||data.sourceFragileValue41!=1||data.sourceArmor41!=0||data.sourceFragile41)))return false;
    if(!std::isfinite(data.sourceKelpRemaining41)||data.sourceKelpRemaining41<0||(!FusionUsesSource41Zombie(data.kind)&&(data.sourceKelpTimes41||data.sourceKelpRemaining41!=0)))return false;
    if(!MiasmaSourceLayerValid41(data.collisionLayer41))return false;
    if(data.sourceLevel41<1||data.sourceLevel41>7158278)return false;
    if(data.sourceFirstArmorType41>10||data.sourceSecondArmorType41>6)return false;
    if(data.sourceBlows41.size()>65535||(!data.sourceBlows41.empty()&&(!FusionUsesSource41Zombie(data.kind)||!SourceBlow41GroundKind(data.kind))))return false;
    for(const auto& blow:data.sourceBlows41)if(!SourceBlow41StateValid(blow))return false;
    const auto& head=data.paperHead;
    if(data.paperShootTicks>75||data.paperShootEvent>2||
        !std::isfinite(head.mAnimTime)||head.mAnimTime<0||head.mAnimTime>1||
        !std::isfinite(head.mAnimRate)||std::abs(head.mAnimRate)>10000||head.mLoopType>5||
        !LawnNet::NetZombieAnimStateFitsFrames(head,65535))return false;
    if(!head.mPresent&&(head.mDead||head.mFrameStart||head.mFrameCount||head.mAnimTime||
        head.mAnimRate||head.mLoopType||head.mLoopCount))return false;
    if(data.sourcePaperArmor41>2||data.sourcePaperShieldStage41>2||
        (data.sourcePaperArmor41&&!SpecialZombie269PaperModifierRecipient41(data.kind))||
        (data.kind!=81&&data.kind!=82&&data.sourcePaperShieldStage41))return false;
    if(data.kind!=104&&(data.paperShootTicks||data.paperShootEvent||head.mPresent))return false;
    if(data.kind!=18&&data.vehicleStopped)return false;
    if(data.kind!=222&&((data.sourceStatusLevel<0&&!(data.kind==205&&data.sourceStatusLevel== -10))||data.sourceStatusLevel>1000000))return false;
    const bool flag41=data.kind==1&&FusionUsesSource41Zombie(1);
    const bool cone41=(data.kind==2||data.kind==4)&&FusionUsesSource41Zombie(data.kind);
    const bool snow41=IsFusionSnowZombie41Kind(data.kind);
    if(snow41&&GetNativeSourceZombieCarrier(data.kind)<0)return false;
    if((flag41?data.firstArmorStage>1:cone41?data.firstArmorStage>2:snow41?!FusionSnowZombie41AppearanceValid(data.kind,data.firstArmorStage):((FusionSourceIceZombie41Kind(data.kind)||FusionSourceBlackFootball41Kind(data.kind)||data.kind==82||data.kind==79||data.kind==87||data.kind==9||data.kind==111||data.kind==109||data.kind==5||data.kind==15||data.kind==104||data.kind==30||data.kind==105||data.kind==110||data.kind==215)?data.firstArmorStage>2:data.firstArmorStage!=0))||!FindFusionZombieProfile(data.kind)||!data.instanceToken||
        !std::isfinite(data.originSpeed)||data.originSpeed<kFusionZombieMinimumOriginSpeed||
        data.originSpeed>(flag41?kFusionZombieMaximumOriginSpeed*1.3f:(data.kind==3||data.kind==122)&&FusionUsesSource41Zombie(data.kind)?2*kFusionZombieMaximumOriginSpeed:data.kind==220?3.3f:data.kind==30?2*kFusionZombieMaximumOriginSpeed:kFusionZombieMaximumOriginSpeed)||!FusionZombieHealthFitsMaximum(data.health,maximumHealth)||
        bool(data.sourceParentId)!=bool(data.sourceParentToken)||(data.dieWithParent&&!data.sourceParentId))return false;
    if(data.targetEntity==NativeZombieTargetEntity::None)return !data.targetId&&!data.targetGeneration;
    return (data.targetEntity==NativeZombieTargetEntity::Plant||data.targetEntity==NativeZombieTargetEntity::Zombie)&&data.targetId&&data.targetGeneration;
}

// The float source pre-update check owns death admission. A zero integer cast
// after headless bleed must not prematurely activate native death callbacks.
inline int NativeSourceZombieLivenessHealth(float health)
{
    if(!std::isfinite(health)||static_cast<double>(health)>(std::numeric_limits<int>::max)())return 0;
    return health<=1.0f?1:static_cast<int>(std::ceil(static_cast<double>(health)));
}

// Explicit opt-in only. No wave/catalog/global native factory is redirected.
// Existing AddZombieInRow initialization and co-op/endless policy are retained.
// True only during the synchronous native carrier initialization of a typed
// source birth, before its source identity can be attached to that carrier.
bool IsNativeSourceZombieBirth(const Board* board);
// Whole-batch peak capacity for the admitted ordinary Day carriers. No dead
// resource is credited before EffectSystem actually returns it to its pool.
bool CanAllocateNativeSourceDayBatch274(Board* board,std::span<const uint16_t> kinds,std::string* error=nullptr);
Zombie* SpawnNativeSourceZombie(Board* board,uint16_t kind,int row,int fromWave,
    int sourcePreset=kFusionZombieSourcePreset);
struct NativeSourceZombieSpawnRequest
{
    uint16_t kind=0xffff;
    int row=0,fromWave=0,sourcePreset=kFusionZombieSourcePreset;
    bool positioned=false,friendly=false,withEffect=false,dieWithParent=false;
    float shadowX=0;
    uint16_t parentId=0;
    uint32_t parentToken=0;
};
Zombie* SpawnNativeSourceZombie(Board* board,const NativeSourceZombieSpawnRequest& request);
Zombie* TrySpawnNativeAdventureWaveVariant(Board* board, int nativeType, int row, int wave, bool allowVehicle);
int GetNativeSourceZombieCarrier(uint16_t kind);
bool IsNativeSourceZombie(const Zombie* zombie);
bool ApplyNativeSourceZombie111Armor(Zombie*,int damage,int& remaining);
bool EmitNativeSpecialZombie269VehicleFx(Zombie*,uint16_t sourceParticle,float x,float y);
bool GetNativeSpecialZombie269PlantTraits(const Plant*,bool& isCaltrop,bool& isNut,int& sourceLevel);
void RefreshNativeSpecialZombie269PaperArmor(Zombie*);

// Root calls this before UpdatePlaying's positive-health assertion. True means
// a typed source death was admitted; caller skips the rest of that live update.
bool UpdateNativeSourceZombieHealth(Zombie* zombie);
// True means typed source subtraction was handled, including authority refusal;
// caller must not also execute the native mBodyHealth -= damage statement.
bool ApplyNativeSourceZombieBodyDamage(Zombie* zombie,int damage);
int GetNativeSourceZombieBiteDamage(const Zombie* zombie,int nativeDamage);
// Root replaces only the typed1022 raw integer-halving block with this call.
// False rejects atomically; do not fall back to raw mutation for a typed actor.
// Same admitted BeSmall: float HP, integer max/armor and existing native scale.
bool TryShrinkNativeSourceZombie(Zombie* zombie);

// Return true only for typed actors; old native NORMAL test controls fall through.
bool UpdateNativeSourceZombieAnimation(Zombie* zombie);
bool StartNativeSourceZombieWalk(Zombie* zombie,int blendTime);
bool UpdateNativeSourceZombieWalking(Zombie* zombie);
bool UpdateNativeSourceZombieAttack(Zombie* zombie);

// Shared source clock-only contact/bites; real native entity/full-generation identity.
bool NativeClockOnlyZombieContact309(Zombie*,bool canAttack);
void NativeClockOnlyZombieBite309(Zombie*);
// Owning source controller must preflight/consume its event before this call.
// Reuses real locked-target/native Eat callbacks; owns no event timer/cursor.
void NativeClockOnlyZombieBite313(Zombie*);
void NativeClockOnlyZombieClear309(Zombie*);

// Source Jackson contact/real native bites without a stock body-track switch.
// contact(canAttack=false) is a read-only eligibility probe: no target assignment.
bool NativeJackson291Contact(Zombie*,bool canAttack);
void NativeJackson291Bite(Zombie*);
void ClearNativeJackson291Target(Zombie*);

// Read-only source state plus existing normalized native body phase. Renderer
// maps this to its actual source clip duration; it must not apply speed twice.
bool GetNativeSourceZombiePresentation(const Zombie* zombie,const char*& stateName,float& normalizedPhase);
}

#endif
