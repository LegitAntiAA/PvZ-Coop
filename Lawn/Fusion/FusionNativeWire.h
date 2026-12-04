#include "FusionTravelBuff360Rules.h"
#ifndef LAWN_FUSION_NATIVE_WIRE_H
#define LAWN_FUSION_NATIVE_WIRE_H

#include "FusionNative.h"
#include "FusionCannon268Rules.h"
#include "FusionNativeProjectileMetadata.h"
#include "FusionNative313Snapshot.h"
#include "FusionBoss361Wire.h"
#include "FusionNativeCapturedSourcePlant314.h"
#include <cmath>
#include <limits>

namespace LawnNet { class NetBuffer; }

namespace LawnFusion
{
constexpr uint16_t kNativeFusionSnapshotVersion=42;
constexpr size_t kNativeFusionSnapshotHeaderBytes=24;
constexpr size_t kNativeFusionSnapshotMaximumDecodedBytes=2*1024*1024;

inline bool NativeSnapshotPlantSourceAttack41Valid(const NativePlantData& data)
{
    // The real initializer may temporarily own an unready timeline. A wire
    // record must already support client adoption before the raw body changes.
    return NativePlantSourceAttack41Valid(data)&&!(FusionUsesSource41Plant(data.kind)&&data.kind==937&&(!data.sourceLaserUmbrella937_41.ready||!data.sourceAttack41.timeline.ready))&&!(FusionUsesSource41Plant(data.kind)&&data.kind==942&&(!data.sourceIFVIronPuff942_41.ready||!data.sourceAttack41.timeline.ready))&&!(FusionUsesSource41Plant(data.kind)&&SourceHypnoCattail993Kind41(data.kind)&&(!data.sourceHypnoCattail993_41.ready||!data.sourceHypnoCattailRig993_41.ready||data.sourceAttack41.policy!=SourcePlantAttack41Policy::Shooter))&&
        !(FusionUsesSource41Plant(data.kind)&&data.kind==952&&data.sourceAttack41.policy==SourcePlantAttack41Policy::Shooter&&data.sourceAttack41.interval==3.f)&&
        (data.sourceAttack41.policy==SourcePlantAttack41Policy::Unbound||
            ((data.sourceAttack41.policy==SourcePlantAttack41Policy::DamageOnly||(FusionUsesSource41Plant(data.kind)&&SourceHypnoCattail993Kind41(data.kind)&&data.sourceHypnoCattail993_41.ready&&SourceHypnoCattail993AttackValid41(data.sourceAttack41))||
                (FusionUsesSource41Plant(data.kind)&&SourcePotPlainLobber41Kind(data.kind)&&
                 data.sourceAttack41.policy==SourcePlantAttack41Policy::PlainPlant&&!data.sourceAttack41.timeline.ready)||
                data.sourceAttack41.timeline.ready)&&data.sourceDamage41.ready&&data.sourceTagsReady41));
}

// Capture the real host native clock only after its full-generation identity
// is established. Other families retain their own native clocks and zero mirror.
inline bool TryCaptureNativePlantAbilityCooldown41(const NativePlantData& before,
    uint32_t generation,int actualCountdown,NativePlantData& out)
{
    if(!generation||before.instanceToken!=generation||!NativePlantAbilityCooldown41Valid(before))return false;
    auto captured=before;
    if(NativePlantHasSourceAbilityCooldown41(before.kind))
    {if(actualCountdown<0||actualCountdown>(NativePlantHasSourcePotCooldown41(before.kind)?50:1500))return false;captured.sourceAbilityCooldown41=uint16_t(actualCountdown);}
    out=captured;return true;
}

// Host-only mirror capture: raw projectile age/velocity are NOT in35B wire.
inline bool TryCaptureNativeMiasma41(const NativeWorld269Miasma41State& before,uint32_t generation,
    int age,float vx,float vy,float vz,float az,NativeWorld269Miasma41State& out)
{
    auto s=before;s.ageTicks=age;
    if(!generation||s.instanceToken!=generation||!NativeWorld269Miasma41StateValid(s)||
       vx!=0||vy!=0||vz!=0||az!=0)return false;
    out=s;return true;
}
// Only actually transmitted raw fields; caller supplies native render order.
inline bool NativeMiasma41RawValid(int rows,int row,int type,int motion,float x,float y,float z,
    float shadow,float rotation,float rotationSpeed,uint8_t flags,int order,int expectedOrder)
{
    return (rows==5||rows==6)&&row>=0&&row<rows&&type==PROJECTILE_PEA&&motion==MOTION_STAR&&
        std::isfinite(x)&&std::isfinite(y)&&std::isfinite(z)&&std::isfinite(shadow)&&
        x>=-1024&&x<=2048&&y>=-1024&&y<=2048&&std::abs(shadow)<=4096&&z==0&&
        rotation==0&&rotationSpeed==0&&!(flags&~1)&&order==expectedOrder&&std::abs(shadow-(y+20))<=.001f;
}
inline bool TryRegisterNativeMiasma41Row(int row,int rows,uint8_t& mask)
{
    if((rows!=5&&rows!=6)||row<0||row>=rows||(mask&(1u<<row)))return false;
    mask|=uint8_t(1u<<row);return true;
}

struct NativeWheat269Snapshot {bool isFromWheat=false;float wheatTime=0;bool source41=false;uint8_t wheatType41=0;float effect100Remaining41=-1;int32_t count41=0;};
struct NativeRollingActor269Snapshot:NativeRollingActor269State {int health=4000;}; // Actual native HP mirror, including source negative HP.
// Pure admission of actual native raw fields; no timer or actor is duplicated.
inline bool NativeEquipmentRawClockValid(const NativeEquipmentData& d,int age,int fullLifetime,uint16_t prefixLifetime)
{
    return age>=0&&fullLifetime>=0&&fullLifetime<=age&&d.phaseStartAge>=0&&d.phaseStartAge<=age&&
        prefixLifetime==(fullLifetime>65535?65535:fullLifetime);
}
inline bool NativeProjectileRawRotationValid(const NativeProjectileData& d,ProjectileType type,ProjectileMotion motion,float rotation,float rotationSpeed,
    const NativeStar269ProjectileState* star=nullptr)
{
    if(!std::isfinite(rotation)||!std::isfinite(rotationSpeed)||std::abs(rotation)>100000.f||std::abs(rotationSpeed)>100000.f)return false;
    if(NativeSourceProjectilePhysicalMode41(d))return NativeProjectileMetadataValid(d,type,motion,star)&&std::abs(rotationSpeed)<=6.283186f;
    if(star)return NativeProjectileMetadataValid(d,type,motion,star)&&rotationSpeed>=0&&rotationSpeed<=6.283186f;
    if(IsFusionCannon268Way14(d.kind))return d.specialType==14&&type==PROJECTILE_COBBIG&&motion==MOTION_LOBBED&&
        FusionCannon268RotationValid(rotation)&&rotationSpeed==0;
    if(d.kind==41||d.kind==42)return type==PROJECTILE_STAR&&
        motion==(d.kind==42&&d.specialType==6?MOTION_HOMING:MOTION_STAR)&&
        NativeProjectileMetadataValid(d,type,motion)&&rotationSpeed>=0&&rotationSpeed<=6.283186f;
    if(d.sourceRevision41&&SourceSpruce41Projectile(d.kind))return NativeProjectileMetadataValid(d,type,motion)&&std::abs(rotationSpeed)<=6.283186f;
    if(d.kind==94)return type==PROJECTILE_PEA&&((d.specialType==16&&motion==MOTION_HOMING)||(d.specialType==2&&motion==MOTION_STAR))&&std::abs(rotationSpeed)<=6.283186f;
    return true;
}
// Only metadata for the same native snapshot records. Position, integer health,
// sun balance and live packet cooldowns remain in NETMSG_SNAPSHOT's native body.
template <typename T> struct NativeSnapshotRecord
{
    uint16_t id = 0;
    T data;
};

struct NativeSnapshotFrame
{
    FusionTravelBuff360Ledger travelBuff369;
    float travelBuffCooldown369=0;
    FusionAdventureSession273 adventure;
    bool sourceLuckyBlover22941=false;
    uint8_t sourceSwordTools24441=7;
    uint32_t sourceTimeStartNativeTick41=0;
    float sourceTimeAnchor41=0;
    float sourceIceDoomFreezeTime41=0;
    uint64_t sourceTreasureCells1296_41=0;
    SourcePumpinerDictionary41 sourceEndChestDictionary41;
    SourcePumpinerChestOpen41 sourcePumpinerChestOpen41;
    SourcePaintingOpen210_41 sourcePaintingOpen210_41;
    SourceLaserBall937Registry41 sourceLaserBalls937_41;
    std::vector<SourceCorner219GridCell41> sourceCornerGrid219_41;
    float sourceSolarCountDown41=30.f;
    bool sourceMagicSnowUpgrade41=false;
    uint32_t epoch = 0;
    uint8_t background = BACKGROUND_1_DAY;
    bool selectionCommitted = false;
    FusionBankState selection;
    std::vector<NativeSnapshotRecord<NativePacketData>> packets;
    // One-shot death flags accompany the same native plant generation.
    std::vector<NativeSnapshotRecord<NativePlantData>> plants;
    // Source phase/hot state and last Torch identity accompany the same native actor.
    std::vector<NativeSnapshotRecord<NativeProjectileData>> projectiles;
    // Subset of the native Zombie records; exact real counters, no extra clock.
    std::vector<NativeSnapshotRecord<NativeZombieColdData>> coldZombies;
    std::vector<NativeSnapshotRecord<NativeZombieButterData>> butterZombies;
    std::vector<NativeSnapshotRecord<NativeZombieActionData>> zombieActions;
    std::vector<NativeSnapshotRecord<NativeCoinData>> coins;
    std::vector<NativeSnapshotRecord<NativeEquipmentData>> equipmentCoins;
    std::vector<NativeSnapshotRecord<NativeEquipmentPlantState>> equipmentPlants;
    // Full-generation identity of each real raw Zombie, independent of source NPC type.
    std::vector<NativeSnapshotRecord<uint32_t>> zombieIdentities;
    int money = 3000;
    uint16_t temporaryLightLevel = 0;
    std::array<NativeGloveHold, kFusionBankPlayers> gloveHolds{};
    int gloveCooldownTicks = 0;
    // Source Garlic phase/captured rows; clients adopt, never tick this state.
    std::vector<NativeSnapshotRecord<GarlicActionState>> garlicZombies;
    // Source identity/float truth for existing native Zombie generations only.
    std::vector<NativeSnapshotRecord<NativeSourceZombieData>> sourceZombies;
    std::vector<NativeSnapshotRecord<NativeDayZombie273State>> dayZombies273;
    // Canonical Jackson presentation; private references and cursors stay host-only.
    std::vector<NativeSnapshotRecord<FusionNightZombie281View>> nightZombies281;
    // Same real actors; countdown/blend/box presentation only, never host cursors.
    std::vector<NativeSnapshotRecord<FusionJackbox300View>> jackboxZombies300;
    std::vector<NativeSnapshotRecord<NativeSourceGraph313Snapshot>> sourceGraphs313;
    std::vector<NativeSnapshotRecord<FusionWaterZombie313View>> waterZombies313;
    std::vector<NativeSnapshotRecord<NativeHeavyZombie313Snapshot>> heavyZombies313;
    std::vector<NativeSnapshotRecord<FusionExtendedZombie313View>> extendedZombies313;
    std::vector<NativeSnapshotRecord<FusionBoss361View>> bossZombies361;
    NativeBossRoom366 bossRoom366;
    std::vector<NativeSnapshotRecord<FusionSourceObstacle313View>> sourceObstacles313;
    std::vector<NativeSnapshotRecord<CapturedSourcePlant314View>> capturedPlants314;
    float sourceGoldDropPoints41=0;int sourceGoldCurseDueWave41=0,sourceGoldCurseLeaderWave41=-1,sourceGoldCurseRewardWave41=-1;
    int32_t sourceGoldSpCurseDueWave41=0,sourceGoldSpCurseRewardWave41=-1;
    float sourcePoints=500;
    FusionExtendedBoard313State extendedBoard313;
    std::vector<NativeSnapshotRecord<NativeStar269PlantState>> star269Plants;
    std::vector<NativeSnapshotRecord<NativeStar269ProjectileState>> star269Projectiles;
    std::vector<NativeSnapshotRecord<NativeDoom269PlantState>> doom269Plants;
    std::vector<NativeSnapshotRecord<NativeCompanion269State>> companions269;
    std::vector<NativeSnapshotRecord<NativeCompanions269PlantState>> companionPlants269;
    std::vector<NativeSnapshotRecord<NativeWorld269PlantState>> worldPlants269;
    std::vector<NativeSnapshotRecord<NativeWorld269BeamState>> worldBeams269;
    std::vector<NativeSnapshotRecord<NativeDroppedCard269Data>> droppedCards269;
    std::vector<NativeSnapshotRecord<NativeRollingActor269Snapshot>> rollingPlants269;
    std::vector<NativeSnapshotRecord<NativeFertilize269Data>> fertilizeCoins269;
    NativeWorldRemainder269BoardState worldRemainder269Board;
    bool goldHypnoSummoned=false;
    std::vector<NativeSnapshotRecord<NativeWorldRemainder269AuxState>> worldRemainder269Aux;
    std::vector<NativeSnapshotRecord<NativeWorldRemainder269ShotState>> worldRemainder269Shots;
    // Source flag/time on the same real plant; host-only lastTick is never serialized.
    std::vector<NativeSnapshotRecord<NativeWheat269Snapshot>> wheatPlants269;
    std::vector<NativeSnapshotRecord<NativeWorld269Miasma41State>> worldMiasmas41;
};

bool ValidateNativeSnapshotFrame(const NativeSnapshotFrame& frame,
    const std::vector<FusionBankEligibleCard>& eligible);
// Host capture only: a destroyed Unity-style target becomes a null reference
// on the outgoing presentation copy. Encode/decode never repair untrusted data.
void ProjectNativeStar269LiveTargets(NativeSnapshotFrame& frame);
// Encode replaces the complete native body only on success. Decode commits
// neither the input cursor nor either output on failure. The original body is
// length bounded and checksummed before its existing incremental decoder runs.
bool EncodeNativeSnapshot(const NativeSnapshotFrame& frame,
    const std::vector<FusionBankEligibleCard>& eligible, LawnNet::NetBuffer& nativeBody);
bool DecodeNativeSnapshot(LawnNet::NetBuffer& wire,
    const std::vector<FusionBankEligibleCard>& eligible, uint32_t expectedEpoch,
    NativeSnapshotFrame& frame, LawnNet::NetBuffer& nativeBody);
}

#endif
