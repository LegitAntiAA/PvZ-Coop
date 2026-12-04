#include "NativeSnapshotFixture41.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Fusion/FusionSplitShooterRules.h"
#include "../../Lawn/Fusion/FusionStraightProjectileRules.h"
#include "../../Lawn/Fusion/FusionRecipe.h"
#include "../../Lawn/Fusion/FusionAction266Rules.h"
#include "../../Lawn/Net/NetCommon.h"
#include <cstdio>
#include <cstring>
#include <initializer_list>
#include <limits>
using namespace LawnFusion;
using LawnNet::NetBuffer;
namespace {
int checks,failures;
#define C(x) do{++checks;if(!(x)){++failures;std::printf("SOURCE110 fail line=%d %s\n",__LINE__,#x);}}while(0)
const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f},{1,false,50,7.5f}};
NativeSnapshotFrame Frame(uint16_t kind)
{
    FusionSeedBank bank;C(bank.Open(19,1,eligible,1));C(bank.Choose(19,0,0,false));C(bank.Choose(19,0,1,false));
    C(bank.SetReady(19,0,true));C(bank.CommitIntro(19));C(bank.BeginPlaying(19));
    NativeSnapshotFrame f;f.epoch=19;f.selectionCommitted=true;f.selection=bank.State();
    for(const auto& p:f.selection.packets){NativePacketData d;d.selectionId=p.id;d.kind=p.kind;d.owner=p.owner;d.price=p.price;d.rechargeSeconds=p.rechargeSeconds;f.packets.push_back({uint16_t(p.id+10),d});}
    NativePlantData p;p.kind=kind;p.owner=LawnNet::NET_SHARED_OWNER;p.instanceToken=0x20001;
    if(SourceFreePeaTap41Kind(kind))C(TryInitSourceFreePeaTap41Clock(p.sourceAttribute41,p.sourceAttribute41));
    LawnFusion::Test::CaptureNativePlantHealthFixture41(p);f.plants={{21,p}};return f;
}
NetBuffer Encode(const NativeSnapshotFrame& f)
{NetBuffer b;b.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(f,eligible,b),b);return b;}
void Roundtrip(const NativeSnapshotFrame& f)
{
    C(ValidateNativeSnapshotFrame(f,eligible));auto wire=Encode(f),input=wire;NativeSnapshotFrame got;NetBuffer body;
    const bool decoded=DecodeNativeSnapshot(input,eligible,19,got,body);FUSION_REQUIRE_NATIVE_FIXTURE(C,decoded&&input.Remaining()==0&&got.plants.size()==1);
    if(decoded){const auto& a=f.plants[0].data;const auto& b=got.plants[0].data;
        C(a.kind==b.kind&&a.instanceToken==b.instanceToken&&a.sourceAbilityCooldown41==b.sourceAbilityCooldown41);
        C(a.sourceAttribute41.ready==b.sourceAttribute41.ready&&a.sourceAttribute41.remaining==b.sourceAttribute41.remaining&&a.sourceAttribute41.maximum==b.sourceAttribute41.maximum&&a.sourceAttribute41.last==b.sourceAttribute41.last&&a.sourceAttribute41.revision==b.sourceAttribute41.revision&&a.sourceAttribute41.completionPending==b.sourceAttribute41.completionPending);
        FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(got,eligible,body)&&body.mData==wire.mData);}
}
void Bad(const NativeSnapshotFrame& f)
{
    NetBuffer b;b.WriteU8(0x55);b.mReadPos=1;const auto saved=b.mData;
    C(!ValidateNativeSnapshotFrame(f,eligible));C(!EncodeNativeSnapshot(f,eligible,b)&&b.mData==saved&&b.mReadPos==1);
}
size_t SinglePayloadDiff(const NetBuffer& a,const NetBuffer& b)
{
    FUSION_REQUIRE_NATIVE_FIXTURE(C,a.Size()>=25&&b.Size()>=25&&(a.Size()==b.Size()&&a.Size()>24&&a.mData[6]==0&&b.mData[6]==0),0);
    size_t at=0,count=0;if(a.Size()!=b.Size())return 0;
    for(size_t i=24;i<a.Size();++i)if(a.mData[i]!=b.mData[i]){at=i;++count;}
    C(count==1);return count==1?at:0;
}
void RejectWire(NetBuffer wire)
{
    FUSION_REQUIRE_NATIVE_FIXTURE(C,wire.Size()>kNativeFusionSnapshotHeaderBytes);
    const auto hash=LawnNet::NetFnv1a32(wire.Data()+24,wire.Size()-24);
    for(int i=0;i<4;++i)wire.mData[20+i]=uint8_t(hash>>(8*i));
    NetBuffer input;input.WriteU8(0x55);input.WriteBytes(wire.Data(),wire.Size());input.mReadPos=1;const auto saved=input.mData;
    auto retained=Frame(0);retained.money=921;NetBuffer body;body.WriteU8(0x42);body.mReadPos=1;
    C(!DecodeNativeSnapshot(input,eligible,19,retained,body));
    FUSION_REQUIRE_NATIVE_FIXTURE(C,body.Size()>=1&&(input.mData==saved&&input.mReadPos==1&&retained.money==921&&retained.plants[0].data.kind==0&&body.Size()==1&&body.mData[0]==0x42&&body.mReadPos==1));
}
}
int RunFusionSource110Tests(int& total)
{
    checks=failures=0;
    // Finite current12 source policies. Flag1 aliases exact inherited
    // Zombie.SetJalaed710CE0 slot57, not an unrestricted future NPC default.
    for(uint16_t kind:{uint16_t(0),uint16_t(1),uint16_t(2),uint16_t(4),uint16_t(9),uint16_t(55),uint16_t(84),uint16_t(85),uint16_t(38),uint16_t(39),uint16_t(41),uint16_t(42)})
    {bool allowed=false;C(TryGetFusionSource41JalaPolicy(kind,allowed));C(allowed==(kind!=38&&kind!=39));}
    bool unchanged=true;C(!TryGetFusionSource41JalaPolicy(65535,unchanged)&&unchanged);

    struct Stat{uint16_t kind;int damage,cost;float recharge;const char* hash;};
    for(const auto& x:{Stat{1008,40,350,50.f,"2ec82d04f6fb1c57f3f9ae1ac8c00d571ee4e2acb9c296a7a7b74e247226797b"},
        Stat{1108,40,450,50.f,"e59af156d593c593e518aedafe15db6d96049dbb797cdf85ff3be579f8f862e0"},
        Stat{1320,30,325,7.5f,"b2bdb04e7d853150db6618a3d9a2b163d773fbcb8a1aedfd57c092575bb8e4df"},
        Stat{1321,30,425,7.5f,"bc08d67d4ec1bdf5041c48e74f77b972aab6634944b9b95566eedbd2b1512962"}})
    {
        const auto* p=FusionFindPlant(x.kind);const auto* book=FusionFindPlantAlmanac(x.kind);
        C(p&&FusionUsesSource41Plant(x.kind)&&p->damage==x.damage&&p->maxHealth==300&&p->sunCost==x.cost&&p->rechargeSeconds==x.recharge&&p->attackIntervalSeconds==1.5f);
        C(book&&!std::strcmp(book->sourceFieldsSha256,x.hash));
    }
    const uint16_t kinds[]={1008,1108,1320,1321},results[]={1108,1017,1321,1322};
    for(unsigned i=0;i<4;++i)
    {
        uint16_t result=65534;C(TryGetSourceFreePeaTap41Result(kinds[i],result)&&result==results[i]);
        auto f=Frame(kinds[i]);C(NativePlantSourceAttribute41Valid(f.plants[0].data));C(!NativePlantHasSourceAbilityCooldown41(kinds[i]));
        for(float remaining:{0.f,.25f,15.f}){auto edge=f;edge.plants[0].data.sourceAttribute41.remaining=remaining;edge.plants[0].data.sourceAttribute41.last=remaining;Roundtrip(edge);}
        for(int fault=0;fault<15;++fault)
        {
            auto bad=f;auto& p=bad.plants[0].data;
            switch(fault){case 0:p.sourceAttribute41.ready=false;break;case 1:p.sourceAttribute41.remaining=15.01f;break;case 2:p.sourceAttribute41.remaining=-.01f;break;case 3:p.sourceAttribute41.maximum=0;break;case 4:p.sourceAttribute41.last=16;break;case 5:p.sourceAttribute41.completionPending=true;break;case 6:p.sourceAttribute41.revision=1;break;case 7:p.sourceAttribute41.remaining=std::numeric_limits<float>::quiet_NaN();break;case 8:p.sourceAttributeCount41=1;break;case 9:p.sourceFurnace41.consumedIngredient=0;break;case 10:p.sourceFurnace41.awardActive=true;break;case 11:p.sourceAbilityCooldown41=1;break;case 12:p.kind=1001;break;case 13:p.kind=1322;break;case 14:p.sourceFurnace41.awardInitialNativeTick=1;break;}
            Bad(bad);
        }
        auto probe=f;probe.plants[0].data.sourceAttribute41.remaining=14.f;
        auto wire=Encode(f);const auto at=SinglePayloadDiff(wire,Encode(probe));
        if(at>=26&&wire.mData[at-2]==0&&wire.mData[at-1]==0&&wire.mData[at]==0x70&&wire.mData[at+1]==0x41)
        {wire.mData[at]=0xc0;wire.mData[at+1]=0x7f;RejectWire(wire);}else C(false);
    }
    for(uint16_t kind:{uint16_t(1319),uint16_t(1322),uint16_t(1385),uint16_t(1386),uint16_t(1387),uint16_t(1388)})
    {
        auto f=Frame(kind);C(NativePlantHasSourceAbilityCooldown41(kind));C(!SourceFreePeaTap41Kind(kind));
        for(uint16_t ticks:{uint16_t(0),uint16_t(1500)}){f.plants[0].data.sourceAbilityCooldown41=ticks;Roundtrip(f);}
        auto bad=f;bad.plants[0].data.sourceAbilityCooldown41=1501;Bad(bad);
        bad=f;C(TryInitSourceFreePeaTap41Clock({},bad.plants[0].data.sourceAttribute41));Bad(bad);
    }
    auto old=Frame(1386),oldProbe=old;oldProbe.plants[0].data.sourceAbilityCooldown41=1;
    const auto cooldownAt=SinglePayloadDiff(Encode(old),Encode(oldProbe));auto newWire=Encode(Frame(1008));
    if(cooldownAt&&cooldownAt<newWire.Size()){C(newWire.mData[cooldownAt]==0);newWire.mData[cooldownAt]=1;RejectWire(newWire);}else C(false);
    auto cherry=GetFusionSource41SplitEmissionSpecs(1108),jala=GetFusionSource41SplitEmissionSpecs(1321);C(cherry.size()==3&&jala.size()==3);
    if(cherry.size()==3&&jala.size()==3)for(unsigned i=0;i<3;++i)
    {
        C(cherry[i].sourceReportsPlant&&jala[i].sourceReportsPlant==(i!=1));
        C(cherry[i].sourcePlaySound==(i!=1)&&jala[i].sourcePlaySound==(i!=1));
        C(cherry[i].projectileKind==1&&jala[i].projectileKind==175);
        C(cherry[i].specialType==(i==1?0:1)&&jala[i].specialType==(i==1?0:1));
        C(!std::strcmp(cherry[i].sourceMuzzleNodePath,i==1?"Shoot":"PeaShooter_Head/Shoot2"));
        auto wrong=jala[i];wrong.sourceReportsPlant=!wrong.sourceReportsPlant;C(!FusionSplitEmissionValid(1321,wrong));
        wrong=jala[i];wrong.sourcePlaySound=!wrong.sourcePlaySound;C(!FusionSplitEmissionValid(1321,wrong));
    }
    for(unsigned phase=0;phase<6;++phase)
    {
        C(FusionSource41SharedProjectilePhaseValid(175,phase,MOTION_STRAIGHT)==(phase==0||phase==2));
        C(FusionSource41SharedProjectilePhaseValid(175,phase,MOTION_BACKWARDS)==(phase==1));
        C(!FusionSource41SharedProjectilePhaseValid(175,phase,MOTION_THREEPEATER));
        C(FusionSource41SharedProjectilePhaseValid(227,phase,MOTION_STRAIGHT)==(phase==0));
    }
    NativeProjectileData rear;rear.kind=175;rear.damage=30;rear.specialType=1;rear.sourceRevision41=true;rear.sourceFromType41=1321;rear.sourceMovingWay41=7;
    C(NativeProjectileMetadataValid(rear,PROJECTILE_PEA,MOTION_BACKWARDS));
    auto wrong=rear;wrong.sourceMovingWay41=0;C(!NativeProjectileMetadataValid(wrong,PROJECTILE_PEA,MOTION_BACKWARDS));
    wrong=rear;wrong.sourceRevision41=false;wrong.sourceFromType41=-1;wrong.sourceMovingWay41=0;C(!NativeProjectileMetadataValid(wrong,PROJECTILE_PEA,MOTION_BACKWARDS));
    auto returned=rear;returned.specialType=2;returned.sourceMovingWay41=0;C(NativeProjectileMetadataValid(returned,PROJECTILE_PEA,MOTION_STRAIGHT));
    returned.sourceMovingWay41=7;C(!NativeProjectileMetadataValid(returned,PROJECTILE_PEA,MOTION_STRAIGHT));
    uint8_t next=255;C(TryAdvanceFusionSplitProjectilePhase(-10.,-10.,1,next)&&next==1);C(TryAdvanceFusionSplitProjectilePhase(-10.001,-10.,1,next)&&next==2);
    total+=checks;std::printf("SOURCE110 checks=%d failures=%d nativeRuntime=NotExecuted\n",checks,failures);return failures;
}
