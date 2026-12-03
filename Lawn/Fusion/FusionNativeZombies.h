#ifndef LAWN_FUSION_NATIVE_ZOMBIES_H
#define LAWN_FUSION_NATIVE_ZOMBIES_H
#include "FusionSourceCornCaltrop1337_41Rules.h"
#include "FusionSourceZombieBaseStatus41.h"
#include "FusionSourceStorm339_41Rules.h"

#include "FusionNativeAnimatorRoot41.h"

#include "FusionZombieRules.h"
#include "FusionSourceShooterGroup41Rules.h"
#include "FusionSpruce41Rules.h"
#include "FusionSourcePortal41Rules.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "FusionSourceGarg41Rules.h"
#include "FusionDayZombie273Rules.h"
#include "SpecialZombie269Rules.h"
#include "FusionSourceBlow41Rules.h"
#include "FusionTrainingDummy54Rules.h"
#include "FusionSourceVoodoo24741Rules.h"
#include <vector>
#include "FusionCatalog.h"
#include "FusionSourceVector219_41Rules.h"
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
    NativeAnimatorRoot41Mirror animatorRoot41; // Host-only last actual body delta; never encoded.
    FusionTrainingDummy54View sourceTrainingDummy54;
    SourceTimeBomb41State sourceTimeBomb41;
    std::vector<SourceBallistaBomb41State> sourceBallistaBombs41;
    SourceWaterSpray41State sourceWaterSpray41;
    SourcePortalEffect41State sourcePortal41;
    std::vector<SourceBlow41State> sourceBlows41;
    uint8_t sourceFireFlyCount41=0; // Actual Zombie.fireFlyedCount23C, accepted positive additions cap20.
    int32_t sourceKelpTimes41=0;
    float sourceKelpRemaining41=0;
    int32_t sourceEndoflameBlocks41=0; // Actual259 blockCount.
    bool sourceSnowBoss22841=false; // Actual UltimateSnowZombie.boss2B8; independent of actor kind.
    bool sourceJacksonHeadFlip26141=false; // Actual UltimateJacksonTurn linked head Transform.Rotate Y180.
    float sourceAirCrashCount41=0; // Actual KirovAirship/Kirov_a.CurrentCount, independent of statusLevel.
    uint16_t kind=0xffff;
    uint32_t instanceToken=0;
    int32_t sourceBaseAttackDamage41=50; // Actual Zombie.theAttackDamage0xD0 fallback; five mutable controllers retain their own sole field.
    float originSpeed=1.0f;
    float sourceButterSpeed41=1.f; // Actual Zombie.butterSpeed(+11C), distinct from Buff6 clock.
    float sourceHoleSpeed41=1.f; // Actual Zombie.holeSpeed(+12C), independent of base speed and status.
    float sourceVoodooRate24741=1.f; // Actual VoodooDollZombie.rate(+0x2B8); DeathMine leader modifier.
    int32_t sourceVoodooType24741=0; // Actual VoodooZombie.get/setVoodooZombieType, including Nothing=-1.
    int32_t sourceRead41=0; // Actual Zombie.read(+100); ricochet state, separate from HP.
    uint8_t sourceArmedEye23341=0,sourceGoldGarg241Flags=0;
    uint8_t sourceDrownGargWeapons41=0; // Actual76/240 weapon renderer/count state, no separate clock.
    SourceCorner219Ref41 sourceTargetCorner219_41; // Actual Zombie.targetCorner(+1C0).
    uint8_t sourceTowards41=255; // Actual Towards0/1 only for base/Day actors;255 retains the existing family policy.
    float submarineShootSeconds311=0;bool submarineShooting311=false;
    uint8_t submarinePhase313=0;float submarineShootSeconds313=0;bool submarineShooting313=false;
    float projectileVx60=0,projectileVy60=0,projectileAx60=0,projectileAy60=0,projectileAngle60=0;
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
    bool sourceSpeedAura41=false; // Source314 permanent origin-speed write, independent of uniqueSpeed.
    bool sourcePaperReturning59=false; // Actual DolphinPaper.Angry direction/uniqueSpeed4, persistent through death.
    bool vehicleStopped=false; // Actual source18 beforeDying/collider-off presentation.
    bool sourceCurse13=false; // Actual EffectType.ZombieCurse13 presence, shared by the GoldCurse component.
    bool sourceLoveEffect41=false; // Actual permanent EffectType.Love11 membership, independent of MC.
    bool sourceLostBroken41=false; // Actual IBreakableZombie.IsBroken95/96.
    uint8_t sourceBaseStatus41=0; // Actual source Zombie.theStatus for owners without a separate family status slot.
    bool sourceColliderEnabled41=true; // Actual Zombie.col.enabled, independent of temporary capture ownership.
    bool beforeDying=false; // Source base BodyTakeDamage latch, independent of deferred limb presentation.
    int32_t sourceStatusLevel=0; // Source Zombie.statusLevel(E0), distinct from current status(2C).
    MiasmaSourceLayer41 collisionLayer41=MiasmaSourceLayer41::Zombie; // Actual source root layer, never inferred from MC.
    float sourceTakeDamageMultiplier41=1,sourceFragileValue41=1,sourceArmor41=0;
    float sourceHypnoArmor41=0; // Actual previous ArmorBonus3 dictionary value.
    float sourceLevitationArmor41=0; // Actual previous ArmorBonus2 dictionary value.
    bool sourceFlyArmor41=false; // ArmorBonus4 previous value:0 or-200; overwrite, never stacked.
    bool sourceFragile41=false; // Actual mutable source fields; not native armor or HP deductions.
    uint8_t sourceFirstArmorType41=0,sourceSecondArmorType41=0; // Mutable source enums, independent of HP/native armor.
    bool sourceFirstArmorPresent41=false,sourceSecondArmorPresent41=false; // Actual source GameObject reference presence.
    bool sourceDisablePlant53Stopped41=false; // Actual child Collider2D.enabled=false latch.
    SourceStorm339State41 sourceStorm33941; // Actual independent skill/weapon/target fields; conditional339 wire.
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
    if(!SourceButterSpeed41Valid(FusionUsesSource41Zombie(data.kind),data.sourceButterSpeed41))return false;
    if(!SourceHoleSpeed41Valid(FusionUsesSource41Zombie(data.kind),data.sourceHoleSpeed41))return false;
    if((!FusionUsesSource41Zombie(data.kind)&&!data.sourceColliderEnabled41)||!SourceBaseStatus41FieldsValid(data.kind,data.sourceBaseStatus41))return false;
    if(data.sourceRead41<0||(!FusionUsesSource41Zombie(data.kind)&&data.sourceRead41))return false;
    if((data.sourceVoodooRate24741!=.5f&&data.sourceVoodooRate24741!=1.f&&data.sourceVoodooRate24741!=2.f)||
       ((!FusionUsesSource41Zombie(data.kind)||data.kind!=247)&&data.sourceVoodooRate24741!=1.f))return false;
    if(!SourceVoodooZombieType24741Valid(data.sourceVoodooType24741)||
       ((!FusionUsesSource41Zombie(data.kind)||data.kind!=247)&&data.sourceVoodooType24741))return false;
    if(!SourceArmedEye23341Valid(data.kind,data.sourceArmedEye23341)||!SourceGoldGarg241FlagsValid(data.kind,data.sourceGoldGarg241Flags)||
       (!FusionUsesSource41Zombie(data.kind)&&(data.sourceArmedEye23341||data.sourceGoldGarg241Flags)))return false;
    if(data.sourceDrownGargWeapons41>7||((!FusionUsesSource41Zombie(data.kind)||(data.kind!=76&&data.kind!=240))&&data.sourceDrownGargWeapons41)||
       (data.kind==76&&data.sourceDrownGargWeapons41!=0&&data.sourceDrownGargWeapons41!=7))return false;
    if(!FusionTrainingDummy54ViewValid(data.sourceTrainingDummy54)||
       ((!FusionUsesSource41Zombie(data.kind)||data.kind!=54)&&data.sourceTrainingDummy54!=FusionTrainingDummy54View{}))return false;
    if(!SourceCorner219RefShape41(data.sourceTargetCorner219_41)||(!FusionUsesSource41Zombie(data.kind)&&(data.sourceTargetCorner219_41.id||data.sourceTargetCorner219_41.token)))return false;
    if(data.sourceTowards41!=255&&(data.sourceTowards41>1||!FusionUsesSource41Zombie(data.kind)))return false;
    if(!std::isfinite(data.sourceHypnoArmor41)||(!FusionUsesSource41Zombie(data.kind)&&data.sourceHypnoArmor41!=0))return false;
    if(!std::isfinite(data.sourceLevitationArmor41)||(!FusionUsesSource41Zombie(data.kind)&&data.sourceLevitationArmor41!=0))return false;
    if(FusionUsesSource41Zombie(data.kind)&&(data.kind==105||data.kind==110||data.kind==215)&&data.firstArmorStage)return false;
    if(data.sourceLostBroken41&&data.kind!=93&&data.kind!=94&&data.kind!=95&&data.kind!=96&&data.kind!=99)return false;
    if(!SourceTimeBomb41Valid(data.sourceTimeBomb41))return false;
    if(!LawnFusionGenerated41::SourceDamage41MutableFactsValid({data.sourceTakeDamageMultiplier41,data.sourceFragileValue41,data.sourceArmor41,data.sourceFragile41})||
        (!FusionUsesSource41Zombie(data.kind)&&(data.sourceFlyArmor41||data.sourceTakeDamageMultiplier41!=1||data.sourceFragileValue41!=1||data.sourceArmor41!=0||data.sourceFragile41)))return false;
    if(!std::isfinite(data.sourceKelpRemaining41)||data.sourceKelpRemaining41<0||(!FusionUsesSource41Zombie(data.kind)&&(data.sourceKelpTimes41||data.sourceKelpRemaining41!=0)))return false;
    if(!std::isfinite(data.sourceAirCrashCount41)||((!FusionUsesSource41Zombie(data.kind)||(data.kind!=26&&!(data.kind>=327&&data.kind<=329)))&&data.sourceAirCrashCount41))return false;
    if(data.sourceBallistaBombs41.size()>65535||!SourceWaterSpray41Valid(data.sourceWaterSpray41)||!SourcePortalEffect41Valid(data.sourcePortal41))return false;
    for(const auto&bomb:data.sourceBallistaBombs41)if(!SourceBallistaBomb41Valid(bomb)||(bomb.report!=-1&&!FusionFindPlant(bomb.report)))return false;
    if(data.sourceEndoflameBlocks41<0||(data.kind!=259&&data.sourceEndoflameBlocks41))return false;
    if(data.kind==339&&FusionUsesSource41Zombie(339)){if(!SourceStorm339State41Valid(data.sourceStorm33941))return false;}
    else if(!(data.sourceStorm33941==SourceStorm339State41{}))return false;
    if((data.kind!=53||!FusionUsesSource41Zombie(53))&&data.sourceDisablePlant53Stopped41)return false;
    if((data.kind!=261||!FusionUsesSource41Zombie(261))&&data.sourceJacksonHeadFlip26141)return false;
    if(data.sourceSnowBoss22841&&(data.kind!=228||!FusionUsesSource41Zombie(228)))return false;
    if(data.sourceFireFlyCount41>20)return false;
    if(!MiasmaSourceLayerValid41(data.collisionLayer41))return false;
    if((!FusionUsesSource41Zombie(data.kind)||data.kind==94||data.kind==132||data.kind==220||data.kind==241||data.kind==249)&&data.sourceBaseAttackDamage41!=50)return false;
    if(data.sourceLevel41<1||data.sourceLevel41>7158278)return false;
    if(data.sourceFirstArmorType41>10||data.sourceSecondArmorType41>6)return false;
    if(data.sourceBlows41.size()>65535||(!data.sourceBlows41.empty()&&!FusionUsesSource41Zombie(data.kind)))return false;
    for(const auto& blow:data.sourceBlows41)if(!SourceBlow41StateValid(blow)||!SourceBlow41KindSupportsMode(data.kind,blow.mode))return false;
    const auto& head=data.paperHead;
    if(data.paperShootTicks>75||data.paperShootEvent>((data.kind==242||SourceGatlingPaper41Kind(data.kind))?5:2)||
        !std::isfinite(head.mAnimTime)||head.mAnimTime<0||head.mAnimTime>1||
        !std::isfinite(head.mAnimRate)||std::abs(head.mAnimRate)>10000||head.mLoopType>5||
        !LawnNet::NetZombieAnimStateFitsFrames(head,65535))return false;
    if(!head.mPresent&&(head.mDead||head.mFrameStart||head.mFrameCount||head.mAnimTime||
        head.mAnimRate||head.mLoopType||head.mLoopCount))return false;
    if(data.sourcePaperArmor41>2||data.sourcePaperShieldStage41>2||
        (data.sourcePaperArmor41&&!SpecialZombie269PaperModifierRecipient41(data.kind))||
        (data.kind!=81&&data.kind!=82&&data.sourcePaperShieldStage41))return false;
    if(data.kind!=104&&data.kind!=242&&!SourceGatlingPaper41Kind(data.kind)&&(data.paperShootTicks||data.paperShootEvent||head.mPresent))return false;
    for(float v:{data.projectileVx60,data.projectileVy60,data.projectileAx60,data.projectileAy60,data.projectileAngle60})
        if(!std::isfinite(v)||std::abs(v)>100000||(data.kind!=60&&v!=0))return false;
    if(data.submarinePhase313>3||!std::isfinite(data.submarineShootSeconds313)||data.submarineShootSeconds313<0||data.submarineShootSeconds313>1.5f||
        (data.kind!=313&&(data.submarinePhase313||data.submarineShootSeconds313||data.submarineShooting313)))return false;
    if(!std::isfinite(data.submarineShootSeconds311)||data.submarineShootSeconds311<0||data.submarineShootSeconds311>.6f||
        (data.kind!=311&&(data.submarineShootSeconds311||data.submarineShooting311)))return false;
    if(data.sourcePaperReturning59&&(data.kind!=59||!FusionUsesSource41Zombie(59)))return false;
    if(data.kind!=18&&data.vehicleStopped)return false;
    if(data.kind!=222&&((data.sourceStatusLevel<0&&!(data.kind==205&&data.sourceStatusLevel== -10))||data.sourceStatusLevel>1000000))return false;
    const bool flag41=data.kind==1&&FusionUsesSource41Zombie(1);
    const bool cone41=(data.kind==2||data.kind==4)&&FusionUsesSource41Zombie(data.kind);
    const bool snow41=IsFusionSnowZombie41Kind(data.kind);
    if(snow41&&GetNativeSourceZombieCarrier(data.kind)<0)return false;
    if((flag41?data.firstArmorStage>1:cone41?data.firstArmorStage>2:FusionSourcePickaxe41Kind(data.kind)?data.firstArmorStage>(data.kind==58?8:2):snow41?!FusionSnowZombie41AppearanceValid(data.kind,data.firstArmorStage):((SourceGatlingPaper41Kind(data.kind)||data.kind==242||data.kind==59||data.kind==78||FusionDayZombie273RollingFlag41(data.kind)||data.kind==125||data.kind==98||FusionSourceElephant41Kind(data.kind)||FusionSourceIceZombie41Kind(data.kind)||FusionSourceBlackFootball41Kind(data.kind)||data.kind==80||data.kind==82||data.kind==79||data.kind==87||data.kind==9||data.kind==111||data.kind==109||data.kind==5||data.kind==15||data.kind==104||data.kind==30||data.kind==105||data.kind==110||data.kind==215)?data.firstArmorStage>2:data.firstArmorStage!=0))||!FindFusionZombieProfile(data.kind)||!data.instanceToken||
        !std::isfinite(data.originSpeed)||data.originSpeed<(FusionUsesSource41Zombie(data.kind)?0.f:kFusionZombieMinimumOriginSpeed)||
        (!FusionUsesSource41Zombie(data.kind)&&data.originSpeed>(data.sourceSpeedAura41?8.f:(flag41||FusionDayZombie273RollingFlag41(data.kind))?kFusionZombieMaximumOriginSpeed*1.3f:(data.kind==3||data.kind==122)&&FusionUsesSource41Zombie(data.kind)?2*kFusionZombieMaximumOriginSpeed:data.kind==125?3*kFusionZombieMaximumOriginSpeed:data.kind==220?3.3f:data.kind==30?2*kFusionZombieMaximumOriginSpeed:kFusionZombieMaximumOriginSpeed))||!FusionZombieHealthFitsMaximum(data.health,maximumHealth,data.kind==241&&FusionUsesSource41Zombie(data.kind))||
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
// Same complete per-request resource/terrain/capacity guard as the factory,
// before origin-speed RNG or allocation; does not reserve a future slot.
bool CanSpawnNativeSourceZombie(Board*,const NativeSourceZombieSpawnRequest&);
Zombie* SpawnNativeSourceZombie(Board* board,const NativeSourceZombieSpawnRequest& request);
Zombie* TrySpawnNativeAdventureWaveVariant(Board* board, int nativeType, int row, int wave, bool allowVehicle);
int GetNativeSourceZombieCarrier(uint16_t kind);
bool IsNativeSourceZombie(const Zombie* zombie);
// Facing is independent of allegiance. Existing family state remains the sole
// receiver where it already owns the real source rotation/turn callbacks.
bool TryGetNativeSourceFacing41(const Zombie*,bool& right);
bool NativeSourceFacingRight41(const Zombie*);
bool SetNativeSourceFacing41(Zombie*,bool right);
bool SetNativeSourceScared41(Zombie*,float speeder=2.f);
// Exact effective slot69 refresh only; never routes through armor damage/fall.
bool RefreshNativeSourceFirstArmorBroken41(Zombie*);
bool ApplyNativeSourceZombie111Armor(Zombie*,int damage,int& remaining);
bool UpdateNativeSourceProjectile60(Zombie*);
Zombie* SpawnNativeSourceProjectile60(Board*,int row,float x,float y,float vx,float vy,float ax,float ay);
bool EmitNativeSpecialZombie269VehicleFx(Zombie*,uint16_t sourceParticle,float x,float y);
bool GetNativeSpecialZombie269PlantTraits(const Plant*,bool& isCaltrop,bool& isNut,int& sourceLevel);
void RefreshNativeSpecialZombie269PaperArmor(Zombie*);

// Root calls this before UpdatePlaying's positive-health assertion. True means
// a typed source death was admitted; caller skips the rest of that live update.
bool UpdateNativeSourceZombieHealth(Zombie* zombie);
// True means typed source subtraction was handled, including authority refusal;
// caller must not also execute the native mBodyHealth -= damage statement.
bool ApplyNativeSourceZombieBodyDamage(Zombie* zombie,int damage);
bool UpdateNativeSourcePickaxeProgress41(Zombie*,float sourceDigSpeed);
bool UpdateNativeHypnoPickaxe75Progress41(Zombie*);
bool RetireAndEmitNativeHypnoFireRow41(Zombie*);
bool NativeSourcePickaxeBite41(Zombie*);
bool ApplyNativeSourceNoLimbBody41(Zombie*,int damage);
int GetNativeSourceZombieBiteDamage(const Zombie* zombie,int nativeDamage);
// Root replaces only the typed1022 raw integer-halving block with this call.
// False rejects atomically; do not fall back to raw mutation for a typed actor.
// Same admitted BeSmall: float HP, integer max/armor and existing native scale.
bool TryShrinkNativeSourceZombie(Zombie* zombie);

// Return true only for typed actors; old native NORMAL test controls fall through.
bool UpdateNativeSourceZombieAnimation(Zombie* zombie);
bool StartNativeSourceZombieWalk(Zombie* zombie,int blendTime);
bool UpdateNativeSourceZombieWalking(Zombie* zombie);
bool ApplyNativeSourceAirCrash41(Zombie*,float value);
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
