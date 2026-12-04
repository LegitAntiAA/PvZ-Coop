#include "../Lawn/Fusion/FusionNativeEquipment268.h"
#include "../Lawn/Fusion/FusionNativeWire.h"
#include "../Lawn/Net/NetCommon.h"
#include "NetProtocolTests/NativeSnapshotFixture41.h"
#include "../Lawn/Fusion/FusionPlantTags41.h"
#include <cstdio>
// Pure family-state admission and the current shared native metadata codec.
int RunFusionNativeEquipment268Tests(int& checks)
{
    using namespace LawnFusion;int failures=0;checks=0;
    const auto check=[&](bool value,int line){++checks;if(!value){++failures;std::printf("FusionNativeEquipment268Tests:%d failed\n",line);}};
#define CHECK(x) check(bool(x),__LINE__)
    NativeEquipmentPlantState s;
    CHECK(NativeEquipmentPlantStateValid(25,s));CHECK(!NativeEquipmentPlantStateValid(26,s));
    s.componentSize=0;CHECK(!NativeEquipmentPlantStateValid(1092,s));s.componentSize=1024;CHECK(NativeEquipmentPlantStateValid(1092,s));
    s.componentSize=1025;CHECK(!NativeEquipmentPlantStateValid(1092,s));s.componentSize=1;
    s.retainedRowRange=5;CHECK(NativeEquipmentPlantStateValid(1100,s));CHECK(!NativeEquipmentPlantStateValid(25,s));s.retainedRowRange=2;
    s.targetItemId=7;CHECK(!NativeEquipmentPlantStateValid(25,s));s.targetItemToken=0x10007;
    CHECK(NativeEquipmentPlantStateValid(25,s));CHECK(!NativeEquipmentPlantStateValid(1154,s));
    s.targetItemId=0;s.targetItemToken=0;s.lastCapturedType=FusionEquipmentType::None;CHECK(!NativeEquipmentPlantStateValid(25,s));
    s.lastCapturedType=FusionEquipmentType::Helmet;CHECK(NativeEquipmentPlantStateValid(25,s));CHECK(!NativeEquipmentPlantStateValid(1092,s));
    s.lastCapturedType=FusionEquipmentType::Bucket;s.seaCallbacks=2;CHECK(NativeEquipmentPlantStateValid(1101,s));
    s.seaCallbacks=3;CHECK(!NativeEquipmentPlantStateValid(1101,s));s.seaGrown=true;CHECK(NativeEquipmentPlantStateValid(1101,s));
    CHECK(!NativeEquipmentPlantStateValid(25,s));s.seaCallbacks=0;s.seaGrown=false;
    s.pendingItemDraw=0;CHECK(NativeEquipmentPlantStateValid(1154,s));CHECK(!NativeEquipmentPlantStateValid(25,s));
    // Source SunMagnetShroom.AnimProduce5CD5F0 chooses one of six entries.
    // The separate reference weighted producer still has ten choices.
    for(int draw=0;draw<6;++draw){s.pendingItemDraw=int8_t(draw);CHECK(NativeEquipmentPlantStateValid(1154,s));}
    for(int draw=6;draw<=10;++draw){s.pendingItemDraw=int8_t(draw);CHECK(!NativeEquipmentPlantStateValid(1154,s));}

    const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f}};
    FusionSeedBank bank;
    CHECK(bank.Open(268,1,eligible,1,1) && bank.Choose(268,0,0,false) && bank.SetReady(268,0,true) &&
        bank.CommitIntro(268) && bank.BeginPlaying(268));
    NativeSnapshotFrame frame;frame.epoch=268;frame.selectionCommitted=true;frame.selection=bank.State();
    for(const auto& selected:frame.selection.packets)
    {
        NativePacketData packet;packet.selectionId=selected.id;packet.kind=selected.kind;packet.isExtra=selected.isExtra;
        packet.owner=selected.owner;packet.randomOrigin=selected.randomOrigin;packet.price=selected.price;packet.rechargeSeconds=selected.rechargeSeconds;
        frame.packets.push_back({100,packet});
    }
    // Real equipment Pumpkins retain the common Defender thirds stage in the
    // same native Plant record; component metadata must not force stage zero.
    // Independent4.1 plant facts: actual maxHP and attack; the first four
    // own MagnetPumpkin's6s attribute clock, IFVPumpkin935 does not.
    struct PumpkinFixture {uint16_t kind;int maximum,damage;bool magnetClock;};
    const PumpkinFixture pumpkins[]={{1092,4000,20,true},{1097,8000,0,true},
        {1098,4000,0,true},{1099,4000,0,true},{935,8000,0,false}};
    for(const auto& fixture:pumpkins)
    {
        const uint16_t kind=fixture.kind;
        NativePlantData plant;plant.kind=kind;plant.instanceToken=0x10000u+kind;plant.owner=LawnNet::NET_SHARED_OWNER;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,TryInitializeSourcePlantAttack41(
            SourcePlantAttack41Policy::DamageOnly,fixture.damage,0,0,plant.sourceAttack41),failures);
        plant.sourceDamage41.ready=true;
        FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,Source41Generated::TryGetPlantTags41(kind,plant.sourceTags41),failures);
        plant.sourceTagsReady41=true;
        if(fixture.magnetClock)plant.sourceAttribute41={true,6.f,-1.f,0.f,false,0};
        LawnFusion::Test::CaptureNativePlantHealthFixture41(plant,fixture.maximum,fixture.maximum);
        frame.plants={{201,plant}};frame.equipmentPlants={{201,NativeEquipmentPlantState{}}};
        for(uint8_t stage:{uint8_t(0),uint8_t(1),uint8_t(2)})
        {
            frame.plants[0].data.damageStage=stage;
            const int health=stage==0?fixture.maximum:stage==1?fixture.maximum/2:fixture.maximum/4;
            LawnFusion::Test::CaptureNativePlantHealthFixture41(frame.plants[0].data,health,fixture.maximum);
            CHECK(ValidateNativeSnapshotFrame(frame,eligible));
            LawnNet::NetBuffer wire;wire.WriteU16(0xa55a);
            CHECK(EncodeNativeSnapshot(frame,eligible,wire));
            NativeSnapshotFrame decoded;LawnNet::NetBuffer body;
            CHECK(DecodeNativeSnapshot(wire,eligible,268,decoded,body));
            CHECK(wire.Remaining()==0 && decoded.plants.size()==1 && decoded.plants[0].data.kind==kind &&
                decoded.plants[0].data.damageStage==stage &&
                decoded.plants[0].data.sourceSnapshotHealth41==health &&
                decoded.plants[0].data.sourceSnapshotMaximum41==fixture.maximum && decoded.equipmentPlants.size()==1 &&
                decoded.equipmentPlants[0].data.componentSize==1 && body.Size()==2 && body.mData[0]==0x5a && body.mData[1]==0xa5);
        }
        frame.plants[0].data.damageStage=3;
        CHECK(!ValidateNativeSnapshotFrame(frame,eligible));
        LawnNet::NetBuffer unchanged;unchanged.WriteU16(0xa55a);const auto original=unchanged.mData;
        CHECK(!EncodeNativeSnapshot(frame,eligible,unchanged) && unchanged.mReadPos==0 && unchanged.mData==original);
    }
#undef CHECK
    std::printf("FusionNativeEquipment268Tests checks=%d failures=%d\n",checks,failures);return failures;
}
