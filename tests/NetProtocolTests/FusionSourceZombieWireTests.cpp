#include "NativeSnapshotFixture41.h"
#include "FusionSourceZombieWireTests.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Fusion/FusionPoisonRules.h"
#include "../../Lawn/Net/NetCommon.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

namespace
{
uint32_t SnapshotMeta32(const LawnNet::NetBuffer& b)
{return uint32_t(b.mData[8])|(uint32_t(b.mData[9])<<8)|(uint32_t(b.mData[10])<<16)|(uint32_t(b.mData[11])<<24);}
void RepairEnvelope32(LawnNet::NetBuffer& b)
{
    if(b.Size()<LawnFusion::kNativeFusionSnapshotHeaderBytes)return;
    const uint32_t length=uint32_t(b.Size()-LawnFusion::kNativeFusionSnapshotHeaderBytes);
    const uint32_t hash=LawnNet::NetFnv1a32(b.Data()+LawnFusion::kNativeFusionSnapshotHeaderBytes,length);
    for(unsigned byte=0;byte<4;++byte){b.mData[16+byte]=uint8_t(length>>(8*byte));b.mData[20+byte]=uint8_t(hash>>(8*byte));}
}

using namespace LawnFusion;
using LawnNet::NetBuffer;
FusionSourceZombieWireTestResult result;
void Check(bool condition,int line)
{
    ++result.mChecks;
    if (!condition) { ++result.mFailures; std::printf("    Source Zombie wire check failed line=%d\n",line); }
}
#define CHECK(condition) Check(!!(condition),__LINE__)
constexpr uint32_t kEpoch = 19;
constexpr size_t kHeaderBytes = kNativeFusionSnapshotHeaderBytes;
// FNS42 Source0/2 records: current fixed fields with absent time-bomb/empty
// Ballista/Blow tails. Keep independent byte assertions below for each field.
constexpr size_t kSourceRecordBytes=217,kActionRecordBytes=81;
enum SourceOffset : size_t {Origin=13,Health=33,Entity=83,Target=84,Generation=86,BeforeDying=159};
enum ActionOffset : size_t {Doom=25,Jalaed=27,PoisonLevel=28,PoisonTicks=32,PoisonPulse=36,WaterTicks=40,WaterCount=44};
const std::vector<FusionBankEligibleCard> eligible = {{0,false,100,7.5f},{1,false,50,7.5f}};

NativeSnapshotFrame Example()
{
    FusionSeedBank bank;
    bank.Open(kEpoch,1,eligible,1);
    bank.Choose(kEpoch,0,0,false); bank.Choose(kEpoch,0,1,false);
    bank.SetReady(kEpoch,0,true); bank.CommitIntro(kEpoch); bank.BeginPlaying(kEpoch);
    NativeSnapshotFrame frame;
    frame.epoch = kEpoch; frame.selectionCommitted = true; frame.selection = bank.State();
    for (const auto& packet : frame.selection.packets)
    {
        NativePacketData data;
        data.selectionId=packet.id; data.kind=packet.kind; data.isExtra=packet.isExtra;
        data.owner=packet.owner; data.randomOrigin=packet.randomOrigin;
        data.price=packet.price; data.rechargeSeconds=packet.rechargeSeconds;
        frame.packets.push_back({static_cast<uint16_t>(packet.id+10),data});
    }
    NativeSourceZombieData basic;
    basic.kind=0; basic.instanceToken=0x10029; basic.originSpeed=.9f; basic.health=269.73f;
    NativeSourceZombieData cone=basic;
    cone.kind=2; cone.instanceToken=0x1002a; cone.originSpeed=1.8f; cone.health=270;
    // A bitten parent may retire before the source target lock clears next update.
    cone.targetEntity=NativeZombieTargetEntity::Plant;
    cone.targetId=65535; cone.targetGeneration=0xffffffff;
    frame.sourceZombies={{41,basic},{42,cone}};
    // Source truth and status tags accompany the same native Zombie IDs.
    NativeZombieActionData basicAction;
    basicAction.colorMask=0; basicAction.scale=1.0f;
    basicAction.doomOnDeath=true; basicAction.jalaedOnDeath=true;
    basicAction.poisonLevel=6; basicAction.poisonTicks=1234; basicAction.poisonDamageTicks=37;
    NativeZombieActionData coneAction;
    coneAction.colorMask=127; coneAction.scale=.5f;
    coneAction.doomOnDeath=false; coneAction.jalaedOnDeath=false;
    coneAction.poisonLevel=0; coneAction.poisonTicks=500; coneAction.poisonDamageTicks=100;
    frame.zombieActions={{41,basicAction},{42,coneAction}};
    frame.temporaryLightLevel=65535;
    return frame;
}

NetBuffer Body()
{
    NetBuffer body; body.WriteI32(500); body.WriteU16(0x1234); body.WriteU8(0x80);
    return body;
}
NetBuffer Encode(const NativeSnapshotFrame& frame)
{
    auto body=Body(); FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(frame,eligible,body),body); return body;
}
uint16_t U16(const NetBuffer& buffer,size_t offset)
{ return buffer.mData[offset] | (static_cast<uint16_t>(buffer.mData[offset+1])<<8); }
void PutU16(NetBuffer& buffer,size_t offset,uint16_t value)
{ buffer.mData[offset]=static_cast<uint8_t>(value); buffer.mData[offset+1]=static_cast<uint8_t>(value>>8); }
void PutU32(NetBuffer& buffer,size_t offset,uint32_t value)
{ for (unsigned byte=0;byte<4;++byte) buffer.mData[offset+byte]=static_cast<uint8_t>(value>>(8*byte)); }
void PutF32(NetBuffer& buffer,size_t offset,float value)
{ std::memcpy(buffer.mData.data()+offset,&value,sizeof(value)); }
size_t UniqueRecord(const NetBuffer& wire,const NetBuffer& prefix)
{
    const size_t end=kHeaderBytes+SnapshotMeta32(wire);
    CHECK(wire.mData[6]==0&&end<=wire.Size()&&prefix.Size()>0);
    if(wire.mData[6]||end>wire.Size()||prefix.Size()==0)return wire.Size();
    const auto begin=wire.mData.begin()+kHeaderBytes,last=wire.mData.begin()+end;
    const auto first=std::search(begin,last,prefix.mData.begin(),prefix.mData.end());
    CHECK(first!=last);if(first==last)return wire.Size();
    CHECK(std::search(first+1,last,prefix.mData.begin(),prefix.mData.end())==last);
    return size_t(first-wire.mData.begin());
}
size_t SourceRecord(const NetBuffer& wire,uint16_t id,uint16_t kind,uint32_t token)
{NetBuffer prefix;prefix.WriteU16(id);prefix.WriteU16(kind);prefix.WriteU32(token);return UniqueRecord(wire,prefix);}
size_t ActionRecord(const NetBuffer& wire,uint16_t id,uint8_t mask,float scale)
{
    // Prefix of the actual Action FNS42 fields, before color/scale/Doom.
    NetBuffer prefix;prefix.WriteU16(id);prefix.WriteU8(0);prefix.WriteU8(0);
    prefix.WriteF32(0);prefix.WriteI32(0);prefix.WriteI32(-1);prefix.WriteF32(0);
    prefix.WriteU8(mask);prefix.WriteF32(scale);return UniqueRecord(wire,prefix);
}

