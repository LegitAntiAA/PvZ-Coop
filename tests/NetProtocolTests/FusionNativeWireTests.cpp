#include "NativeSnapshotFixture41.h"
#include "FusionNativeWireTests.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Fusion/FusionProducerRules.h"
#include "../../Lawn/Fusion/FusionRollingActors269Rules.h"
#include "../../Lawn/Fusion/FusionSplitShooterRules.h"
#include "../../Lawn/Fusion/FusionFireRules.h"
#include "../../Lawn/Fusion/FusionDeathRules.h"
#include "../../Lawn/Fusion/FusionChomperRules.h"
#include "../../Lawn/Fusion/FusionLobberRules.h"
#include "../../Lawn/Fusion/FusionShooterTiming.h"
#include "../../Lawn/Fusion/FusionMoneyRules.h"
#include "../../Lawn/Fusion/FusionPoisonRules.h"
#include "../../Lawn/Fusion/FusionEconomyRules.h"
#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include "../../Lawn/Fusion/FusionNativeDayZombie273.h"
#include "../../Lawn/Fusion/FusionNativeEquipment268.h"
#include "../../Lawn/Fusion/FusionChomper268Rules.h"
#include "../../Lawn/Fusion/FusionShulk268Rules.h"
#include "../../Lawn/Fusion/FusionExtras268Rules.h"
#include "../../Lawn/Net/NetCommon.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <limits>
#include <utility>
#include <source_location>
#include <cmath>

namespace
{
using LawnFusion::kNativeFusionSnapshotHeaderBytes;
using LawnFusion::kNativeFusionSnapshotMaximumDecodedBytes;
uint32_t SnapshotMeta32(const LawnNet::NetBuffer& b)
{return uint32_t(b.mData[8])|(uint32_t(b.mData[9])<<8)|(uint32_t(b.mData[10])<<16)|(uint32_t(b.mData[11])<<24);}
void RepairEnvelope32(LawnNet::NetBuffer& b)
{
    if(b.Size()<LawnFusion::kNativeFusionSnapshotHeaderBytes)return;
    const uint32_t length=uint32_t(b.Size()-LawnFusion::kNativeFusionSnapshotHeaderBytes);
    const uint32_t hash=LawnNet::NetFnv1a32(b.Data()+LawnFusion::kNativeFusionSnapshotHeaderBytes,length);
    for(unsigned byte=0;byte<4;++byte){b.mData[16+byte]=uint8_t(length>>(8*byte));b.mData[20+byte]=uint8_t(hash>>(8*byte));}
}

FusionNativeWireTestResult result;
// These offset fixtures have empty Star/Doom/Companion/World/Card/Rolling/Fert
// vectors. FNS23 adds a16-byte Board singleton and two U16 counts to FNS22.
// FNS30 suffix: six empty313 vectors, four source/board scalars, then
// empty Boss vector,33 canonical room bytes and absent Travel ledger Bool.
// FNS42 adds actual GoldDrop F32 and five signed due-wave I32 defaults.
constexpr size_t empty313TailBytes=6*2+6*4+4*4+2+33+1+2;
constexpr size_t empty269FamilyCountBytes=10*2+20+2+2+2+2+empty313TailBytes;
constexpr size_t emptyNight291CountBytes=4+empty313TailBytes; // Jackson/Jackbox counts +313 suffix after Day.
constexpr size_t emptyJackbox306CountBytes=2+empty313TailBytes;
constexpr size_t disabledAdventureSessionBytes=1; // FNS26, after temporaryLightLevel and before Garlic.
void Check(bool condition, int line)
{
    ++result.mChecks;
    if (!condition) { ++result.mFailures; std::printf("    Native Fusion wire check failed line=%d\n", line); }
}
#define CHECK(condition) Check(!!(condition), __LINE__)

const std::vector<LawnFusion::FusionBankEligibleCard> eligible = {
    {0, false, 100, 7.5f}, {0, true, 200, 7.5f}, {1, false, 50, 7.5f}, {1, true, 100, 7.5f}};

LawnFusion::NativeSnapshotFrame Example()
{
    using namespace LawnFusion;
    FusionSeedBank bank;
    bank.Open(19, 1, eligible, 3);
    bank.Choose(19, 0, 0, false); bank.Choose(19, 0, 1, false);
    bank.Choose(19, 1, 0, true); bank.Choose(19, 1, 1, true);
    bank.SetReady(19, 0, true); bank.SetReady(19, 1, true);
    bank.CommitIntro(19); bank.BeginPlaying(19);
    NativeSnapshotFrame frame;
    frame.epoch = 19; frame.selectionCommitted = true; frame.selection = bank.State();
    for (const auto& selected : frame.selection.packets)
    {
        NativePacketData data;
        data.selectionId = selected.id; data.kind = selected.kind; data.isExtra = selected.isExtra;
        data.owner = selected.owner; data.randomOrigin = selected.randomOrigin;
        data.price = selected.price; data.rechargeSeconds = selected.rechargeSeconds;
        frame.packets.push_back({(uint16_t)(selected.id + 10), data});
    }
    NativePlantData plant;plant.instanceToken=0x10001u;
    plant.kind = 1000; plant.firstParent = 0; plant.secondParent = 1;
    plant.packetId = 13; plant.owner = 1; plant.productionTicks = 2500;
    plant.idleSeconds = 2.5f; plant.shootSeconds = 0.2f;
    LawnFusion::Test::CaptureNativePlantHealthFixture41(plant);frame.plants.push_back({21, plant});
    NativeProjectileData projectile; projectile.kind = 8; projectile.damage = 100; projectile.sunOnHit = 5;
    frame.projectiles.push_back({31, projectile}); frame.coins.push_back({41, 5});
    return frame;
}

// Finite Source OnCreate/PotEffects fixture group. This captures the real
// canonical damage/tag state; native Lobber phase time remains shootSeconds.
bool InitializeWireLobberFixture41(LawnFusion::NativePlantData& data)
{
    using namespace LawnFusion;
    switch(data.kind){case 26:case 32:case 1116:case 28:case 1111:case 1113:
        case 1121:case 1124:case 1134:case 1138:case 1141:break;default:return false;}
    const auto*definition=FusionFindPlant(data.kind);if(!definition||!definition->hasStats)return false;
    auto next=data;
    if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,definition->damage,0,0,next.sourceAttack41)||
       !Source41Generated::TryGetPlantTags41(data.kind,next.sourceTags41))return false;
    next.sourceTagsReady41=true;next.sourceDamage41.ready=true;
    float ordinary=0,enhanced=0;
    if(SourceCabbagePot41Values(data.kind,ordinary,enhanced)){
        next.sourceAttack41.policy=SourcePlantAttack41Policy::PlainPlant;next.sourceAttack41.interval=ordinary;
    }
    // The fixture cell contains no Pot. Actual Corn/Melon effects restore
    // their default probability4 and no sputter in this case.
    if(SourceCornPot41Kind(data.kind))next.sourceButterP41=4;
    if(SourceMelonPot41Kind(data.kind))next.sourceMelonSputter41=false;
    LawnFusion::Test::CaptureNativePlantHealthFixture41(next,definition->maxHealth,definition->maxHealth);
    if(!NativePlantSourceAttack41Valid(next)||!NativePlantSourceAttribute41Valid(next))return false;
    data=std::move(next);return true;
}

// Captured DTO facts of the real Source Lobber emitter, after the common
// PrepareNativeProjectileSource41 scalar preparation and captured-attack mark.
// That actor-facing entry lives in Native.cpp (not this pure unit target).
// This helper constructs test data only; the real metadata validator decides
// admission. No fake native factory, entity callback or successful stub exists.
bool CaptureWireLobberPayloadFixture41(LawnFusion::NativeProjectileData& data,uint16_t from,int raw)
{
    using namespace LawnFusion;auto next=data;
    next.sourceRevision41=true;next.sourceBlackHole41={};next.sourceFromType41=from;next.sourceMovingWay41=8;
    next.sourceBulletStatus41=0;next.sourceNativeAge41=next.sourceExistAnchorAge41=0;next.sourceExistBaseSeconds41=0;
    next.sourceCapturedAttack41=true;next.damage=raw;next.sunOnHit=0;
    if(!NativeProjectileSource41FieldsValid(next))return false;data=std::move(next);return true;
}

bool InitializeWireDamageFixture41(LawnFusion::NativePlantData& data)
{
    using namespace LawnFusion;
    switch(data.kind){case 10:case 251:case 255:case 915:case 1139:case 1129:break;default:return false;}
    const auto* d=FusionFindPlant(data.kind);
    if(!d||!d->hasStats||!FusionUsesSource41Plant(data.kind))return false;
    if(!TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,d->damage,0,0,data.sourceAttack41)||
        !Source41Generated::TryGetPlantTags41(data.kind,data.sourceTags41))return false;
    data.sourceDamage41.ready=data.sourceTagsReady41=true;
    LawnFusion::Test::CaptureNativePlantHealthFixture41(data,d->maxHealth,d->maxHealth);return true;
}

// Test-only locators inspect the real, uncompressed codec result. Source
// records have conditional fields; no fixed record stride is assumed.
bool FindWirePrefix41(const LawnNet::NetBuffer& wire,const LawnNet::NetBuffer& prefix,size_t& offset)
{
    if(wire.Size()<kNativeFusionSnapshotHeaderBytes||wire.mData[6]||!prefix.Size())return false;
    const size_t end=kNativeFusionSnapshotHeaderBytes+SnapshotMeta32(wire);
    if(end>wire.Size()||prefix.Size()>end-kNativeFusionSnapshotHeaderBytes)return false;
    size_t found=0,count=0;
    for(size_t at=kNativeFusionSnapshotHeaderBytes;at+prefix.Size()<=end;++at)
        if(std::equal(prefix.mData.begin(),prefix.mData.end(),wire.mData.begin()+at)){found=at;++count;}
    if(count!=1)return false;offset=found;return true;
}

template<class Mutate> bool FindWireScalar41(const LawnNet::NetBuffer& wire,size_t width,Mutate mutate,size_t& offset)
{
    using namespace LawnFusion;
    if(wire.Size()<kNativeFusionSnapshotHeaderBytes||wire.mData[6])return false;
    auto input=wire;input.mReadPos=0;NativeSnapshotFrame frame;LawnNet::NetBuffer body;
    if(!DecodeNativeSnapshot(input,eligible,19,frame,body)||!mutate(frame))return false;
    auto probe=body;
    if(!EncodeNativeSnapshot(frame,eligible,probe)||probe.Size()!=wire.Size()||probe.mData[6]||SnapshotMeta32(probe)!=SnapshotMeta32(wire))return false;
    const size_t end=kNativeFusionSnapshotHeaderBytes+SnapshotMeta32(wire);size_t first=end,last=0;
    for(size_t at=kNativeFusionSnapshotHeaderBytes;at<end;++at)
        if(wire.mData[at]!=probe.mData[at]){first=(std::min)(first,at);last=at;}
    if(first==end||last-first>=width)return false;offset=first;return true;
}

struct WirePlantFields41
{
    size_t record=0,production=0,pending=0,producer=0,death=0;
    size_t idle=0,shoot=0,animation=0,token=0,shot=0,rage=0,bag=0,mode=0;
};
bool FindWirePlant41(const LawnNet::NetBuffer& wire,uint16_t id,WirePlantFields41& fields)
{
    using namespace LawnFusion;
    auto input=wire;input.mReadPos=0;NativeSnapshotFrame frame;LawnNet::NetBuffer body;
    if(!DecodeNativeSnapshot(input,eligible,19,frame,body))return false;
    const auto actor=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==id;});
    if(actor==frame.plants.end())return false;const auto& d=actor->data;
    // These fixtures do not use the three variable components preceding the
    // ordinary prefix. Refuse them explicitly rather than guessing an offset.
    if(FusionUsesSource41Plant(d.kind)&&(d.kind==937||d.kind==942||d.kind==1487))return false;
    LawnNet::NetBuffer prefix;prefix.WriteU16(id);prefix.WriteU16(d.kind);
    if(FusionUsesSource41Plant(d.kind)){
        if(d.kind==926)prefix.WriteI32(d.sourceCattailLourCount926_41);
        prefix.WriteI32(d.sourceShootingLevel41);
    }
    prefix.WriteU16(d.firstParent);prefix.WriteU16(d.secondParent);prefix.WriteU16(d.packetId);
    prefix.WriteU8(d.owner);prefix.WriteU8(d.randomOrigin);
    const auto production=prefix.Size();prefix.WriteI32(d.productionTicks);prefix.WriteI32(d.pendingProductionTicks);
    prefix.WriteU8(d.producerRewardFlags);prefix.WriteU8(d.deathEventFlags);
    WirePlantFields41 next;
    if(!FindWirePrefix41(wire,prefix,next.record))return false;
    next.production=next.record+production;next.pending=next.production+4;next.producer=next.production+8;next.death=next.production+9;
    if(!FindWireScalar41(wire,4,[&](NativeSnapshotFrame& f){
        auto p=std::find_if(f.plants.begin(),f.plants.end(),[&](const auto& p){return p.id==id;});
        if(p==f.plants.end())return false;
        p->data.animationSpeed=std::nextafter(p->data.animationSpeed,p->data.animationSpeed>=1.1f?0.f:std::numeric_limits<float>::infinity());
        return true;
    },next.animation))return false;
    next.idle=next.animation-8;next.shoot=next.animation-4;next.token=next.animation+8;
    next.shot=next.animation+12;next.rage=next.animation+16;next.bag=next.animation+18;next.mode=next.animation+20;
    if(next.mode>=wire.Size())return false;fields=next;return true;
}

bool FindWireProjectile41(const LawnNet::NetBuffer& wire,uint16_t id,size_t& offset)
{
    using namespace LawnFusion;auto input=wire;input.mReadPos=0;NativeSnapshotFrame frame;LawnNet::NetBuffer body;
    if(!DecodeNativeSnapshot(input,eligible,19,frame,body))return false;
    const auto p=std::find_if(frame.projectiles.begin(),frame.projectiles.end(),[&](const auto& p){return p.id==id;});
    if(p==frame.projectiles.end())return false;
    LawnNet::NetBuffer prefix;prefix.WriteU16(id);prefix.WriteU16(p->data.kind);prefix.WriteI32(p->data.damage);
    prefix.WriteI32(p->data.sunOnHit);prefix.WriteU8(p->data.specialType);prefix.WriteU8(p->data.fireState);
    prefix.WriteU16(p->data.lastTorchId);prefix.WriteU32(p->data.lastTorchToken);
    return FindWirePrefix41(wire,prefix,offset);
}

bool FindWireCold41(const LawnNet::NetBuffer& wire,uint16_t id,const LawnFusion::NativeZombieColdData& d,size_t& offset)
{
    LawnNet::NetBuffer prefix;prefix.WriteU16(id);prefix.WriteI32(d.level);prefix.WriteI32(d.threshold);
    prefix.WriteI32(d.chilledTicks);prefix.WriteI32(d.frozenTicks);return FindWirePrefix41(wire,prefix,offset);
}
bool FindWireAction41(const LawnNet::NetBuffer& wire,uint16_t id,size_t& offset)
{
    using namespace LawnFusion;auto input=wire;input.mReadPos=0;NativeSnapshotFrame frame;LawnNet::NetBuffer body;
    if(!DecodeNativeSnapshot(input,eligible,19,frame,body))return false;
    const auto actor=std::find_if(frame.zombieActions.begin(),frame.zombieActions.end(),[&](const auto& p){return p.id==id;});
    if(actor==frame.zombieActions.end())return false;const auto& d=actor->data;
    LawnNet::NetBuffer prefix;prefix.WriteU16(id);prefix.WriteU8(d.sourceGold41);prefix.WriteU8(d.sourceGoldDropCommitted41);
    prefix.WriteF32(d.sourceGoldCurseRemaining41);prefix.WriteI32(d.sourceGoldCurseReward41);
    prefix.WriteI32(d.sourceSuperHypnoTransformAnchorAge41);prefix.WriteF32(d.sourceSeaMarkRemaining41);
    prefix.WriteU8(d.colorMask);prefix.WriteF32(d.scale);prefix.WriteU8(d.doomOnDeath);prefix.WriteU8(d.garlicDoom41);prefix.WriteU8(d.jalaedOnDeath);
    return FindWirePrefix41(wire,prefix,offset);
}

bool FindWireWaterTarget41(const LawnNet::NetBuffer& wire,uint16_t id,size_t& offset)
{
    using namespace LawnFusion;auto input=wire;input.mReadPos=0;NativeSnapshotFrame frame;LawnNet::NetBuffer body;
    if(!DecodeNativeSnapshot(input,eligible,19,frame,body))return false;
    const auto actor=std::find_if(frame.plants.begin(),frame.plants.end(),[&](const auto& p){return p.id==id;});
    if(actor==frame.plants.end()||actor->data.kind==1151)return false;const auto& d=actor->data;
    LawnNet::NetBuffer prefix;prefix.WriteU16(d.waterTargetId);prefix.WriteU32(d.waterTargetToken);
    for(auto ref:{d.sourceFollowPlant41,d.sourceTargetPlant41,d.sourceJalapuff41}){prefix.WriteU16(ref.id);prefix.WriteU32(ref.token);}
    prefix.WriteF32(d.sourceJalaPuffShield41.x);prefix.WriteF32(d.sourceJalaPuffShield41.y);
    prefix.WriteU8(d.sourceJalaPuffShield41.row);prefix.WriteU8(d.sourceJalaPuffShield41.bound);
    prefix.WriteI32(d.sourceManualDisableCount41);prefix.WriteU16(uint16_t(d.disable363.size()));
    for(auto ttl:d.disable363)prefix.WriteU16(ttl);
    // The genuine common manual-disable counter follows these refs. A valid
    // single-scalar probe works even for actors immune to timed Blink leases.
    size_t manual=0;
    if(!FindWireScalar41(wire,4,[&](NativeSnapshotFrame& f){
        auto p=std::find_if(f.plants.begin(),f.plants.end(),[&](const auto& p){return p.id==id;});
        if(p==f.plants.end()||p->data.sourceManualDisableCount41==(std::numeric_limits<int32_t>::max)())return false;
        ++p->data.sourceManualDisableCount41;return true;
    },manual)||manual<kNativeFusionSnapshotHeaderBytes+34)return false;
    const size_t begin=manual-34;
    if(begin+prefix.Size()>wire.Size()||!std::equal(prefix.mData.begin(),prefix.mData.end(),wire.mData.begin()+begin))return false;
    offset=begin;return true;
}

void RejectAtomically(LawnNet::NetBuffer forged,std::source_location caller=std::source_location::current(),const char* group="unlabelled",int member=-1)
{
    // Semantic rejection must still hold with a modified opaque native body
    // and its correct checksum, and at a nonzero input cursor.
    const size_t metadata = SnapshotMeta32(forged);
    const size_t payload = kNativeFusionSnapshotHeaderBytes+ metadata;
    if(payload<forged.Size())forged.mData[payload] ^= 0x40;
    const auto hash = LawnNet::NetFnv1a32(forged.Data()+kNativeFusionSnapshotHeaderBytes,forged.Size()-kNativeFusionSnapshotHeaderBytes);
    for (int byte=0;byte<4;++byte) forged.mData[20+byte]=static_cast<uint8_t>(hash>>(byte*8));
    RepairEnvelope32(forged);
    LawnNet::NetBuffer prefixed; prefixed.WriteU8(0x77); prefixed.WriteBytes(forged.Data(),forged.Size()); prefixed.mReadPos=1;
    const auto input=prefixed.mData;
    auto previous=Example(); previous.epoch=777; previous.money=321;
    previous.temporaryLightLevel=444;previous.background=BACKGROUND_3_POOL;
    previous.zombieIdentities={{701,0xdeadbeef}};previous.plants[0].data.waterTargetId=702;previous.plants[0].data.waterTargetToken=0xcafebabe;
    LawnFusion::NativeEquipmentData equipment;equipment.instanceToken=33;previous.equipmentCoins={{703,equipment}};
    previous.wheatPlants269={{704,{true,31.5f}}};
    LawnFusion::NativeDayZombie273State day;day.status=3;day.shadowEnabled=false;
    previous.dayZombies273={{705,day}};
    previous.nightZombies281={{706,{}}};previous.nightZombies281[0].data.lookBack=false;
    LawnFusion::NativeZombieActionData previousAction;
    previousAction.colorMask=42; previousAction.scale=2.0f;
    previousAction.doomOnDeath=true; previousAction.jalaedOnDeath=true;
    previousAction.poisonLevel=6; previousAction.poisonTicks=1234; previousAction.poisonDamageTicks=37;
    previous.zombieActions.push_back({700,previousAction});
    previous.garlicZombies.push_back({701,{LawnFusion::GarlicActionPhase::Waiting,true,44,0,32,-1,-1,0,0}});
    LawnNet::NetBuffer native; native.WriteU8(0x99);
    const bool accepted=LawnFusion::DecodeNativeSnapshot(prefixed,eligible,19,previous,native);
    if(accepted)
    {
        std::printf("    Unexpected accepted malformed vector caller=%u group=%s member=%d\n",caller.line(),group,member);
        for(const auto& p:previous.projectiles)std::printf("    Projectile kind=%u damage=%d fire=%u special=%u variant=%u\n",
            p.data.kind,p.data.damage,p.data.fireState,p.data.specialType,p.data.effectVariant);
    }
    CHECK(!accepted);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,native.Size()>=1&&(prefixed.mReadPos==1 && prefixed.mData==input && previous.epoch==777 && previous.money==321 &&
        previous.coins.size()==1 && previous.coins[0].data.value==5 && !previous.coins[0].data.money &&
        previous.projectiles[0].data.kind==8 && !previous.projectiles[0].data.isZombieBullet &&
        !previous.projectiles[0].data.hitLatched && !previous.projectiles[0].data.umbrellaed &&
        previous.background==BACKGROUND_3_POOL && previous.zombieActions.size()==1 && previous.zombieActions[0].id==700 &&
        previous.zombieActions[0].data.colorMask==42 && previous.zombieActions[0].data.scale==2.0f &&
        previous.zombieActions[0].data.doomOnDeath && previous.zombieActions[0].data.jalaedOnDeath &&
        previous.zombieActions[0].data.poisonLevel==6 && previous.zombieActions[0].data.poisonTicks==1234 &&
        previous.zombieActions[0].data.poisonDamageTicks==37 && previous.temporaryLightLevel==444 &&
        previous.plants[0].data.batchShotCount==0 && previous.plants[0].data.batchRageTicks==0 &&
        previous.plants[0].data.batchBagCount==0 && previous.plants[0].data.batchMode==0 &&
        previous.garlicZombies.size()==1 && previous.garlicZombies[0].id==701 && previous.garlicZombies[0].data.waitTicks==44 &&
        previous.garlicZombies[0].data.faceTicks==32 && previous.zombieIdentities.size()==1&&previous.zombieIdentities[0].data==0xdeadbeef&&
        previous.plants[0].data.waterTargetId==702&&previous.plants[0].data.waterTargetToken==0xcafebabe&&
        previous.wheatPlants269.size()==1&&previous.wheatPlants269[0].id==704&&previous.wheatPlants269[0].data.isFromWheat&&previous.wheatPlants269[0].data.wheatTime==31.5f&&
        previous.dayZombies273.size()==1&&previous.dayZombies273[0].id==705&&previous.dayZombies273[0].data.status==3&&
        !previous.dayZombies273[0].data.shadowEnabled&&previous.dayZombies273[0].data.shootCountdown==1.5f&&
        previous.nightZombies281.size()==1&&previous.nightZombies281[0].id==706&&!previous.nightZombies281[0].data.lookBack&&
        previous.equipmentCoins.size()==1&&previous.equipmentCoins[0].id==703&&previous.equipmentCoins[0].data.instanceToken==33&&native.Size()==1 && native.mData[0]==0x99));
}
}

