#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Fusion/FusionPlantAttack41Timeline.h"
#include "../../Lawn/Net/NetCommon.h"
#include <cstdio>
#include <initializer_list>
#include <limits>
using namespace LawnFusion;
using LawnNet::NetBuffer;
namespace {
int checks,failures;
#define C(x) do{++checks;if(!(x)){++failures;std::printf("SOURCE35 fail line=%d %s\n",__LINE__,#x);}}while(0)
const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f},{1,false,50,7.5f}};
NativeSnapshotFrame Frame(uint16_t kind)
{
    FusionSeedBank bank;bank.Open(19,1,eligible,1);bank.Choose(19,0,0,false);bank.Choose(19,0,1,false);
    bank.SetReady(19,0,true);bank.CommitIntro(19);bank.BeginPlaying(19);
    NativeSnapshotFrame f;f.epoch=19;f.selectionCommitted=true;f.selection=bank.State();
    for(const auto& p:f.selection.packets){NativePacketData d;d.selectionId=p.id;d.kind=p.kind;d.owner=p.owner;d.price=p.price;d.rechargeSeconds=p.rechargeSeconds;f.packets.push_back({uint16_t(p.id+10),d});}
    NativePlantData plant;plant.kind=kind;plant.owner=LawnNet::NET_SHARED_OWNER;plant.instanceToken=0x20001;
    // A snapshot carries captured native HP, including for an otherwise unbound
    // Source actor. Zero maximum is an uncaptured initializer, not an adoptable frame.
    plant.sourceSnapshotHealth41=300;plant.sourceSnapshotMaximum41=300;
    if(kind==1425)
    {
        plant.animationSpeed=.904202104f; // Actual first native birth; legacy fallback rejected it.
        plant.sourceDamage41.ready=true;plant.sourceTagsReady41=true;
        C(TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy::PeaScaredy1425,20,1.5f,.75f,plant.sourceAttack41));
        C(TryInitializeSourceAttackTimeline41(plant.sourceAttack41));
    }
    if(FindSourceFurnace41Profile(kind))
    {
        plant.animationSpeed=1.0875f;
        plant.sourceAttribute41.ready=true;
        C(TryAssignSourceAttributeCountdown41(plant.sourceAttribute41,3.f,plant.sourceAttribute41));
        C(TryInitSourceFurnace41(kind,plant.sourceFurnace41,plant.sourceAttributeCount41));
    }
    f.plants={{21,plant}};return f;
}
NetBuffer Encode(const NativeSnapshotFrame& f)
{
    NetBuffer b;b.WriteU32(0x12345678);C(EncodeNativeSnapshot(f,eligible,b));return b;
}
void Bad(const NativeSnapshotFrame& f)
{
    NetBuffer b;b.WriteU8(0x55);const auto saved=b.mData;
    C(!ValidateNativeSnapshotFrame(f,eligible));
    // Exercise malformed-state rejection with a valid writer cursor as well as
    // retaining the original read-cursor transactionality check below.
    C(!EncodeNativeSnapshot(f,eligible,b)&&b.mData==saved&&b.mReadPos==0);
    b.mReadPos=1;
    C(!EncodeNativeSnapshot(f,eligible,b)&&b.mData==saved&&b.mReadPos==1);
}
void Roundtrip(const NativeSnapshotFrame& f)
{
    C(ValidateNativeSnapshotFrame(f,eligible));
    auto wire=Encode(f),input=wire;NativeSnapshotFrame got;NetBuffer body;
    const bool decoded=DecodeNativeSnapshot(input,eligible,19,got,body);C(decoded&&input.Remaining()==0&&got.plants.size()==1);
    if(decoded){C(EncodeNativeSnapshot(got,eligible,body)&&body.mData==wire.mData);}
}
void RejectWire(NetBuffer wire)
{
    const bool encoded=wire.Size()>kNativeFusionSnapshotHeaderBytes&&wire.mData[6]==0;
    C(encoded);if(!encoded)return; // Retain the failure; never checksum a failed encode.
    const auto checksum=LawnNet::NetFnv1a32(wire.Data()+24,wire.Size()-24);
    for(int i=0;i<4;++i)wire.mData[20+i]=uint8_t(checksum>>(8*i));
    NetBuffer input;input.WriteU8(0x55);input.WriteBytes(wire.Data(),wire.Size());input.mReadPos=1;
    const auto saved=input.mData;auto retained=Frame(0);retained.money=123;NetBuffer body;body.WriteU8(0x42);body.mReadPos=1;
    C(!DecodeNativeSnapshot(input,eligible,19,retained,body));
    C(input.mData==saved&&input.mReadPos==1&&retained.money==123&&retained.plants[0].data.kind==0&&body.Size()==1&&body.mData[0]==0x42&&body.mReadPos==1);
}
void CorruptSingleByte(const NativeSnapshotFrame& f,const NativeSnapshotFrame& probe,uint8_t invalid)
{
    auto wire=Encode(f),other=Encode(probe);
    const bool comparable=wire.Size()>kNativeFusionSnapshotHeaderBytes&&wire.Size()==other.Size()&&wire.mData[6]==0;
    C(comparable);if(!comparable)return;
    size_t at=0,count=0;for(size_t i=24;i<wire.Size();++i)if(wire.mData[i]!=other.mData[i]){at=i;++count;}
    C(count==1);if(count!=1)return;wire.mData[at]=invalid;RejectWire(wire);
}
}
int RunNativeSource35Tests(int& total)
{
    checks=failures=0;C(kNativeFusionSnapshotVersion==42&&LawnNet::NET_PROTOCOL_VERSION==89);
    Roundtrip(Frame(0));
    auto dying=Frame(0);dying.plants[0].data.sourceSnapshotHealth41=0;Roundtrip(dying);
    auto uncaptured=Frame(0);uncaptured.plants[0].data.sourceSnapshotMaximum41=0;Bad(uncaptured);
    auto negativeHealth=Frame(0);negativeHealth.plants[0].data.sourceSnapshotHealth41=-1;Bad(negativeHealth);
    auto mutablePlant=Frame(1425);
    auto& s=mutablePlant.plants[0].data.sourceAttack41;
    SourceAttackEmission41 emission;
    for(int i=0;i<30;++i)C(TrySource1425Shot41(s,emission));
    C(TryAddSourceJalaCornLease41(s,3.f));C(TryAddSourceJalaCornLease41(s,6.f));
    C(TrySetSourceAttackTimelineInputs41(s,true,false));
    float advanced=0;bool event=false;C(TryStepSourceAttackTimeline41(s,1.f,.1f,advanced,event));
    s.parent.onShootTimes=7;s.parent.fastShoot=true;s.parent.fastShootTimer=.2f;
    Roundtrip(mutablePlant);
    for(float speed:{.9f,1.1f})
    {auto boundary=mutablePlant;boundary.plants[0].data.animationSpeed=speed;Roundtrip(boundary);}
    for(float speed:{.8999f,1.1001f,std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()})
    {auto invalid=mutablePlant;invalid.plants[0].data.animationSpeed=speed;Bad(invalid);}
    auto initializing=mutablePlant;initializing.plants[0].data.sourceAttack41.timeline={};
    C(NativePlantSourceAttack41Valid(initializing.plants[0].data));
    Bad(initializing); // Valid initializer prefix must never reach client adoption.
    auto missingDamage=mutablePlant;missingDamage.plants[0].data.sourceDamage41.ready=false;Bad(missingDamage);
    auto missingTags=mutablePlant;missingTags.plants[0].data.sourceTagsReady41=false;Bad(missingTags);
    // Current SDK preserves direct Damage assignment and independent dictionary
    // entries. These valid states must round-trip without recomputing the cache.
    auto assigned=mutablePlant;
    C(TryAssignSourcePlantDamage41(assigned.plants[0].data.sourceAttack41,s.damage+1));Roundtrip(assigned);
    auto dictionary=mutablePlant;
    C(TryModifySourcePlantDamage41(dictionary.plants[0].data.sourceAttack41,53,0.f));Roundtrip(dictionary);
    for(int i=0;i<11;++i)
    {
        auto bad=mutablePlant;auto& a=bad.plants[0].data.sourceAttack41;
        if(i==0)a.baseDamage=21;if(i==1)a.damage=-1;if(i==2)a.policy=SourcePlantAttack41Policy::GatlingDoom930;
        if(i==3)a.damageCount=uint8_t(a.damageEntries.size()+1);if(i==4)a.jalaRemaining[0]=-1;if(i==5)a.timeline.phase=SourceAttackPhase41(255);
        if(i==6)a.parent.dreamTime=std::numeric_limits<float>::quiet_NaN();if(i==7)a.parent.fastShootTimer=1.1f;
        if(i==8)bad.plants[0].data.kind=0;if(i==9)a.timeline.ready=false;if(i==10)a.jalaRemaining.resize(65536,3.f);
        Bad(bad);
    }
    auto probe=mutablePlant;probe.plants[0].data.sourceAttack41.timeline.nearZombie=!probe.plants[0].data.sourceAttack41.timeline.nearZombie;
    // Source's unchecked int32 shot counter may wrap through negative values.
    auto wrapped=mutablePlant;wrapped.plants[0].data.sourceAttack41.parent.onShootTimes=(std::numeric_limits<int32_t>::min)();Roundtrip(wrapped);
    CorruptSingleByte(mutablePlant,probe,2);
    for(uint16_t kind:{35,1223,1224,1225,1226,1265,1480,1481,1482,1483})
    {
        auto f=Frame(kind);Roundtrip(f);
        if(kind!=35)
        {
            auto& p=f.plants[0].data;p.sourceAttributeCount41=1;p.sourceFurnace41.consumedIngredient=FindSourceFurnace41Profile(kind)->ingredient;
            C(TryStartSourceFurnace41Award(kind,p.sourceFurnace41,0xffffffffu,p.sourceFurnace41));
            p.sourceFurnace41.awardElapsed=.99f;p.sourceAttribute41.revision=0xffffffffu;
            Roundtrip(f);probe=f;probe.plants[0].data.sourceFurnace41.awardActive=false;probe.plants[0].data.sourceFurnace41.awardElapsed=0;probe.plants[0].data.sourceFurnace41.awardInitialNativeTick=0;
        }
        for(int i=0;i<10;++i)
        {
            auto bad=f;auto& p=bad.plants[0].data;
            if(i==0)p.sourceAttribute41.ready=false;if(i==1)p.sourceAttributeCount41=-1;if(i==2)p.sourceAttributeCount41=61;
            if(i==3)p.sourceAttribute41.remaining=std::numeric_limits<float>::infinity();if(i==4)p.sourceAttribute41.last=std::numeric_limits<float>::quiet_NaN();
            if(i==5)p.sourceFurnace41.consumedIngredient=9999;if(i==6)p.sourceFurnace41.awardElapsed=1;
            if(i==7)p.sourceFurnace41.awardElapsed=-.01f;if(i==8)p.sourceFurnace41.awardActive=false,p.sourceFurnace41.awardInitialNativeTick=1;
            if(i==9)p.kind=0;Bad(bad);
        }
        auto readyProbe=f;readyProbe.plants[0].data.sourceAttribute41.completionPending=!readyProbe.plants[0].data.sourceAttribute41.completionPending;
        CorruptSingleByte(f,readyProbe,2);
    }
    auto wire=Encode(Frame(0));
    C(wire.Size()>kNativeFusionSnapshotHeaderBytes);
    if(wire.Size()>kNativeFusionSnapshotHeaderBytes){wire.mData[4]=34;wire.mData[5]=0;RejectWire(wire);}
    total+=checks;std::printf("FNS35_SOURCE checks=%d failures=%d stubs=0 nativeRuntime=NotExecuted\n",checks,failures);return failures;
}