void RejectWireAtomically(NetBuffer forged)
{
    // Correct the opaque body's checksum after changing it as well. Semantic
    // rejection must precede exposure of either metadata or this valid body.
    if (forged.Size()>=kHeaderBytes)
    {
        const size_t body=kHeaderBytes+SnapshotMeta32(forged);
        if (body<forged.Size())
        {
            forged.mData[body]^=0x40;
            PutU32(forged,20,LawnNet::NetFnv1a32(forged.Data()+kNativeFusionSnapshotHeaderBytes,forged.Size()-kNativeFusionSnapshotHeaderBytes));
        }
    }
    RepairEnvelope32(forged);
    NetBuffer input; input.WriteU16(0xaabb); input.WriteBytes(forged.Data(),forged.Size()); input.mReadPos=2;
    const auto originalInput=input.mData;
    auto output=Example(); output.epoch=777; output.selection.epoch=777;
    output.money=321; output.sourceZombies[0].data.health=37.75f;output.background=BACKGROUND_1_DAY;
    const auto originalFrame=Encode(output).mData;
    NetBuffer native; native.WriteU16(0x9988); native.mReadPos=1;
    const auto originalBody=native.mData;
    CHECK(!DecodeNativeSnapshot(input,eligible,kEpoch,output,native));
    CHECK(input.mReadPos==2 && input.mData==originalInput);
    CHECK(native.mReadPos==1 && native.mData==originalBody);
    CHECK(Encode(output).mData==originalFrame);
}