FusionNativeWireTestResult RunFusionNativeWireTests()
{
    using namespace LawnFusion;
    using LawnNet::NetBuffer;
    result = {};
    std::printf("[ RUN      ] Fusion.NativeSnapshotExtensionTransactional\n");
    // Exact native tile intervals. A real Pool-row5 SDL click previously
    // produced row4 because input retained the Day100px divisor.
    constexpr int dayEdges[]={80,180,280,380,480,580};
    constexpr int poolEdges[]={80,165,250,335,420,505,590};
    for(uint8_t bg:{uint8_t(BACKGROUND_1_DAY),uint8_t(BACKGROUND_3_POOL),uint8_t(BACKGROUND_4_FOG)})
    {
        const bool pool=bg!=BACKGROUND_1_DAY;
        const int* edges=pool?poolEdges:dayEdges;
        const int count=pool?6:5;
        for(int row=0;row<count;++row)
            for(int y:{edges[row],(edges[row]+edges[row+1])/2,edges[row+1]-1})
            {
                CHECK(NativeFusionPixelToRow(bg,y)==row);
                CHECK(NativeFusionPixelToRow(bg,y,true)==row);
            }
        for(int y:{(std::numeric_limits<int>::min)(),79})
        {CHECK(NativeFusionPixelToRow(bg,y)==-1);CHECK(NativeFusionPixelToRow(bg,y,true)==0);}
        for(int y:{edges[count],(std::numeric_limits<int>::max)()})
        {CHECK(NativeFusionPixelToRow(bg,y)==-1);CHECK(NativeFusionPixelToRow(bg,y,true)==count-1);}
    }
    CHECK(NativeFusionPixelToRow(BACKGROUND_3_POOL,555)==5);
    CHECK(NativeFusionPoolEntryRight(9)==680&&NativeFusionPoolEntryRight(10)==752);
    CHECK(NativeFusionPixelToRow(BACKGROUND_2_NIGHT,555)==4);
    // A source1181 callback can start Garlic on a native Pool swimmer.
    // Keep Day/swimmer, high-ground, missing-head and MC refusals intact.
    for(uint8_t bg:{uint8_t(BACKGROUND_1_DAY),uint8_t(BACKGROUND_3_POOL),uint8_t(BACKGROUND_4_FOG)})
        for(int row=0;row<6;++row)
        {
            CHECK(NativeGarlicRawFlagsValid(bg,row,8)==(row<NativeFusionRowsForBackground(bg)));
            CHECK(NativeGarlicRawFlagsValid(bg,row,10)==(bg!=BACKGROUND_1_DAY&&(row==2||row==3)));
            CHECK(!NativeGarlicRawFlagsValid(bg,row,0));
            CHECK(!NativeGarlicRawFlagsValid(bg,row,12));
            CHECK(!NativeGarlicRawFlagsValid(bg,row,136));
        }
    CHECK(!NativeGarlicRawFlagsValid(BACKGROUND_2_NIGHT,2,10));
    CHECK(!NativeGarlicRawFlagsValid(BACKGROUND_3_POOL,6,10));
    // Passive267 torches have no shooting timing profile. They still need
    // their own state validator, including902's actual conversion counter.
    for (uint16_t kind : {uint16_t(902),uint16_t(932)})
        for (float speed : {.9f,1.f,1.1f})
        {
            auto torch=Example();auto& data=torch.plants[0].data;
            data.kind=kind;data.firstParent=kind==902?1052:1055;
            data.secondParent=kind==902?1054:1150;
            data.packetId=0;data.productionTicks=data.pendingProductionTicks=0;
            data.shootSeconds=-1;data.animationSpeed=speed;
            // Actual Source902/932 passive parents are DamageOnly. UltimateTorch
            // also owns its three-second Attribute clock and threshold60.
            CHECK(TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,0,0,0,data.sourceAttack41));
            if(kind==902){data.sourceAttribute41.ready=true;CHECK(TryAssignSourceAttributeCountdown41(data.sourceAttribute41,3,data.sourceAttribute41));data.sourceAttributeCount41=60;}
            data.sourceTagsReady41=true;data.sourceDamage41.ready=true;
            data.batchShotCount=kind==902?21:0;
            if(!ValidateNativeSnapshotFrame(torch,eligible))std::printf("DIAG torch kind=%u attack=%d attr=%d damage=%d tags=%d hp=%d/%d\n",kind,NativePlantSourceAttack41Valid(data),NativePlantSourceAttribute41Valid(data),NativePlantSourceDamage41Valid(data),NativePlantSourceTags41Valid(data),data.sourceSnapshotHealth41,data.sourceSnapshotMaximum41);
            CHECK(ValidateNativeSnapshotFrame(torch,eligible));
            NetBuffer wire;wire.WriteU32(0x267);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(torch,eligible,wire),result);
            NativeSnapshotFrame decoded;NetBuffer body;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(wire,eligible,19,decoded,body),result);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.plants.size()==1&&decoded.plants[0].data.kind==kind&&
                decoded.plants[0].data.batchShotCount==data.batchShotCount&&decoded.plants[0].data.animationSpeed==speed,result);
            if(kind==932)
            {
                data.batchShotCount=1;NetBuffer untouched;untouched.WriteU32(0x267);
                const auto previous=untouched.mData;
                CHECK(!EncodeNativeSnapshot(torch,eligible,untouched)&&untouched.mData==previous);
            }
        }
    // The native bank stays10 wide while its eligible pool grows beyond10.
    std::vector<FusionBankEligibleCard> largePool;
    for (uint16_t kind=0;kind<8;++kind)
        for (bool extra : {false,true}) largePool.push_back({kind,extra,extra?100:50,7.5f});
    FusionSeedBank nativeBank;
    CHECK(nativeBank.Open(31,1,largePool,3,kNativeFusionBankCapacity));
    CHECK(nativeBank.State().targetCount==10 && nativeBank.State().quotas[0]==5 && nativeBank.State().quotas[1]==5);
    NativeSnapshotFrame nativeChoosing;
    nativeChoosing.epoch=31; nativeChoosing.selection=nativeBank.State();
    CHECK(ValidateNativeSnapshotFrame(nativeChoosing,largePool));
    auto oversizedBank=nativeBank.State();
    ++oversizedBank.revision; oversizedBank.targetCount=14; oversizedBank.quotas[0]=oversizedBank.quotas[1]=7;
    CHECK(FusionSeedBank::ValidateSnapshot(oversizedBank,largePool)); // Source reference permits14.
    CHECK(!nativeBank.ApplySnapshot(oversizedBank));
    CHECK(nativeBank.State().targetCount==10 && nativeBank.State().revision==1);
    nativeChoosing.selection=oversizedBank;
    CHECK(!ValidateNativeSnapshotFrame(nativeChoosing,largePool));
    CHECK(!nativeBank.Open(32,1,largePool,3,0) && nativeBank.State().epoch==31);
    CHECK(!nativeBank.Open(32,1,largePool,3,kFusionBankCapacity+1) && nativeBank.State().epoch==31);
    const auto source = Example();
    const bool sourceValid=ValidateNativeSnapshotFrame(source,eligible);
    CHECK(sourceValid);
    if(!sourceValid)return result;
    NetBuffer body; body.WriteU32(0x12345678); body.WriteU8(0x42);
    const auto original = body.mData;
    const bool sourceEncoded=EncodeNativeSnapshot(source,eligible,body);
    CHECK(sourceEncoded);
    if(!sourceEncoded)return result;
    CHECK(body.Size() > original.size());
    constexpr auto empty313Golden=[]
    {
        std::array<uint8_t,90> bytes{};
        for(size_t i:{size_t(20),size_t(24),size_t(32)})for(size_t b=0;b<4;++b)bytes[i+b]=0xff; // leader/reward/SP-reward -1; due waves start0.
        bytes[38]=250;bytes[39]=67; // sourcePoints500.f after six counts +Gold ledger.
        bytes[63]=0x70;bytes[64]=0x17; // disabled room's source Hammer CD6000.
        return bytes;
    }();
    const size_t defaultMetadataEnd=kNativeFusionSnapshotHeaderBytes+SnapshotMeta32(body);
    CHECK(empty313TailBytes==empty313Golden.size()&&std::equal(empty313Golden.begin(),empty313Golden.end(),body.mData.begin()+defaultMetadataEnd-empty313TailBytes));
    NativeSnapshotFrame decoded;
    NetBuffer native;
    NetBuffer wire = body;
    const bool sourceDecoded=DecodeNativeSnapshot(wire,eligible,19,decoded,native);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,sourceDecoded,result);
    if(!sourceDecoded)return result;
    CHECK(wire.Remaining() == 0 && native.mData == original);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.plants.size() == 1 && decoded.plants[0].data.kind == 1000,result);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,body.Size()>=25&&(decoded.plants[0].data.producerRewardFlags == 0 && decoded.plants[0].data.deathEventFlags == 0 &&
        body.mData[4] == kNativeFusionSnapshotVersion && body.mData[5] == 0 && body.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]==BACKGROUND_1_DAY && body.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5]==1),result);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.packets[0].id != decoded.packets[0].data.selectionId,result);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.plants[0].data.firstParent == 0 && decoded.plants[0].data.secondParent == 1,result);
    for(uint32_t sequence=0;sequence<=3;++sequence)
    {
        auto firing=source;firing.plants[0].data.batchShotCount=sequence;
        firing.projectiles[0].data.damage=30;
        firing.projectiles[0].data.sunOnHit=sequence==0?5:0;
        NetBuffer encoded;
        const bool encodedValid=EncodeNativeSnapshot(firing,eligible,encoded);
        CHECK(encodedValid==(sequence<=2));
        if(encodedValid)
        {
            NativeSnapshotFrame restored;NetBuffer nativeBody;
            const bool restoredValid=DecodeNativeSnapshot(encoded,eligible,source.epoch,restored,nativeBody);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,restoredValid,result);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,restoredValid&&restored.plants.size()==1&&restored.plants[0].data.batchShotCount==sequence&&
                restored.plants[0].data.productionTicks==2500&&restored.projectiles[0].data.damage==30,result);
        }
    }
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.coins.size() == 1 && decoded.coins[0].data.value == 5 && !decoded.coins[0].data.money,result);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.money == kFusionMoneyInitial,result);
    CHECK(!decoded.projectiles[0].data.fireState && !decoded.projectiles[0].data.lastTorchId && !decoded.projectiles[0].data.lastTorchToken &&
        !decoded.projectiles[0].data.isZombieBullet && !decoded.projectiles[0].data.hitLatched && !decoded.projectiles[0].data.umbrellaed);
    NetBuffer roundTrip = native;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(decoded, eligible, roundTrip),result);
    CHECK(roundTrip.mData == body.mData);

    // Background is authoritative metadata, including the native row geometry.
    for (uint8_t background : {uint8_t(BACKGROUND_1_DAY),uint8_t(BACKGROUND_2_NIGHT),uint8_t(BACKGROUND_3_POOL),uint8_t(BACKGROUND_4_FOG),uint8_t(BACKGROUND_5_ROOF),uint8_t(BACKGROUND_6_BOSS)})
    {
        auto terrain=source;terrain.background=background;
        NetBuffer encoded;encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(terrain,eligible,encoded),result);
        CHECK(encoded.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]==background && encoded.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5]==1);
        NativeSnapshotFrame restored;NetBuffer terrainBody;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,terrainBody),result);
        CHECK(restored.background==background && NativeFusionRowsForBackground(restored.background)==((background==BACKGROUND_3_POOL||background==BACKGROUND_4_FOG)?6:5));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,terrainBody) && terrainBody.mData==encoded.mData,result);
    }
    for (uint8_t background : {uint8_t(6),uint8_t(7),uint8_t(255)})
    {
        auto forged=body;forged.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]=background;RejectAtomically(forged);
        auto invalidTerrain=source;invalidTerrain.background=background;
        NetBuffer preserved;preserved.mData=original;
        CHECK(!EncodeNativeSnapshot(invalidTerrain,eligible,preserved) && preserved.mData==original);
    }
    for (uint8_t invalidBoolean : {uint8_t(2),uint8_t(255)})
    {auto forged=body;forged.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5]=invalidBoolean;RejectAtomically(forged);}

    // FNS13 appends source Garlic state after all FNS12 fields. The body
    // remains the only position/HP authority; no client clock is introduced.
    auto garlicFrame = source;
    GarlicActionState waiting{GarlicActionPhase::Waiting,true,100,0,50,-1,-1,0,0};
    GarlicActionState movingDown{GarlicActionPhase::Moving,false,0,99,0,1,2,150,250};
    GarlicActionState movingUp{GarlicActionPhase::Moving,true,0,0,150,4,3,450,350};
    GarlicActionState recovering; recovering.faceTicks=50;
    garlicFrame.garlicZombies={{51,waiting},{52,movingDown},{53,movingUp},{54,recovering},{55,{}}};
    CHECK(NativeGarlicRowY(0)==50 && NativeGarlicRowY(4)==450);
    CHECK(NativeGarlicActionStateValid(waiting) && NativeGarlicActionStateValid(movingDown) && NativeGarlicActionStateValid(movingUp));
    auto impossibleCertain = movingDown;
    impossibleCertain.certainRow = true; impossibleCertain.targetRow = 0; impossibleCertain.targetY = 50;
    CHECK(!NativeGarlicActionStateValid(impossibleCertain));
    CHECK(FusionGarlicLogicalRow(movingUp,4)==4 && FusionGarlicSortingRow(movingUp,4)==3);
    CHECK(FusionGarlicPreventsEating(waiting) && FusionGarlicPreventsEating(movingDown) && !FusionGarlicPreventsEating(recovering));
    NetBuffer garlicWire; garlicWire.mData=original;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(garlicFrame,eligible,garlicWire),result);
    NativeSnapshotFrame garlicDecoded; NetBuffer garlicBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(garlicWire,eligible,19,garlicDecoded,garlicBody),result);
    CHECK(garlicDecoded.garlicZombies.size()==5 && garlicBody.mData==original);
    for (size_t index=0;index<garlicFrame.garlicZombies.size() && index<garlicDecoded.garlicZombies.size();++index)
    {
        const auto& before=garlicFrame.garlicZombies[index];const auto& after=garlicDecoded.garlicZombies[index];
        CHECK(before.id==after.id && before.data.phase==after.data.phase && before.data.certainRow==after.data.certainRow &&
            before.data.waitTicks==after.data.waitTicks && before.data.moveElapsedTicks==after.data.moveElapsedTicks &&
            before.data.faceTicks==after.data.faceTicks && before.data.moveDurationTicks==after.data.moveDurationTicks && before.data.originRow==after.data.originRow &&
            before.data.targetRow==after.data.targetRow && before.data.startY==after.data.startY && before.data.targetY==after.data.targetY);
    }
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(garlicDecoded,eligible,garlicBody) && garlicBody.mData==garlicWire.mData,result);
    GarlicActionState poolEdge{GarlicActionPhase::Moving,false,0,99,0,5,4,475,390};
    CHECK(NativeGarlicRowY(4,6)==390 && NativeGarlicRowY(5,6)==475 &&
        NativeGarlicActionStateValid(poolEdge,6) && !NativeGarlicActionStateValid(poolEdge,5));
    for (uint8_t background : {uint8_t(BACKGROUND_3_POOL),uint8_t(BACKGROUND_4_FOG)})
    {
        auto pool=source;pool.background=background;pool.garlicZombies={{51,poolEdge}};
        NetBuffer encoded;encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(pool,eligible,encoded),result);
        NativeSnapshotFrame restored;NetBuffer poolBody;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,poolBody),result);
        CHECK(restored.background==background && restored.garlicZombies.size()==1 &&
            restored.garlicZombies[0].data.originRow==5 && restored.garlicZombies[0].data.targetRow==4 &&
            restored.garlicZombies[0].data.startY==475 && restored.garlicZombies[0].data.targetY==390);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,poolBody) && poolBody.mData==encoded.mData,result);
        auto day=encoded;day.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]=BACKGROUND_1_DAY;RejectAtomically(day);
        const size_t end=kNativeFusionSnapshotHeaderBytes+(SnapshotMeta32(encoded));
        const size_t rowRecord=end-empty269FamilyCountBytes-8-23; // Empty source/equipment/269 counts follow this sole Garlic record.
        for (int variant=0;variant<4;++variant)
        {
            auto forged=encoded;
            if(variant==0)forged.mData[rowRecord+12]=6;
            if(variant==1)forged.mData[rowRecord+13]=5;
            const uint32_t wrongY=variant==2?0x44098000u:0x43e10000u; // Day row5 Y550 / row4 Y450.
            if(variant>=2)for(int byte=0;byte<4;++byte)forged.mData[rowRecord+(variant==2?14:18)+byte]=static_cast<uint8_t>(wrongY>>(byte*8));
            RejectAtomically(forged);
        }
    }
    const size_t garlicMetadata=SnapshotMeta32(garlicWire);
    const size_t baseMetadata=SnapshotMeta32(body);
    constexpr size_t garlicRecordBytes=23; // id2 + phase/bool2 + fourU16 + rows2 + twoF32.
    const size_t garlicCount=kNativeFusionSnapshotHeaderBytes+garlicMetadata-empty269FamilyCountBytes-10-garlicFrame.garlicZombies.size()*garlicRecordBytes;
    const size_t firstGarlic=garlicCount+2;
    CHECK(garlicMetadata==baseMetadata+5*garlicRecordBytes && garlicCount==kNativeFusionSnapshotHeaderBytes+baseMetadata-empty269FamilyCountBytes-10);
    CHECK(std::equal(body.mData.begin()+kNativeFusionSnapshotHeaderBytes,body.mData.begin()+garlicCount,garlicWire.mData.begin()+kNativeFusionSnapshotHeaderBytes));
    CHECK(garlicWire.mData[garlicCount]==5 && garlicWire.mData[garlicCount+1]==0 &&
        garlicWire.mData[firstGarlic]==51 && garlicWire.mData[firstGarlic+2]==1 && garlicWire.mData[firstGarlic+3]==1 &&
        garlicWire.mData[firstGarlic+4]==100 && garlicWire.mData[firstGarlic+10]==100 && garlicWire.mData[firstGarlic+11]==0 &&
        garlicWire.mData[firstGarlic+12]==255 && garlicWire.mData[firstGarlic+13]==255);
    for(uint16_t duration:{uint16_t(1),uint16_t(250),uint16_t(10000)})
    {
        auto timed=source;auto moving=movingDown;moving.moveDurationTicks=duration;moving.moveElapsedTicks=0;
        timed.garlicZombies={{52,moving}};CHECK(NativeGarlicActionStateValid(moving));
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(timed,eligible,encoded),result);
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.garlicZombies.size()==1&&restored.garlicZombies[0].data.moveDurationTicks==duration&&restored.garlicZombies[0].data.moveElapsedTicks==0);
        const size_t end=kNativeFusionSnapshotHeaderBytes+SnapshotMeta32(encoded),record=end-empty269FamilyCountBytes-8-garlicRecordBytes;
        CHECK(encoded.mData[record+10]==uint8_t(duration)&&encoded.mData[record+11]==uint8_t(duration>>8)&&encoded.mData[record+12]==1&&encoded.mData[record+13]==2);
    }
    for (int variant=0;variant<23;++variant)
    {
        NetBuffer forged=garlicWire;
        const size_t move=firstGarlic+garlicRecordBytes;
        const auto write32=[&](size_t offset,uint32_t value)
        {for(int byte=0;byte<4;++byte)forged.mData[offset+byte]=static_cast<uint8_t>(value>>(byte*8));};
        if(variant==0)forged.mData[firstGarlic]=0;
        if(variant==1)forged.mData[move]=51;
        if(variant==2){forged.mData[garlicCount]=1;forged.mData[garlicCount+1]=4;} //1025, rejected before allocation.
        if(variant==3)forged.mData[firstGarlic+2]=3;
        if(variant==4)forged.mData[firstGarlic+3]=2;
        if(variant==5)forged.mData[firstGarlic+4]=0;
        if(variant==6)forged.mData[firstGarlic+4]=101;
        if(variant==7)forged.mData[firstGarlic+6]=1;
        if(variant==8)forged.mData[firstGarlic+8]=151;
        if(variant==9)forged.mData[move+6]=100;
        if(variant==10)forged.mData[move+4]=1;
        if(variant==11)forged.mData[move+12]=255;
        if(variant==12)forged.mData[move+13]=5;
        if(variant==13)write32(move+14,0x7fc00000u); // NaN.
        if(variant==14)write32(move+18,0x7f800000u); // Infinity.
        if(variant==15)write32(move+14,0x43170000u); //151 instead of source-normal row1 Y150.
        if(variant==16)write32(move+18,0x437b0000u); //251 instead of row2 Y250.
        if(variant==17)forged.mData[move+13]=1; // Same row is not a Moving action.
        if(variant==18)forged.mData[move+13]=3; // Non-adjacent rows.
        if(variant==19)write32(firstGarlic+14,0x3f800000u); // Waiting has no captured Ys.
        if(variant==20)forged.mData[firstGarlic+4*garlicRecordBytes+3]=1; // Idle cannot retain certainRow.
        if(variant==21)forged.mData[move+10]=forged.mData[move+11]=0; // Duration must be positive.
        if(variant==22){forged.mData[move+10]=0x11;forged.mData[move+11]=0x27;} //10001 exceeds source maximum.
        RejectAtomically(forged);
    }
    for (int variant=0;variant<6;++variant)
    {
        auto invalidGarlic=garlicFrame;
        if(variant==0)invalidGarlic.garlicZombies.push_back(invalidGarlic.garlicZombies[0]);
        if(variant==1)invalidGarlic.garlicZombies[0].id=0;
        if(variant==2)invalidGarlic.garlicZombies[0].data.waitTicks=101;
        if(variant==3)invalidGarlic.garlicZombies[1].data.startY=std::numeric_limits<float>::quiet_NaN();
        if(variant==4)invalidGarlic.garlicZombies[1].data.targetY=350;
        if(variant==5)invalidGarlic.garlicZombies.resize(1025,{60,waiting});
        NetBuffer preserved;preserved.mData=original;const auto bytes=preserved.mData;
        CHECK(!EncodeNativeSnapshot(invalidGarlic,eligible,preserved) && preserved.mData==bytes && preserved.mReadPos==0);
    }
    for (size_t length=0;length<garlicWire.Size();++length)
    {
        NetBuffer cut;cut.WriteU8(0x77);cut.WriteBytes(garlicWire.Data(),length);cut.mReadPos=1;
        const auto input=cut.mData;auto previous=garlicFrame;previous.epoch=777;
        NetBuffer oldBody;oldBody.WriteU8(0x99);
        CHECK(!DecodeNativeSnapshot(cut,eligible,19,previous,oldBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,oldBody.Size()>=1&&(cut.mReadPos==1 && cut.mData==input && previous.epoch==777 && previous.garlicZombies.size()==5 &&
            previous.garlicZombies[1].data.moveElapsedTicks==99 && oldBody.Size()==1 && oldBody.mData[0]==0x99),result);
    }
    auto garlicChoosing=nativeChoosing;
    garlicChoosing.selection=nativeBank.State();garlicChoosing.garlicZombies={{51,waiting}};
    CHECK(!ValidateNativeSnapshotFrame(garlicChoosing,largePool));

    // New base recipients use the shared timeline and canonical native payload
    // identity; unused traits must still reject before reader/world admission.
    for (uint16_t kind : {uint16_t(21),uint16_t(23),uint16_t(29)})
    {
        auto recipient = source;
        auto& actor = recipient.plants[0].data;
        actor.kind = kind; actor.firstParent = actor.secondParent = kFusionNoPlant;
        actor.productionTicks = actor.pendingProductionTicks = 0;
        actor.shootSeconds = kind == 29 ? -1.0f : .2f;
        if(kind==21){
            // Actual Cactus21 uses the shared Source Shooter controller;
            // its legacy native shooting-counter mirror is deliberately -1.
            const auto*definition=FusionFindPlant(21);CHECK(definition&&definition->hasStats);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,definition&&definition->hasStats,result);
            CHECK(TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::Shooter,definition->damage,
                definition->attackIntervalSeconds,definition->attackIntervalSeconds*.2f,actor.sourceAttack41));
            actor.sourceAttack41.timeline.ready=true;actor.sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
            actor.sourceDamage41.ready=true;actor.sourceTagsReady41=true;actor.idleSeconds=0;actor.shootSeconds=-1;
        }
        recipient.projectiles.clear();
        if (kind != 29)
        {
            NativeProjectileData shot; shot.kind = kind == 21 ? 37 : 39;
            shot.damage = 20; shot.specialType = kind == 21 ? 0 : 9;
            recipient.projectiles.push_back({31,shot});
            CHECK(NativeProjectileMetadataValid(shot,kind == 21 ? PROJECTILE_SPIKE : PROJECTILE_STAR,
                kind == 21 ? MOTION_STRAIGHT : MOTION_STAR));
            CHECK(!NativeProjectileMetadataValid(shot,PROJECTILE_PEA,
                kind == 21 ? MOTION_STRAIGHT : MOTION_STAR));
        }
        NetBuffer encoded; encoded.WriteU8(0x44);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(recipient,eligible,encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored,input = encoded;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,(DecodeNativeSnapshot(input,eligible,19,copy,restored) && copy.plants.size()==1 && restored.Size()>=1 && copy.plants[0].data.kind == kind &&
            copy.plants[0].data.firstParent == kFusionNoPlant && copy.plants[0].data.secondParent == kFusionNoPlant &&
            restored.Size() == 1 && restored.mData[0] == 0x44),result);
        if (kind != 29)
            for (int trait = 0; trait < 5; ++trait)
            {
                auto invalid = recipient; auto& shot = invalid.projectiles[0].data;
                if (trait == 0) shot.specialType = 1;
                if (trait == 1) shot.melonEnhanced = true;
                if (trait == 2) shot.effectVariant = 1;
                if (trait == 3) shot.sunOnHit = 5;
                if (trait == 4) { shot.lastTorchId = 21; shot.lastTorchToken = 0x10001u; }
                NetBuffer preserved; preserved.WriteU8(0x55);
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preserved.Size()>=1&&(!EncodeNativeSnapshot(invalid,eligible,preserved) && preserved.Size() == 1 && preserved.mData[0] == 0x55),result);
            }
        else
        {
            for (uint8_t stage : {uint8_t(0),uint8_t(1),uint8_t(2)})
            { recipient.plants[0].data.damageStage = stage; CHECK(ValidateNativeSnapshotFrame(recipient,eligible)); }
            recipient.plants[0].data.kind = 1130;
            recipient.plants[0].data.firstParent = 27; recipient.plants[0].data.secondParent = 29;
            recipient.plants[0].data.damageStage = 0; CHECK(ValidateNativeSnapshotFrame(recipient,eligible));
            recipient.plants[0].data.damageStage = 1; CHECK(!ValidateNativeSnapshotFrame(recipient,eligible));
        }
    }

    // Chomper variants use the same wire fields and cache native phase time.
    for (uint16_t kind : {uint16_t(1012),uint16_t(1014),uint16_t(1016)})
    {
        auto family = source;
        auto& actor = family.plants[0].data;
        actor.kind = kind; actor.firstParent = kind == 1012 ? 3 : kind == 1014 ? 1 : 2;
        actor.secondParent = 5; actor.productionTicks = actor.pendingProductionTicks = 0;
        // Actual Source BasePlants init owns a ready Attribute clock and the
        // forty-second digestInterval. Source countdown assignment preserves
        // last0; native shootSeconds is only the short phase presentation cache.
        actor.sourceAttribute41.ready=true;actor.sourceChomperDerived41.digestInterval=40;
        family.gloveHolds[1] = {family.plants[0].id,actor.instanceToken};
        for (float elapsed : {-1.0f,0.0f,.65f,1.92f})
            for (float speed : {.9f,1.0f,1.1f})
            {
                actor.shootSeconds = elapsed; actor.animationSpeed = speed;
                actor.damageStage = kind == 1012 ? 2 : 0;
                NetBuffer encoded = native;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(family,eligible,encoded),result);
                NativeSnapshotFrame copy; NetBuffer restored;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
                CHECK(copy.plants[0].data.kind == kind && copy.plants[0].data.shootSeconds == elapsed &&
                    copy.plants[0].data.animationSpeed == speed && copy.plants[0].data.instanceToken == actor.instanceToken &&
                    copy.plants[0].data.damageStage == actor.damageStage);
                CHECK(copy.gloveHolds[1].instanceToken == actor.instanceToken && restored.mData == native.mData);
            }
        for(float remaining:{39.99f,40.f})for(float speed:{.9f,1.f,1.1f}){
            actor.animationSpeed=speed;actor.shootSeconds=-1;
            CHECK(TryAssignSourceAttributeCountdown41(actor.sourceAttribute41,remaining,actor.sourceAttribute41));
            NetBuffer encoded=native;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(family,eligible,encoded),result);
            NativeSnapshotFrame copy;NetBuffer restored;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored)&&copy.plants.size()==1,result);
            const auto&got=copy.plants[0].data;
            CHECK(got.kind==kind&&got.sourceAttribute41.ready&&got.sourceAttribute41.remaining==remaining&&got.sourceAttribute41.last==0&&
                got.sourceAttribute41.maximum==-1&&!got.sourceAttribute41.revision&&got.sourceChomperDerived41.digestInterval==40&&got.shootSeconds==-1);
            CHECK(copy.gloveHolds[1].instanceToken==actor.instanceToken&&restored.mData==native.mData);
            auto wrongCache=family;wrongCache.plants[0].data.shootSeconds=remaining;
            NetBuffer unchanged;unchanged.WriteU8(0x55);const auto before=unchanged.mData;
            CHECK(!ValidateNativeSnapshotFrame(wrongCache,eligible));
            CHECK(!EncodeNativeSnapshot(wrongCache,eligible,unchanged)&&unchanged.mData==before);
        }
        for (float invalid : {-.5f,40.01f})
        {
            actor.shootSeconds = invalid;
            CHECK(!ValidateNativeSnapshotFrame(family,eligible));
        }
        actor.shootSeconds = 0; actor.productionTicks = 1;
        CHECK(!ValidateNativeSnapshotFrame(family,eligible));
        actor.productionTicks = 0; actor.pendingProductionTicks = 1;
        CHECK(!ValidateNativeSnapshotFrame(family,eligible));
        actor.pendingProductionTicks = 0; actor.firstParent = 0;
        CHECK(!ValidateNativeSnapshotFrame(family,eligible));
        actor.firstParent = kind == 1012 ? 3 : kind == 1014 ? 1 : 2;
        actor.damageStage = kind == 1012 ? 3 : 1;
        CHECK(!ValidateNativeSnapshotFrame(family,eligible));
    }

    // Lobbers use existing native body motion plus bounded source metadata.
    // Their captured target observations remain host-only, outside this frame.
    struct LobberBinding { uint16_t kind, firstParent, secondParent; };
    for (const auto& binding : {LobberBinding{26,kFusionNoPlant,kFusionNoPlant},
        LobberBinding{32,kFusionNoPlant,kFusionNoPlant}, LobberBinding{1116,32,10},
        LobberBinding{28,kFusionNoPlant,kFusionNoPlant}, LobberBinding{1111,26,1},
        LobberBinding{1113,26,28}, LobberBinding{1121,32,28}, LobberBinding{1124,26,32},
        LobberBinding{1134,31,26}, LobberBinding{1138,31,28}, LobberBinding{1141,31,32}})
    for (bool alternate : {false,true})
    {
        auto lobbers = source;
        const uint16_t kind = binding.kind;
        const auto* profile = FusionSource41LobberPlant(kind)?FindFusionSource41LobberProfile(kind,alternate):FindFusionLobberProfile(kind,alternate);
        if (alternate && !profile) continue;
        CHECK(profile != nullptr);
        if (!profile) continue;
        auto& plant = lobbers.plants[0].data;
        plant.kind = kind; plant.productionTicks = plant.pendingProductionTicks = 0;
        plant.firstParent = binding.firstParent;
        plant.secondParent = binding.secondParent;
        plant.animationSpeed = .9f; plant.shootSeconds = .3f;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,InitializeWireLobberFixture41(plant),result);
        auto& payload = lobbers.projectiles[0].data;
        payload = {}; payload.kind = profile->projectileKind; payload.damage = profile->damage;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,CaptureWireLobberPayloadFixture41(payload,kind,plant.sourceAttack41.damage),result);
        if(!ValidateNativeSnapshotFrame(lobbers,eligible))std::printf("DIAG Lobber kind=%u alternate=%d projectile=%u metadata=%d attack=%d attr=%d damage=%d\n",kind,alternate,payload.kind,
            NativeProjectileMetadataValid(payload,profile->nativeType,MOTION_LOBBED),NativeSnapshotPlantSourceAttack41Valid(plant),NativePlantSourceAttribute41Valid(plant),NativePlantSourceDamage41Valid(plant));
        NetBuffer encoded = native;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(lobbers,eligible,encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(copy.plants.size() == 1 && copy.projectiles.size() == 1 && copy.plants[0].data.kind == kind && copy.plants[0].data.shootSeconds == .3f &&
            copy.projectiles[0].data.kind == payload.kind && copy.projectiles[0].data.damage == payload.damage &&
            copy.projectiles[0].data.sunOnHit == payload.sunOnHit);
        CHECK(restored.mData == native.mData && copy.plants.size() == 1 && copy.plants[0].data.instanceToken == plant.instanceToken);
        CHECK(!FusionFireProjectileMetadataValid(payload.kind,payload.damage,payload.sunOnHit,0,0,0,PROJECTILE_PEA));
        CHECK(copy.projectiles[0].data.sourceRevision41&&copy.projectiles[0].data.sourceCapturedAttack41&&
            copy.projectiles[0].data.sourceFromType41==kind&&copy.projectiles[0].data.sourceMovingWay41==8);
        // Captured Source damage is mutable (dictionary/effect writes), not a
        // constructor literal. Preserve strict signed-domain rejection below.
        for(int raw:{0,payload.damage+1}){auto changed=lobbers;changed.projectiles[0].data.damage=raw;
            NetBuffer wire=native;CHECK(EncodeNativeSnapshot(changed,eligible,wire));NativeSnapshotFrame got;NetBuffer rawBody;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(wire,eligible,19,got,rawBody)&&got.projectiles.size()==1,result);
            CHECK(got.projectiles[0].data.damage==raw&&rawBody.mData==native.mData);}
        for (int field = 0; field < 5; ++field)
        {
            auto invalid = lobbers;
            auto& data = invalid.projectiles[0].data;
            if (field == 0) data.damage=-1;
            if (field == 1) data.sunOnHit = payload.sunOnHit == 5 ? 0 : 5;
            if (field == 2) data.specialType = 1;
            if (field == 3) data.fireState = 1;
            if (field == 4) {
                auto paired=lobbers;paired.projectiles[0].data.lastTorchId=21;
                paired.projectiles[0].data.lastTorchToken=plant.instanceToken;
                NetBuffer complete=native;CHECK(EncodeNativeSnapshot(paired,eligible,complete));
                NativeSnapshotFrame got;NetBuffer raw;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(complete,eligible,19,got,raw)&&got.projectiles.size()==1,result);
                CHECK(got.projectiles[0].data.lastTorchId==21&&got.projectiles[0].data.lastTorchToken==plant.instanceToken);
                data.lastTorchId=21;data.lastTorchToken=0;
            }
            NetBuffer untouched = native;
            const bool accepted=EncodeNativeSnapshot(invalid,eligible,untouched);
            CHECK(!accepted);
            CHECK(untouched.mData == native.mData && untouched.mReadPos == native.mReadPos);
        }
    }

    // Every source41 lobber state must survive the common frame validator.
    // The separate timing table previously made its maximum duration zero.
    for (const auto& binding : {LobberBinding{1209,25,28},LobberBinding{1211,kFusionNoPlant,kFusionNoPlant},
        LobberBinding{1280,6,32},LobberBinding{1314,25,32},LobberBinding{1315,kFusionNoPlant,kFusionNoPlant},
        LobberBinding{1489,25,26},LobberBinding{1490,kFusionNoPlant,kFusionNoPlant}})
    for (float speed : {.9f,.938878179f,1.f,1.1f})
    {
        auto lobbers=source;
        auto& actor=lobbers.plants[0].data;
        actor.kind=binding.kind; actor.firstParent=binding.firstParent; actor.secondParent=binding.secondParent;
        actor.productionTicks=actor.pendingProductionTicks=0;
        if (binding.firstParent==kFusionNoPlant) { actor.owner=LawnNet::NET_SHARED_OWNER; actor.packetId=0; }
        actor.animationSpeed=speed; actor.shootSeconds=.15f;
        CHECK(ValidateNativeSnapshotFrame(lobbers,eligible));
        NetBuffer encoded=native;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(lobbers,eligible,encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(!copy.plants.empty()&&copy.plants[0].data.kind==binding.kind&&copy.plants[0].data.shootSeconds==.15f);
        actor.shootSeconds=FusionShooterMaximumDuration(binding.kind,speed);
        CHECK(!ValidateNativeSnapshotFrame(lobbers,eligible));
    }

    // Source producers share the native frame; pure producers carry a copy of
    // their native counter, and only SunNut owns persistent threshold bits.
    // Finite positive births for the Source controllers introduced after the
    // original batch codec cases. This is not a repair of received snapshots.
    const auto sourceBatchKind=[](uint16_t kind) {
        switch(kind) {
        case 22:case 907:case 933:case 1009:case 1011:case 1015:case 1042:case 1043:
        case 1064:case 1079:case 1080:case 1091:case 1107:case 1109:case 1167:
        case 1170:case 1171:case 1173:case 1179:case 1188:case 1191:case 1192:
        case 1396:case 1397:return true;
        default:return false;
        }
    };
    const auto sourceUnboundedShot=[](uint16_t kind) {
        return kind==1096||kind==1183||kind==1081||kind==1059||kind==1061;
    };
    const auto initializeSourceBatch=[&](NativePlantData& data) {
        if(!sourceBatchKind(data.kind)||!FusionUsesSource41Plant(data.kind)||
           data.sourceAttack41.policy!=SourcePlantAttack41Policy::Unbound||
           data.sourceTagsReady41||data.sourceDamage41.ready||data.sourceAttribute41.ready)return false;
        const auto* definition=FusionFindPlant(data.kind);if(!definition||!definition->hasStats)return false;
        auto next=data;
        const bool shooter=data.kind==1079||data.kind==933||data.kind==1191||data.kind==1170;
        if(!TryInitializeSourcePlantAttack41(shooter?SourcePlantAttack41Policy::Shooter:SourcePlantAttack41Policy::DamageOnly,
            definition->damage,shooter?definition->attackIntervalSeconds:0,
            shooter?definition->attackIntervalSeconds*.5f:0,next.sourceAttack41)||
           !Source41Generated::TryGetPlantTags41(data.kind,next.sourceTags41))return false;
        next.sourceTagsReady41=true;next.sourceDamage41.ready=true;next.idleSeconds=0;next.shootSeconds=-1;
        Test::CaptureNativePlantHealthFixture41(next,definition->maxHealth,definition->maxHealth);
        if(shooter||data.kind==1043||data.kind==1064) {
            next.sourceAttack41.timeline.ready=true;
            next.sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
        }
        if(data.kind==1042||data.kind==1171) {
            auto& state=next.sourceScaredy41;state.ready=true;
            state.countdown=data.kind==1171?0:definition->attackIntervalSeconds*.5f;
            if(data.kind==1042)state.interval=definition->attackIntervalSeconds;
            if(!TryInitializeSourceShooterParent41(state.parent))return false;
        }
        if(data.kind==1109||data.kind==1167) {
            auto& state=next.sourceSniper41;state.ready=true;state.countdown=definition->attackIntervalSeconds*.5f;
            if(!TryInitializeSourceShooterParent41(state.parent))return false;
        }
        if(data.kind==907) {
            auto& state=next.sourceDoomShooter41;state.ready=true;state.interval=definition->attackIntervalSeconds;
            state.countdown=definition->attackIntervalSeconds*.5f;
            if(!TryInitializeSourceShooterParent41(state.parent))return false;
        }
        if(data.kind==933){next.sourceShootingLevel41=200;next.sourceCactus4_41.superQueued=true;}
        if(data.kind==1191)next.sourceShootingLevel41=200;
        if(data.kind==1011||data.kind==1015||data.kind==1192) {
            next.sourceAttribute41.ready=true;
            next.sourceChomperDerived41.digestInterval=data.kind==1011?30.f:data.kind==1015?20.f:60.f;
        }
        if(data.kind==1107) {
            SourceAttributeClock41 initialized;
            if(!TryInitSourceFreePeaTap41Clock(next.sourceAttribute41,initialized))return false;
            next.sourceAttribute41=initialized;
        }
        if(data.kind==1171)next.sourceAttribute41={true,20,-1,0,false,0};
        if(data.kind==1170)next.sourceAttribute41={true,20,-1,0,false,0};
        if(data.kind==1043)next.sourceAttribute41={true,0,-1,0,false,0};
        if(data.kind==1091)next.sourceAttribute41={true,30,-1,0,false,0};
        if(data.kind==1173||data.kind==1179)next.sourceAttribute41={true,1,-1,0,false,0};
        if(data.kind==1009)next.sourceAttribute41={true,15,-1,0,false,0};
        if(data.kind==1188)next.sourceAttribute41={true,5,-1,0,false,0};
        if(data.kind==22||data.kind==1080)next.shootSeconds=0; // Blover.Start owns this real finite clip.
        if(data.kind==1396||data.kind==1397)next.batchMode=1; // Start is synchronous, before its own Die.
        if(!NativePlantSourceAttack41Valid(next)||!NativePlantSourceAttribute41Valid(next))return false;
        data=std::move(next);return true;
    };
    {NativePlantData unknown;unknown.kind=65534;unknown.batchShotCount=17;
     CHECK(!initializeSourceBatch(unknown)&&unknown.kind==65534&&unknown.batchShotCount==17&&
         unknown.sourceAttack41.policy==SourcePlantAttack41Policy::Unbound&&!unknown.sourceTagsReady41&&!unknown.sourceDamage41.ready);}
    auto producers = source;
    for (uint16_t kind : {uint16_t(1), uint16_t(1033), uint16_t(1006)})
    {
        NativePlantData data;
        data.kind = kind; data.owner = LawnNet::NET_SHARED_OWNER;
        data.instanceToken = 0x10002u + static_cast<uint32_t>(producers.plants.size());
        if (kind != 1) { data.firstParent = 1; data.secondParent = kind == 1033 ? 1 : 3; }
        const auto* profile=FindFusionProducerProfile(kind);
        CHECK(profile&&(FusionProducerUsesSource41Cycle(*profile) ?
            TryGetFusionProducerCycleTicks(*profile,1.05f,data.productionTicks) :
            TryGetFusionProducerCycleTicks(*profile,2,data.productionTicks)));
        CHECK(data.productionTicks == (kind == 1 ? 2625 : kind == 1033 ? 2101 : 1575));
        data.pendingProductionTicks = 50;
        data.producerRewardFlags = kind == 1006 ? 3 : 0;
        LawnFusion::Test::CaptureNativePlantHealthFixture41(data);producers.plants.push_back({static_cast<uint16_t>(21 + producers.plants.size()), data});
    }
    NetBuffer producerWire; producerWire.mData = original;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(producers, eligible, producerWire),result);
    NativeSnapshotFrame producerDecoded; NetBuffer producerBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(producerWire, eligible, 19, producerDecoded, producerBody),result);
    CHECK(producerDecoded.plants.size() == 4 && producerBody.mData == original);
    CHECK(producerDecoded.plants[2].data.kind == 1033 && producerDecoded.plants[2].data.productionTicks == 2101 &&
        producerDecoded.plants[2].data.pendingProductionTicks == 50 && producerDecoded.plants[2].data.producerRewardFlags == 0);
    CHECK(producerDecoded.plants[3].data.kind == 1006 && producerDecoded.plants[3].data.firstParent == 1 &&
        producerDecoded.plants[3].data.secondParent == 3 && producerDecoded.plants[3].data.productionTicks == 1575 &&
        producerDecoded.plants[3].data.producerRewardFlags == 3);
    for (uint8_t flags = 0; flags <= 3; ++flags)
    {
        auto frame = producers; frame.plants[3].data.producerRewardFlags = flags;
        CHECK(ValidateNativeSnapshotFrame(frame, eligible));
    }
    for (size_t i = 0; i < producers.plants.size(); ++i)
    {
        for (int field = 0; field < 3; ++field)
        {
            auto invalidProducer = producers;
            auto& data = invalidProducer.plants[i].data;
            if (field == 0) data.productionTicks = FusionProducerMaximumTicks(data.kind)+1;
            else if (field == 1) data.pendingProductionTicks = 51;
            else data.producerRewardFlags = data.kind == 1006 ? 4 : 1;
            NetBuffer preserved; preserved.mData = original;
            CHECK(!EncodeNativeSnapshot(invalidProducer, eligible, preserved));
            CHECK(preserved.mData == original && preserved.mReadPos == 0);
        }
    }
    auto zeroProducer = producers;
    zeroProducer.plants[1].data.productionTicks = zeroProducer.plants[1].data.pendingProductionTicks = 0;
    CHECK(ValidateNativeSnapshotFrame(zeroProducer, eligible));
    for (uint16_t kind : {uint16_t(31),uint16_t(1140)})
    {
        auto moneyProducer=source;
        auto& data=moneyProducer.plants[0].data;
        data.kind=kind; data.firstParent=data.secondParent=kind==31?kFusionNoPlant:31;
        data.productionTicks=FusionProducerMaximumTicks(kind); data.pendingProductionTicks=50;
        data.animationSpeed=1; data.shootSeconds=-1;
        NetBuffer encoded; encoded.mData=original;
        CHECK(data.productionTicks==(kind==31?2700:2200) && EncodeNativeSnapshot(moneyProducer,eligible,encoded));
        NativeSnapshotFrame copy; NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(copy.plants.size()==1 && copy.plants[0].data.kind==kind &&
            copy.plants[0].data.productionTicks==data.productionTicks && copy.plants[0].data.pendingProductionTicks==50 &&
            copy.money==3000 && restored.mData==original);
        for (int field=0;field<3;++field)
        {
            auto invalid=moneyProducer;
            if (field==0) ++invalid.plants[0].data.productionTicks;
            if (field==1) invalid.plants[0].data.pendingProductionTicks=51;
            if (field==2) invalid.plants[0].data.producerRewardFlags=1;
            NetBuffer untouched; untouched.mData=original;
            CHECK(!EncodeNativeSnapshot(invalid,eligible,untouched) && untouched.mData==original && untouched.mReadPos==0);
        }
    }

    // Producer field order is unchanged: flags follow the twoI32 deadlines. Altered
    // metadata must reject even with a changed opaque body and valid checksum.
    constexpr size_t headerBytes = kNativeFusionSnapshotHeaderBytes, bankStateBytes = 22, selectedPacketBytes = 21, nativePacketBytes = 17;
    WirePlantFields41 basePlantFields;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(body,source.plants[0].id,basePlantFields),result);
    // Source CheckMix creates the real SpreadFume/SpreadScaredy intermediate.
    // Its source Start spawns the ordered final children, then retires itself.
    for (const uint16_t incoming : {7, 9})
    {
        auto puff = source;
        puff.plants.front().data = NativePlantData{};
        auto& actor = puff.plants.front().data;
        actor.kind = incoming==7?1396:1397;actor.firstParent=6;
        actor.secondParent = incoming;
        actor.instanceToken = 0x20001;
        actor.owner = 1;
        actor.packetId = 13;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeSourceBatch(actor),result);
        NetBuffer encoded; encoded.mData = original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(puff, eligible, encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored;
        const bool decodedOk = DecodeNativeSnapshot(encoded, eligible, puff.epoch, copy, restored);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if (decodedOk)
            CHECK(copy.plants.size() == 1 && copy.plants.front().data.kind == (incoming==7?1396:1397) &&
                copy.plants.front().data.firstParent == 6 && copy.plants.front().data.secondParent == incoming &&
                copy.plants.front().data.instanceToken == actor.instanceToken && restored.mData == original);
        std::swap(actor.firstParent, actor.secondParent);
        CHECK(!ValidateNativeSnapshotFrame(puff, eligible));
    }

    // FNS15 carries the batch state on the same native Plant generation. Use
    // actual directional ancestry for the entire40, including standalone elite
    // forms with no incoming source recipe (their acquisition is separate).
    const uint16_t batchAncestry[][3] = {
        {1036,6,10},{1037,7,10},{1038,9,10},{1040,10,11},{1023,7,8},
        {1042,9,11},{1043,7,11},{1044,6,11},{1045,8,11},{1046,7,1040},
        {1171,4,9},{1054,13,16},{1020,kFusionNoPlant,kFusionNoPlant},
        {1152,6,1020},{1107,0,1105},{1109,1168,0},{1161,kFusionNoPlant,kFusionNoPlant},
        {1165,10,1168},{1167,16,1109},{1168,1109,0},{1096,kFusionNoPlant,kFusionNoPlant},
        {1183,6,23},{1191,11,21},{929,908,1},{1192,5,11},
        {20,kFusionNoPlant,kFusionNoPlant},{22,kFusionNoPlant,kFusionNoPlant},
        {1091,24,22},{1052,16,1053},{1053,16,18},{1055,14,18},{1059,13,18},
        {1061,17,18},{1062,16,17},{1063,13,17},{1064,14,17},{1173,10,16},
        {1080,20,22},{1179,2,16},{1182,10,18}
    };
    for (const auto& ancestry : batchAncestry)
    {
        auto batch=source;auto& actor=batch.plants[0].data;
        actor.kind=ancestry[0];actor.firstParent=ancestry[1];actor.secondParent=ancestry[2];
        actor.productionTicks=actor.pendingProductionTicks=0;actor.shootSeconds=-1;
        if(sourceBatchKind(actor.kind))FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeSourceBatch(actor),result);
        const float fireDuration=sourceBatchKind(actor.kind)?0:FusionFireActionMaximumDuration(actor.kind,actor.animationSpeed);
        if(fireDuration>0)
        {
            actor.shootSeconds=fireDuration-.01f;CHECK(ValidateNativeSnapshotFrame(batch,eligible));
            actor.shootSeconds=fireDuration;CHECK(!ValidateNativeSnapshotFrame(batch,eligible));
            actor.shootSeconds=-1;
        }
        if(actor.kind==1109||actor.kind==1167)actor.sourceSniper41.shots=5;
        if(actor.kind==1161){actor.batchShotCount=0x7fffffffu;actor.batchMode=6;}
        if(actor.kind==1165||actor.kind==1168){actor.batchRageTicks=500;actor.batchMode=1;}
        NetBuffer encoded;encoded.mData=original;
        const bool encodedOk=EncodeNativeSnapshot(batch,eligible,encoded);CHECK(encodedOk);
        if(!encodedOk)continue;
        WirePlantFields41 actorFields;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(encoded,batch.plants[0].id,actorFields),result);
        CHECK(encoded.mData[actorFields.shot]==static_cast<uint8_t>(actor.batchShotCount) &&
            encoded.mData[actorFields.rage]==static_cast<uint8_t>(actor.batchRageTicks) &&
            encoded.mData[actorFields.bag]==actor.batchBagCount && encoded.mData[actorFields.mode]==actor.batchMode);
        NativeSnapshotFrame copy;NetBuffer restored;
        const bool decodedOk=DecodeNativeSnapshot(encoded,eligible,19,copy,restored);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if(decodedOk)
        {
            CHECK(copy.plants.size()==1 && copy.plants[0].data.kind==actor.kind &&
                copy.plants[0].data.firstParent==actor.firstParent && copy.plants[0].data.secondParent==actor.secondParent &&
                copy.plants[0].data.instanceToken==actor.instanceToken &&
                copy.plants[0].data.batchShotCount==actor.batchShotCount && copy.plants[0].data.batchRageTicks==actor.batchRageTicks &&
                copy.plants[0].data.batchBagCount==actor.batchBagCount && copy.plants[0].data.batchMode==actor.batchMode && restored.mData==original);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored) && restored.mData==encoded.mData,result);
            if(sourceBatchKind(actor.kind)) {
                const auto& actual=copy.plants[0].data;
                CHECK(actual.sourceAttack41.policy==actor.sourceAttack41.policy&&
                    actual.sourceAttack41.timeline.ready==actor.sourceAttack41.timeline.ready&&
                    actual.sourceAttribute41.ready==actor.sourceAttribute41.ready&&
                    actual.sourceAttribute41.remaining==actor.sourceAttribute41.remaining&&
                    actual.sourceSniper41.shots==actor.sourceSniper41.shots&&actual.sourceTags41==actor.sourceTags41&&
                    actual.sourceSnapshotHealth41==actor.sourceSnapshotHealth41&&actual.sourceSnapshotMaximum41==actor.sourceSnapshotMaximum41);
            }
        }
        for(int field=0;field<4;++field)
        {
            if(field==0&&sourceUnboundedShot(actor.kind)) {
                for(uint32_t count:{1u,0x7fffffffu,0x80000000u,0xffffffffu}) {
                    auto positive=batch;positive.plants[0].data.batchShotCount=count;
                    NetBuffer value;value.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(positive,eligible,value),result);
                    NativeSnapshotFrame retained;NetBuffer raw;
                    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(value,eligible,19,retained,raw),result);
                    CHECK(retained.plants[0].data.batchShotCount==count&&raw.mData==original);
                }
                continue;
            }
            NetBuffer forged=encoded;
            const size_t offset=field==0?actorFields.shot:field==1?actorFields.rage:field==2?actorFields.bag:actorFields.mode;
            uint32_t value=1;
            if(field==0)value=actor.kind==1161||actor.kind==1165||actor.kind==1168?0x80000000u:actor.kind==1000||actor.kind==1055?3:1;
            if(field==1&&(actor.kind==1165||actor.kind==1168))value=501;
            if(field==2&&(actor.kind==1165||actor.kind==1168))value=2;
            if(field==3)value=actor.kind==1161?7:actor.kind==1165||actor.kind==1168?2:1;
            auto invalid=batch;auto& state=invalid.plants[0].data;
            if(field==0)state.batchShotCount=value;if(field==1)state.batchRageTicks=uint16_t(value);
            if(field==2)state.batchBagCount=uint16_t(value);if(field==3)state.batchMode=uint8_t(value);
            NetBuffer preserved;preserved.mData=original;
            CHECK(!ValidateNativeSnapshotFrame(invalid,eligible));
            CHECK(!EncodeNativeSnapshot(invalid,eligible,preserved)&&preserved.mData==original&&!preserved.mReadPos);
            const int width=field==0?4:field==3?1:2;
            for(int byte=0;byte<width;++byte)forged.mData[offset+byte]=static_cast<uint8_t>(value>>(byte*8));
            RejectAtomically(forged);
        }
    }
    // Actual ScaredyPotato readiness is the Attribute countdown; Source no
    // longer publishes the old native batchMode1 mirror.
    for(float remaining : {0.f,20.f})
    {
        auto potato=source;auto& actor=potato.plants[0].data;
        actor.kind=1171;actor.firstParent=4;actor.secondParent=9;
        actor.productionTicks=actor.pendingProductionTicks=0;actor.shootSeconds=-1;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeSourceBatch(actor),result);
        actor.sourceAttribute41.remaining=remaining;
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(potato,eligible,encoded),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(copy.plants[0].data.sourceAttribute41.remaining==remaining&&!copy.plants[0].data.batchMode&&restored.mData==original);
        actor.batchMode=1;CHECK(!ValidateNativeSnapshotFrame(potato,eligible));
    }
    // Batch266 retains source directional recipes, typed Money upgrades and
    // shared source actors separately. These are codec cases, not acquisition
    // or gameplay acceptance for the corresponding plants.
    const uint16_t batch266Ancestry[][3]={
        {1117,28,29},{1118,26,29},{1119,29,32},{1149,16,32},{1126,26,1121},
        {1079,20,21},{1081,20,23},{1159,kFusionNoPlant,kFusionNoPlant},{1160,kFusionNoPlant,kFusionNoPlant},
        {1011,0,5},{1135,1134,kFusionNoPlant},{1005,2,1001},{901,1005,1017},{907,11,1032},{933,904,21},
        {1002,1,2},{1009,1,4},{1015,4,5},{1060,17,1060},{1070,7,1070},{1071,1070,16},
        {1072,1037,1070},{1074,1060,10},{1075,1060,16},{1087,24,20},{1145,29,31},
        {1146,1145,kFusionNoPlant},{1163,4,16},{1170,6,4},{1190,24,4},
        {1057,kFusionNoPlant,kFusionNoPlant},{1155,kFusionNoPlant,kFusionNoPlant},
        {1048,3,17},{1189,3,10},{1039,1027,10},{1031,6,1},{1184,27,1},{1136,27,31},
        {1137,1136,kFusionNoPlant},{1188,1187,kFusionNoPlant}
    };
    CHECK(sizeof(batch266Ancestry)/sizeof(batch266Ancestry[0])==40);
    for(const auto& ancestry:batch266Ancestry)
    {
        auto frame=source;auto& actor=frame.plants[0].data;
        actor.kind=ancestry[0];actor.firstParent=ancestry[1];actor.secondParent=ancestry[2];
        actor.productionTicks=actor.pendingProductionTicks=0;actor.shootSeconds=-1;
        if(actor.firstParent==kFusionNoPlant){actor.owner=LawnNet::NET_SHARED_OWNER;actor.packetId=0;}
        if(sourceBatchKind(actor.kind))FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeSourceBatch(actor),result);
        if(actor.kind==1015){actor.batchMode=2;actor.shootSeconds=0;}
        if(actor.kind==907)actor.batchShotCount=15;
        if(actor.kind==1031)actor.batchMode=1;
        if(actor.kind==1188)
        {
            actor.sourceAttributeCount41=200;actor.sourceGoldSunflowerWait41=.1f;actor.sourceSkillRemaining41=20;
        }
        NetBuffer encoded;encoded.mData=original;
        const bool encodedOk=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(encodedOk);
        if(!encodedOk)continue;
        WirePlantFields41 actorFields;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(encoded,frame.plants[0].id,actorFields),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        const bool decodedOk=DecodeNativeSnapshot(encoded,eligible,19,copy,restored);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if(decodedOk)
        {
            const auto& actual=copy.plants[0].data;
            CHECK(actual.kind==actor.kind&&actual.firstParent==actor.firstParent&&actual.secondParent==actor.secondParent&&
                actual.owner==actor.owner&&actual.packetId==actor.packetId&&actual.instanceToken==actor.instanceToken&&
                actual.batchShotCount==actor.batchShotCount&&actual.batchRageTicks==actor.batchRageTicks&&
                actual.batchBagCount==actor.batchBagCount&&actual.batchMode==actor.batchMode&&
                actual.productionTicks==actor.productionTicks&&actual.pendingProductionTicks==actor.pendingProductionTicks&&restored.mData==original);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored)&&restored.mData==encoded.mData,result);
        }
        if(actor.kind==1188)
        {
            // Source GoldSunflower stores actual Attribute charges and the
            // ContinueProduce WaitForSeconds; its old integer mirrors are zero.
            CHECK(actor.sourceAttributeCount41==200&&actor.sourceGoldSunflowerWait41==.1f&&
                !actor.productionTicks&&!actor.pendingProductionTicks&&!actor.batchShotCount&&!actor.batchMode);
            for(int count:{0,1,200})for(float wait:{-1.f,0.f,.1f})
            {
                auto gold=frame;auto& state=gold.plants[0].data;
                state.sourceAttributeCount41=count;state.sourceGoldSunflowerWait41=wait;
                NetBuffer positive;positive.mData=original;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(gold,eligible,positive),result);
                NativeSnapshotFrame retained;NetBuffer nativeBody;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(positive,eligible,19,retained,nativeBody),result);
                CHECK(retained.plants[0].data.sourceAttributeCount41==count&&
                    retained.plants[0].data.sourceGoldSunflowerWait41==wait&&nativeBody.mData==original);
            }
            for(int field=0;field<5;++field)
            {
                auto invalid=frame;auto& state=invalid.plants[0].data;
                if(field==0)state.sourceAttributeCount41=201;
                if(field==1)state.sourceGoldSunflowerWait41=.1001f;
                if(field==2)state.sourceGoldSunflowerWait41=-1.0001f;
                if(field==3)state.sourceAttribute41.ready=false;
                if(field==4)state.pendingProductionTicks=1;
                NetBuffer preserved;preserved.mData=original;
                // WaitForSeconds bounds are checked by PlantRecord's F32 codec;
                // the other mutations additionally fail frame-level semantics.
                if(field!=1&&field!=2)CHECK(!ValidateNativeSnapshotFrame(invalid,eligible));
                CHECK(!EncodeNativeSnapshot(invalid,eligible,preserved)&&preserved.mData==original&&!preserved.mReadPos);
            }
        }
        for(int field=0;field<5;++field)
        {
            if(field==0&&sourceUnboundedShot(actor.kind)) {
                for(uint32_t count:{1u,0x7fffffffu,0x80000000u,0xffffffffu}) {
                    auto positive=frame;positive.plants[0].data.batchShotCount=count;
                    NetBuffer value;value.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(positive,eligible,value),result);
                    NativeSnapshotFrame retained;NetBuffer raw;
                    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(value,eligible,19,retained,raw),result);
                    CHECK(retained.plants[0].data.batchShotCount==count&&raw.mData==original);
                }
                continue;
            }
            auto forged=encoded;
            const size_t offset=field==0?actorFields.shot:field==1?actorFields.rage:field==2?actorFields.bag:field==3?actorFields.mode:actorFields.record+(FusionUsesSource41Plant(actor.kind)?8:4);
            const uint32_t value=field==0?(actor.kind==907?16:1):field==1?1:
                field==2?1:field==3?(actor.kind==1015?3:actor.kind==1031||actor.kind==1135||actor.kind==1170?2:1):65534;
            auto invalid=frame;auto& state=invalid.plants[0].data;
            if(field==0)state.batchShotCount=value;if(field==1)state.batchRageTicks=uint16_t(value);
            if(field==2)state.batchBagCount=uint16_t(value);if(field==3)state.batchMode=uint8_t(value);
            if(field==4)state.kind=uint16_t(value);
            NetBuffer preserved;preserved.mData=original;
            CHECK(!ValidateNativeSnapshotFrame(invalid,eligible));
            CHECK(!EncodeNativeSnapshot(invalid,eligible,preserved)&&preserved.mData==original&&!preserved.mReadPos);
            const int width=field==0?4:field==3?1:2;
            for(int byte=0;byte<width;++byte)forged.mData[offset+byte]=static_cast<uint8_t>(value>>(byte*8));
            RejectAtomically(forged);
        }
        if(actor.firstParent==kFusionNoPlant)
        {
            auto invalid=frame;invalid.plants[0].data.owner=1;invalid.plants[0].data.packetId=13;
            NetBuffer unchanged;unchanged.mData=original;
            CHECK(!EncodeNativeSnapshot(invalid,eligible,unchanged)&&unchanged.mData==original);
        }
        if(IsFusionMoneyUpgradeAncestry(actor.firstParent,actor.secondParent,actor.kind))
        {
            auto invalid=frame;invalid.plants[0].data.secondParent=0;
            NetBuffer unchanged;unchanged.mData=original;
            CHECK(!EncodeNativeSnapshot(invalid,eligible,unchanged)&&unchanged.mData==original);
        }
    }
    // All7 BigGatling visual modes and the two coupled native Rage states
    // survive snapshots; malformed combinations must never partially commit.
    for(uint8_t mode=0;mode<=6;++mode)
    {
        auto batch=source;auto& actor=batch.plants[0].data;
        actor.kind=1161;actor.firstParent=actor.secondParent=kFusionNoPlant;
        actor.productionTicks=actor.pendingProductionTicks=0;actor.shootSeconds=-1;
        actor.batchMode=mode;
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(batch,eligible,encoded),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored) && copy.plants[0].data.batchMode==mode && restored.mData==original,result);
    }
    for(uint16_t kind : {uint16_t(1165),uint16_t(1168)})
    {
        auto batch=source;auto& actor=batch.plants[0].data;actor.kind=kind;
        actor.firstParent=kind==1165?10:1109;actor.secondParent=kind==1165?1168:0;
        actor.productionTicks=actor.pendingProductionTicks=0;actor.shootSeconds=-1;
        CHECK(ValidateNativeSnapshotFrame(batch,eligible));
        actor.batchRageTicks=1;CHECK(!ValidateNativeSnapshotFrame(batch,eligible));
        actor.batchMode=1;CHECK(ValidateNativeSnapshotFrame(batch,eligible));
        actor.batchRageTicks=0;CHECK(!ValidateNativeSnapshotFrame(batch,eligible));
    }
    WirePlantFields41 sourceProducerFields,sunflowerFields,sunNutFields;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(producerWire,producers.plants[0].id,sourceProducerFields)&&
        FindWirePlant41(producerWire,producers.plants[1].id,sunflowerFields)&&
        FindWirePlant41(producerWire,producers.plants[3].id,sunNutFields),result);
    const size_t sunNutFlags=sunNutFields.producer;
    CHECK(sunNutFlags < producerWire.Size() && producerWire.mData[sunNutFlags] == 3);
    NativeSnapshotFrame preservedFrame; preservedFrame.epoch = 777;
    NetBuffer preservedBody; preservedBody.WriteU8(0x99);
    for (int field = 0; field < 4; ++field)
    {
        NetBuffer forgedProducer = producerWire; forgedProducer.mReadPos = 0;
        if (field == 0) forgedProducer.mData[sunNutFlags] = 4;
        else if (field == 1) forgedProducer.mData[sourceProducerFields.producer] = 1;
        else
        {
            const size_t offset=field==2?sunflowerFields.production:sunflowerFields.pending;
            const uint32_t value = field == 2 ? 2702 : 51;
            for (int byte = 0; byte < 4; ++byte) forgedProducer.mData[offset+byte] = static_cast<uint8_t>(value >> (byte*8));
        }
        const size_t metadataBytes = SnapshotMeta32(forgedProducer);
        const size_t opaqueBody = headerBytes + metadataBytes;
        forgedProducer.mData[opaqueBody] ^= 0x80;
        const auto changedHash = LawnNet::NetFnv1a32(forgedProducer.Data()+kNativeFusionSnapshotHeaderBytes,forgedProducer.Size()-kNativeFusionSnapshotHeaderBytes);
        for (int byte = 0; byte < 4; ++byte) forgedProducer.mData[20+byte] = static_cast<uint8_t>(changedHash >> (byte*8));
        CHECK(!DecodeNativeSnapshot(forgedProducer, eligible, 19, preservedFrame, preservedBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preservedBody.Size()>=1&&(forgedProducer.mReadPos == 0 && preservedFrame.epoch == 777 && preservedBody.Size() == 1 && preservedBody.mData[0] == 0x99),result);
    }
    for (uint16_t version : {uint16_t(2), uint16_t(3), uint16_t(4), uint16_t(5), uint16_t(6), uint16_t(7), uint16_t(8), uint16_t(9), uint16_t(10), uint16_t(11), uint16_t(12), uint16_t(13), uint16_t(14), uint16_t(15), uint16_t(16), uint16_t(17), uint16_t(18), uint16_t(19), uint16_t(20), uint16_t(21), uint16_t(22),uint16_t(23),uint16_t(24),uint16_t(25),uint16_t(26),uint16_t(27),uint16_t(28),uint16_t(29),uint16_t(30),uint16_t(31),uint16_t(kNativeFusionSnapshotVersion+1)})
    {
        NetBuffer wrongVersion = producerWire; wrongVersion.mReadPos = 0;
        wrongVersion.mData[4] = static_cast<uint8_t>(version); wrongVersion.mData[5] = 0;
        CHECK(!DecodeNativeSnapshot(wrongVersion, eligible, 19, preservedFrame, preservedBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preservedBody.Size()>=1&&(wrongVersion.mReadPos == 0 && preservedFrame.epoch == 777 && preservedBody.mData[0] == 0x99),result);
    }

    // Death bits belong to a real plant identity, not its cell or glove owner.
    // The opaque body markers below are not a complete Board snapshot: this
    // verifies codec retention across body changes, not native MovePlant.
    auto deaths = source;
    struct DeathPlant { uint16_t kind, first, second; };
    for (const auto entry : {DeathPlant{1003,2,3}, DeathPlant{1010,3,4}, DeathPlant{1162,2,4}})
    {
        NativePlantData data;
        data.kind = entry.kind; data.firstParent = entry.first; data.secondParent = entry.second;
        data.owner = 1; data.packetId = 13;
        data.instanceToken = 0x20001u + static_cast<uint32_t>(deaths.plants.size());
        LawnFusion::Test::CaptureNativePlantHealthFixture41(data);deaths.plants.push_back({static_cast<uint16_t>(21 + deaths.plants.size()), data});
    }
    constexpr size_t potatoNutIndex = 2;
    const auto potatoNutId = deaths.plants[potatoNutIndex].id;
    const auto potatoNutToken = deaths.plants[potatoNutIndex].data.instanceToken;
    deaths.gloveHolds[0] = {potatoNutId, potatoNutToken}; // Cross-owner hold is allowed.
    deaths.gloveCooldownTicks = 333;
    NetBuffer deathWire;
    for (uint8_t flags = 0; flags <= 3; ++flags)
    {
        deaths.plants[potatoNutIndex].data.deathEventFlags = flags;
        CHECK(ValidateNativeSnapshotFrame(deaths, eligible));
        NetBuffer deathBody; deathBody.mData = original;
        deathBody.WriteI32(724); deathBody.WriteI32(330 + flags);
        const auto expectedBody = deathBody.mData;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(deaths, eligible, deathBody),result);
        WirePlantFields41 potatoFields;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(deathBody,potatoNutId,potatoFields),result);
        const size_t potatoFlags=potatoFields.death;
        CHECK(deathBody.mData[potatoFlags] == flags && deathBody.mData[potatoFlags-1] == 0);
        deathWire = deathBody;
        NativeSnapshotFrame deathDecoded; NetBuffer decodedDeathBody;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(deathBody, eligible, 19, deathDecoded, decodedDeathBody),result);
        CHECK(decodedDeathBody.mData == expectedBody && deathDecoded.plants.size() == 4);
        const auto& record = deathDecoded.plants[potatoNutIndex];
        CHECK(record.id == potatoNutId && record.data.instanceToken == potatoNutToken &&
            record.data.kind == 1010 && record.data.firstParent == 3 && record.data.secondParent == 4 &&
            record.data.owner == 1 && record.data.packetId == 13 && record.data.randomOrigin == 0 &&
            record.data.deathEventFlags == flags && record.data.producerRewardFlags == 0);
        CHECK(deathDecoded.gloveHolds[0].plantId == potatoNutId &&
            deathDecoded.gloveHolds[0].instanceToken == potatoNutToken && deathDecoded.gloveCooldownTicks == 333);
        CHECK(deathDecoded.plants[0].data.productionTicks == source.plants[0].data.productionTicks &&
            deathDecoded.plants[0].data.pendingProductionTicks == source.plants[0].data.pendingProductionTicks &&
            deathDecoded.plants[0].data.idleSeconds == source.plants[0].data.idleSeconds &&
            deathDecoded.plants[0].data.shootSeconds == source.plants[0].data.shootSeconds &&
            deathDecoded.plants[1].data.deathEventFlags == 0 && deathDecoded.plants[3].data.deathEventFlags == 0);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(deathDecoded, eligible, decodedDeathBody) && decodedDeathBody.mData == deathWire.mData,result);
    }
    struct BadDeathFlags { size_t plant; uint8_t flags; };
    for (const auto bad : {BadDeathFlags{potatoNutIndex,4}, BadDeathFlags{potatoNutIndex,128},
        BadDeathFlags{0,1}, BadDeathFlags{1,1}, BadDeathFlags{3,2}})
    {
        auto invalidDeath = deaths;
        invalidDeath.plants[bad.plant].data.deathEventFlags = bad.flags;
        NetBuffer untouched; untouched.mData = original;
        CHECK(!EncodeNativeSnapshot(invalidDeath, eligible, untouched));
        CHECK(untouched.mData == original && untouched.mReadPos == 0);

        NetBuffer forgedDeath = deathWire;
        WirePlantFields41 badDeathFields;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(forgedDeath,deaths.plants[bad.plant].id,badDeathFields),result);
        forgedDeath.mData[badDeathFields.death]=bad.flags;
        const size_t metadataBytes = SnapshotMeta32(forgedDeath);
        const size_t opaqueBody = headerBytes + metadataBytes;
        forgedDeath.mData[opaqueBody] ^= 0x80;
        const auto changedHash = LawnNet::NetFnv1a32(forgedDeath.Data()+kNativeFusionSnapshotHeaderBytes,forgedDeath.Size()-kNativeFusionSnapshotHeaderBytes);
        for (int byte = 0; byte < 4; ++byte) forgedDeath.mData[20+byte] = static_cast<uint8_t>(changedHash >> (byte*8));
        NetBuffer prefixed; prefixed.WriteU8(0xee); prefixed.WriteBytes(forgedDeath.Data(),forgedDeath.Size());
        prefixed.mReadPos = 1;
        auto output = deaths;
        output.epoch = 777; output.gloveCooldownTicks = 777;
        output.plants[potatoNutIndex].data.deathEventFlags = 1;
        NetBuffer outputBody; outputBody.WriteU8(0x99); outputBody.WriteU8(0x88); outputBody.mReadPos = 1;
        CHECK(!DecodeNativeSnapshot(prefixed, eligible, 19, output, outputBody));
        CHECK(prefixed.mReadPos == 1 && output.epoch == 777 && output.gloveCooldownTicks == 777 &&
            output.plants[potatoNutIndex].id == potatoNutId && output.plants[potatoNutIndex].data.instanceToken == potatoNutToken &&
            output.plants[potatoNutIndex].data.firstParent == 3 && output.plants[potatoNutIndex].data.secondParent == 4 &&
            output.plants[potatoNutIndex].data.deathEventFlags == 1 && output.gloveHolds[0].plantId == potatoNutId &&
            output.plants[0].data.productionTicks == source.plants[0].data.productionTicks);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,outputBody.Size()>=2&&(outputBody.Size() == 2 && outputBody.mReadPos == 1 && outputBody.mData[0] == 0x99 && outputBody.mData[1] == 0x88),result);
    }

    // Exact cold counters extend the same native Zombie records. These are
    // opaque native record prefixes, not a complete Board snapshot; the real
    // Board preflight additionally checks IDs and capped counters before apply.
    auto cold = source;
    cold.coldZombies.push_back({51, {0, 400, 0, 0}}); // Warm preserves the raised threshold.
    cold.coldZombies.push_back({52, {750, 200, 1400, 400}}); // Frozen buildup may exceed its threshold.
    NetBuffer coldPrefixes;
    for (const auto& record : cold.coldZombies)
    {
        const size_t begin = coldPrefixes.Size();
        coldPrefixes.WriteU16(record.id); coldPrefixes.WriteU8(ZOMBIE_NORMAL); coldPrefixes.WriteU8(2);
        coldPrefixes.WriteI16(0); coldPrefixes.WriteI32(10000); coldPrefixes.WriteI16(800); coldPrefixes.WriteI16(1000);
        LawnNet::NetZombieHealthState health{};
        health.mBody = health.mBodyMax = 270;
        CHECK(LawnNet::NetEncodeZombieHealthState(health, coldPrefixes));
        for (int i = 0; i < 5; ++i) coldPrefixes.WriteU8(0);
        CHECK(coldPrefixes.Size() - begin == 51);
        coldPrefixes.WriteU8(static_cast<uint8_t>(record.data.chilledTicks > 255 ? 255 : record.data.chilledTicks));
        coldPrefixes.WriteU8(0); // Butter remains in the ordinary body.
        coldPrefixes.WriteU8(static_cast<uint8_t>(record.data.frozenTicks > 255 ? 255 : record.data.frozenTicks));
        coldPrefixes.WriteU8(255); coldPrefixes.WriteU8(0);
        coldPrefixes.WriteF32(0.5f); coldPrefixes.WriteF32(0); coldPrefixes.WriteF32(12);
        CHECK(coldPrefixes.Size() - begin == 68);
    }
    const auto coldOriginal = coldPrefixes.mData;
    NetBuffer coldWire = coldPrefixes;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(cold, eligible, coldWire),result);
    NativeSnapshotFrame coldDecoded; NetBuffer coldBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(coldWire, eligible, 19, coldDecoded, coldBody),result);
    CHECK(coldBody.mData == coldOriginal && coldDecoded.coldZombies.size() == 2);
    CHECK(coldDecoded.coldZombies[0].id == 51 && coldDecoded.coldZombies[0].data.level == 0 &&
        coldDecoded.coldZombies[0].data.threshold == 400 && !coldDecoded.coldZombies[0].data.chilledTicks && !coldDecoded.coldZombies[0].data.frozenTicks);
    CHECK(coldDecoded.coldZombies[1].id == 52 && coldDecoded.coldZombies[1].data.level == 750 &&
        coldDecoded.coldZombies[1].data.threshold == 200 && coldDecoded.coldZombies[1].data.chilledTicks == 1400 &&
        coldDecoded.coldZombies[1].data.frozenTicks == 400 && coldBody.mData[68+51] == 255 && coldBody.mData[68+53] == 255);
    NetBuffer coldRoundTrip = coldBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(coldDecoded, eligible, coldRoundTrip) && coldRoundTrip.mData == coldWire.mData,result);
    for (int variant = 0; variant < 10; ++variant)
    {
        auto invalidCold = cold;
        auto& data = invalidCold.coldZombies[0].data;
        if (variant == 0) data.level = -1;
        if (variant == 1) data.threshold = 0;
        if (variant == 2) data.threshold = 101;
        if (variant == 3) data.threshold = 500;
        if (variant == 4) data.chilledTicks = -1;
        if (variant == 5) data.chilledTicks = 1501;
        if (variant == 6) data.frozenTicks = -1;
        if (variant == 7) data.frozenTicks = 501;
        if (variant == 8) invalidCold.coldZombies[1].id = invalidCold.coldZombies[0].id;
        if (variant == 9) invalidCold.coldZombies[0].id = 0;
        NetBuffer previous; previous.mData = original;
        CHECK(!EncodeNativeSnapshot(invalidCold, eligible, previous));
        CHECK(previous.mReadPos == 0 && previous.mData == original);
    }
    // Thresholds above the231 domain require the same record's admitted41
    // source identity. A different actor, legacy kind or absent owner cannot
    // widen the cold domain for this record.
    for(uint16_t kind:{uint16_t(55),uint16_t(84),uint16_t(85)})
    {
        auto snow=source;NativeSourceZombieData zombie;zombie.kind=kind;zombie.instanceToken=0x41001;
        snow.sourceZombies={{51,zombie}};snow.zombieIdentities={{51,zombie.instanceToken}};
        snow.coldZombies={{51,{0,1000,0,0}}};
        CHECK(ValidateNativeSnapshotFrame(snow,eligible));
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(snow,eligible,encoded),result);
        NativeSnapshotFrame restored;NetBuffer body;
        const bool decoded=DecodeNativeSnapshot(encoded,eligible,19,restored,body);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded,result);
        if(decoded)CHECK(restored.coldZombies.size()==1&&restored.coldZombies[0].data.threshold==1000&&body.mData==original);
        for(int fault=0;fault<4;++fault)
        {
            auto bad=snow;
            if(fault==0)bad.sourceZombies.clear();
            if(fault==1)bad.sourceZombies[0].data.kind=65000;
            if(fault==2)bad.coldZombies[0].id=52;
            if(fault==3)bad.coldZombies[0].data.threshold=1100;
            NetBuffer untouched;untouched.mData=original;
            CHECK(!EncodeNativeSnapshot(bad,eligible,untouched));CHECK(untouched.mData==original&&untouched.mReadPos==0);
        }
    }
    auto maximumCold = source;
    for (uint16_t id = 1000; id < 2024; ++id) maximumCold.coldZombies.push_back({id, {}});
    CHECK(ValidateNativeSnapshotFrame(maximumCold, eligible));
    NetBuffer maximumColdWire; maximumColdWire.mData = original;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(maximumCold, eligible, maximumColdWire),result);
    NativeSnapshotFrame maximumColdDecoded; NetBuffer maximumColdBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(maximumColdWire, eligible, 19, maximumColdDecoded, maximumColdBody),result);
    CHECK(maximumColdDecoded.coldZombies.size() == 1024 && maximumColdDecoded.coldZombies.front().id == 1000 &&
        maximumColdDecoded.coldZombies.back().id == 2023 && maximumColdBody.mData == original);
    maximumCold.coldZombies.push_back({2024, {}});
    CHECK(!ValidateNativeSnapshotFrame(maximumCold, eligible));
    NetBuffer rejectedCount; rejectedCount.mData = original;
    CHECK(!EncodeNativeSnapshot(maximumCold, eligible, rejectedCount) && rejectedCount.mData == original);

    constexpr size_t coldRecordBytes=18;
    size_t firstCold=0;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireCold41(coldWire,cold.coldZombies[0].id,cold.coldZombies[0].data,firstCold),result);
    const size_t coldCount=firstCold-2;
    // FNS12 appends source projectile traits, action masks, typed cash and the
    // separate money ledger. These are metadata for existing native actors.
    auto moneyFrame=source;
    moneyFrame.projectiles[0].data={};
    moneyFrame.projectiles[0].data.kind=59; moneyFrame.projectiles[0].data.damage=80;
    moneyFrame.projectiles[0].data.melonEnhanced=true;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,CaptureWireLobberPayloadFixture41(moneyFrame.projectiles[0].data,32,80),result);
    moneyFrame.coldZombies={{51,{0,100,1400,400}}};
    moneyFrame.butterZombies={{52,{400,true}}};
    NativeZombieActionData basicAction;
    basicAction.colorMask=0; basicAction.scale=1.0f;
    basicAction.doomOnDeath=true; basicAction.jalaedOnDeath=true;
    basicAction.poisonLevel=6; basicAction.poisonTicks=1234; basicAction.poisonDamageTicks=37;
    NativeZombieActionData poisonedAction;
    poisonedAction.colorMask=127; poisonedAction.scale=1.0f;
    poisonedAction.doomOnDeath=false; poisonedAction.jalaedOnDeath=false;
    poisonedAction.poisonLevel=5; poisonedAction.poisonTicks=0; poisonedAction.poisonDamageTicks=100;
    moneyFrame.zombieActions={{51,basicAction},{52,poisonedAction}};
    moneyFrame.coins={{60,{5,false}},{61,{25,false}},{62,{25,true}},{63,{100,true}},{64,{300,true}},{65,{1000,true}}};
    moneyFrame.money=99999;
    moneyFrame.temporaryLightLevel=65535;
    moneyFrame.gloveHolds[1]={moneyFrame.plants[0].id,moneyFrame.plants[0].data.instanceToken};
    moneyFrame.gloveCooldownTicks=1000;
    NetBuffer moneyWire; moneyWire.mData=original;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(moneyFrame,eligible,moneyWire),result);
    NativeSnapshotFrame moneyDecoded; NetBuffer moneyBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(moneyWire,eligible,19,moneyDecoded,moneyBody),result);
    CHECK(moneyDecoded.money==99999 && moneyDecoded.projectiles[0].data.melonEnhanced && !moneyDecoded.projectiles[0].data.effectVariant);
    CHECK(moneyDecoded.zombieActions.size()==2 && moneyDecoded.zombieActions[0].data.colorMask==0 && moneyDecoded.zombieActions[1].data.colorMask==127 &&
        moneyDecoded.zombieActions[0].data.scale==1 && moneyDecoded.zombieActions[1].data.scale==1 &&
        moneyDecoded.zombieActions[0].data.doomOnDeath && !moneyDecoded.zombieActions[1].data.doomOnDeath &&
        moneyDecoded.zombieActions[0].data.jalaedOnDeath && !moneyDecoded.zombieActions[1].data.jalaedOnDeath &&
        moneyDecoded.zombieActions[0].data.poisonLevel==6 && moneyDecoded.zombieActions[0].data.poisonTicks==1234 &&
        moneyDecoded.zombieActions[0].data.poisonDamageTicks==37 && moneyDecoded.zombieActions[1].data.poisonLevel==5 &&
        moneyDecoded.zombieActions[1].data.poisonTicks==0 && moneyDecoded.zombieActions[1].data.poisonDamageTicks==100 &&
        moneyDecoded.temporaryLightLevel==65535);
    CHECK(moneyDecoded.coldZombies[0].data.frozenTicks==400 && moneyDecoded.butterZombies[0].data.ticks==400 && moneyDecoded.butterZombies[0].data.visible);
    CHECK(moneyDecoded.gloveCooldownTicks==1000 && moneyDecoded.gloveHolds[1].instanceToken==moneyFrame.plants[0].data.instanceToken && moneyBody.mData==original);
    CHECK(moneyDecoded.coins.size()==moneyFrame.coins.size());
    for (size_t i=0;i<moneyDecoded.coins.size() && i<moneyFrame.coins.size();++i)
        CHECK(moneyDecoded.coins[i].id==moneyFrame.coins[i].id && moneyDecoded.coins[i].data.value==moneyFrame.coins[i].data.value &&
            moneyDecoded.coins[i].data.money==moneyFrame.coins[i].data.money);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(moneyDecoded,eligible,moneyBody) && moneyBody.mData==moneyWire.mData,result);
    size_t firstMoneyCold=0,firstAction=0,firstCoin=0,moneyOffset=0,lightOffset=0;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireCold41(moneyWire,moneyFrame.coldZombies[0].id,moneyFrame.coldZombies[0].data,firstMoneyCold)&&
        FindWireAction41(moneyWire,moneyFrame.zombieActions[0].id,firstAction),result);
    constexpr size_t actionRecordBytes=81,coinRecordBytes=20;
    const size_t actionCount=firstAction-2;
    const size_t coinCount=firstAction+moneyFrame.zombieActions.size()*actionRecordBytes;
    firstCoin=coinCount+2;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireScalar41(moneyWire,4,[](NativeSnapshotFrame& f){--f.money;return true;},moneyOffset)&&
        FindWireScalar41(moneyWire,2,[](NativeSnapshotFrame& f){--f.temporaryLightLevel;return true;},lightOffset),result);
    const size_t moneyMetadata=SnapshotMeta32(moneyWire);
    CHECK(moneyWire.mData[actionCount]==2&&moneyWire.mData[coinCount]==6);
    CHECK(moneyWire.mData[firstAction+25]==1&&moneyWire.mData[firstAction+actionRecordBytes+25]==0&&
        moneyWire.mData[lightOffset]==255&&moneyWire.mData[lightOffset+1]==255);
    CHECK(moneyWire.mData[firstAction+27]==1&&moneyWire.mData[firstAction+actionRecordBytes+27]==0&&
        moneyWire.mData[firstAction+28]==6&&moneyWire.mData[firstAction+29]==0&&
        moneyWire.mData[firstAction+32]==0xd2&&moneyWire.mData[firstAction+33]==4&&
        moneyWire.mData[firstAction+36]==37&&moneyWire.mData[firstAction+37]==0&&
        moneyWire.mData[firstAction+actionRecordBytes+28]==5&&moneyWire.mData[firstAction+actionRecordBytes+36]==100);
    size_t firstProjectile=0;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireProjectile41(body,source.projectiles[0].id,firstProjectile),result);
    CHECK(body.mData[firstProjectile+22]==0 && body.mData[firstProjectile+23]==0 && body.mData[firstProjectile+24]==0 && body.mData[firstProjectile+25]==0);
    for (size_t flag : {size_t(22),size_t(23),size_t(24),size_t(25)})
        for (uint8_t invalidBoolean : {uint8_t(2),uint8_t(255)})
        {auto forged=body;forged.mData[firstProjectile+flag]=invalidBoolean;RejectAtomically(forged);}
    // FNS17 keeps source allegiance, hit latch and one-shot Umbrella upgrade
    // on the existing native projectile identity; way13 alone is not allegiance.
    struct PlanarMetadata {uint16_t kind;int damage;bool hostile,umbrellaed;};
    for(bool latched:{false,true})
    {
        auto pendingFrame=source;auto& shot=pendingFrame.projectiles[0].data;shot={};
        shot.kind=3;shot.damage=300;shot.specialType=9;shot.isZombieBullet=true;shot.hitLatched=latched;
        NetBuffer pendingWire;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(pendingFrame,eligible,pendingWire),result);
        NativeSnapshotFrame restored;NetBuffer ordinary;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(pendingWire,eligible,source.epoch,restored,ordinary),result);
        CHECK(restored.projectiles.size()==1&&restored.projectiles[0].data.hitLatched==latched&&restored.projectiles[0].data.isZombieBullet);
    }
    const PlanarMetadata planarMetadata[]={
        {58,60,true,false},{59,80,false,false},{59,160,false,false},
        {59,140,false,true},{59,280,false,true}};
    for(const auto& spec:planarMetadata)for(bool latched:{false,true})
    {
        auto frame=source;auto& shot=frame.projectiles[0].data;shot={};
        shot.kind=spec.kind;shot.damage=spec.damage;shot.specialType=13;
        shot.isZombieBullet=spec.hostile;shot.hitLatched=latched;shot.umbrellaed=spec.umbrellaed;
        const auto type=spec.hostile?PROJECTILE_BASKETBALL:PROJECTILE_MELON;
        CHECK(NativeProjectileMetadataType(shot)==type&&NativeProjectileMetadataMotion(shot)==MOTION_LOBBED);
        CHECK(NativeProjectileMetadataValid(shot,type,MOTION_LOBBED));
        CHECK(!NativeProjectileMetadataValid(shot,type==PROJECTILE_MELON?PROJECTILE_BASKETBALL:PROJECTILE_MELON,MOTION_LOBBED));
        CHECK(!NativeProjectileMetadataValid(shot,type,MOTION_STRAIGHT));
        NetBuffer encoded;encoded.mData=original;
        const bool encodedOk=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(encodedOk);
        if(!encodedOk)continue;
        size_t firstProjectile=0;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireProjectile41(encoded,frame.projectiles[0].id,firstProjectile),result);
        CHECK(encoded.mData[firstProjectile+22]==spec.hostile&&encoded.mData[firstProjectile+23]==latched&&
            encoded.mData[firstProjectile+24]==spec.umbrellaed);
        NativeSnapshotFrame copy;NetBuffer restored;
        const bool decodedOk=DecodeNativeSnapshot(encoded,eligible,19,copy,restored);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if(decodedOk)
        {
            const auto& actual=copy.projectiles[0].data;
            CHECK(copy.projectiles[0].id==frame.projectiles[0].id&&actual.kind==spec.kind&&actual.damage==spec.damage&&
                actual.specialType==13&&actual.isZombieBullet==spec.hostile&&actual.hitLatched==latched&&
                actual.umbrellaed==spec.umbrellaed&&restored.mData==original);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored)&&restored.mData==encoded.mData,result);
        }
        for(int field=0;field<10;++field)
        {
            auto forged=encoded;
            if(field==0)forged.mData[firstProjectile+22]=!spec.hostile;
            if(field==1)forged.mData[firstProjectile+12]=12;
            if(field==2)forged.mData[firstProjectile+4]=static_cast<uint8_t>(spec.damage+1);
            if(field==3)forged.mData[firstProjectile+24]=!spec.umbrellaed;
            if(field==4)forged.mData[firstProjectile+8]=1;
            if(field==5)forged.mData[firstProjectile+13]=1;
            if(field==6)forged.mData[firstProjectile+14]=1;
            if(field==7)forged.mData[firstProjectile+16]=1;
            if(field==8)forged.mData[firstProjectile+20]=1;
            if(field==9)forged.mData[firstProjectile+21]=1;
            RejectAtomically(forged);
        }
        for(size_t flag:{size_t(22),size_t(23),size_t(24)})for(uint8_t invalid:{uint8_t(2),uint8_t(255)})
        {auto forged=encoded;forged.mData[firstProjectile+flag]=invalid;RejectAtomically(forged);}
    }
    // Existing friendly lobbers retain their full original metadata after the
    // exact source floor(damage*1.75) inversion; arbitrary damage cannot enter.
    auto umbrellaCabbage=source;auto& upgraded=umbrellaCabbage.projectiles[0].data;upgraded={};
    upgraded.kind=52;upgraded.damage=70;upgraded.umbrellaed=true;
    CHECK(NativeProjectileMetadataValid(upgraded,PROJECTILE_CABBAGE,MOTION_LOBBED));
    NetBuffer umbrellaWire;umbrellaWire.mData=original;
    const bool umbrellaEncoded=EncodeNativeSnapshot(umbrellaCabbage,eligible,umbrellaWire);CHECK(umbrellaEncoded);
    if(umbrellaEncoded)
    {
        size_t firstProjectile=0;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireProjectile41(umbrellaWire,umbrellaCabbage.projectiles[0].id,firstProjectile),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        const bool decodedOk=DecodeNativeSnapshot(umbrellaWire,eligible,19,copy,restored);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if(decodedOk)CHECK(copy.projectiles[0].data.kind==52&&copy.projectiles[0].data.damage==70&&
            copy.projectiles[0].data.umbrellaed&&!copy.projectiles[0].data.hitLatched&&!copy.projectiles[0].data.isZombieBullet);
        for(int field=0;field<5;++field)
        {
            auto forged=umbrellaWire;
            if(field<2)forged.mData[firstProjectile+4]=static_cast<uint8_t>(field==0?69:71);
            if(field==2)forged.mData[firstProjectile+22]=1;
            if(field==3)forged.mData[firstProjectile+23]=1;
            if(field==4)forged.mData[firstProjectile+12]=13;
            RejectAtomically(forged);
        }
    }
    auto fractionalUpgrade=source;auto& sunCabbage=fractionalUpgrade.projectiles[0].data;sunCabbage={};
    sunCabbage.kind=53;sunCabbage.umbrellaed=true;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,CaptureWireLobberPayloadFixture41(sunCabbage,1111,87),result); // Actual Sun0, floor(50*1.75), not88.
    CHECK(NativeProjectileMetadataValid(sunCabbage,PROJECTILE_CABBAGE,MOTION_LOBBED));
    NetBuffer fractionalWire;fractionalWire.mData=original;
    const bool fractionalEncoded=EncodeNativeSnapshot(fractionalUpgrade,eligible,fractionalWire);CHECK(fractionalEncoded);
    if(fractionalEncoded)
    {
        size_t firstProjectile=0;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireProjectile41(fractionalWire,fractionalUpgrade.projectiles[0].id,firstProjectile),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        const bool decodedOk=DecodeNativeSnapshot(fractionalWire,eligible,19,copy,restored);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if(decodedOk)CHECK(copy.projectiles[0].data.damage==87&&copy.projectiles[0].data.sunOnHit==0&&
            copy.projectiles[0].data.umbrellaed&&EncodeNativeSnapshot(copy,eligible,restored)&&restored.mData==fractionalWire.mData);
        auto bad=fractionalWire;bad.mData[firstProjectile+4]=88;RejectAtomically(bad);
        bad=fractionalWire;bad.mData[firstProjectile+8]=5;RejectAtomically(bad);
    }
    for(size_t flag:{size_t(22),size_t(23),size_t(24),size_t(25)})
    {auto foreign=body;foreign.mData[firstProjectile+flag]=1;RejectAtomically(foreign);}
    CHECK(moneyWire.mData[firstProjectile+20]==1 && moneyWire.mData[firstProjectile+21]==0 &&
        moneyWire.mData[firstAction+actionRecordBytes+20]==127 && moneyWire.mData[firstCoin+6]==0 && moneyWire.mData[firstCoin+2*coinRecordBytes+6]==1);
    CHECK(NativeProjectileMetadataValid(moneyFrame.projectiles[0].data,PROJECTILE_MELON,MOTION_LOBBED));
    CHECK(!NativeProjectileMetadataValid(moneyFrame.projectiles[0].data,PROJECTILE_PEA,MOTION_LOBBED));
    CHECK(!NativeProjectileMetadataValid(moneyFrame.projectiles[0].data,PROJECTILE_MELON,MOTION_STRAIGHT));
    // The renderer's new payloads must also enter through the same central
    // type/motion contract used by body preflight and snapshot validation.
    struct Batch266Payload { uint16_t kind;int damage;uint8_t way,variant;ProjectileType type;ProjectileMotion motion; };
    const Batch266Payload batch266Payloads[]={
        {3,300,0,0,PROJECTILE_PEA,MOTION_STRAIGHT},{23,300,0,0,PROJECTILE_PEA,MOTION_STRAIGHT},
        {23,1800,0,1,PROJECTILE_PEA,MOTION_STRAIGHT},
        {4,80,1,0,PROJECTILE_PEA,MOTION_STRAIGHT},{5,80,1,0,PROJECTILE_PEA,MOTION_STRAIGHT},
        {38,20,0,0,PROJECTILE_SPIKE,MOTION_STRAIGHT},{39,40,2,0,PROJECTILE_STAR,MOTION_STAR},
        {39,40,9,0,PROJECTILE_STAR,MOTION_STAR},{40,40,2,0,PROJECTILE_STAR,MOTION_STAR},
        {40,40,9,1,PROJECTILE_STAR,MOTION_STAR},{40,40,6,1,PROJECTILE_STAR,MOTION_STAR},
        {61,40,0,0,PROJECTILE_KERNEL,MOTION_LOBBED},{62,60,0,0,PROJECTILE_BUTTER,MOTION_LOBBED},
        {63,40,0,0,PROJECTILE_CABBAGE,MOTION_LOBBED},{64,100,0,0,PROJECTILE_MELON,MOTION_LOBBED},
        {86,120,0,0,PROJECTILE_MELON,MOTION_LOBBED},{71,140,0,0,PROJECTILE_MELON,MOTION_LOBBED},
        {75,80,0,0,PROJECTILE_CABBAGE,MOTION_LOBBED},{75,160,0,0,PROJECTILE_CABBAGE,MOTION_LOBBED},
        {100,300,0,0,PROJECTILE_SPIKE,MOTION_STRAIGHT},{100,300,18,0,PROJECTILE_SPIKE,MOTION_STAR}
    };
    for(const auto& spec:batch266Payloads)
    {
        auto frame=source;auto& shot=frame.projectiles[0].data;shot={};
        shot.kind=spec.kind;shot.damage=spec.damage;shot.specialType=spec.way;shot.effectVariant=spec.variant;
        // These admitted Source Lobber classes carry actual captured attack,
        // not the old reference constructor literals (61/62/64/86 differ).
        if(const auto* profile=FindFusionSource41LobberProjectileProfile(spec.kind))
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,CaptureWireLobberPayloadFixture41(shot,profile->kind,spec.damage),result);
        CHECK(NativeProjectileMetadataType(shot)==spec.type&&NativeProjectileMetadataMotion(shot)==spec.motion);
        const bool metadataValid=NativeProjectileMetadataValid(shot,spec.type,spec.motion);
        if(!metadataValid)std::printf("B266_INVALID kind=%u raw=%d way=%u variant=%u profile=%d traitsSun=%d lobValid=%d rawValid=%d\n",spec.kind,spec.damage,spec.way,spec.variant,FindFusionLobberProjectileProfile(spec.kind)?FindFusionLobberProjectileProfile(spec.kind)->damage:-1,FindFusionLobberProjectileTraits(spec.kind)?FindFusionLobberProjectileTraits(spec.kind)->sunReward:-1,FusionLobberProjectileMetadataValid(shot.kind,shot.damage,shot.sunOnHit,spec.type),NativeProjectileMetadataValidClassRaw41(shot,spec.type,spec.motion));
        CHECK(metadataValid);
        CHECK(!NativeProjectileMetadataValid(shot,spec.type==PROJECTILE_PEA?PROJECTILE_SPIKE:PROJECTILE_PEA,spec.motion));
        CHECK(!NativeProjectileMetadataValid(shot,spec.type,spec.motion==MOTION_STRAIGHT?MOTION_LOBBED:MOTION_STRAIGHT));
        NetBuffer encoded;encoded.mData=original;
        const bool encodedOk=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(encodedOk);
        if(!encodedOk)continue;
        WirePlantFields41 actorFields;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(encoded,frame.plants[0].id,actorFields),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        const bool decodedOk=DecodeNativeSnapshot(encoded,eligible,19,copy,restored);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decodedOk,result);
        if(decodedOk)
        {
            const auto& actual=copy.projectiles[0].data;
            CHECK(actual.kind==shot.kind&&actual.damage==shot.damage&&actual.specialType==shot.specialType&&
                actual.effectVariant==shot.effectVariant&&!actual.sunOnHit&&!actual.fireState&&!actual.lastTorchId&&
                !actual.lastTorchToken&&!actual.melonEnhanced&&restored.mData==original);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored)&&restored.mData==encoded.mData,result);
        }
        size_t firstProjectile=0;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireProjectile41(encoded,frame.projectiles[0].id,firstProjectile),result);
        for(int field=0;field<5;++field)
        {
            auto forged=encoded;
            if(field==0){const uint32_t raw=shot.sourceCapturedAttack41?0xffffffffu:uint32_t(spec.damage+1);
                for(unsigned byte=0;byte<4;++byte)forged.mData[firstProjectile+4+byte]=uint8_t(raw>>(8*byte));}
            if(field==1)forged.mData[firstProjectile+8]=1;
            if(field==2)forged.mData[firstProjectile+12]=255;
            if(field==3)forged.mData[firstProjectile+21]=255;
            if(field==4)forged.mData[firstProjectile+14]=1; // Incomplete generation stamp.
            RejectAtomically(forged,std::source_location::current(),"batch266",field);
        }
        if(shot.sourceCapturedAttack41){
            for(int raw:{0,spec.damage+1}){auto changed=frame;changed.projectiles[0].data.damage=raw;
                NetBuffer wire;wire.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(changed,eligible,wire),result);
                NativeSnapshotFrame got;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(wire,eligible,19,got,opaque),result);
                CHECK(got.projectiles[0].data.damage==raw&&opaque.mData==original);}
            if(spec.kind==75){auto invalid=frame;invalid.projectiles[0].data.effectVariant=1;
                NetBuffer untouched;untouched.mData=original;CHECK(!EncodeNativeSnapshot(invalid,eligible,untouched)&&untouched.mData==original);}
        }
    }
    for (int variant=0;variant<31;++variant)
    {
        NetBuffer forged=moneyWire;
        auto write32=[&](size_t offset,uint32_t value)
        { for (int byte=0;byte<4;++byte) forged.mData[offset+byte]=static_cast<uint8_t>(value>>(byte*8)); };
        if (variant==0) forged.mData[firstProjectile+20]=2; // Noncanonical Bool.
        if (variant==1) forged.mData[firstProjectile+21]=1; // Color variant belongs to payload13 only.
        if (variant==2) forged.mData[firstAction+20]=128;
        if (variant==3) { forged.mData[firstAction+actionRecordBytes]=51; forged.mData[firstAction+actionRecordBytes+1]=0; } // Duplicate action generation ID.
        if (variant==4) { forged.mData[firstAction]=0; forged.mData[firstAction+1]=0; }
        if (variant==5) forged.mData[firstCoin+6]=2; // Noncanonical typed-coin Bool.
        if (variant==6) forged.mData[firstCoin+6]=1; // Sun5 is never a Money value.
        if (variant==7) write32(firstCoin+2*coinRecordBytes+2,0); // Claimed tombstones are not live snapshot coins.
        if (variant==8) { forged.mData[firstCoin+7]=60; forged.mData[firstCoin+8]=0; }
        if (variant==9) write32(moneyOffset,100000);
        if (variant==10) write32(moneyOffset,0xffffffffu);
        if (variant==11)
        {
            forged.mData[firstProjectile+2]=8; write32(firstProjectile+4,100); write32(firstProjectile+8,5);
        } // Otherwise valid kind8 cannot carry a Melon enhancement.
        if (variant==12) { forged.mData[actionCount]=1; forged.mData[actionCount+1]=4; } // Bounded vector rejects1025 before allocation.
        if (variant==13) write32(firstAction+21,0); // Zero scale.
        if (variant==14) write32(firstAction+21,0xbf800000u); // Negative scale -1.
        if (variant==15) write32(firstAction+21,0x7fc00000u); // NaN.
        if (variant==16) write32(firstAction+21,0x41100000u); // Scale9 exceeds8.
        if (variant==17) write32(firstAction+21,0x7f800000u); // Infinity.
        if (variant==18) forged.mData[firstAction+25]=2; // Noncanonical Doom-on-death Bool.
        if (variant==19) forged.mData[firstAction+actionRecordBytes+25]=255;
        if (variant==20) forged.mData[firstAction+27]=2;
        if (variant==21) forged.mData[firstAction+actionRecordBytes+27]=255;
        if (variant==22) write32(firstAction+28,0xffffffffu); // Negative poison level.
        if (variant==23) write32(firstAction+28,static_cast<uint32_t>(kFusionPoisonMaximumLevel)+1);
        if (variant==24) write32(firstAction+32,0xffffffffu); // Negative duration.
        if (variant==25) write32(firstAction+36,0); // Pulse interval is1..100 even while inactive.
        if (variant==26) write32(firstAction+36,101);
        if (variant==27) write32(firstAction+36,0xffffffffu);
        if (variant==28) write32(firstAction+32,0); // Level6 cannot remain untimed.
        if (variant==29) write32(firstAction+actionRecordBytes+28,6);
        if (variant==30) write32(firstAction+actionRecordBytes+36,0x7fffffffu);
        RejectAtomically(forged,std::source_location::current(),"money",variant);
    }
    // Poison's partial untimed stacks and warmed timed level0 are real source
    // states. The pulse remainder survives all of them, including INT32 clocks.
    const FusionPoisonState poisonStates[]={
        {0,0,100},{1,0,37},{5,0,1},{0,1234,37},{5,500,100},{6,1000,1},
        {kFusionPoisonMaximumLevel,(std::numeric_limits<int>::max)(),100}
    };
    for(const auto state:poisonStates)
    {
        auto frame=moneyFrame;auto& status=frame.zombieActions[0].data;
        status.poisonLevel=state.level;status.poisonTicks=state.ticks;status.poisonDamageTicks=state.damageTicks;
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,encoded),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        if(copy.zombieActions.size()==2)
        {
            const auto& actual=copy.zombieActions[0].data;
            CHECK(actual.poisonLevel==state.level&&actual.poisonTicks==state.ticks&&actual.poisonDamageTicks==state.damageTicks&&
                actual.doomOnDeath&&actual.jalaedOnDeath&&restored.mData==original);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored)&&restored.mData==encoded.mData,result);
        }
        else CHECK(false);
    }
    for(int variant=0;variant<8;++variant)
    {
        auto frame=moneyFrame;auto& status=frame.zombieActions[0].data;
        if(variant==0)status.poisonLevel=-1;
        if(variant==1)status.poisonLevel=kFusionPoisonMaximumLevel+1;
        if(variant==2)status.poisonTicks=-1;
        if(variant==3)status.poisonTicks=0;
        if(variant==4)status.poisonDamageTicks=0;
        if(variant==5)status.poisonDamageTicks=101;
        if(variant==6)status.poisonDamageTicks=-1;
        if(variant==7)status.poisonDamageTicks=(std::numeric_limits<int>::max)();
        NetBuffer untouched;untouched.WriteU8(0x77);untouched.WriteU8(0x99);untouched.mReadPos=1;
        const auto bytes=untouched.mData;
        CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
        CHECK(!EncodeNativeSnapshot(frame,eligible,untouched)&&untouched.mData==bytes&&untouched.mReadPos==1);
    }
    for(int value:{15,50})
    {
        auto frame=moneyFrame;frame.coins[0].data={value,false};
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,encoded),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored)&&copy.coins[0].data.value==value&&
            !copy.coins[0].data.money&&restored.mData==original,result);
        frame.coins[0].data.money=true;
        NetBuffer untouched;untouched.mData=original;
        CHECK(!EncodeNativeSnapshot(frame,eligible,untouched)&&untouched.mData==original);
    }
    // The source lease count occupies the fullU16 range; no narrower semantic
    // bound is imposed. The existing truncation matrix covers missing bytes.
    for(uint16_t light : {uint16_t(0),uint16_t(1),uint16_t(3000),uint16_t(65535)})
    {
        auto room=moneyFrame;room.temporaryLightLevel=light;
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(room,eligible,encoded),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored) && copy.temporaryLightLevel==light &&
            copy.zombieActions[0].data.doomOnDeath && restored.mData==original,result);
    }
    // HypnoPuff scales the actual native actor. This exact F32 is metadata,
    // not an inference from HP, remaining armour, or a local ghost generation.
    for (float scale : {.5f,1.0f,2.0f,8.0f})
    {
        auto scaled=moneyFrame;
        scaled.zombieActions[0].data.scale=scale;
        scaled.zombieActions[1].data.scale=scale;
        NetBuffer encoded;encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(scaled,eligible,encoded),result);
        NativeSnapshotFrame copy;NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(copy.zombieActions.size()==2 && copy.zombieActions[0].id==51 && copy.zombieActions[0].data.colorMask==0 &&
            copy.zombieActions[1].id==52 && copy.zombieActions[1].data.colorMask==127 &&
            copy.zombieActions[0].data.scale==scale && copy.zombieActions[1].data.scale==scale && restored.mData==original);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored) && restored.mData==encoded.mData,result);
    }
    for (float scale : {0.0f,-1.0f,(std::numeric_limits<float>::quiet_NaN)(),8.001f,(std::numeric_limits<float>::infinity)()})
    {
        auto invalid=moneyFrame;invalid.zombieActions[0].data.scale=scale;
        NetBuffer previous;previous.WriteU8(0x77);previous.WriteU8(0x99);previous.mReadPos=1;
        const auto input=previous.mData;
        CHECK(!EncodeNativeSnapshot(invalid,eligible,previous));
        CHECK(previous.mData==input && previous.mReadPos==1);
    }
    for (int amount : {0,3000,99999})
    {
        auto frame=moneyFrame; frame.money=amount; NetBuffer encoded; encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored) && copy.money==amount && restored.mData==original,result);
    }
    for (int variant=0;variant<12;++variant)
    {
        auto invalid=moneyFrame;
        if (variant==0) invalid.money=-1;
        if (variant==1) invalid.money=100000;
        if (variant==2) invalid.zombieActions[0].data.colorMask=128;
        if (variant==3) invalid.zombieActions.push_back(invalid.zombieActions[0]);
        if (variant==4) invalid.zombieActions[0].id=0;
        if (variant==5) invalid.coins[2].data.value=5;
        if (variant==6) invalid.coins[3].data.money=false;
        if (variant==7) invalid.coins[3].data.value=-1;
        if (variant==8) invalid.coins[3].data.value=1001;
        if (variant==9) invalid.coins.push_back(invalid.coins[0]);
        if (variant==10) invalid.coins[0].id=0;
        if (variant==11) invalid.projectiles[0].data.effectVariant=7;
        NetBuffer preserved; preserved.mData=original;
        CHECK(!EncodeNativeSnapshot(invalid,eligible,preserved) && preserved.mData==original && preserved.mReadPos==0);
    }
    for (uint16_t version : {uint16_t(12),uint16_t(13),uint16_t(14),uint16_t(15),uint16_t(16),uint16_t(17)})
    {
        NetBuffer wrong=moneyWire; wrong.mData[4]=static_cast<uint8_t>(version); wrong.mData[5]=0;
        RejectAtomically(wrong);
    }
    for (uint8_t color : {uint8_t(0),uint8_t(3),uint8_t(6)})
    {
        auto colored=source; auto& data=colored.projectiles[0].data;
        data={}; data.kind=13; data.damage=20; data.effectVariant=color;
        CHECK(NativeProjectileMetadataValid(data,PROJECTILE_PUFF,MOTION_STRAIGHT));
        CHECK(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_STRAIGHT));
        CHECK(!NativeProjectileMetadataValid(data,PROJECTILE_PUFF,MOTION_LOBBED));
        NetBuffer encoded; encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(colored,eligible,encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(copy.projectiles.size()==1 && copy.projectiles[0].data.kind==13 &&
            copy.projectiles[0].data.effectVariant==color && !copy.projectiles[0].data.melonEnhanced && restored.mData==original);
        if (encoded.Size()>firstProjectile+21)
        { encoded.mData[firstProjectile+21]=7; RejectAtomically(encoded); }
    }
    for (uint8_t phase : {uint8_t(3),uint8_t(4)})
    {
        auto three=source; auto& data=three.projectiles[0].data;
        data={}; data.kind=0; data.damage=20; data.specialType=phase;
        CHECK(NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_THREEPEATER));
        CHECK(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_STRAIGHT));
        CHECK(!NativeProjectileMetadataValid(data,PROJECTILE_PUFF,MOTION_THREEPEATER));
        NetBuffer encoded; encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(three,eligible,encoded),result);
        NativeSnapshotFrame copy; NetBuffer restored;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
        CHECK(copy.projectiles.size()==1 && copy.projectiles[0].data.specialType==phase &&
            copy.projectiles[0].data.kind==0 && restored.mData==original);
        if (encoded.Size()>firstProjectile+12)
        { encoded.mData[firstProjectile+12]=5; RejectAtomically(encoded); }
    }
    // The same source payload9 supports the previously accepted short Puff
    // native motion and the long-range Scaredy straight adapter. A new family
    // must not remove the older valid native tuple during body preflight.
    NativeProjectileData puff;puff.kind=9;puff.damage=20;
    CHECK(NativeProjectileMetadataValid(puff,PROJECTILE_PUFF,MOTION_PUFF));
    CHECK(NativeProjectileMetadataValid(puff,PROJECTILE_PUFF,MOTION_STRAIGHT));
    CHECK(!NativeProjectileMetadataValid(puff,PROJECTILE_PEA,MOTION_PUFF));
    CHECK(!NativeProjectileMetadataValid(puff,PROJECTILE_PUFF,MOTION_BACKWARDS));
    // Butter mirrors the actual native counter beyond the raw body's255 cap.
    // Visibility remains independent: a new.5s effect can be hidden, while a
    // previous visible effect survives an overwrite to the same50 ticks.
    const size_t butterCount = coldCount + 2; // Source example has no cold records.
    const size_t firstButter = butterCount + 2;
    NetBuffer butterWire;
    for (int ticks : {0,1,50,100,200,255,256,400,599,600})
        for (bool visible : {false,true})
        {
            if (!ticks && visible) continue;
            auto butter = source;
            butter.butterZombies.push_back({700,{ticks,visible}});
            NetBuffer encoded = native;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(butter,eligible,encoded),result);
            CHECK(encoded.mData[butterCount] == 1 && encoded.mData[firstButter] == (700 & 255));
            NativeSnapshotFrame copy; NetBuffer restored;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored),result);
            CHECK(copy.butterZombies.size() == 1 && copy.butterZombies[0].id == 700 &&
                copy.butterZombies[0].data.ticks == ticks && copy.butterZombies[0].data.visible == visible);
            CHECK(restored.mData == native.mData);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(copy,eligible,restored) && restored.mData == encoded.mData,result);
            if (ticks == 400 && visible) butterWire = encoded;
        }
    for (int variant = 0; variant < 4; ++variant)
    {
        auto invalid = source;
        invalid.butterZombies.push_back({700,{400,true}});
        if (variant == 0) invalid.butterZombies[0].data.ticks = 601;
        if (variant == 1) invalid.butterZombies[0].data.ticks = -1;
        if (variant == 2) invalid.butterZombies[0].data.ticks = 0;
        if (variant == 3) invalid.butterZombies[0].id = 0;
        NetBuffer untouched = native;
        CHECK(!EncodeNativeSnapshot(invalid,eligible,untouched) && untouched.mData == native.mData);
    }
    auto duplicateButter = source;
    duplicateButter.butterZombies = {{700,{400,true}},{700,{50,false}}};
    CHECK(!ValidateNativeSnapshotFrame(duplicateButter,eligible));
    for (int variant = 0; variant < 4; ++variant)
    {
        NetBuffer forged = butterWire;
        if (variant == 0) { forged.mData[firstButter+2] = 0x59; forged.mData[firstButter+3] = 2; } //601.
        if (variant == 1) forged.mData[firstButter+6] = 2; // Invalid serialized Bool.
        if (variant == 2) for (int byte = 0; byte < 4; ++byte) forged.mData[firstButter+2+byte] = 0; //0,true.
        if (variant == 3) { forged.mData[firstButter] = 0; forged.mData[firstButter+1] = 0; }
        const size_t bytes = SnapshotMeta32(forged);
        const size_t payload = headerBytes + bytes;
        if(payload<forged.Size())forged.mData[payload] ^= 0x40;
        const auto hash = LawnNet::NetFnv1a32(forged.Data()+kNativeFusionSnapshotHeaderBytes,forged.Size()-kNativeFusionSnapshotHeaderBytes);
        for (int byte = 0; byte < 4; ++byte) forged.mData[20+byte] = static_cast<uint8_t>(hash >> (byte*8));
        NetBuffer prefixed; prefixed.WriteU8(0x77); prefixed.WriteBytes(forged.Data(),forged.Size()); prefixed.mReadPos = 1;
        NativeSnapshotFrame preserved; preserved.epoch = 777;
        NetBuffer preservedNative; preservedNative.WriteU8(0x99);
        CHECK(!DecodeNativeSnapshot(prefixed,eligible,19,preserved,preservedNative));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preservedNative.Size()>=1&&(prefixed.mReadPos == 1 && preserved.epoch == 777 && preserved.butterZombies.empty() &&
            preservedNative.Size() == 1 && preservedNative.mData[0] == 0x99),result);
    }
    CHECK(coldWire.mData[coldCount] == 2 && coldWire.mData[firstCold] == 51);
    for (int variant = 0; variant < 7; ++variant)
    {
        NetBuffer forged = coldWire; forged.mReadPos = 0;
        if (variant < 4)
        {
            const int values[] = {-1, 101, 1501, 501};
            const uint32_t value = static_cast<uint32_t>(values[variant]);
            const size_t offset = firstCold + 2 + variant*4;
            for (int byte = 0; byte < 4; ++byte) forged.mData[offset+byte] = static_cast<uint8_t>(value >> (byte*8));
        }
        if (variant == 4) forged.mData[firstCold+coldRecordBytes] = 51; // Duplicate ID.
        if (variant == 5) { forged.mData[coldCount] = 1; forged.mData[coldCount+1] = 4; } //1025.
        if (variant == 6) { forged.mData[firstCold] = 0; forged.mData[firstCold+1] = 0; }
        const size_t metadataBytes = SnapshotMeta32(forged);
        const size_t payload = headerBytes + metadataBytes;
        forged.mData[payload+10] ^= 0x80;
        const auto hash = LawnNet::NetFnv1a32(forged.Data()+kNativeFusionSnapshotHeaderBytes,forged.Size()-kNativeFusionSnapshotHeaderBytes);
        for (int byte = 0; byte < 4; ++byte) forged.mData[20+byte] = static_cast<uint8_t>(hash >> (byte*8));
        CHECK(!DecodeNativeSnapshot(forged, eligible, 19, preservedFrame, preservedBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preservedBody.Size()>=1&&(forged.mReadPos == 0 && preservedFrame.epoch == 777 && preservedFrame.coldZombies.empty() &&
            preservedBody.Size() == 1 && preservedBody.mData[0] == 0x99),result);
    }
    for (uint16_t kind : {uint16_t(15), uint16_t(18)})
    {
        auto coldProjectile = source;
        coldProjectile.projectiles[0].data = {};
        coldProjectile.projectiles[0].data.kind = kind;
        CHECK(ValidateNativeSnapshotFrame(coldProjectile, eligible));
        for (uint8_t phase : {uint8_t(1), uint8_t(2)})
        {
            coldProjectile.projectiles[0].data.specialType = phase;
            NetBuffer previous; previous.mData = original;
            if(kind==15)
            {
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(coldProjectile, eligible, previous),result);
                NativeSnapshotFrame decodedCold;NetBuffer restoredColdBody;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(previous,eligible,19,decodedCold,restoredColdBody) &&
                    decodedCold.projectiles[0].data.kind==15 && decodedCold.projectiles[0].data.specialType==phase && restoredColdBody.mData==original,result);
            }
            else CHECK(!EncodeNativeSnapshot(coldProjectile, eligible, previous) && previous.mData == original);
        }
        coldProjectile.projectiles[0].data.specialType=5;
        NetBuffer previous;previous.mData=original;
        CHECK(!EncodeNativeSnapshot(coldProjectile,eligible,previous) && previous.mData==original);
    }
    auto baseIce = source;
    baseIce.plants[0].data = {};
    baseIce.plants[0].data.instanceToken = 0x10001u;
    baseIce.plants[0].data.kind = 10;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,InitializeWireDamageFixture41(baseIce.plants[0].data),result);
    baseIce.plants[0].data.sourceAttribute41={true,1.5f,-1,0,false,0};
    CHECK(ValidateNativeSnapshotFrame(baseIce, eligible));
    baseIce.plants[0].data.firstParent = 0;
    CHECK(!ValidateNativeSnapshotFrame(baseIce, eligible));

    // Protocol53 native projectile record is35bytes: motion stays byte28; velocity
    // and age are host fields, not replicated fields. The codec body is opaque
    // here; Board's Fusion preflight checks the same phase against this motion.
    NetBuffer splitWire;
    for (uint16_t kind : {uint16_t(0), uint16_t(1), uint16_t(10)})
        for (uint8_t phase = 0; phase <= 2; ++phase)
        {
            auto frame = source;
            frame.projectiles[0].data = {};
            auto& data = frame.projectiles[0].data;
            data.kind = kind; data.damage = kind == 1 ? 60 : 20; data.specialType = phase;
            const auto motion = phase == 1 ? MOTION_BACKWARDS : MOTION_STRAIGHT;
            NetBuffer record;
            record.WriteU16(frame.projectiles[0].id); record.WriteU8(PROJECTILE_PEA); record.WriteU8(2);
            record.WriteF32(200); record.WriteF32(250); record.WriteF32(0); record.WriteF32(280);
            record.WriteI32(10000); record.WriteF32(0);
            record.WriteU8(static_cast<uint8_t>(motion)); record.WriteU8(0); record.WriteU8(0);record.WriteF32(0);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,record.Size()>=29&&(record.Size() == 35 && record.mData[28] == motion),result);
            const auto originalRecord = record.mData;
            CHECK(ValidateNativeSnapshotFrame(frame, eligible) && EncodeNativeSnapshot(frame, eligible, record));
            NativeSnapshotFrame restored; NetBuffer restoredRecord;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(record, eligible, 19, restored, restoredRecord),result);
            CHECK(restored.projectiles.size() == 1 && restored.projectiles[0].id == frame.projectiles[0].id &&
                restored.projectiles[0].data.kind == kind && restored.projectiles[0].data.damage == data.damage &&
                restored.projectiles[0].data.specialType == phase && !restored.projectiles[0].data.sunOnHit);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,restoredRecord.Size()>=29&&(restoredRecord.mData == originalRecord && FusionSplitProjectilePhaseValid(kind, phase,
                static_cast<ProjectileMotion>(restoredRecord.mData[28]))),result);
            CHECK(!FusionSplitProjectilePhaseValid(kind, phase, phase == 1 ? MOTION_STRAIGHT : MOTION_BACKWARDS));
            if (kind == 10 && phase == 2) { splitWire = record; splitWire.mReadPos = 0; }
        }
    for (int variant = 0; variant < 6; ++variant)
    {
        auto frame = source;
        auto& data = frame.projectiles[0].data;
        data = {}; data.kind = 10; data.damage = 20; data.specialType = 1;
        if (variant == 0) data.specialType = 3;
        if (variant == 1) { data.kind = 8; data.damage = 100; }
        if (variant == 2) data.kind = 9;
        if (variant == 3) data.kind = 2;
        if (variant == 4) data.damage = 60;
        if (variant == 5) data.sunOnHit = 5;
        NetBuffer previous; previous.mData = original;
        CHECK(!EncodeNativeSnapshot(frame, eligible, previous));
        CHECK(previous.mData == original && previous.mReadPos == 0);
    }
    // Invalid metadata still rejects if an altered native payload has a valid
    // checksum; no input read position or pre-existing output may be consumed.
    size_t projectileMetadata=0;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireProjectile41(splitWire,source.projectiles[0].id,projectileMetadata),result);
    CHECK(projectileMetadata+12 < splitWire.Size() && splitWire.mData[projectileMetadata+12] == 2);
    for (int variant = 0; variant < 6; ++variant)
    {
        NetBuffer bad = splitWire;
        if (variant == 0) bad.mData[projectileMetadata+12] = 3;
        if (variant >= 1 && variant <= 3)
        {
            bad.mData[projectileMetadata+2] = variant == 1 ? 8 : variant == 2 ? 9 : 2;
            if (variant == 1) bad.mData[projectileMetadata+4] = 100;
        }
        if (variant == 4) bad.mData[projectileMetadata+4] = 60;
        if (variant == 5) bad.mData[projectileMetadata+8] = 5;
        const size_t metadataBytes = SnapshotMeta32(bad);
        const size_t payload = headerBytes + metadataBytes;
        bad.mData[payload] ^= 0x80;
        const auto hash = LawnNet::NetFnv1a32(bad.Data()+kNativeFusionSnapshotHeaderBytes,bad.Size()-kNativeFusionSnapshotHeaderBytes);
        for (int byte = 0; byte < 4; ++byte) bad.mData[20+byte] = static_cast<uint8_t>(hash >> (byte*8));
        CHECK(!DecodeNativeSnapshot(bad, eligible, 19, preservedFrame, preservedBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preservedBody.Size()>=1&&(bad.mReadPos == 0 && preservedFrame.epoch == 777 && preservedBody.Size() == 1 && preservedBody.mData[0] == 0x99),result);
    }

    // Yellow hot state does not change sourcekind0. A retired/moved Torch is
    // an opaque identity, so no matching live Plant record is required here.
    NetBuffer hotWire;
    for (uint8_t phase = 0; phase <= 2; ++phase)
        for (bool stamped : {false, true})
        {
            auto hot = source;
            auto& data = hot.projectiles[0].data;
            data = {}; data.kind = 0; data.damage = 40; data.fireState = 1; data.specialType = phase;
            data.lastTorchId = stamped ? 65000 : 0;
            data.lastTorchToken = stamped ? 0xf1234567u : 0;
            const auto motion = phase == 1 ? MOTION_BACKWARDS : MOTION_STRAIGHT;
            NetBuffer record;
            record.WriteU16(hot.projectiles[0].id); record.WriteU8(PROJECTILE_FIREBALL); record.WriteU8(2);
            record.WriteF32(200); record.WriteF32(250); record.WriteF32(0); record.WriteF32(280);
            record.WriteI32(10000); record.WriteF32(0);
            record.WriteU8(static_cast<uint8_t>(motion)); record.WriteU8(0); record.WriteU8(0);record.WriteF32(0);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,record.Size()>=29&&(record.Size() == 35 && record.mData[2] == PROJECTILE_FIREBALL && record.mData[28] == motion),result);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,record.Size()>=3&&(FusionFireProjectileMetadataValid(data.kind, data.damage, data.sunOnHit, data.fireState,
                data.lastTorchId, data.lastTorchToken, static_cast<ProjectileType>(record.mData[2]))),result);
            CHECK(!FusionFireProjectileMetadataValid(data.kind, data.damage, data.sunOnHit, data.fireState,
                data.lastTorchId, data.lastTorchToken, PROJECTILE_PEA));
            CHECK(ValidateNativeSnapshotFrame(hot, eligible));
            const auto originalRecord = record.mData;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(hot, eligible, record),result);
            NativeSnapshotFrame restored; NetBuffer restoredBody;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(record, eligible, 19, restored, restoredBody),result);
            CHECK(restored.projectiles.size() == 1 && restored.projectiles[0].data.kind == 0 &&
                restored.projectiles[0].data.damage == 40 && restored.projectiles[0].data.fireState == 1 &&
                restored.projectiles[0].data.specialType == phase && restored.projectiles[0].data.lastTorchId == data.lastTorchId &&
                restored.projectiles[0].data.lastTorchToken == data.lastTorchToken && restoredBody.mData == originalRecord);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,restoredBody.Size()>=29&&(FusionSplitProjectilePhaseValid(0, phase, static_cast<ProjectileMotion>(restoredBody.mData[28]))),result);
            hotWire = record; hotWire.mReadPos = 0;
        }
    // ThreeTorch small is a kind0 hot marker, distinct from colorfulPuff13's
    // palette. Heating and IceTorch replacement preserve the native way/motion
    // and the opaque lastTorch generation, including the Rage way15.
    for(uint8_t phase : {kFusionThreeUpper,kFusionThreeLower,uint8_t(15)})
        for(uint16_t kind : {uint16_t(15),uint16_t(97)})
        {
            auto coldShot=source;auto& shot=coldShot.projectiles[0].data;
            shot={};shot.kind=kind;shot.specialType=phase;shot.lastTorchId=65000;shot.lastTorchToken=0xf1234567u;
            const auto motion=phase==15?MOTION_STAR:MOTION_THREEPEATER;
            CHECK(NativeProjectileMetadataMotion(shot)==motion && NativeProjectileMetadataType(shot)==PROJECTILE_PEA);
            CHECK(NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion));
            NetBuffer encoded;encoded.mData=original;
            const bool encodedOk=EncodeNativeSnapshot(coldShot,eligible,encoded);CHECK(encodedOk);
            if(!encodedOk)continue;
            NativeSnapshotFrame copy;NetBuffer restored;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored) && copy.projectiles[0].data.kind==kind &&
                copy.projectiles[0].data.specialType==phase && copy.projectiles[0].data.lastTorchId==65000 &&
                copy.projectiles[0].data.lastTorchToken==0xf1234567u && restored.mData==original,result);
            auto forged=encoded;forged.mData[projectileMetadata+21]=1;RejectAtomically(forged);
            forged=encoded;forged.mData[projectileMetadata+14]=forged.mData[projectileMetadata+15]=0;RejectAtomically(forged);
        }
    for(uint8_t phase : {kFusionThreeUpper,kFusionThreeLower})
        for(const auto& tier : {std::pair<uint8_t,int>{1,30},{2,55},{3,70},{3,95}})
        {
            auto hot=source;auto& shot=hot.projectiles[0].data;
            shot={};shot.kind=0;shot.specialType=phase;shot.fireState=tier.first;shot.damage=tier.second;
            shot.effectVariant=1;shot.lastTorchId=65000;shot.lastTorchToken=0xf1234567u;
            CHECK(NativeProjectileMetadataValid(shot,PROJECTILE_FIREBALL,MOTION_THREEPEATER));
            NetBuffer encoded;encoded.mData=original;
            const bool encodedOk=EncodeNativeSnapshot(hot,eligible,encoded);CHECK(encodedOk);
            if(!encodedOk)continue;
            NativeSnapshotFrame copy;NetBuffer restored;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,restored) && copy.projectiles[0].data.effectVariant==1 &&
                copy.projectiles[0].data.damage==tier.second && copy.projectiles[0].data.specialType==phase && restored.mData==original,result);
            auto forged=encoded;forged.mData[projectileMetadata+21]=2;RejectAtomically(forged);
            forged=encoded;forged.mData[projectileMetadata+21]=0;
            if(tier.first==3&&tier.second==70)
            {
                // 4.1 also has a full-size 70-damage red pea; clearing the
                // small-pellet marker yields that independently legal tuple.
                RepairEnvelope32(forged);
                forged.mReadPos=0;
                NativeSnapshotFrame fullSize;NetBuffer fullSizeBody;
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(forged,eligible,19,fullSize,fullSizeBody)&&
                    fullSize.projectiles[0].data.damage==70&&fullSize.projectiles[0].data.effectVariant==0,result);
            }
            else RejectAtomically(forged);
        }
    auto melted = source;
    auto& meltedData = melted.projectiles[0].data;
    meltedData = {}; meltedData.kind = 0; meltedData.lastTorchId = 65000; meltedData.lastTorchToken = 0xf1234567u;
    CHECK(ValidateNativeSnapshotFrame(melted, eligible));
    CHECK(!FusionFireProjectileMetadataValid(0, 20, 0, 0, 65000, 0xf1234567u, PROJECTILE_FIREBALL));
    NetBuffer meltedWire; meltedWire.mData = original;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(melted, eligible, meltedWire),result);
    NativeSnapshotFrame meltedDecoded; NetBuffer meltedBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(meltedWire, eligible, 19, meltedDecoded, meltedBody),result);
    CHECK(!meltedDecoded.projectiles[0].data.fireState && meltedDecoded.projectiles[0].data.damage == 20 &&
        meltedDecoded.projectiles[0].data.lastTorchId == 65000 && meltedDecoded.projectiles[0].data.lastTorchToken == 0xf1234567u);
    CHECK(hotWire.mData[projectileMetadata+13] == 1 && hotWire.mData[projectileMetadata+14] == (65000 & 255));
    // Source PuffTorch1061 now legitimately heats SplitPuff payload10 while
    // retaining its native phase and opaque Torch generation.
    auto hotPuff=source;auto& hotPuffData=hotPuff.projectiles[0].data;
    hotPuffData={};hotPuffData.kind=10;hotPuffData.damage=40;hotPuffData.fireState=1;hotPuffData.specialType=2;
    hotPuffData.lastTorchId=65000;hotPuffData.lastTorchToken=0xf1234567u;
    NetBuffer hotPuffWire;hotPuffWire.mData=original;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(hotPuff,eligible,hotPuffWire),result);
    NativeSnapshotFrame hotPuffDecoded;NetBuffer hotPuffBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(hotPuffWire,eligible,19,hotPuffDecoded,hotPuffBody) &&
        hotPuffDecoded.projectiles[0].data.kind==10 && hotPuffDecoded.projectiles[0].data.fireState==1 &&
        hotPuffDecoded.projectiles[0].data.damage==40 && hotPuffDecoded.projectiles[0].data.specialType==2 &&
        hotPuffDecoded.projectiles[0].data.lastTorchId==65000 && hotPuffDecoded.projectiles[0].data.lastTorchToken==0xf1234567u && hotPuffBody.mData==original,result);
    for (int variant = 0; variant < 10; ++variant)
    {
        NetBuffer forged = hotWire;
        auto write32 = [&](size_t offset, uint32_t value)
        {
            for (int byte = 0; byte < 4; ++byte) forged.mData[offset+byte] = static_cast<uint8_t>(value >> (byte*8));
        };
        if (variant == 0) forged.mData[projectileMetadata+13] = 2;
        if (variant == 1) { forged.mData[projectileMetadata+14] = 0; forged.mData[projectileMetadata+15] = 0; }
        if (variant == 2) write32(projectileMetadata+16, 0);
        if (variant == 3) forged.mData[projectileMetadata+2] = 1;
        if (variant == 4) forged.mData[projectileMetadata+2] = 15; // Coldkind15 cannot retain hot state1.
        if (variant == 5) write32(projectileMetadata+4, 20);
        if (variant == 6) write32(projectileMetadata+8, 5);
        if (variant == 7) forged.mData[projectileMetadata+13] = 0; // Ordinarykind0 cannot deal40.
        if (variant == 8)
        {
            forged.mData[projectileMetadata+13] = 0;
            forged.mData[projectileMetadata+2] = 1;
            write32(projectileMetadata+4, 60); // OrdinaryCherry still cannot carry a Torch stamp.
        }
        if (variant == 9) forged.mData[projectileMetadata+2] = 25; // Visualslot25 is not this sourcekind.
        const size_t metadataBytes = SnapshotMeta32(forged);
        const size_t payload = headerBytes + metadataBytes;
        forged.mData[payload+4] ^= 0x80;
        const auto hash = LawnNet::NetFnv1a32(forged.Data()+kNativeFusionSnapshotHeaderBytes,forged.Size()-kNativeFusionSnapshotHeaderBytes);
        for (int byte = 0; byte < 4; ++byte) forged.mData[20+byte] = static_cast<uint8_t>(hash >> (byte*8));
        CHECK(!DecodeNativeSnapshot(forged, eligible, 19, preservedFrame, preservedBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,preservedBody.Size()>=1&&(forged.mReadPos == 0 && preservedFrame.epoch == 777 && preservedBody.Size() == 1 && preservedBody.mData[0] == 0x99),result);
    }

    // A9-column peer must not accept or apply a10-column native world.
    NetBuffer oldGeometry = body;
    oldGeometry.mData[4] = 1; oldGeometry.mData[5] = 0;
    NativeSnapshotFrame oldFrame; oldFrame.epoch = 777;
    NetBuffer oldBody; oldBody.WriteU8(0x99);
    CHECK(!DecodeNativeSnapshot(oldGeometry, eligible, 19, oldFrame, oldBody));
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,oldBody.Size()>=1&&(oldGeometry.mReadPos == 0 && oldFrame.epoch == 777 && oldBody.Size() == 1 && oldBody.mData[0] == 0x99),result);

    // Choosing already owns real native packets. Committed describes the
    // selection phase, not whether any SeedPacket objects have been created.
    FusionSeedBank choosingBank;
    CHECK(choosingBank.Open(19, 1, eligible, 3));
    NativeSnapshotFrame choosing;
    choosing.epoch = 19; choosing.selection = choosingBank.State();
    CHECK(ValidateNativeSnapshotFrame(choosing, eligible));
    CHECK(choosingBank.Choose(19, 0, 0, false));
    choosing.selection = choosingBank.State();
    choosing.packets.push_back(source.packets[0]);
    CHECK(ValidateNativeSnapshotFrame(choosing, eligible));
    NetBuffer choosingWire; choosingWire.WriteU8(0x42);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(choosing, eligible, choosingWire),result);
    NativeSnapshotFrame choosingDecoded; NetBuffer choosingBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(choosingWire, eligible, 19, choosingDecoded, choosingBody),result);
    CHECK(!choosingDecoded.selectionCommitted && choosingDecoded.selection.phase == FusionBankPhase::Choosing && choosingDecoded.packets.size() == 1);
    choosing.selectionCommitted = true;
    CHECK(!ValidateNativeSnapshotFrame(choosing, eligible));
    auto uncommittedPlaying = source;
    uncommittedPlaying.selectionCommitted = false;
    CHECK(!ValidateNativeSnapshotFrame(uncommittedPlaying, eligible));
    NetBuffer falseCommitWire = body;
    falseCommitWire.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5] = 0;
    NativeSnapshotFrame previousCommit; previousCommit.epoch = 777;
    NetBuffer previousCommitBody; previousCommitBody.WriteU8(0x99);
    CHECK(!DecodeNativeSnapshot(falseCommitWire, eligible, 19, previousCommit, previousCommitBody));
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,previousCommitBody.Size()>=1&&(falseCommitWire.mReadPos == 0 && previousCommit.epoch == 777 && previousCommitBody.Size() == 1 && previousCommitBody.mData[0] == 0x99),result);

    // Native level setup/free cards have no source bank packet. Their shared
    // owner is legal; an unowned purchased packet or mystery origin is not.
    auto freePlant = source;
    freePlant.plants[0].data.kind = 0;
    freePlant.plants[0].data.productionTicks=0;
    freePlant.plants[0].data.firstParent = freePlant.plants[0].data.secondParent = kFusionNoPlant;
    freePlant.plants[0].data.packetId = 0;
    freePlant.plants[0].data.owner = LawnNet::NET_SHARED_OWNER;
    CHECK(ValidateNativeSnapshotFrame(freePlant, eligible));
    freePlant.plants[0].data.randomOrigin = 1;
    CHECK(!ValidateNativeSnapshotFrame(freePlant, eligible));
    freePlant.plants[0].data.randomOrigin = 0;
    freePlant.plants[0].data.packetId = source.plants[0].data.packetId;
    CHECK(!ValidateNativeSnapshotFrame(freePlant, eligible));
    freePlant.plants[0].data.packetId = 0;
    freePlant.plants[0].data.owner = 4;
    CHECK(!ValidateNativeSnapshotFrame(freePlant, eligible));

    for (size_t length = 0; length < body.Size(); ++length)
    {
        NetBuffer truncated; truncated.mData.assign(body.mData.begin(), body.mData.begin() + length);
        NativeSnapshotFrame previous; previous.epoch = 777;
        NetBuffer previousBody; previousBody.WriteU8(0x99);
        CHECK(!DecodeNativeSnapshot(truncated, eligible, 19, previous, previousBody));
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,previousBody.Size()>=1&&(truncated.mReadPos == 0 && previous.epoch == 777 && previousBody.Size() == 1 && previousBody.mData[0] == 0x99),result);
    }
    for (size_t offset : {size_t(0), size_t(4), size_t(6), size_t(7), size_t(8), size_t(12), size_t(16), size_t(20), body.Size() - 1})
    {
        NetBuffer bad = body; bad.mData[offset] ^= 0x40;
        NativeSnapshotFrame previous; previous.epoch = 777;
        NetBuffer previousBody;
        CHECK(!DecodeNativeSnapshot(bad, eligible, 19, previous, previousBody));
        CHECK(bad.mReadPos == 0 && previous.epoch == 777 && previousBody.Size() == 0);
    }
    NetBuffer wrongEpoch = body;
    CHECK(!DecodeNativeSnapshot(wrongEpoch, eligible, 20, decoded, native));
    CHECK(wrongEpoch.mReadPos == 0);
    NetBuffer trailing = body; trailing.WriteU8(0);
    CHECK(!DecodeNativeSnapshot(trailing, eligible, 19, decoded, native));
    NetBuffer badBoolean = body; badBoolean.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5] = 2;RepairEnvelope32(badBoolean);
    CHECK(!DecodeNativeSnapshot(badBoolean, eligible, 19, decoded, native));

    auto invalid = source;
    invalid.plants[0].data.kind = 1032;
    NetBuffer untouched; untouched.WriteU8(0x7a);
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,untouched.Size()>=1&&(untouched.Size() == 1 && untouched.mData[0] == 0x7a),result);
    invalid = source; invalid.plants[0].data.firstParent = 1;
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    invalid = source; invalid.plants[0].data.idleSeconds = std::numeric_limits<float>::infinity();
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    invalid = source; invalid.packets[0].data.selectionId = 1234;
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    // Source CardUI cost is a canonical mutable field (actual surcharge and
    // achievement writers); selected-card literals are a reference-only gate.
    {auto priced=source;++priced.packets[0].data.price;
        NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(priced,eligible,encoded),result);
        NativeSnapshotFrame got;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,got,opaque),result);
        CHECK(got.packets[0].data.price==priced.packets[0].data.price&&opaque.mData==original);}
    invalid = source;invalid.packets[0].data.sourceCardCostFlags41=4;
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    invalid = source; invalid.packets.push_back(invalid.packets[0]);
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    invalid = source; invalid.coins[0].data = 16;
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    invalid = source; invalid.projectiles[0].data.damage = 20;
    CHECK(!EncodeNativeSnapshot(invalid, eligible, untouched));
    NetBuffer oversized; oversized.mData.resize(kNativeFusionSnapshotMaximumDecodedBytes+1, 0x44);
    CHECK(!EncodeNativeSnapshot(source, eligible, oversized));
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,oversized.Size()>=1&&(oversized.Size() == kNativeFusionSnapshotMaximumDecodedBytes+1 && oversized.mData[0] == 0x44),result);

    // Public mystery placeholders retain only origin/ownership through Intro.
    FusionSeedBank pendingBank;
    CHECK(pendingBank.Open(25, 1, eligible, 1));
    CHECK(pendingBank.ToggleMystery(25, 0, true));
    CHECK(pendingBank.SetReady(25, 0, true)); CHECK(pendingBank.CommitIntro(25));
    NativeSnapshotFrame pending;
    pending.epoch = 25; pending.selectionCommitted = true; pending.selection = pendingBank.State();
    for (const auto& selected : pending.selection.packets)
    {
        NativePacketData data;
        data.selectionId = selected.id; data.kind = kFusionNoPlant; data.owner = selected.owner; data.randomOrigin = selected.randomOrigin;
        pending.packets.push_back({(uint16_t)(selected.id + 10), data});
    }
    CHECK(ValidateNativeSnapshotFrame(pending, eligible));
    pending.selectionCommitted = false;
    CHECK(!ValidateNativeSnapshotFrame(pending, eligible));
    pending.selectionCommitted = true;
    pending.packets[0].data.isExtra = true;
    CHECK(!ValidateNativeSnapshotFrame(pending, eligible));
    // FNS18 extends existing real actors; source kinds with several movingWays
    // retain every old tuple while their new paths carry exact metadata.
    const Batch266Payload batch268Payloads[]={
        {20,40,6,0,PROJECTILE_PEA,MOTION_HOMING},{34,20,6,0,PROJECTILE_SPIKE,MOTION_HOMING},
        {35,40,6,0,PROJECTILE_SPIKE,MOTION_HOMING},{37,20,6,0,PROJECTILE_SPIKE,MOTION_HOMING},
        {37,20,7,0,PROJECTILE_SPIKE,MOTION_STAR},{37,20,0,0,PROJECTILE_SPIKE,MOTION_STRAIGHT},
        {29,20,0,0,PROJECTILE_PEA,MOTION_STRAIGHT},{29,20,4,0,PROJECTILE_PEA,MOTION_THREEPEATER},
        {29,20,5,0,PROJECTILE_PEA,MOTION_THREEPEATER},{32,40,0,0,PROJECTILE_PEA,MOTION_STRAIGHT},
        {32,40,4,0,PROJECTILE_PEA,MOTION_THREEPEATER},{32,40,5,0,PROJECTILE_PEA,MOTION_THREEPEATER},
        {32,40,255,0,PROJECTILE_PEA,MOTION_LOBBED},{41,20,2,0,PROJECTILE_STAR,MOTION_STAR},{41,20,9,0,PROJECTILE_STAR,MOTION_STAR},
        {65,1800,14,0,PROJECTILE_COBBIG,MOTION_LOBBED},{68,3600,14,0,PROJECTILE_COBBIG,MOTION_LOBBED},
        {69,1800,14,0,PROJECTILE_COBBIG,MOTION_LOBBED},{73,200,14,0,PROJECTILE_COBBIG,MOTION_LOBBED},
        {73,200,14,1,PROJECTILE_COBBIG,MOTION_LOBBED},{83,120,14,0,PROJECTILE_COBBIG,MOTION_LOBBED},
        {83,120,14,2,PROJECTILE_COBBIG,MOTION_LOBBED},{84,1800,14,0,PROJECTILE_COBBIG,MOTION_LOBBED},
        {85,360,0,0,PROJECTILE_KERNEL,MOTION_STRAIGHT},{72,120,0,0,PROJECTILE_MELON,MOTION_LOBBED},
        {72,120,0,1,PROJECTILE_MELON,MOTION_LOBBED},{77,60,0,0,PROJECTILE_KERNEL,MOTION_LOBBED},
        {79,80,0,0,PROJECTILE_BUTTER,MOTION_LOBBED},{80,450,0,0,PROJECTILE_MELON,MOTION_LOBBED},
        {82,120,0,0,PROJECTILE_MELON,MOTION_LOBBED},{6,80,1,0,PROJECTILE_PEA,MOTION_STRAIGHT},
        {89,300,0,0,PROJECTILE_PEA,MOTION_STRAIGHT},{94,10,16,0,PROJECTILE_PEA,MOTION_HOMING},{94,10,2,0,PROJECTILE_PEA,MOTION_STAR}};
    for(const auto& spec:batch268Payloads)
    {
        auto frame=source;auto& shot=frame.projectiles[0].data;shot={};shot.kind=spec.kind;shot.damage=spec.damage;shot.specialType=spec.way;shot.effectVariant=spec.variant;
        if(spec.kind==72){
            // Actual914 star-up is status9/scale.8, not the former color variant.
            shot.effectVariant=0;shot.sourceProjectileScale41=.4f;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,CaptureWireLobberPayloadFixture41(shot,914,spec.damage),result);
            shot.sourceMelonButterP41=4;
            if(spec.variant){shot.sourceBulletStatus41=9;shot.sourceProjectileScale41*=2;}
        }
        CHECK(NativeProjectileMetadataType(shot)==spec.type&&NativeProjectileMetadataMotion(shot)==spec.motion);
        CHECK(NativeProjectileMetadataValid(shot,spec.type,spec.motion));
        CHECK(!NativeProjectileMetadataValid(shot,spec.type==PROJECTILE_PEA?PROJECTILE_SPIKE:PROJECTILE_PEA,spec.motion));
        CHECK(!NativeProjectileMetadataValid(shot,spec.type,spec.motion==MOTION_STRAIGHT?MOTION_LOBBED:MOTION_STRAIGHT));
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.projectiles.size()==1&&restored.projectiles[0].data.kind==spec.kind&&restored.projectiles[0].data.specialType==spec.way&&opaque.mData==original);
        for(int corrupt=0;corrupt<4;++corrupt)
        {
            auto forged=encoded;
            if(corrupt==0){const uint32_t raw=shot.sourceCapturedAttack41?0xffffffffu:uint32_t(spec.damage+1);
                for(unsigned byte=0;byte<4;++byte)forged.mData[firstProjectile+4+byte]=uint8_t(raw>>(8*byte));}
            if(corrupt==1)forged.mData[firstProjectile+12]=254;
            if(corrupt==2)forged.mData[firstProjectile+21]=7;
            if(corrupt==3)forged.mData[firstProjectile+22]=1;
            RejectAtomically(forged,std::source_location::current(),"batch268",corrupt);
        }
    }
    for(uint16_t kind:{uint16_t(61),uint16_t(62),uint16_t(63),uint16_t(64),uint16_t(72),uint16_t(80),uint16_t(82)})
    {
        auto frame=source;auto& shot=frame.projectiles[0].data;shot={};shot.kind=kind;shot.melonEnhanced=true;
        const auto* p=FindFusionLobberProjectileProfile(kind);CHECK(p!=nullptr);if(!p)continue;shot.damage=p->damage;
        if(kind!=80){
            if(kind==72)shot.sourceProjectileScale41=.4f;
            //914 split children preserve their parent's real sputter flag and
            // use literal child raw20/40/40/80 rather than a different caster.
            const uint16_t report=(kind>=61&&kind<=64)||kind==72?914:1142;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,CaptureWireLobberPayloadFixture41(shot,report,p->damage),result);
            if(kind==72)shot.sourceMelonButterP41=4;
        }
        CHECK(NativeProjectileMetadataValid(shot,p->nativeType,MOTION_LOBBED));NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,encoded),result);
    }
    // Free typed actors use the existing native level-factory ancestry rule;
    // actual purchase/owner/placement qualification belongs to grouped runtime.
    // Finite positive Source births. No validator-side repair and no reuse of
    // another kind's tags, HP, controller, clocks or layer state.
    const auto initializeTyped268Source41=[](NativePlantData& data) {
        switch(data.kind) {
        case 25:case 1100:case 1101:case 1102:case 1092:case 1097:case 1098:case 1099:case 935:
        case 1027:case 1028:case 1029:case 1154:case 15:case 1049:case 1050:case 1051:case 1066:case 1156:
        case 252:case 1067:case 1068:case 1069:case 1076:case 1083:case 1120:case 1122:case 1123:case 1132:
        case 1139:case 1142:case 914:case 915:case 1013:case 903:case 921:case 33:case 1177:case 1129:case 1162:
        case 941:case 952:case 996:break;
        default:return false;
        }
        if(!FusionUsesSource41Plant(data.kind)||data.sourceAttack41.policy!=SourcePlantAttack41Policy::Unbound||
            data.sourceTagsReady41||data.sourceDamage41.ready||data.sourceAttribute41.ready)return false;
        const auto* definition=FusionFindPlant(data.kind);if(!definition||!definition->hasStats)return false;
        auto next=data;
        const auto policy=data.kind==915||data.kind==1066||data.kind==941?SourcePlantAttack41Policy::PlainPlant:
            data.kind==1076||data.kind==252||data.kind==996||data.kind==914||data.kind==952?SourcePlantAttack41Policy::Shooter:SourcePlantAttack41Policy::DamageOnly;
        const bool timed=policy!=SourcePlantAttack41Policy::DamageOnly;
        if(!TryInitializeSourcePlantAttack41(policy,definition->damage,timed?definition->attackIntervalSeconds:0,
            timed?definition->attackIntervalSeconds*.5f:0,next.sourceAttack41)||
            !Source41Generated::TryGetPlantTags41(data.kind,next.sourceTags41))return false;
        next.sourceTagsReady41=true;next.sourceDamage41.ready=true;next.idleSeconds=0;next.shootSeconds=-1;
        Test::CaptureNativePlantHealthFixture41(next,definition->maxHealth,definition->maxHealth);
        if(data.kind==25||data.kind==1100||data.kind==1101||data.kind==1102)
            next.sourceAttribute41={true,data.kind==1102?.5f:0.f,-1,0,false,0};
        if(data.kind==1092||data.kind==1097||data.kind==1098||data.kind==1099)
            next.sourceAttribute41={true,6,-1,0,false,0};
        if(data.kind==1154)next.sourceAttribute41={true,10,-1,0,false,0};
        if(data.kind==1013||data.kind==903||data.kind==921)next.sourceAttribute41.ready=true;
        if(data.kind==33||data.kind==1177)next.sourceAttribute41={true,.5f,-1,0,false,0};
        if(data.kind==1083)next.sourceAttribute41={true,60,-1,0,false,0};
        if(data.kind==1076)next.sourceAttribute41={true,30,-1,0,false,0};
        if(data.kind==915)next.sourceAttribute41={true,1,-1,0,false,0};
        if(data.kind==941)next.sourceAttribute41.ready=true;
        if(data.kind==252||data.kind==996||data.kind==1076||data.kind==914||data.kind==952||data.kind==915||data.kind==1050||data.kind==1066||data.kind==941||data.kind==903||data.kind==921) {
            next.sourceAttack41.timeline.ready=true;next.sourceAttack41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
        }
        if(SourceUltimateMelon914Kind41(data.kind)) {
            next.sourceAttributeCount41=42;next.sourceAttack41.countdown=0;
            next.sourceAttack41.interval=2.f; // Actual ordinary OnCreate CabbagePotEffect, after raw factory stats.
            next.sourceAttack41.timeline.phase=FindSourceUltimateMelon914Profile41(data.kind)->phases[0];
        }
        if(data.kind==915) {
            next.sourceCannon915Layer41.timeline.ready=true;
            next.sourceCannon915Layer41.timeline.phase=SourceAttackPhase41::ShooterEmpty;next.productionTicks=100;
        }
        if(data.kind==1050||data.kind==1066||data.kind==941) {
            next.sourceKelpGrab41.timeline.ready=true;
            next.sourceKelpGrab41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
        }
        if(data.kind==1013){next.batchBagCount=4;next.pendingProductionTicks=1;}
        if(!NativePlantSourceAttack41Valid(next)||!NativePlantSourceAttribute41Valid(next))return false;
        data=std::move(next);return true;
    };
    for(uint16_t kind:{uint16_t(25),uint16_t(1100),uint16_t(1101),uint16_t(1102),uint16_t(1092),uint16_t(1097),uint16_t(1098),uint16_t(1099),uint16_t(935),uint16_t(1027),uint16_t(1028),uint16_t(1029),uint16_t(1154),
        uint16_t(15),uint16_t(1049),uint16_t(1050),uint16_t(1051),uint16_t(1066),uint16_t(1156),uint16_t(252),uint16_t(1067),uint16_t(1068),uint16_t(1069),uint16_t(1076),uint16_t(1083),
        uint16_t(1120),uint16_t(1122),uint16_t(1123),uint16_t(1132),uint16_t(1139),uint16_t(1142),uint16_t(914),uint16_t(915),uint16_t(1013),uint16_t(903),uint16_t(921),uint16_t(33),uint16_t(1177),uint16_t(1129),uint16_t(1162)})
    {
        auto frame=source;auto& actor=frame.plants[0].data;actor={};actor.kind=kind;actor.instanceToken=0x10001;actor.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeTyped268Source41(actor),result);
        if(const auto* cannon=FindFusionCannon268Profile(kind);cannon&&cannon->manual&&kind!=915)actor.productionTicks=kind==1120?501:51;
        if(kind==1102){actor.batchMode=kEquipmentBlow;actor.shootSeconds=0;}
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.plants.size()==1&&restored.plants[0].data.kind==kind&&opaque.mData==original);
        CHECK(restored.plants[0].data.sourceSnapshotHealth41==actor.sourceSnapshotHealth41&&
            restored.plants[0].data.sourceSnapshotMaximum41==actor.sourceSnapshotMaximum41&&
            restored.plants[0].data.sourceAttack41.policy==actor.sourceAttack41.policy&&
            restored.plants[0].data.sourceAttribute41.remaining==actor.sourceAttribute41.remaining&&
            restored.plants[0].data.sourceAttack41.timeline.ready==actor.sourceAttack41.timeline.ready);
        if(!IsFusionExtras268Kind(kind))for(float speed:{.9f,1.1f}){auto edge=frame;edge.plants[0].data.animationSpeed=speed;CHECK(ValidateNativeSnapshotFrame(edge,eligible));}
        {auto bad=frame;bad.plants[0].data.animationSpeed=1.1001f;CHECK(!ValidateNativeSnapshotFrame(bad,eligible));}
        WirePlantFields41 actorFields;size_t target=0;
        const bool plantFound=FindWirePlant41(encoded,frame.plants[0].id,actorFields);
        const bool targetFound=FindWireWaterTarget41(encoded,frame.plants[0].id,target);
        if(!plantFound||!targetFound)std::printf("LOCATOR_FAIL kind=%u plant=%d target=%d\n",kind,plantFound,targetFound);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,plantFound&&targetFound,result);
        for(int invalid=0;invalid<3;++invalid)
        {
            auto rejected=frame;auto& data=rejected.plants[0].data;
            if(invalid==0)data.batchMode=255;if(invalid==1)data.batchRageTicks=255;
            if(invalid==2){data.waterTargetId=1;data.waterTargetToken=0;}
            NetBuffer preserved;preserved.mData=original;
            CHECK(!EncodeNativeSnapshot(rejected,eligible,preserved)&&preserved.mData==original&&!preserved.mReadPos);
            auto forged=encoded;if(invalid==0)forged.mData[actorFields.mode]=255;if(invalid==1)forged.mData[actorFields.rage]=255;if(invalid==2)forged.mData[target]=1;RejectAtomically(forged);}
    }
    // Source 4.1 constructor/Encode agreement, independently pinned intervals and Awake count.
    for(uint16_t kind:{uint16_t(941),uint16_t(1066),uint16_t(914),uint16_t(952),uint16_t(252),uint16_t(996),uint16_t(1076)})
    {
        auto frame=source;auto& actor=frame.plants[0].data;actor={};actor.kind=kind;
        actor.instanceToken=0x10001;actor.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeTyped268Source41(actor),result);
        const float interval=kind==941?5.f:kind==1066?3.f:kind==914||kind==952?2.f:kind==996?.5f:1.5f;
        CHECK(actor.sourceAttack41.interval==interval);
        NetBuffer encoded;encoded.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,encoded),result);
        NativeSnapshotFrame restored;NetBuffer opaque;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.plants[0].data.sourceAttack41.interval==interval&&opaque.mData==original);
        for(int invalid=0;invalid<4;++invalid)
        {
            auto rejected=frame;auto& data=rejected.plants[0].data;
            if(invalid==0)data.sourceAttack41.timeline.ready=false;
            if(invalid==1)data.batchBagCount=1;
            if(invalid==2)data.damageStage=1;
            if(invalid==3)data.productionTicks=1;
            NetBuffer preserved;preserved.mData=original;
            CHECK(!EncodeNativeSnapshot(rejected,eligible,preserved)&&preserved.mData==original&&!preserved.mReadPos);
        }
        if(kind==941||kind==1066) {
            auto rejected=frame;rejected.plants[0].data.sourceAttack41.interval=kind==941?3.f:5.f;
            CHECK(!NativePlantSourceAttack41Valid(rejected.plants[0].data));
            CHECK(!ValidateNativeSnapshotFrame(rejected,eligible));
        }
        if(kind==952){auto early=frame;early.plants[0].data.sourceAttack41.interval=3.f;
            CHECK(!ValidateNativeSnapshotFrame(early,eligible));}
        if(kind==914||kind==952)for(int count:{0,41,43}) {
            auto rejected=frame;rejected.plants[0].data.sourceAttributeCount41=count;
            CHECK(!NativePlantSourceAttribute41Valid(rejected.plants[0].data));
            CHECK(!ValidateNativeSnapshotFrame(rejected,eligible));
        }
    }
    {NativePlantData unknown;unknown.kind=0;const auto before=unknown;
        CHECK(!initializeTyped268Source41(unknown)&&unknown.sourceAttack41.policy==before.sourceAttack41.policy&&
            !unknown.sourceTagsReady41&&!unknown.sourceDamage41.ready&&!unknown.sourceSnapshotHealth41&&!unknown.sourceSnapshotMaximum41);}
    // Grap count survives duration expiry; unbounded checked source stacking is
    // represented without inventing a narrower cap or a second cold clock.
    for(const auto pair:{std::pair{0,0},std::pair{0,31},std::pair{200,1},std::pair{1200,6},std::pair{(std::numeric_limits<int>::max)(),(std::numeric_limits<int>::max)()}})
    {
        auto frame=moneyFrame;frame.zombieActions[0].data.waterGrapTicks=pair.first;frame.zombieActions[0].data.waterGrapCount=pair.second;
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.zombieActions[0].data.waterGrapTicks==pair.first&&restored.zombieActions[0].data.waterGrapCount==pair.second);
        size_t action=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireAction41(encoded,frame.zombieActions[0].id,action),result);
        for(int field=0;field<2;++field){auto forged=encoded;for(int byte=0;byte<4;++byte)forged.mData[action+(field?44:40)+byte]=255;RejectAtomically(forged);}
        if(pair.first>0){auto forged=encoded;for(int byte=0;byte<4;++byte)forged.mData[action+44+byte]=0;RejectAtomically(forged);}
    }
    {
        auto frame=source;auto& plant=frame.plants[0].data;plant={};plant.kind=15;plant.instanceToken=0x10001;plant.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeTyped268Source41(plant),result);
        plant.batchMode=1;plant.productionTicks=20;plant.waterTargetId=555;plant.waterTargetToken=0x10003;frame.zombieIdentities={{555,0x10003}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok)
        {
            WirePlantFields41 actorFields;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(encoded,frame.plants[0].id,actorFields),result);
            size_t target=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireWaterTarget41(encoded,frame.plants[0].id,target),result);
            CHECK(encoded.mData[target]==43&&encoded.mData[target+1]==2&&encoded.mData[target+2]==3);
            for(int invalid=0;invalid<4;++invalid){auto forged=encoded;
                if(invalid==0)for(unsigned byte=0;byte<4;++byte)forged.mData[target+2+byte]=0;
                if(invalid==1)forged.mData[actorFields.mode]=0;
                if(invalid==2)for(unsigned byte=0;byte<4;++byte)forged.mData[actorFields.production+byte]=255;
                if(invalid==3)forged.mData[target+2]^=1;
                RejectAtomically(forged);}
            auto duplicate=frame;auto copy=duplicate.plants[0];copy.id=22;copy.data.instanceToken=0x10002;duplicate.plants.push_back(copy);CHECK(!ValidateNativeSnapshotFrame(duplicate,eligible));
            copy.data={};copy.data.kind=1050;copy.data.instanceToken=0x10002;copy.data.owner=LawnNet::NET_SHARED_OWNER;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeTyped268Source41(copy.data),result);
            copy.data.batchMode=20;copy.data.waterTargetId=555;copy.data.waterTargetToken=0x10003;
            copy.data.sourceAttack41.timeline.shootQueued=true;copy.data.sourceKelpGrab41.timeline.shootQueued=true;
            duplicate.plants.back()=copy;CHECK(ValidateNativeSnapshotFrame(duplicate,eligible));
            auto missing=frame;missing.zombieIdentities.clear();CHECK(!ValidateNativeSnapshotFrame(missing,eligible));
        }
    }
    {
        auto frame=source;auto& plant=frame.plants[0].data;plant={};plant.kind=25;plant.instanceToken=0x10001;plant.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeTyped268Source41(plant),result);
        NativeEquipmentData item;item.type=FusionEquipmentType::Bucket;item.factoryType=FusionEquipmentType::Door;
        item.phase=NativeEquipmentPhase::Attached;item.instanceToken=0x10007;item.sourcePlantId=21;item.sourcePlantToken=plant.instanceToken;
        item.anchorX=200;item.anchorY=250;item.gravity=9.8f;item.disappear=false;item.attachmentBasis={2,1,-1,.5f};
        NativeEquipmentPlantState magnet;magnet.targetItemId=501;magnet.targetItemToken=item.instanceToken;magnet.lastCapturedType=FusionEquipmentType::Door;
        frame.equipmentCoins={{501,item}};frame.equipmentPlants={{21,magnet}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok)
        {
            NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
            CHECK(restored.equipmentCoins.size()==1&&restored.equipmentPlants.size()==1&&restored.equipmentCoins[0].data.type==FusionEquipmentType::Bucket&&
                restored.equipmentCoins[0].data.factoryType==FusionEquipmentType::Door&&restored.equipmentCoins[0].data.attachmentBasis==item.attachmentBasis&&opaque.mData==original);
            NetBuffer itemPrefix;itemPrefix.WriteU16(501);itemPrefix.WriteU8(uint8_t(item.type));itemPrefix.WriteU8(uint8_t(item.factoryType));
            itemPrefix.WriteU8(uint8_t(item.phase));itemPrefix.WriteU32(item.instanceToken);itemPrefix.WriteU16(item.sourcePlantId);itemPrefix.WriteU32(item.sourcePlantToken);
            NetBuffer plantPrefix;plantPrefix.WriteU16(21);plantPrefix.WriteU32(magnet.seaCallbacks);plantPrefix.WriteU16(magnet.componentSize);
            plantPrefix.WriteU16(magnet.targetItemId);plantPrefix.WriteU32(magnet.targetItemToken);plantPrefix.WriteU8(uint8_t(magnet.lastCapturedType));
            size_t firstEquipment=0,firstEquipmentPlant=0;
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,itemPrefix,firstEquipment)&&FindWirePrefix41(encoded,plantPrefix,firstEquipmentPlant),result);
            CHECK(encoded.mData[firstEquipment]==245&&encoded.mData[firstEquipment+2]==0&&encoded.mData[firstEquipment+3]==10&&
                encoded.mData[firstEquipment+4]==3&&encoded.mData[firstEquipment+48]==0&&encoded.mData[firstEquipment+50]==0&&encoded.mData[firstEquipmentPlant+8]==245);
            for(int invalid=0;invalid<19;++invalid)
            {
                auto forged=encoded;auto write=[&](size_t offset,uint32_t value){for(int byte=0;byte<4;++byte)forged.mData[offset+byte]=uint8_t(value>>(byte*8));};
                if(invalid==0)forged.mData[firstEquipment+2]=255;
                if(invalid==1)forged.mData[firstEquipment+3]=255;
                if(invalid==2)forged.mData[firstEquipment+4]=255;
                if(invalid==3)write(firstEquipment+5,0);
                if(invalid==4)forged.mData[firstEquipment+9]=forged.mData[firstEquipment+10]=0;
                if(invalid==5)write(firstEquipment+11,0);
                if(invalid==6)forged.mData[firstEquipment+15]=0;
                if(invalid==7)write(firstEquipment+16,0x7fc00000);
                if(invalid==8)write(firstEquipment+40,0);
                if(invalid==9)write(firstEquipment+44,0xffffffff);
                if(invalid==10)forged.mData[firstEquipment+48]=2;
                if(invalid==11)forged.mData[firstEquipment+49]=255;
                if(invalid==12)write(firstEquipment+51,0x7fc00000);
                if(invalid==13)for(int m=0;m<4;++m)write(firstEquipment+51+m*4,0);
                if(invalid==14)write(firstEquipment+11,0x10002);
                if(invalid==15)write(firstEquipmentPlant+10,0x10008);
                if(invalid==16)forged.mData[firstEquipmentPlant+16]=2;
                if(invalid==17)forged.mData[firstEquipmentPlant+17]=0; // Only1154 owns pending RNG draw.
                if(invalid==18)forged.mData[firstEquipment+50]=2; // Noncanonical weapon Bool.
                RejectAtomically(forged,std::source_location::current(),"equipment",invalid);
            }
            for(int invalid=0;invalid<5;++invalid)
            {
                auto bad=frame;
                if(invalid==0)bad.coins.push_back({501,{25,false}});
                if(invalid==1){auto copy=bad.equipmentCoins[0];copy.id=502;copy.data.instanceToken=0x10008;bad.equipmentCoins.push_back(copy);}
                if(invalid==2)bad.equipmentPlants[0].id=22;
                if(invalid==3)bad.equipmentCoins[0].data.sourcePlantToken=0x10002;
                if(invalid==4)bad.equipmentCoins[0].data.factoryType=FusionEquipmentType::Helmet;
                NetBuffer untouched;untouched.mData=original;CHECK(!EncodeNativeSnapshot(bad,eligible,untouched)&&untouched.mData==original);
            }
        }
        for(int type=0;type<=10;++type)for(auto phase:{NativeEquipmentPhase::Falling,NativeEquipmentPhase::World,NativeEquipmentPhase::Cursor})
        {
            auto world=source;NativeEquipmentData v;v.type=v.factoryType=static_cast<FusionEquipmentType>(type);v.phase=phase;v.instanceToken=0x10007;
            v.gravity=9.8f;v.claimSlot=phase==NativeEquipmentPhase::Cursor?0:255;world.equipmentCoins={{501,v}};
            NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(world,eligible,encoded);CHECK(ok);if(!ok)continue;
            NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);CHECK(restored.equipmentCoins[0].data.type==v.type&&opaque.mData==original);
            if(phase==NativeEquipmentPhase::Cursor)
            {auto duplicate=world;auto copy=duplicate.equipmentCoins[0];copy.id=502;copy.data.instanceToken=0x10008;duplicate.equipmentCoins.push_back(copy);CHECK(!ValidateNativeSnapshotFrame(duplicate,eligible));}
        }
    }
    {
        auto frame=source;frame.zombieIdentities={{555,0x10003}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok)
        {
            NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
            CHECK(restored.zombieIdentities.size()==1&&restored.zombieIdentities[0].id==555&&restored.zombieIdentities[0].data==0x10003&&opaque.mData==original);
            const size_t end=kNativeFusionSnapshotHeaderBytes+(SnapshotMeta32(encoded)),first=end-empty269FamilyCountBytes-6;
            for(int invalid=0;invalid<2;++invalid){auto forged=encoded;if(invalid==0)forged.mData[first]=forged.mData[first+1]=0;else for(int byte=0;byte<4;++byte)forged.mData[first+2+byte]=0;RejectAtomically(forged);}
        }
        for(int invalid=0;invalid<3;++invalid)
        {auto bad=frame;if(invalid==0)bad.zombieIdentities.push_back({556,0x10003});if(invalid==1)bad.zombieIdentities.push_back({555,0x10004});if(invalid==2)bad.zombieIdentities[0].data=0;CHECK(!ValidateNativeSnapshotFrame(bad,eligible));}
        frame.zombieIdentities.clear();for(int i=1;i<=1024;++i)frame.zombieIdentities.push_back({uint16_t(i),uint32_t(0x10000+i)});
        NetBuffer maximum;maximum.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,maximum),result);
        frame.zombieIdentities.push_back({1025,0x10401});CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
    }
    for(uint16_t kind:{uint16_t(915),uint16_t(1139),uint16_t(1129)})
    {
        auto frame=source;auto& actor=frame.plants[0].data;actor={};actor.kind=kind;actor.instanceToken=0x10001;actor.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,InitializeWireDamageFixture41(actor),result);
        if(kind==915){
            // Genuine Cannon915 ready graph/attribute state, not the former
            // second integer cooldown mirror in pendingProductionTicks.
            actor.sourceAttack41.policy=SourcePlantAttack41Policy::PlainPlant;
            actor.sourceAttack41.interval=35;actor.sourceAttack41.countdown=7;
            actor.sourceAttack41.timeline.ready=true;actor.sourceAttack41.timeline.phase=SourceAttackPhase41::GatlingShoot2;
            actor.sourceCannon915Layer41.timeline.ready=true;actor.sourceCannon915Layer41.timeline.phase=SourceAttackPhase41::ShooterEmpty;
            actor.sourceAttribute41={true,0,-1,0,false,0};actor.batchMode=2;
        }
        if(kind==1139){actor.batchMode=1;actor.batchRageTicks=201;actor.shootSeconds=0;}
        if(kind==1129){actor.batchMode=2;actor.damageStage=2;}
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.plants[0].data.kind==kind&&restored.plants[0].data.batchMode==actor.batchMode&&restored.plants[0].data.pendingProductionTicks==actor.pendingProductionTicks);
        auto forged=encoded;WirePlantFields41 fields;
        if(kind==915){size_t pending=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireScalar41(encoded,4,[](NativeSnapshotFrame& f){f.plants[0].data.productionTicks=1;return true;},pending),result);
            for(unsigned byte=0;byte<4;++byte)forged.mData[pending+byte]=uint8_t(uint32_t(3501)>>(8*byte));}
        else{
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(encoded,frame.plants[0].id,fields),result);
            if(kind==1139)forged.mData[fields.production]=1;
            if(kind==1129)forged.mData[fields.mode]=3;
        }
        RejectAtomically(forged);
    }
    // Protocol57 keeps native clock fields exact across the old U16 lifetime
    // boundary. These predicates are also used by real Board raw preflight.
    {
        NativeEquipmentData d;d.phaseStartAge=0;
        for(const auto sample:{std::pair{0,0},std::pair{31,30},std::pair{65535,65535},std::pair{65536,65536},std::pair{(std::numeric_limits<int>::max)(),(std::numeric_limits<int>::max)()}})
        {
            const uint16_t prefix=uint16_t((std::min)(65535,sample.second));
            CHECK(NativeEquipmentRawClockValid(d,sample.first,sample.second,prefix));
            NetBuffer coin;coin.WriteU16(501);coin.WriteU8(COIN_NONE);coin.WriteU8(COIN_MOTION_COIN);coin.WriteF32(200);coin.WriteF32(250);
            coin.WriteI32(10000);coin.WriteU16(4096);coin.WriteU16(0);coin.WriteU8(0);coin.WriteU8(255);coin.WriteU8(0);coin.WriteU16(prefix);
            for(int i=0;i<5;++i)coin.WriteU8(255);coin.WriteI32(sample.first);coin.WriteI32(sample.second);coin.WriteU8(0); // Actual mTimesDropped.
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,coin.Size()>=25&&(coin.Size()==39&&coin.mData[2]==COIN_NONE&&coin.mData[23]==uint8_t(prefix)),result);
            coin.mReadPos=30;const int age=coin.ReadI32Or(),life=coin.ReadI32Or();uint8_t uses=255;CHECK(coin.ReadU8(&uses)&&!uses&&age==sample.first&&life==sample.second&&NativeEquipmentRawClockValid(d,age,life,prefix));
            CHECK(!NativeEquipmentRawClockValid(d,sample.first,sample.second,uint16_t(prefix^1)));
        }
        CHECK(!NativeEquipmentRawClockValid(d,-1,0,0)&&!NativeEquipmentRawClockValid(d,0,-1,0)&&!NativeEquipmentRawClockValid(d,1,2,2));
        d.phaseStartAge=2;CHECK(!NativeEquipmentRawClockValid(d,1,0,0));d.phaseStartAge=-1;CHECK(!NativeEquipmentRawClockValid(d,1,0,0));
    }
    for(uint16_t kind:{uint16_t(65),uint16_t(68),uint16_t(69),uint16_t(73),uint16_t(83),uint16_t(84)})
    {
        NativeProjectileData d;d.kind=kind;d.specialType=14;
        for(float rotation:{kFusionCannon268UpRotation,kFusionCannon268DownRotation})
        {
            CHECK(NativeProjectileRawRotationValid(d,PROJECTILE_COBBIG,MOTION_LOBBED,rotation,0));
            CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_KERNEL,MOTION_LOBBED,rotation,0));
            CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_COBBIG,MOTION_STRAIGHT,rotation,0));
            CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_COBBIG,MOTION_LOBBED,rotation,1));
        }
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_COBBIG,MOTION_LOBBED,0,0));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_COBBIG,MOTION_LOBBED,(std::numeric_limits<float>::quiet_NaN)(),0));
    }
    for(uint8_t way:{uint8_t(16),uint8_t(2)})
    {
        NativeProjectileData d;d.kind=94;d.specialType=way;const auto motion=way==16?MOTION_HOMING:MOTION_STAR;
        for(float phase:{-6.283186f,0.f,6.283186f})CHECK(NativeProjectileRawRotationValid(d,PROJECTILE_PEA,motion,.5f,phase));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_PEA,motion,.5f,6.2832f));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_PEA,motion,.5f,(std::numeric_limits<float>::infinity)()));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_SPIKE,motion,.5f,0));
    }
    // Shared ground-terrain admission must keep real Pool/Fog lanes hittable,
    // while a stray Day swimmer or an out-of-lawn row remains inadmissible.
    for(uint8_t background:{uint8_t(BACKGROUND_1_DAY),uint8_t(BACKGROUND_3_POOL),uint8_t(BACKGROUND_4_FOG)})
        for(int row=-1;row<=6;++row)
        {
            const bool valid=row>=0&&row<NativeFusionRowsForBackground(background);
            CHECK(NativeFusionGroundTerrainAllowed(background,row,false)==valid);
            CHECK(NativeFusionGroundTerrainAllowed(background,row,true)==
                (background!=BACKGROUND_1_DAY&&(row==2||row==3)));
        }
    CHECK(!NativeFusionGroundTerrainAllowed(255,2,false));
    CHECK(!NativeFusionGroundTerrainAllowed(255,2,true));
    // Source41 root ray and independently integrated child angle share the
    // canonical raw record. A late join never reconstructs it from local age.
    for(uint8_t way:{uint8_t(2),uint8_t(9)})
    {
        NativeProjectileData d;d.kind=41;d.damage=20;d.specialType=way;
        for(float angle:{0.f,1.5707964f,6.283186f})
            CHECK(NativeProjectileRawRotationValid(d,PROJECTILE_STAR,MOTION_STAR,.5f,angle));
        for(float angle:{-.00001f,6.2832f,(std::numeric_limits<float>::quiet_NaN)(),(std::numeric_limits<float>::infinity)()})
            CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,MOTION_STAR,.5f,angle));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_PEA,MOTION_STAR,.5f,0));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,MOTION_STRAIGHT,.5f,0));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,MOTION_STAR,(std::numeric_limits<float>::quiet_NaN)(),0));
        auto bad=d;bad.damage=21;CHECK(!NativeProjectileRawRotationValid(bad,PROJECTILE_STAR,MOTION_STAR,.5f,0));
        bad=d;bad.specialType=0;CHECK(!NativeProjectileRawRotationValid(bad,PROJECTILE_STAR,MOTION_STAR,.5f,0));
        bad=d;bad.isZombieBullet=true;CHECK(!NativeProjectileRawRotationValid(bad,PROJECTILE_STAR,MOTION_STAR,.5f,0));
        bad=d;bad.effectVariant=1;CHECK(!NativeProjectileRawRotationValid(bad,PROJECTILE_STAR,MOTION_STAR,.5f,0));
    }
    for(uint8_t way:{uint8_t(2),uint8_t(9),uint8_t(6)})
    {
        NativeProjectileData d;d.kind=42;d.damage=20;d.specialType=way;
        const auto motion=way==6?MOTION_HOMING:MOTION_STAR;
        CHECK(NativeProjectileRawRotationValid(d,PROJECTILE_STAR,motion,.5f,0));
        CHECK(NativeProjectileRawRotationValid(d,PROJECTILE_STAR,motion,.5f,6.283186f));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,motion,.5f,-.01f));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,motion,.5f,6.2832f));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,motion,.5f,(std::numeric_limits<float>::quiet_NaN)()));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_PEA,motion,.5f,0));
        CHECK(!NativeProjectileRawRotationValid(d,PROJECTILE_STAR,MOTION_STRAIGHT,.5f,0));
    }
    {NativeProjectileData d;d.kind=85;CHECK(NativeProjectileRawRotationValid(d,PROJECTILE_KERNEL,MOTION_STRAIGHT,0,0));}
    // Source null-target coroutine keeps its natural grab/sink clocks. Only
    // the complete nullable reference detaches; mixed pairs remain malformed.
    for(uint8_t mode:{uint8_t(1),uint8_t(2)})
    {
        auto frame=source;auto& actor=frame.plants[0].data;actor={};actor.kind=15;actor.instanceToken=0x10001;actor.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,initializeTyped268Source41(actor),result);
        actor.batchMode=mode;actor.productionTicks=mode==1?20:0;actor.pendingProductionTicks=mode==2?25:0;
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.plants[0].data.batchMode==mode&&!restored.plants[0].data.waterTargetId&&!restored.plants[0].data.waterTargetToken);
        size_t target=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireWaterTarget41(encoded,frame.plants[0].id,target),result);
        auto mixed=encoded;mixed.mData[target]=1;RejectAtomically(mixed);
    }
    {
        // SetParent(Board,true) retains its current world basis after Drop.
        auto frame=source;NativeEquipmentData dropped;dropped.type=dropped.factoryType=FusionEquipmentType::Bucket;
        dropped.phase=NativeEquipmentPhase::World;dropped.instanceToken=0x10009;dropped.gravity=9.8f;dropped.attachmentBasis={2,1,-1,.5f};frame.equipmentCoins={{501,dropped}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok){NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);CHECK(restored.equipmentCoins[0].data.attachmentBasis==dropped.attachmentBasis&&!restored.equipmentCoins[0].data.sourcePlantId);}
    }
    // FNS21 cards bind a real Coin identity, with canonical serialized Bools
    // and one authenticated cursor lease shared with equipment/glove tools.
    {
        NativeDroppedCard269Data card;card.kind=0;card.instanceToken=0x20001;card.heldSlot=1;card.landed=true;
        auto frame=source;frame.droppedCards269={{501,card}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok)
        {
            NativeSnapshotFrame decoded;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,decoded,opaque),result);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,decoded.droppedCards269.size()==1&&decoded.droppedCards269[0].id==501&&decoded.droppedCards269[0].data.instanceToken==card.instanceToken&&decoded.droppedCards269[0].data.heldSlot==1&&decoded.droppedCards269[0].data.landed&&!decoded.droppedCards269[0].data.flashing&&opaque.mData==original,result);
            NetBuffer prefix;prefix.WriteU16(501);prefix.WriteU16(card.kind);prefix.WriteI32(card.cost);prefix.WriteU32(card.instanceToken);
            prefix.WriteU8(card.heldSlot);prefix.WriteU8(card.landed);prefix.WriteU8(card.flashing);
            size_t firstCard=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,prefix,firstCard),result);
            CHECK(encoded.mData[firstCard]==(501&255)&&encoded.mData[firstCard+12]==1&&encoded.mData[firstCard+13]==1&&encoded.mData[firstCard+14]==0);
            for(size_t flag:{firstCard+13,firstCard+14})for(uint8_t invalid:{uint8_t(2),uint8_t(255)})
            {auto forged=encoded;forged.mData[flag]=invalid;RejectAtomically(forged);}
        }
        for(int invalid=0;invalid<5;++invalid)
        {
            auto bad=frame;
            if(invalid==0)bad.droppedCards269[0].data.landed=false;
            if(invalid==1)bad.droppedCards269[0].data.heldSlot=2; // Inactive slot.
            if(invalid==2){auto duplicate=bad.droppedCards269[0];duplicate.id=502;bad.droppedCards269.push_back(duplicate);} // Duplicate token and lease.
            if(invalid==3){auto duplicate=bad.droppedCards269[0];duplicate.id=502;++duplicate.data.instanceToken;bad.droppedCards269.push_back(duplicate);} // Distinct Coin, same cursor.
            if(invalid==4)bad.coins.push_back({501,{5,false}}); // One raw Coin cannot be both card and sun.
            CHECK(!ValidateNativeSnapshotFrame(bad,eligible));
        }
        auto gloveOnly=source;gloveOnly.gloveHolds[1]={gloveOnly.plants[0].id,gloveOnly.plants[0].data.instanceToken};
        CHECK(ValidateNativeSnapshotFrame(gloveOnly,eligible));gloveOnly.droppedCards269=frame.droppedCards269;CHECK(!ValidateNativeSnapshotFrame(gloveOnly,eligible));
        auto equipmentOnly=source;NativeEquipmentData held;held.type=held.factoryType=FusionEquipmentType::Bucket;held.gravity=9.8f;held.instanceToken=0x20003;held.phase=NativeEquipmentPhase::Cursor;held.claimSlot=1;
        equipmentOnly.equipmentCoins={{503,held}};CHECK(ValidateNativeSnapshotFrame(equipmentOnly,eligible));
        equipmentOnly.droppedCards269=frame.droppedCards269;CHECK(!ValidateNativeSnapshotFrame(equipmentOnly,eligible));
        for(uint16_t kind:{uint16_t(241),uint16_t(244),uint16_t(245),uint16_t(250),uint16_t(1175),uint16_t(255),uint16_t(242),uint16_t(249),uint16_t(254),uint16_t(34),uint16_t(1174)})
        {auto available=frame;available.droppedCards269[0].data.kind=kind;CHECK(GetNativeSeedForPlant(kind)!=SEED_NONE&&ValidateNativeSnapshotFrame(available,eligible));}
        auto wheatCard=frame;wheatCard.droppedCards269[0].data.kind=253;CHECK(GetNativeSeedForPlant(253)==SEED_SUNFLOWER&&ValidateNativeSnapshotFrame(wheatCard,eligible));
        auto emperorCard=frame;emperorCard.droppedCards269[0].data.kind=900;CHECK(GetNativeSeedForPlant(900)==SEED_HYPNOSHROOM&&ValidateNativeSnapshotFrame(emperorCard,eligible));
        auto nowAvailable=frame;nowAvailable.droppedCards269[0].data.kind=938;
        CHECK(GetNativeSeedForPlant(938)!=SEED_NONE&&ValidateNativeSnapshotFrame(nowAvailable,eligible));
        auto unavailable=frame;unavailable.droppedCards269[0].data.kind=65000;
        CHECK(GetNativeSeedForPlant(65000)==SEED_NONE&&!ValidateNativeSnapshotFrame(unavailable,eligible));
        auto uses=card;uses.heldSlot=255;CHECK(NativeDroppedCard269CoinStateValid(uses,20,0,0));CHECK(!NativeDroppedCard269CoinStateValid(uses,20,1,0));
        uses.kind=6;CHECK(NativeDroppedCard269CoinStateValid(uses,20,2,0));CHECK(!NativeDroppedCard269CoinStateValid(uses,20,3,0));
    }
    // One real native Plant carries physical255 and an independent factory/art
    // identity. Signed source HP survives even though the legacy raw prefix isU16.
    for(uint16_t factory:{uint16_t(251),uint16_t(255)})for(int health:{4000,0,-25})
    {
        auto frame=source;auto& plant=frame.plants[0].data;plant={};plant.kind=FusionRollingActor269PhysicalKind(factory);plant.owner=LawnNet::NET_SHARED_OWNER;plant.instanceToken=0x10001;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,InitializeWireDamageFixture41(plant),result);
        plant.sourceAttribute41={true,plant.kind==251?1.f:0.f,-1,plant.kind==251?1.f:0.f,false,0};
        plant.animationSpeed=plant.kind==251?2.f:1.f;
        NativeRollingActor269Snapshot rolling;rolling.kind=plant.kind;rolling.factoryKind=factory;rolling.instanceToken=plant.instanceToken;rolling.bornTick=123;
        rolling.originX=100;rolling.originY=200;rolling.rootOffsetX=40;rolling.rootOffsetY=5;rolling.health=health;
        rolling.lastTick=456;rolling.directDestroy=true;rolling.touching={0x10002};rolling.damageHistory={{0x10002,600}}; // Host-only, not wire-authored.
        frame.rollingPlants269={{frame.plants[0].id,rolling}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.rollingPlants269.size()==1&&restored.rollingPlants269[0].id==frame.plants[0].id&&restored.rollingPlants269[0].data.factoryKind==factory&&restored.rollingPlants269[0].data.kind==plant.kind&&restored.rollingPlants269[0].data.health==health&&restored.rollingPlants269[0].data.instanceToken==plant.instanceToken&&opaque.mData==original);
        if(restored.rollingPlants269.size()==1)CHECK(restored.rollingPlants269[0].data.lastTick==-1&&!restored.rollingPlants269[0].data.directDestroy&&restored.rollingPlants269[0].data.touching.empty()&&restored.rollingPlants269[0].data.damageHistory.empty());
        for(int invalid=0;invalid<5;++invalid)
        {
            auto bad=frame;
            if(invalid==0)bad.rollingPlants269.clear();
            if(invalid==1)++bad.rollingPlants269[0].id;
            if(invalid==2)++bad.rollingPlants269[0].data.instanceToken;
            if(invalid==3)bad.rollingPlants269[0].data.factoryKind=253;
            if(invalid==4)bad.plants.clear();
            CHECK(!ValidateNativeSnapshotFrame(bad,eligible));
        }
        NetBuffer prefix;prefix.WriteU16(frame.plants[0].id);prefix.WriteU16(rolling.kind);prefix.WriteU16(rolling.factoryKind);prefix.WriteU32(rolling.instanceToken);prefix.WriteI32(rolling.bornTick);
        size_t firstRolling=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,prefix,firstRolling),result);
        auto forged=encoded;forged.mData[firstRolling+6]^=1;RejectAtomically(forged); // Mismatched opaque actor token.
    }
    // FNS22 Fert extends a real Coin. Its nullable target is an opaque current
    // Plant generation; cursor ownership shares the existing tool lease rules.
    {
        auto frame=source;NativeFertilize269Data item;item.instanceToken=0x70001;
        item.targetId=frame.plants[0].id;item.targetToken=frame.plants[0].data.instanceToken;
        item.phase=NativeFertilize269Phase::Using;item.phaseStartAge=10;item.anchorX=125;item.anchorY=250;
        frame.fertilizeCoins269={{541,item}};CHECK(NativeFertilize269DataValid(item));
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok)
        {
            NativeSnapshotFrame copy;NetBuffer opaque;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,copy,opaque),result);
            CHECK(copy.fertilizeCoins269.size()==1&&copy.fertilizeCoins269[0].id==541&&copy.fertilizeCoins269[0].data.instanceToken==item.instanceToken&&copy.fertilizeCoins269[0].data.targetId==item.targetId&&copy.fertilizeCoins269[0].data.targetToken==item.targetToken&&copy.fertilizeCoins269[0].data.phase==NativeFertilize269Phase::Using&&copy.fertilizeCoins269[0].data.phaseStartAge==10&&copy.fertilizeCoins269[0].data.anchorX==125&&opaque.mData==original);
            NetBuffer prefix;prefix.WriteU16(541);prefix.WriteU32(item.instanceToken);prefix.WriteU16(item.targetId);prefix.WriteU32(item.targetToken);
            size_t firstFert=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,prefix,firstFert),result);
            CHECK(encoded.mData[firstFert]==(541&255)&&encoded.mData[firstFert+12]==3&&encoded.mData[firstFert+13]==0&&encoded.mData[firstFert+14]==255);
            auto bad=encoded;bad.mData[firstFert+12]=4;RejectAtomically(bad); // Unknown phase cannot masquerade as a Bool.
        }
        auto wrongGeneration=frame;++wrongGeneration.fertilizeCoins269[0].data.targetToken;CHECK(!ValidateNativeSnapshotFrame(wrongGeneration,eligible));
        auto missingTarget=frame;++missingTarget.fertilizeCoins269[0].data.targetId;CHECK(!ValidateNativeSnapshotFrame(missingTarget,eligible));
        auto cursor=source;item.targetId=0;item.targetToken=0;item.phase=NativeFertilize269Phase::Cursor;item.heldSlot=1;item.phaseStartAge=0;
        cursor.fertilizeCoins269={{541,item}};CHECK(ValidateNativeSnapshotFrame(cursor,eligible));
        auto inactiveSlot=cursor;inactiveSlot.fertilizeCoins269[0].data.heldSlot=2;CHECK(!ValidateNativeSnapshotFrame(inactiveSlot,eligible));
        auto gloveOnly=source;gloveOnly.gloveHolds[1]={source.plants[0].id,source.plants[0].data.instanceToken};CHECK(ValidateNativeSnapshotFrame(gloveOnly,eligible));
        gloveOnly.fertilizeCoins269=cursor.fertilizeCoins269;CHECK(!ValidateNativeSnapshotFrame(gloveOnly,eligible));
    }
    {
        auto ordinary=source;NativePlantData base;base.kind=0;base.instanceToken=0x71001;LawnFusion::Test::CaptureNativePlantHealthFixture41(base);ordinary.plants[0].data=base;
        CHECK(ValidateNativeSnapshotFrame(ordinary,eligible));
        ordinary.wheatPlants269={{ordinary.plants[0].id,{true,0}}};
        CHECK(!ValidateNativeSnapshotFrame(ordinary,eligible)); // Isolate the exact pool-membership guard.
        auto maximum=source;maximum.plants.clear();
        for(unsigned i=0;i<1024;++i)
        {auto plant=source.plants[0];plant.id=uint16_t(i+1);plant.data.instanceToken=0x80000+i;maximum.plants.push_back(plant);maximum.wheatPlants269.push_back({plant.id,{true,0}});}
        CHECK(ValidateNativeSnapshotFrame(maximum,eligible));
        maximum.wheatPlants269.push_back({1025,{true,0}});CHECK(!ValidateNativeSnapshotFrame(maximum,eligible));
    }
    // FNS24 appends only the source flag/float on an existing native plant.
    // The canonical source pool is shared with production; no host lastTick.
    CHECK(FusionEve269Candidates().size()==138);
    CHECK(FusionEve269Candidate(1000)&&FusionEve269Candidate(1121)&&FusionEve269Candidate(1192));
    CHECK(!FusionEve269Candidate(253)&&!FusionEve269Candidate(1018)&&!FusionEve269Candidate(65535));
    for(float time:{0.f,30.9906139f,31.01f,32.f})
    {
        auto frame=source;frame.wheatPlants269={{frame.plants[0].id,{true,time}}};
        NetBuffer encoded;encoded.mData=original;const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
        NativeSnapshotFrame restored;NetBuffer opaque;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,opaque),result);
        CHECK(restored.wheatPlants269.size()==1&&restored.wheatPlants269[0].id==frame.plants[0].id&&
            restored.wheatPlants269[0].data.isFromWheat&&restored.wheatPlants269[0].data.wheatTime==time&&opaque.mData==original);
        NetBuffer prefix;prefix.WriteU16(frame.plants[0].id);prefix.WriteU8(1);prefix.WriteF32(time);prefix.WriteU8(0);prefix.WriteU8(0);prefix.WriteF32(-1);prefix.WriteI32(0);
        size_t record=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,prefix,record),result);const size_t count=record-2;const size_t end=kNativeFusionSnapshotHeaderBytes+SnapshotMeta32(encoded);
        CHECK(encoded.mData[count]==1&&encoded.mData[count+1]==0&&encoded.mData[record+2]==1);
        for(uint8_t badBool:{uint8_t(0),uint8_t(2),uint8_t(255)})
        {auto bad=encoded;bad.mData[record+2]=badBool;RejectAtomically(bad);}
        for(float invalidTime:{-.01f,32.01f,std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()})
        {
            auto bad=encoded;std::memcpy(bad.mData.data()+record+3,&invalidTime,4);RejectAtomically(bad);
            auto invalidFrame=frame;invalidFrame.wheatPlants269[0].data.wheatTime=invalidTime;
            NetBuffer preserved;preserved.WriteU8(0xa5);const auto bytes=preserved.mData;
            CHECK(!ValidateNativeSnapshotFrame(invalidFrame,eligible)&&!EncodeNativeSnapshot(invalidFrame,eligible,preserved)&&preserved.mData==bytes);
        }
        auto orphan=encoded;orphan.mData[record]=0xfe;orphan.mData[record+1]=0xff;RejectAtomically(orphan);
        for(int fault=0;fault<5;++fault)
        {
            auto invalid=frame;
            if(fault==0)invalid.wheatPlants269[0].data.isFromWheat=false;
            if(fault==1)invalid.wheatPlants269.push_back(invalid.wheatPlants269[0]);
            if(fault==2)invalid.plants.clear();
            if(fault==3)invalid.plants[0].data.kind=0; // Valid ordinary kind, outside exact Eve pool.
            if(fault==4)invalid.wheatPlants269.resize(1025,invalid.wheatPlants269[0]);
            NetBuffer preserved;preserved.WriteU8(0xa5);const auto bytes=preserved.mData;
            CHECK(!ValidateNativeSnapshotFrame(invalid,eligible)&&!EncodeNativeSnapshot(invalid,eligible,preserved)&&preserved.mData==bytes);
        }
        // A duplicate wire entry still has a valid framing/body checksum.
        auto duplicate=encoded;duplicate.mData.insert(duplicate.mData.begin()+end-emptyNight291CountBytes-2,encoded.mData.begin()+record,encoded.mData.begin()+record+7);
        duplicate.mData[count]=2;const size_t metadata=end-kNativeFusionSnapshotHeaderBytes+7;for(unsigned byte=0;byte<4;++byte)duplicate.mData[8+byte]=uint8_t(metadata>>(8*byte));RejectAtomically(duplicate);
        for(uint16_t badVersion:{uint16_t(23),uint16_t(24),uint16_t(25),uint16_t(26),uint16_t(27),uint16_t(28),uint16_t(29),uint16_t(30),uint16_t(31),uint16_t(kNativeFusionSnapshotVersion+1)})
        {auto bad=encoded;bad.mData[4]=uint8_t(badVersion);bad.mData[5]=0;RejectAtomically(bad);}
        auto cleared=source;NetBuffer clearWire;clearWire.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(cleared,eligible,clearWire)&&DecodeNativeSnapshot(clearWire,eligible,19,restored,opaque)&&restored.wheatPlants269.empty(),result);
    }
    // FNS26 Day state extends the SAME source/native Zombie identity. Profiles
    // being understood by the codec does not admit their runtime factories.
    const auto dayFrame=[&](uint16_t kind,unsigned variant)
    {
        auto frame=source;NativeSourceZombieData zombie;zombie.kind=kind;
        zombie.instanceToken=0x27301;zombie.health=270;
        frame.sourceZombies={{601,zombie}};frame.zombieIdentities={{601,zombie.instanceToken}};
        NativeDayZombie273State state;
        if(kind==3){state.status=variant==0?0:variant==1?2:3;state.shadowEnabled=state.status!=3;}
        if(FusionDayZombie273Doll(kind)||kind==106||kind==107)state.armorStage=uint8_t(variant);
        if(FusionDayZombie273Shooter(kind))
        {state.shootCountdown=.625f+variant*.125f;state.shootEvent=uint8_t(variant);}
        if(variant&&(FusionDayZombie273Shooter(kind)||FusionDayZombie273Doll(kind)))
        {
            auto& head=state.head;head.mPresent=true;head.mDead=variant==2;
            head.mFrameStart=123;head.mFrameCount=20;head.mAnimTime=21845.f/65535.f;
            head.mAnimRate=variant==1?1.25f:-1.25f;head.mLoopType=2;head.mLoopCount=7;
        }
        frame.dayZombies273={{601,state}};return frame;
    };
    const auto rejectDayFrame=[&](const NativeSnapshotFrame& frame)
    {
        NetBuffer preserved;preserved.mData=original;const auto before=preserved.mData;
        CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
        CHECK(!EncodeNativeSnapshot(frame,eligible,preserved)&&preserved.mData==before);
    };
    for(uint16_t kind:{uint16_t(3),uint16_t(21),uint16_t(22),uint16_t(23),uint16_t(100),uint16_t(106),uint16_t(107),uint16_t(108)})
        for(unsigned variant=0;variant<3;++variant)
        {
            auto frame=dayFrame(kind,variant);const auto& expected=frame.dayZombies273[0].data;
            CHECK(ValidateNativeSnapshotFrame(frame,eligible));
            NetBuffer encoded;encoded.mData=original;
            const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
            const size_t end=kNativeFusionSnapshotHeaderBytes+(SnapshotMeta32(encoded));
            constexpr size_t dayRecordBytes=2+13+LawnNet::NET_ZOMBIE_ANIM_WIRE_BYTES;
            NetBuffer prefix;prefix.WriteU16(601);prefix.WriteF32(expected.shootCountdown);prefix.WriteU8(expected.status);
            prefix.WriteU8(expected.armorStage);prefix.WriteU8(expected.shootEvent);prefix.WriteU8(expected.shadowEnabled);
            prefix.WriteF32(expected.sourcePoleAcceleration41);prefix.WriteU8(expected.sourceHypnoPea41);
            size_t record=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,prefix,record),result);const size_t count=record-2;
            CHECK(dayRecordBytes==26&&encoded.mData[count]==1&&encoded.mData[count+1]==0&&
                encoded.mData[record]==(601&255)&&encoded.mData[record+1]==(601>>8)&&
                encoded.mData[record+6]==expected.status&&encoded.mData[record+7]==expected.armorStage&&
                encoded.mData[record+8]==expected.shootEvent&&encoded.mData[record+9]==expected.shadowEnabled);
            NetBuffer headWire;CHECK(LawnNet::NetEncodeZombieAnimState(expected.head,headWire));
            CHECK(headWire.Size()==11&&std::equal(headWire.mData.begin(),headWire.mData.end(),encoded.mData.begin()+record+15));
            NativeSnapshotFrame restored;NetBuffer opaque;
            const bool read=DecodeNativeSnapshot(encoded,eligible,19,restored,opaque);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,read,result);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,read&&restored.dayZombies273.size()==1&&restored.sourceZombies.size()==1&&opaque.mData==original,result);
            if(read&&restored.dayZombies273.size()==1&&restored.sourceZombies.size()==1)
            {
                const auto& actual=restored.dayZombies273[0].data;const auto& a=actual.head;const auto& e=expected.head;
                CHECK(restored.dayZombies273[0].id==601&&restored.sourceZombies[0].id==601&&
                    restored.sourceZombies[0].data.kind==kind&&restored.sourceZombies[0].data.instanceToken==0x27301&&
                    actual.shootCountdown==expected.shootCountdown&&actual.status==expected.status&&
                    actual.armorStage==expected.armorStage&&actual.shootEvent==expected.shootEvent&&actual.shadowEnabled==expected.shadowEnabled);
                CHECK(a.mPresent==e.mPresent&&a.mDead==e.mDead&&a.mFrameStart==e.mFrameStart&&a.mFrameCount==e.mFrameCount&&
                    a.mAnimTime==e.mAnimTime&&a.mAnimRate==e.mAnimRate&&a.mLoopType==e.mLoopType&&a.mLoopCount==e.mLoopCount);
                CHECK(!actual.dollFalling&&actual.poleEventFrame==-1&&!actual.poleEventValid&&
                    actual.poleEvent.loop==0&&actual.poleEvent.seconds==0&&!actual.headDropPending&&!actual.headDropDamageFlags);
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,opaque)&&opaque.mData==encoded.mData,result);
            }
            // These are host event-consumption/allocation guards, never peer clocks.
            auto hostOnly=frame;auto& privateState=hostOnly.dayZombies273[0].data;
            privateState.dollFalling=true;privateState.poleEventFrame=12345;
            privateState.poleEvent={77,std::numeric_limits<float>::quiet_NaN()};privateState.poleEventValid=true;
            privateState.headDropPending=true;privateState.headDropDamageFlags=0xffffffff;
            NetBuffer privateWire;privateWire.mData=original;
            CHECK(ValidateNativeSnapshotFrame(hostOnly,eligible)&&EncodeNativeSnapshot(hostOnly,eligible,privateWire)&&privateWire.mData==encoded.mData);
        }
    for(int fault=0;fault<18;++fault)
    {
        auto bad=dayFrame(3,0);auto& state=bad.dayZombies273[0].data;
        if(fault==0)bad.sourceZombies.clear();
        if(fault==1)bad.sourceZombies[0].data.kind=0; // Known ordinary NPC cannot acquire Day state.
        if(fault==2)++bad.dayZombies273[0].id;
        if(fault==3)bad.dayZombies273[0].id=0;
        if(fault==4)bad.dayZombies273.push_back(bad.dayZombies273[0]);
        if(fault==5)bad.dayZombies273.clear(); // Known Pole3 still REQUIRES its typed state.
        if(fault==6)++bad.zombieIdentities[0].data;
        if(fault==7)state.status=1;
        if(fault==8)state.shadowEnabled=false;
        if(fault==9)state.armorStage=1;
        if(fault==10)state.shootEvent=1;
        if(fault==11)state.shootCountdown=0;
        if(fault==12){state.head.mPresent=true;state.head.mFrameCount=1;}
        if(fault==13)state.head.mFrameCount=1; // Noncanonical absent head.
        if(fault==14)state.shootCountdown=std::numeric_limits<float>::quiet_NaN();
        if(fault==15)state.shootCountdown=-.011f;
        if(fault==16)state.shootCountdown=1.601f;
        if(fault==17)bad.dayZombies273.resize(1025,bad.dayZombies273[0]);
        rejectDayFrame(bad);
    }
    // Reject actual-kind mismatches, even when BOTH source kinds are known.
    {auto bad=dayFrame(3,2);bad.sourceZombies[0].data.kind=21;rejectDayFrame(bad);}
    {auto bad=dayFrame(100,1);bad.sourceZombies[0].data.kind=106;rejectDayFrame(bad);}
    for(float countdown:{-.01f,0.f,1.5f,1.6f})
    {auto frame=dayFrame(100,1);frame.dayZombies273[0].data.shootCountdown=countdown;CHECK(ValidateNativeSnapshotFrame(frame,eligible));}
    for(int fault=0;fault<9;++fault)
    {
        auto bad=dayFrame(100,1);auto& state=bad.dayZombies273[0].data;
        if(fault==0)state.armorStage=1;
        if(fault==1)state.shootEvent=3;
        if(fault==2)state.head.mPresent=false;
        if(fault==3)state.head.mFrameCount=0;
        if(fault==4){state.head.mFrameStart=65530;state.head.mFrameCount=6;}
        if(fault==5)state.head.mAnimTime=1.01f;
        if(fault==6)state.head.mAnimRate=std::numeric_limits<float>::infinity();
        if(fault==7)state.head.mLoopType=6;
        if(fault==8)state.shadowEnabled=false;
        rejectDayFrame(bad);
    }
    // Wire faults retain a valid opaque body/checksum and must be transactional.
    {
        auto frame=dayFrame(100,1);NetBuffer encoded;encoded.mData=original;
        const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);
        if(ok)
        {
            const size_t end=kNativeFusionSnapshotHeaderBytes+SnapshotMeta32(encoded);const auto& state=frame.dayZombies273[0].data;
            NetBuffer prefix;prefix.WriteU16(frame.dayZombies273[0].id);prefix.WriteF32(state.shootCountdown);prefix.WriteU8(state.status);prefix.WriteU8(state.armorStage);
            prefix.WriteU8(state.shootEvent);prefix.WriteU8(state.shadowEnabled);prefix.WriteF32(state.sourcePoleAcceleration41);prefix.WriteU8(state.sourceHypnoPea41);
            size_t record=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePrefix41(encoded,prefix,record),result);const size_t count=record-2;
            for(int fault=0;fault<12;++fault)
            {
                auto forged=encoded;
                if(fault==0)forged.mData[record]=0; // Unknown ID in existing source vector.
                if(fault==1)forged.mData[record+6]=255; // Source ChangeStatus2 is legal; unknown status is not.
                if(fault==2)forged.mData[record+7]=3;
                if(fault==3)forged.mData[record+8]=3;
                if(fault==4)forged.mData[record+9]=2; // Noncanonical Bool.
                if(fault==5)forged.mData[record+9]=0;
                if(fault==6){float n=std::numeric_limits<float>::quiet_NaN();std::memcpy(forged.mData.data()+record+2,&n,4);}
                if(fault==7)forged.mData[record+25]=4; // Unknown head flags.
                if(fault==8)forged.mData[record+25]=0; // Absent head with stale frame/time bytes.
                if(fault==9)forged.mData[record+17]=forged.mData[record+18]=0; // Present head, empty frame span.
                if(fault==10)forged.mData[record+23]=6;
                if(fault==11){forged.mData[count]=1;forged.mData[count+1]=4;} // Count1025.
                RejectAtomically(forged);
            }
            auto duplicate=encoded;
            duplicate.mData.insert(duplicate.mData.begin()+record+26,encoded.mData.begin()+record,encoded.mData.begin()+record+26);
            duplicate.mData[count]=2;const size_t larger=end-kNativeFusionSnapshotHeaderBytes+26;
            for(unsigned byte=0;byte<4;++byte)duplicate.mData[8+byte]=uint8_t(larger>>(8*byte));RejectAtomically(duplicate);
            auto missing=encoded;missing.mData.erase(missing.mData.begin()+record,missing.mData.begin()+record+26);missing.mData[count]=0;
            const size_t smaller=end-kNativeFusionSnapshotHeaderBytes-26;for(unsigned byte=0;byte<4;++byte)missing.mData[8+byte]=uint8_t(smaller>>(8*byte));RejectAtomically(missing);
            // Truncate every head suffix while preserving the original native body.
            for(size_t retained=0;retained<11;++retained)
            {
                auto truncated=encoded;const size_t cut=record+15+retained;
                truncated.mData.erase(truncated.mData.begin()+cut,truncated.mData.begin()+record+26);
                const size_t size=cut-kNativeFusionSnapshotHeaderBytes+emptyNight291CountBytes;for(unsigned byte=0;byte<4;++byte)truncated.mData[8+byte]=uint8_t(size>>(8*byte));RejectAtomically(truncated);
            }
        }
    }
    // Day0/11 use the existing native projectile identity. Reflected friendly
    // shots may double damage; a consumed hit latch belongs only to hostile shots.
    for(uint16_t kind:{uint16_t(0),uint16_t(11)})for(uint8_t way:{uint8_t(0),uint8_t(9)})
        for(bool hostile:{false,true})for(int multiplier:{1,2})for(bool latched:{false,true})
        {
            auto frame=source;auto& shot=frame.projectiles[0].data;shot={};shot.kind=kind;
            shot.damage=(kind==0?20:80)*multiplier;shot.specialType=way;shot.isZombieBullet=hostile;shot.hitLatched=latched;
            const auto motion=way==9?MOTION_BACKWARDS:MOTION_STRAIGHT;
            const bool valid=(!hostile||multiplier==1)&&(!latched||hostile);
            CHECK(NativeDay273ProjectileMetadataValid(shot,PROJECTILE_PEA,motion)==valid);
            CHECK(NativeProjectileMetadataType(shot)==PROJECTILE_PEA&&NativeProjectileMetadataMotion(shot)==motion);
            CHECK(!NativeDay273ProjectileMetadataValid(shot,PROJECTILE_SPIKE,motion));
            CHECK(!NativeDay273ProjectileMetadataValid(shot,PROJECTILE_PEA,MOTION_LOBBED));
            if(!valid){rejectDayFrame(frame);continue;}
            CHECK(NativeProjectileMetadataValid(shot,PROJECTILE_PEA,motion));
            NetBuffer encoded;encoded.mData=original;
            const bool ok=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(ok);if(!ok)continue;
            NativeSnapshotFrame restored;NetBuffer opaque;
            const bool read=DecodeNativeSnapshot(encoded,eligible,19,restored,opaque);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,read,result);
            if(read&&restored.projectiles.size()==1)
            {
                const auto& actual=restored.projectiles[0].data;
                CHECK(restored.projectiles[0].id==frame.projectiles[0].id&&actual.kind==kind&&actual.damage==shot.damage&&
                    actual.specialType==way&&actual.isZombieBullet==hostile&&actual.hitLatched==latched&&
                    !actual.sunOnHit&&!actual.fireState&&!actual.lastTorchId&&!actual.lastTorchToken&&!actual.melonEnhanced&&
                    !actual.effectVariant&&!actual.umbrellaed&&!actual.goldAttracted&&opaque.mData==original);
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,opaque)&&opaque.mData==encoded.mData,result);
            }
            else CHECK(false);
            if(hostile&&way==9&&!latched)
            {
                for(size_t offset:{size_t(8),size_t(13),size_t(14),size_t(16),size_t(20),size_t(21),size_t(24),size_t(25)})
                {auto forged=encoded;forged.mData[firstProjectile+offset]=1;RejectAtomically(forged);}
                for(int fault=0;fault<8;++fault)
                {
                    auto bad=frame;auto& data=bad.projectiles[0].data;
                    if(fault==0)data.sunOnHit=1;if(fault==1)data.fireState=1;
                    if(fault==2)data.lastTorchId=1;if(fault==3)data.lastTorchToken=1;
                    if(fault==4)data.melonEnhanced=true;if(fault==5)data.effectVariant=1;
                    if(fault==6)data.umbrellaed=true;if(fault==7)data.goldAttracted=true;
                    CHECK(!NativeDay273ProjectileMetadataValid(data,PROJECTILE_PEA,motion));rejectDayFrame(bad);
                }
            }
        }
    // The exact Day helper must not claim another family's otherwise valid tuple.
    {NativeProjectileData foreign;foreign.kind=3;foreign.damage=300;foreign.specialType=9;foreign.isZombieBullet=true;
        CHECK(!NativeDay273ProjectileMetadataValid(foreign,PROJECTILE_PEA,MOTION_BACKWARDS));
        CHECK(NativeProjectileMetadataValid(foreign,PROJECTILE_PEA,MOTION_BACKWARDS));}
    // FNS27: one Jackson view for the same real Zombie. Private controller
    // references/cursors are excluded, and malformed records reject atomically.
    {
        using Phase=FusionNightZombie281Phase;
        const auto nightFrame=[](const FusionNightZombie281View& view)
        {
            auto frame=Example();NativeSourceZombieData source;
            source.kind=10;source.instanceToken=0x29101;source.health=720;
            frame.sourceZombies={{601,source}};frame.zombieIdentities={{601,source.instanceToken}};
            frame.nightZombies281={{601,view}};return frame;
        };
        const auto rejectNight=[&](const NativeSnapshotFrame& frame)
        {
            NetBuffer body;body.mData=original;const auto bytes=body.mData;
            CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
            CHECK(!EncodeNativeSnapshot(frame,eligible,body)&&body.mData==bytes);
        };
        const auto roundtripNight=[&](const FusionNightZombie281View& view)
        {
            auto frame=nightFrame(view);CHECK(ValidateNativeSnapshotFrame(frame,eligible));
            NetBuffer encoded;encoded.mData=original;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,encoded),encoded);
            NativeSnapshotFrame restored;NetBuffer body;
            const bool read=DecodeNativeSnapshot(encoded,eligible,19,restored,body);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,read&&restored.nightZombies281.size()==1&&body.mData==original,encoded);
            if(read&&restored.nightZombies281.size()==1)
            {
                const auto& actual=restored.nightZombies281[0].data;
                CHECK(actual.phase==view.phase&&actual.outgoing==view.outgoing&&actual.lookBack==view.lookBack&&
                    actual.moonWalkFinished==view.moonWalkFinished&&actual.canAttack==view.canAttack&&actual.loseDancer==view.loseDancer&&
                    actual.outgoingSourceSeconds==view.outgoingSourceSeconds&&actual.transitionElapsed==view.transitionElapsed&&actual.transitionTotal==view.transitionTotal);
                FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,body)&&body.mData==encoded.mData,encoded);
            }
            return encoded;
        };
        for(unsigned phase=0;phase<7;++phase)
        {
            FusionNightZombie281View view;view.phase=Phase(phase);
            view.moonWalkFinished=phase!=0;view.canAttack=phase>=2;
            roundtripNight(view);
        }
        const std::pair<Phase,Phase> edges[]={
            {Phase::Moonwalk,Phase::Point},{Phase::Point,Phase::ArmRaise},
            {Phase::Walk,Phase::ArmRaise},{Phase::Walk,Phase::EatFromWalk},{Phase::Walk,Phase::Point},
            {Phase::ArmRaise,Phase::Walk},{Phase::ArmRaise,Phase::EatFromRaise},
            {Phase::EatFromWalk,Phase::Walk},{Phase::EatFromRaise,Phase::ArmRaise},
            {Phase::Moonwalk,Phase::Death},{Phase::Point,Phase::Death},{Phase::Walk,Phase::Death},
            {Phase::ArmRaise,Phase::Death},{Phase::EatFromWalk,Phase::Death},{Phase::EatFromRaise,Phase::Death}};
        for(const auto& [from,to]:edges)
        {
            FusionNightZombie281Clip clip;CHECK(TryGetFusionNightZombie281Clip(from,clip));
            FusionNightZombie281View view;view.phase=to;view.outgoing=from;
            view.moonWalkFinished=true;view.canAttack=to!=Phase::Point;
            view.outgoingSourceSeconds=.5f*clip.seconds;
            view.transitionTotal=from==Phase::ArmRaise&&to==Phase::Walk?.02f:.25f;
            view.transitionElapsed=.5f*view.transitionTotal;roundtripNight(view);
        }
        FusionNightZombie281View good;good.phase=Phase::Point;good.outgoing=Phase::Moonwalk;
        good.moonWalkFinished=true;good.outgoingSourceSeconds=1;good.transitionTotal=.25f;good.transitionElapsed=.125f;
        const auto encoded=roundtripNight(good);
        const size_t metadata=SnapshotMeta32(encoded);
        const size_t first=kNativeFusionSnapshotHeaderBytes+metadata-17-emptyJackbox306CountBytes; // id U16, two phases/flags U8,3F32.
        for(unsigned fault=0;fault<14;++fault)
        {
            auto bad=nightFrame(good);auto& view=bad.nightZombies281[0].data;
            if(fault==0)bad.nightZombies281.clear();
            if(fault==1)bad.sourceZombies.clear();
            if(fault==2)bad.sourceZombies[0].data.kind=0;
            if(fault==3)bad.nightZombies281.push_back(bad.nightZombies281[0]);
            if(fault==4)bad.nightZombies281[0].id=602;
            if(fault==5)view.phase=Phase(7);
            if(fault==6)view.outgoing=Phase(7);
            if(fault==7)view.moonWalkFinished=false,view.canAttack=true;
            if(fault==8)view.outgoingSourceSeconds=-.1f;
            if(fault==9)view.outgoingSourceSeconds=2.1f;
            if(fault==10)view.transitionElapsed=-.1f;
            if(fault==11)view.transitionElapsed=.3f;
            if(fault==12)view.transitionTotal=-.25f;
            if(fault==13)view.transitionTotal=0;
            rejectNight(bad);
        }
        for(size_t at:{first+2,first+3,first+4})
        {auto bad=encoded;bad.mData[at]=255;RejectAtomically(bad);}
        for(size_t at:{first+5,first+9,first+13})
        {
            auto bad=encoded;const uint32_t bits=0x7fc00000;
            for(unsigned i=0;i<4;++i)bad.mData[at+i]=uint8_t(bits>>(i*8));RejectAtomically(bad);
        }
        NativeNightZombie281State state;
        static_cast<FusionNightZombie281View&>(state)=good;
        state.dancers={1,2,3,0xffffffff};state.tick=123;state.moonWalkElapsed=2.5f;state.eventPosition={7,.5f};
        auto privateCopy=nightFrame(static_cast<const FusionNightZombie281View&>(state));
        NetBuffer canonical;canonical.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(privateCopy,eligible,canonical)&&canonical.mData==encoded.mData,result);
    }
    // FNS28: the same real Jackbox generation owns one canonical view.
    // Its runtime speed may double only with the source box already absent.
    {
        using Phase=FusionJackbox300Phase;
        const auto makeJackbox=[](uint16_t kind,const FusionJackbox300View& view,float speed=1.f)
        {
            auto frame=Example();NativeSourceZombieData source;
            source.kind=kind;source.instanceToken=0x30001;source.health=720;source.originSpeed=speed;
            frame.sourceZombies={{701,source}};frame.zombieIdentities={{701,source.instanceToken}};
            frame.jackboxZombies300={{701,view}};return frame;
        };
        const auto rejectJackbox=[&](const NativeSnapshotFrame& frame)
        {
            NetBuffer body;body.mData=original;
            CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
            CHECK(!EncodeNativeSnapshot(frame,eligible,body)&&body.mData==original);
        };
        const auto roundtripJackbox=[&](const NativeSnapshotFrame& frame)
        {
            NetBuffer encoded;encoded.mData=original;
            CHECK(ValidateNativeSnapshotFrame(frame,eligible));
            const bool written=EncodeNativeSnapshot(frame,eligible,encoded);CHECK(written);
            NativeSnapshotFrame actual;NetBuffer input=encoded,body;
            const bool read=written&&DecodeNativeSnapshot(input,eligible,frame.epoch,actual,body);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,read&&actual.jackboxZombies300.size()==1&&body.mData==original,encoded);
            if(read)FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(actual,eligible,body)&&body.mData==encoded.mData,encoded);
            return encoded;
        };
        FusionJackbox300View good;good.phase=Phase::Eat;good.outgoing=Phase::Walk;
        good.countdown=3;good.originalCountdown=4.4f;good.outgoingSeconds=.75f;
        good.transitionTotal=.25f;good.transitionElapsed=.125f;
        const auto encoded=roundtripJackbox(makeJackbox(24,good));
        roundtripJackbox(makeJackbox(30,good));
        for(unsigned phase=0;phase<4;++phase)
        {
            FusionJackbox300View view;view.phase=Phase(phase);
            if(view.phase==Phase::Pop){view.countdown=0;view.popTriggered=true;}
            roundtripJackbox(makeJackbox(24,view));
        }
        auto disarmed=good;disarmed.boxPresent=false;disarmed.audioPlaying=false;
        roundtripJackbox(makeJackbox(30,disarmed,3.6f));
        roundtripJackbox(makeJackbox(30,good,3.6f));
        roundtripJackbox(makeJackbox(24,disarmed,3.6f));
        for(unsigned fault=0;fault<16;++fault)
        {
            auto bad=makeJackbox(30,good);auto& view=bad.jackboxZombies300[0].data;
            if(fault==0)bad.jackboxZombies300.clear();
            if(fault==1)bad.sourceZombies.clear();
            if(fault==2)bad.sourceZombies[0].data.kind=0;
            if(fault==3)bad.jackboxZombies300.push_back(bad.jackboxZombies300[0]);
            if(fault==4)bad.jackboxZombies300[0].id=702;
            if(fault==5)view.phase=Phase(255);
            if(fault==6)view.outgoing=Phase(255);
            if(fault==7)view.originalCountdown=8;
            if(fault==8)view.countdown=-1;
            if(fault==9)view.boxPresent=false,view.audioPlaying=true;
            if(fault==10)view.popTriggered=true;
            if(fault==11)view.transitionTotal=.5f;
            if(fault==12)view.transitionElapsed=.3f;
            if(fault==13)view.outgoingSeconds=2;
            if(fault==14)view.transitionElapsed=std::numeric_limits<float>::quiet_NaN();
            if(fault==15)view.countdown=std::numeric_limits<float>::infinity();
            rejectJackbox(bad);
        }
        const size_t metadata=SnapshotMeta32(encoded);
        const size_t first=kNativeFusionSnapshotHeaderBytes+metadata-empty313TailBytes-25; // id2, phase/outgoing/flags3, five F32.
        for(size_t at:{first+2,first+3,first+4})
        {auto bad=encoded;bad.mData[at]=255;RejectAtomically(bad);}
        for(size_t at:{first+5,first+9,first+13,first+17,first+21})
        {
            auto bad=encoded;const uint32_t bits=0x7fc00000;
            for(unsigned i=0;i<4;++i)bad.mData[at+i]=uint8_t(bits>>(8*i));RejectAtomically(bad);
        }
        NativeJackbox300State privateState;static_cast<FusionJackbox300View&>(privateState)=good;
        privateState.localUID=0xffffffff;privateState.tick=234;privateState.incomingPosition={9,.75f};
        privateState.outgoingPosition={7,.2f};privateState.initialized=true;
        NetBuffer canonical;canonical.mData=original;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(makeJackbox(24,static_cast<const FusionJackbox300View&>(privateState)),eligible,canonical)&&canonical.mData==encoded.mData,result);
    }
    std::printf(result.mFailures ? "[  FAILED  ] Fusion.NativeWire\n" : "[       OK ] Fusion.NativeWire\n");
    // Actual FNS codec: stacked source Invoke deadlines, no separate phase.
    {
        auto disabled=source;disabled.plants[0].data.disable363={1,250,500};
        NetBuffer encoded;encoded.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(disabled,eligible,encoded),result);
        NativeSnapshotFrame restored;NetBuffer raw;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,19,restored,raw),result);
        CHECK(restored.plants.size()==disabled.plants.size()&&restored.plants[0].data.disable363==disabled.plants[0].data.disable363);
        for(auto bad:{std::vector<uint16_t>{0},std::vector<uint16_t>{501},std::vector<uint16_t>{500,1}})
        {auto invalid=source;invalid.plants[0].data.disable363=bad;NetBuffer untouched;untouched.WriteU8(0x55);const auto original=untouched.mData;CHECK(!EncodeNativeSnapshot(invalid,eligible,untouched)&&untouched.mData==original);}
        NetBuffer bad;bad.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(disabled,eligible,bad),result);
        // A legal single deadline probe locates the actual conditional record.
        size_t ttl=0;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWireScalar41(bad,2,[](NativeSnapshotFrame& f){f.plants[0].data.disable363[0]=2;return true;},ttl),result);
        bad.mData[ttl]=0;bad.mData[ttl+1]=0;RejectAtomically(bad);
    }
    // Source41 activation cooldown is the actual host Plant counter. The
    // client consumes one explicit canonical mirror; it never runs that clock.
    {
        const int firstCheck=result.mChecks;
        const auto makeCooldown=[](uint16_t kind,uint16_t ticks)
        {
            auto frame=Example();frame.plants.clear();
            NativePlantData data;data.kind=kind;data.owner=1;data.instanceToken=0x12340021;
            data.sourceAbilityCooldown41=ticks;LawnFusion::Test::CaptureNativePlantHealthFixture41(data);frame.plants.push_back({21,data});return frame;
        };
        for(uint16_t kind:{uint16_t(1319),uint16_t(1322),uint16_t(1385),uint16_t(1386),uint16_t(1387),uint16_t(1388)})for(int ticks:{0,1,1499,1500})
        {
            auto frame=makeCooldown(kind,uint16_t(ticks));auto& data=frame.plants[0].data;
            CHECK(NativePlantHasSourceAbilityCooldown41(kind)&&NativePlantAbilityCooldown41Valid(data));
            NativePlantData captured;captured.kind=3;
            CHECK(TryCaptureNativePlantAbilityCooldown41(data,data.instanceToken,ticks,captured));
            CHECK(captured.kind==kind&&captured.instanceToken==data.instanceToken&&captured.sourceAbilityCooldown41==ticks);
            CHECK(ValidateNativeSnapshotFrame(frame,eligible));
            NetBuffer wire;wire.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,wire),result);
            NativeSnapshotFrame restored;NetBuffer body;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(wire,eligible,19,restored,body),result);
            uint32_t originalBody=0;CHECK(restored.plants.size()==1&&restored.plants[0].data.sourceAbilityCooldown41==ticks&&body.Size()==4&&body.ReadU32(&originalBody)&&originalBody==0x12345678);
            CHECK(restored.plants[0].data.kind==kind&&restored.plants[0].data.instanceToken==data.instanceToken);
            NetBuffer canonical;canonical.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,canonical)&&canonical.mData==wire.mData,result);
            for(int badClock:{-1,1501,65536})
            {NativePlantData unchanged;unchanged.kind=3;CHECK(!TryCaptureNativePlantAbilityCooldown41(data,data.instanceToken,badClock,unchanged)&&unchanged.kind==3);}
            for(uint32_t badGeneration:{uint32_t(0),uint32_t(data.instanceToken+1)})
            {NativePlantData unchanged;unchanged.kind=3;CHECK(!TryCaptureNativePlantAbilityCooldown41(data,badGeneration,ticks,unchanged)&&unchanged.kind==3);}
        }
        for(uint16_t kind:{uint16_t(0),uint16_t(1043),uint16_t(1328),uint16_t(1047)})
        {
            auto frame=makeCooldown(kind,0);auto& data=frame.plants[0].data;NativePlantData captured;
            CHECK(!NativePlantHasSourceAbilityCooldown41(kind)&&NativePlantAbilityCooldown41Valid(data));
            CHECK(TryCaptureNativePlantAbilityCooldown41(data,data.instanceToken,12000,captured)&&captured.sourceAbilityCooldown41==0);
            data.sourceAbilityCooldown41=1;CHECK(!NativePlantAbilityCooldown41Valid(data));
            NativePlantData unchanged;unchanged.kind=3;
            CHECK(!TryCaptureNativePlantAbilityCooldown41(data,data.instanceToken,0,unchanged)&&unchanged.kind==3);
            NetBuffer untouched;untouched.WriteU32(0x12345678);const auto original=untouched.mData;
            CHECK(!EncodeNativeSnapshot(frame,eligible,untouched)&&untouched.mData==original);
        }
        for(uint16_t kind:{uint16_t(1319),uint16_t(1322),uint16_t(1385),uint16_t(1386),uint16_t(1387),uint16_t(1388)})
        {
            auto bad=makeCooldown(kind,1501);CHECK(!ValidateNativeSnapshotFrame(bad,eligible));
            NetBuffer untouched;untouched.WriteU32(0x12345678);const auto original=untouched.mData;
            CHECK(!EncodeNativeSnapshot(bad,eligible,untouched)&&untouched.mData==original);
            auto first=makeCooldown(kind,1),second=makeCooldown(kind,2);NetBuffer one,two;
            one.WriteU32(0x12345678);two.WriteU32(0x12345678);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(first,eligible,one)&&EncodeNativeSnapshot(second,eligible,two),result);
            FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,one.Size()>=25&&(one.mData[6]==0&&one.Size()==two.Size()),result);
            size_t changed=one.Size(),differences=0;
            for(size_t i=kNativeFusionSnapshotHeaderBytes;i<one.Size();++i)if(one.mData[i]!=two.mData[i]){changed=i;++differences;}
            CHECK(differences==1&&changed<one.Size());
            if(differences==1){one.mData[changed]=0xdd;one.mData[changed+1]=5;RejectAtomically(one);}
            WirePlantFields41 fields;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,FindWirePlant41(two,second.plants[0].id,fields),result);
            auto alien=two;alien.mData[fields.record+2]=uint8_t(1328);alien.mData[fields.record+3]=uint8_t(1328>>8);
            RejectAtomically(alien); // A source41 actor without this ability cannot carry a positive mirror.
        }
        std::printf("COOLDOWN41 focusedChecks=%d snapshotMirrorOnly=1 nativeRuntime=NotExecuted\n",result.mChecks-firstCheck);
    }

    return result;
}