void RejectFrame(const NativeSnapshotFrame& frame)
{
    CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
    auto body=Body(); const auto original=body.mData;
    CHECK(!EncodeNativeSnapshot(frame,eligible,body));
    CHECK(body.mReadPos==0 && body.mData==original);
}
}

FusionSourceZombieWireTestResult RunFusionSourceZombieWireTests()
{
    result={};
    std::printf("[ RUN      ] Fusion.SourceZombieWireTransactional\n");
    const auto frame=Example(); CHECK(ValidateNativeSnapshotFrame(frame,eligible));
    const auto wire=Encode(frame); CHECK(U16(wire,4)==kNativeFusionSnapshotVersion && wire.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]==BACKGROUND_1_DAY && wire.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5]==1);
    for (uint8_t background : {uint8_t(BACKGROUND_1_DAY),uint8_t(BACKGROUND_2_NIGHT),uint8_t(BACKGROUND_3_POOL),uint8_t(BACKGROUND_4_FOG),uint8_t(BACKGROUND_5_ROOF),uint8_t(BACKGROUND_6_BOSS)})
    {
        auto terrain=frame;terrain.background=background;
        auto terrainWire=Encode(terrain);
        CHECK(terrainWire.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]==background && terrainWire.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5]==1);
        NativeSnapshotFrame restored;NetBuffer nativeTerrain;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(terrainWire,eligible,kEpoch,restored,nativeTerrain),result);
        CHECK(restored.background==background && restored.sourceZombies.size()==terrain.sourceZombies.size() && nativeTerrain.mData==Body().mData);
        if(!restored.sourceZombies.empty())CHECK(restored.sourceZombies[0].data.health==frame.sourceZombies[0].data.health);
        CHECK(Encode(restored).mData==terrainWire.mData);
    }
    {auto invalid=frame;invalid.sourceZombies[0].data.kind=11;RejectFrame(invalid);} // A source duck cannot inhabit Day.
    for (uint8_t background : {uint8_t(6),uint8_t(7),uint8_t(255)})
    {
        auto bad=wire;bad.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+4]=background;RejectWireAtomically(bad);
        auto invalid=frame;invalid.background=background;RejectFrame(invalid);
    }
    for (uint8_t invalidBoolean : {uint8_t(2),uint8_t(255)})
    {auto bad=wire;bad.mData[LawnFusion::kNativeFusionSnapshotHeaderBytes+5]=invalidBoolean;RejectWireAtomically(bad);}
    const size_t first=SourceRecord(wire,41,0,0x10029),second=SourceRecord(wire,42,2,0x1002a);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,first>=kHeaderBytes+2&&second+kSourceRecordBytes<=wire.Size(),result);
    const size_t sourceCount=first-2;CHECK(second-first==kSourceRecordBytes);
    CHECK(U16(wire,sourceCount)==2 && U16(wire,first)==41 && U16(wire,first+2)==0);
    CHECK(U16(wire,second)==42 && U16(wire,second+2)==2);
    CHECK(wire.mData[first+BeforeDying]==0&&wire.mData[second+BeforeDying]==0);
    for(uint8_t invalid:{uint8_t(2),uint8_t(255)})
    {auto bad=wire;bad.mData[first+BeforeDying]=invalid;RejectWireAtomically(bad);}
    {
        auto dying=frame;dying.sourceZombies[0].data.beforeDying=true;dying.sourceZombies[0].data.sourceStatusLevel=3;
        auto encoded=Encode(dying);NativeSnapshotFrame restored;NetBuffer body;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,kEpoch,restored,body)&&restored.sourceZombies.size()==2&&restored.sourceZombies[0].data.beforeDying&&restored.sourceZombies[0].data.sourceStatusLevel==3,result);
    }
    const size_t equipmentTail=second+kSourceRecordBytes;
    auto noSources=frame;noSources.sourceZombies.clear();const auto withoutSources=Encode(noSources);
    // Independent source-record width check without assuming the size of all
    // later FNS42 families/defaults (the old FNS30 120-byte tail is obsolete).
    CHECK(SnapshotMeta32(wire)==SnapshotMeta32(withoutSources)+2*kSourceRecordBytes);
    CHECK(U16(wire,equipmentTail)==0 && U16(wire,equipmentTail+2)==0 && U16(wire,equipmentTail+4)==0);
    NetBuffer input; input.WriteU32(0x12345678); input.WriteBytes(wire.Data(),wire.Size()); input.mReadPos=4;
    NativeSnapshotFrame decoded; NetBuffer native;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(input,eligible,kEpoch,decoded,native),result);
    CHECK(input.mReadPos==input.Size() && native.mReadPos==0 && native.mData==Body().mData);
    CHECK(decoded.sourceZombies.size()==2);
    CHECK(decoded.temporaryLightLevel==65535 && decoded.zombieActions.size()==2 &&
        decoded.zombieActions[0].id==41 && decoded.zombieActions[0].data.doomOnDeath && decoded.zombieActions[0].data.jalaedOnDeath &&
        decoded.zombieActions[0].data.poisonLevel==6 && decoded.zombieActions[0].data.poisonTicks==1234 &&
        decoded.zombieActions[0].data.poisonDamageTicks==37 && decoded.zombieActions[1].id==42 &&
        !decoded.zombieActions[1].data.doomOnDeath && !decoded.zombieActions[1].data.jalaedOnDeath &&
        decoded.zombieActions[1].data.poisonLevel==0 && decoded.zombieActions[1].data.poisonTicks==500 &&
        decoded.zombieActions[1].data.poisonDamageTicks==100 && decoded.zombieActions[1].data.scale==.5f);
    if (decoded.sourceZombies.size()==2)
    {
        const auto& basic=decoded.sourceZombies[0]; const auto& cone=decoded.sourceZombies[1];
        CHECK(basic.id==41 && basic.data.kind==0 && basic.data.instanceToken==0x10029 &&
            basic.data.originSpeed==.9f && basic.data.health==269.73f &&
            basic.data.targetEntity==NativeZombieTargetEntity::None && !basic.data.targetId && !basic.data.targetGeneration);
        CHECK(cone.id==42 && cone.data.kind==2 && cone.data.instanceToken==0x1002a &&
            cone.data.originSpeed==1.8f && cone.data.health==270 &&
            cone.data.targetEntity==NativeZombieTargetEntity::Plant && cone.data.targetId==65535 && cone.data.targetGeneration==0xffffffff);
        CHECK(Encode(decoded).mData==wire.mData);
    }
    auto dangling=frame;
    dangling.sourceZombies[0].data.targetEntity=NativeZombieTargetEntity::Zombie;
    dangling.sourceZombies[0].data.targetId=65000; dangling.sourceZombies[0].data.targetGeneration=0xffee1234;
    CHECK(ValidateNativeSnapshotFrame(dangling,eligible));
    auto danglingWire=Encode(dangling);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(danglingWire,eligible,kEpoch,decoded,native),result);
    CHECK(decoded.sourceZombies[0].data.targetId==65000 && decoded.sourceZombies[0].data.targetGeneration==0xffee1234);

    for (float health : {0.0f,-.27f,-12.5f,static_cast<float>((std::numeric_limits<int>::min)()),
        std::nextafter(static_cast<float>((std::numeric_limits<int>::max)()),0.0f)})
    {
        auto boundary=frame; boundary.sourceZombies[0].data.health=health;
        auto encoded=Encode(boundary);
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,kEpoch,decoded,native),result);
        CHECK(decoded.sourceZombies[0].data.health==health);
    }
    // All byte truncations, including the appended record's final target token.
    for (size_t length=0;length<wire.Size();++length)
    { auto truncated=wire; truncated.mData.resize(length); RejectWireAtomically(truncated); }
    for (uint16_t version : {uint16_t(13),uint16_t(14),uint16_t(15),uint16_t(16),uint16_t(17),uint16_t(18),uint16_t(19),uint16_t(20),uint16_t(21),uint16_t(22),uint16_t(23),uint16_t(24),uint16_t(25),uint16_t(26),uint16_t(27),uint16_t(28),uint16_t(29),uint16_t(30),uint16_t(31),uint16_t(32),uint16_t(kNativeFusionSnapshotVersion+1)})
    { auto wrongVersion=wire; PutU16(wrongVersion,4,version); RejectWireAtomically(wrongVersion); }
    const size_t firstAction=ActionRecord(wire,41,0,1.f),secondAction=ActionRecord(wire,42,127,.5f);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,firstAction+kActionRecordBytes<=wire.Size()&&secondAction+kActionRecordBytes<=wire.Size(),result);
    CHECK(secondAction-firstAction==kActionRecordBytes);
    CHECK(U16(wire,firstAction)==41 && wire.mData[firstAction+Doom]==1 && wire.mData[firstAction+Jalaed]==1 &&
        U16(wire,secondAction)==42 && wire.mData[secondAction+Doom]==0 && wire.mData[secondAction+Jalaed]==0);
    CHECK(wire.mData[firstAction+PoisonLevel]==6 && wire.mData[firstAction+PoisonLevel+1]==0 &&
        wire.mData[firstAction+PoisonTicks]==0xd2 && wire.mData[firstAction+PoisonTicks+1]==4 && wire.mData[firstAction+PoisonPulse]==37 &&
        wire.mData[secondAction+PoisonLevel]==0 && wire.mData[secondAction+PoisonTicks]==0xf4 &&
        wire.mData[secondAction+PoisonTicks+1]==1 && wire.mData[secondAction+PoisonPulse]==100);
    CHECK(U16(wire,firstAction+WaterTicks)==0 && U16(wire,firstAction+WaterCount)==0 &&
        U16(wire,secondAction+WaterTicks)==0 && U16(wire,secondAction+WaterCount)==0);
    for(uint8_t invalid : {uint8_t(2),uint8_t(255)})
        for(size_t offset : {firstAction+Doom,firstAction+Jalaed,secondAction+Doom,secondAction+Jalaed})
        { auto bad=wire;bad.mData[offset]=invalid;RejectWireAtomically(bad); }
    for(int variant=0;variant<9;++variant)
    {
        auto bad=wire;
        if(variant==0)PutU32(bad,firstAction+PoisonLevel,0xffffffffu);
        if(variant==1)PutU32(bad,firstAction+PoisonLevel,static_cast<uint32_t>(kFusionPoisonMaximumLevel)+1);
        if(variant==2)PutU32(bad,firstAction+PoisonTicks,0xffffffffu);
        if(variant==3)PutU32(bad,firstAction+PoisonTicks,0); // Timed level6 cannot become untimed.
        if(variant==4)PutU32(bad,firstAction+PoisonPulse,0);
        if(variant==5)PutU32(bad,firstAction+PoisonPulse,101);
        if(variant==6)PutU32(bad,firstAction+PoisonPulse,0xffffffffu);
        if(variant==7){PutU32(bad,secondAction+PoisonLevel,6);PutU32(bad,secondAction+PoisonTicks,0);}
        if(variant==8)PutU32(bad,secondAction+PoisonPulse,0x7fffffffu);
        RejectWireAtomically(bad);
    }

    // Current Source originSpeed is finite/nonnegative mutable state, not the
    // Reference birth-only .9..1.8 range. Real stopped/growing/multiplied
    // movement writers retain these values; malformed negative/NaN/Inf stay bad.
    for(float speed:{0.f,std::nextafter(.9f,0.f),std::nextafter(1.8f,2.f)}){
        auto current=frame;current.sourceZombies[0].data.originSpeed=speed;CHECK(ValidateNativeSnapshotFrame(current,eligible));
        auto bytes=Encode(current);NativeSnapshotFrame restored;NetBuffer body;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(bytes,eligible,kEpoch,restored,body)&&restored.sourceZombies.size()==2,result);
        CHECK(restored.sourceZombies[0].data.originSpeed==speed);
    }
    // Keep malformed canonical fields at their actual FNS42 named offsets.
    for (uint16_t kind : {uint16_t(1),uint16_t(65000)})
    { auto bad=wire; PutU16(bad,first+2,kind); RejectWireAtomically(bad); }
    for (float speed : {std::nextafter(0.f,-1.f),
        (std::numeric_limits<float>::infinity)(),-(std::numeric_limits<float>::infinity)(),
        (std::numeric_limits<float>::quiet_NaN)()})
    { auto bad=wire; PutF32(bad,first+Origin,speed); RejectWireAtomically(bad); }
    for (float health : {static_cast<float>((std::numeric_limits<int>::max)()),
        std::nextafter(static_cast<float>((std::numeric_limits<int>::min)()),-(std::numeric_limits<float>::infinity)()),
        (std::numeric_limits<float>::infinity)(),-(std::numeric_limits<float>::infinity)(),
        (std::numeric_limits<float>::quiet_NaN)()})
    { auto bad=wire; PutF32(bad,first+Health,health); RejectWireAtomically(bad); }
    { auto bad=wire; PutU16(bad,first,0); RejectWireAtomically(bad); }
    { auto bad=wire; PutU32(bad,first+4,0); RejectWireAtomically(bad); }
    { auto bad=wire; PutU16(bad,second,41); RejectWireAtomically(bad); }
    { auto bad=wire; PutU32(bad,second+4,0x10029); RejectWireAtomically(bad); }
    { auto bad=wire; bad.mData[first+Entity]=3; RejectWireAtomically(bad); }
    { auto bad=wire; bad.mData[first+Entity]=255; RejectWireAtomically(bad); }
    { auto bad=wire; PutU16(bad,first+Target,11); RejectWireAtomically(bad); } // None with dangling identity.
    { auto bad=wire; PutU32(bad,first+Generation,1); RejectWireAtomically(bad); }
    { auto bad=wire; PutU16(bad,second+Target,0); RejectWireAtomically(bad); } // Plant with missing identity.
    { auto bad=wire; PutU32(bad,second+Generation,0); RejectWireAtomically(bad); }
    { auto bad=wire; bad.mData[second+Entity]=2; PutU16(bad,second+Target,42); RejectWireAtomically(bad); } // Self Zombie.
    for (uint16_t count : {uint16_t(1),uint16_t(3),uint16_t(1025),uint16_t(65535)})
    { auto bad=wire; PutU16(bad,sourceCount,count); RejectWireAtomically(bad); }

    auto maximum=frame; maximum.sourceZombies.clear();
    for (uint16_t index=1;index<=1024;++index)
    {
        NativeSourceZombieData data; data.kind=index%2?0:2; data.instanceToken=0x10000+index;
        maximum.sourceZombies.push_back({index,data});
    }
    CHECK(ValidateNativeSnapshotFrame(maximum,eligible));
    auto maximumWire=Encode(maximum);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(maximumWire,eligible,kEpoch,decoded,native),result);
    CHECK(decoded.sourceZombies.size()==1024);
    maximum.sourceZombies.push_back({1025,frame.sourceZombies[0].data}); RejectFrame(maximum);
    auto duplicate=frame; duplicate.sourceZombies[1].id=41; RejectFrame(duplicate);
    duplicate=frame; duplicate.sourceZombies[1].data.instanceToken=0x10029; RejectFrame(duplicate);
    auto unknown=frame; unknown.sourceZombies[0].data.kind=1; RejectFrame(unknown);
    auto empty=frame; empty.sourceZombies.clear(); auto emptyWire=Encode(empty);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(emptyWire,eligible,kEpoch,decoded,native) && decoded.sourceZombies.empty(),result);

    // FNS19: real parent and stored projectile generations survive one transaction.
    auto linked=frame;
    NativePlantData parent;parent.kind=1084;parent.instanceToken=0x20001;parent.batchMode=0;
    CHECK(TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::DamageOnly,0,0,0,parent.sourceAttack41));
    parent.sourceAttack41.timeline.ready=true;parent.sourceAttack41.timeline.phase=SourceAttackPhase41::GatlingShooting;
    parent.sourceTagsReady41=true;parent.sourceDamage41.ready=true;
    LawnFusion::Test::CaptureNativePlantHealthFixture41(parent);linked.plants.push_back({60,parent});
    linked.sourceZombies[0].data.sourceParentId=60;
    linked.sourceZombies[0].data.sourceParentToken=parent.instanceToken;
    linked.sourceZombies[0].data.dieWithParent=true;
    NativeStar269PlantState storage;storage.sourceMaxBullets41=80;storage.attracting=true;storage.slots[79]={61,0x30001};
    linked.star269Plants.push_back({60,storage});
    NativeProjectileData star;star.kind=43;star.damage=80;star.specialType=10;
    linked.projectiles.push_back({61,star});
    NativeStar269ProjectileState flight;flight.instanceToken=0x30001;flight.ownerId=60;
    flight.ownerToken=parent.instanceToken;flight.ownerSlot=79;flight.accelerated=true;flight.colliderEnabled=false;
    linked.star269Projectiles.push_back({61,flight});
    NativePlantData doom;doom.kind=930;doom.instanceToken=0x20002;
    LawnFusion::Test::CaptureNativePlantHealthFixture41(doom);linked.plants.push_back({62,doom});
    NativeDoom269PlantState doomState;doomState.interval=.2f;doomState.ordinal=3;doomState.queuedTrigger=true;doomState.lastUpdateTick=999;
    linked.doom269Plants.push_back({62,doomState});
    // Source1084/920 keep actual mode0/25 independently of the managed
    // storage-active bool; Reference batchMode1 must not gate their snapshots.
    for(uint16_t kind:{uint16_t(1084),uint16_t(920)})for(uint8_t mode:{uint8_t(0),uint8_t(25)})for(bool attracting:{false,true}){
        auto current=frame;auto own=parent;own.kind=kind;own.batchMode=mode;
        own.sourceAttack41.timeline.phase=attracting?SourceAttackPhase41::GatlingShooting:SourceAttackPhase41::ShooterEmpty;
        current.plants={{60,own}};NativeStar269PlantState state;state.sourceMaxBullets41=20;state.attracting=attracting;
        current.star269Plants={{60,state}};CHECK(ValidateNativeSnapshotFrame(current,eligible));
        auto bytes=Encode(current);NativeSnapshotFrame restored;NetBuffer raw;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(bytes,eligible,kEpoch,restored,raw)&&restored.star269Plants.size()==1&&restored.plants.size()==1,result);
        CHECK(restored.plants[0].data.kind==kind&&restored.plants[0].data.batchMode==mode&&restored.star269Plants[0].data.attracting==attracting);
        auto missing=current;missing.star269Plants.clear();RejectFrame(missing);
        for(uint8_t invalid:{uint8_t(1),uint8_t(2)}){auto oldMode=current;oldMode.plants[0].data.batchMode=invalid;RejectFrame(oldMode);}
        // The Reference API still rejects Source-only storage metadata.
        auto reference=state;reference.sourceMaxBullets41=0;CHECK(NativeStar269PlantStateValid(kind,reference,false));
        reference.sourceMaxBullets41=20;CHECK(!NativeStar269PlantStateValid(kind,reference,false));
    }
    auto linkedWire=Encode(linked);
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(linkedWire,eligible,kEpoch,decoded,native),result);
    CHECK(decoded.star269Plants.size()==1&&decoded.star269Plants[0].data.slots[79].token==0x30001);
    CHECK(decoded.star269Projectiles.size()==1&&decoded.star269Projectiles[0].data.ownerToken==parent.instanceToken);
    CHECK(decoded.sourceZombies[0].data.sourceParentToken==parent.instanceToken&&decoded.sourceZombies[0].data.dieWithParent);
    CHECK(decoded.doom269Plants.size()==1&&decoded.doom269Plants[0].data.queuedTrigger&&decoded.doom269Plants[0].data.lastUpdateTick==-1);
    for(int fault=0;fault<10;++fault)
    {
        auto bad=linked;
        if(fault==0)++bad.sourceZombies[0].data.sourceParentToken;
        if(fault==1)++bad.star269Plants[0].data.slots[79].token;
        if(fault==2)++bad.star269Projectiles[0].data.ownerToken;
        if(fault==3)bad.star269Projectiles[0].data.ownerSlot=78;
        if(fault==4)bad.star269Projectiles[0].data.colliderEnabled=true;
        if(fault==5)bad.star269Plants[0].data.slots[80]={63,0x30002};
        if(fault==6)bad.star269Plants.clear();
        if(fault==7)bad.doom269Plants.clear();
        if(fault==8)bad.doom269Plants[0].data.interval=100;
        if(fault==9)bad.projectiles[0].data.specialType=6;
        RejectFrame(bad);
    }
    auto released=linked;released.star269Plants[0].data.slots[79]={};
    released.projectiles[0].data.specialType=6;
    auto& releasedFlight=released.star269Projectiles[0].data;
    releasedFlight.ownerId=releasedFlight.ownerSlot=0;releasedFlight.ownerToken=0;releasedFlight.colliderEnabled=true;releasedFlight.trackSpeed=10;
    CHECK(ValidateNativeSnapshotFrame(released,eligible));
    released.star269Projectiles[0].data.targetZombieId=70;
    released.star269Projectiles[0].data.targetZombieToken=0x40001;
    released.zombieIdentities={{70,0x40001},{41,0x10029},{42,0x1002a}};
    ProjectNativeStar269LiveTargets(released);
    CHECK(released.star269Projectiles[0].data.targetZombieToken==0x40001&&ValidateNativeSnapshotFrame(released,eligible));
    released.zombieIdentities[0].data=0x50001; // Same network ID, another actual generation.
    CHECK(!ValidateNativeSnapshotFrame(released,eligible));
    ProjectNativeStar269LiveTargets(released);
    CHECK(!released.star269Projectiles[0].data.targetZombieId&&!released.star269Projectiles[0].data.targetZombieToken&&ValidateNativeSnapshotFrame(released,eligible));
    // Source111 persists the actual head sprite stage independently of current
    // armor HP. Other source kinds cannot borrow this family-specific byte.
    for(uint8_t stage:{uint8_t(0),uint8_t(1),uint8_t(2)})
    {
        auto armor=frame;auto& actor=armor.sourceZombies[0].data;actor.kind=111;actor.firstArmorStage=stage;
        CHECK(NativeSourceZombieDataValid(actor,270));
        auto encoded=Encode(armor);NativeSnapshotFrame copy;NetBuffer opaque;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(encoded,eligible,kEpoch,copy,opaque),result);
        CHECK(copy.sourceZombies.size()==2&&copy.sourceZombies[0].data.kind==111&&copy.sourceZombies[0].data.firstArmorStage==stage&&opaque.mData==Body().mData);
        const size_t firstArmor=SourceRecord(encoded,41,111,0x10029);
        CHECK(encoded.mData[firstArmor+97]==stage);
        for(uint8_t invalid:{uint8_t(3),uint8_t(255)})
        {auto bad=encoded;bad.mData[firstArmor+97]=invalid;RejectWireAtomically(bad);}
        auto badBool=encoded;badBool.mData[firstArmor+96]=2;RejectWireAtomically(badBool); // Adjacent dieWithParent remains canonical Bool.
    }
    for(uint8_t stage:{uint8_t(1),uint8_t(2),uint8_t(255)})
    {auto bad=frame;bad.sourceZombies[0].data.firstArmorStage=stage;CHECK(!NativeSourceZombieDataValid(bad.sourceZombies[0].data,270));RejectFrame(bad);}
    // Attached source104 head uses the actual native reanimation snapshot.
    // A corrupt optional field must not expose any partial actor/body update.
    auto paper=frame;auto& actor=paper.sourceZombies[0].data;actor.kind=104;
    actor.paperShootTicks=75;actor.paperShootEvent=1;
    auto& head=actor.paperHead;head.mPresent=true;head.mFrameStart=5;head.mFrameCount=12;
    head.mAnimTime=.625f;head.mAnimRate=36;head.mLoopType=3;head.mLoopCount=0;
    auto paperWire=Encode(paper);NativeSnapshotFrame paperCopy;NetBuffer paperBody;
    FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(paperWire,eligible,kEpoch,paperCopy,paperBody),result);
    CHECK(paperCopy.sourceZombies[0].data.paperShootTicks==75&&paperCopy.sourceZombies[0].data.paperShootEvent==1&&
        paperCopy.sourceZombies[0].data.paperHead.mPresent&&paperCopy.sourceZombies[0].data.paperHead.mAnimTime==.625f&&
        paperCopy.sourceZombies[0].data.paperHead.mFrameStart==5&&Encode(paperCopy).mData==paperWire.mData);
    const size_t paperRecord=SourceRecord(paperWire,41,104,0x10029);
    for(int fault=0;fault<11;++fault)
    {
        auto bad=paperWire;
        if(fault==0)bad.mData[paperRecord+100]=76;
        if(fault==1)bad.mData[paperRecord+101]=3;
        if(fault==2)bad.mData[paperRecord+102]=2;
        if(fault==3)bad.mData[paperRecord+103]=2;
        if(fault==4)PutU16(bad,paperRecord+106,0);
        if(fault==5)PutF32(bad,paperRecord+108,(std::numeric_limits<float>::quiet_NaN)());
        if(fault==6)PutF32(bad,paperRecord+108,1.01f);
        if(fault==7)PutF32(bad,paperRecord+112,(std::numeric_limits<float>::infinity)());
        if(fault==8)bad.mData[paperRecord+116]=6;
        if(fault==9)bad.mData[paperRecord+102]=0; // Noncanonical absent head.
        if(fault==10)PutU16(bad,paperRecord+2,0); // Other kind cannot borrow104's head.
        RejectWireAtomically(bad);
    }
    auto stoppedVehicle=frame;stoppedVehicle.sourceZombies[0].data.kind=18;
    stoppedVehicle.sourceZombies[0].data.vehicleStopped=true;
    auto stoppedWire=Encode(stoppedVehicle);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(stoppedWire,eligible,kEpoch,paperCopy,paperBody),result);
    CHECK(paperCopy.sourceZombies[0].data.vehicleStopped);
    auto corruptStopped=stoppedWire;corruptStopped.mData[SourceRecord(stoppedWire,41,18,0x10029)+149]=2;RejectWireAtomically(corruptStopped);
    corruptStopped=stoppedWire;PutU16(corruptStopped,SourceRecord(stoppedWire,41,18,0x10029)+2,0);RejectWireAtomically(corruptStopped);
    std::printf("[ %s ] Fusion.SourceZombieWireTransactional checks=%d failures=%d\n",
        result.mFailures?"  FAILED  ":"       OK ",result.mChecks,result.mFailures);
    return result;
}
