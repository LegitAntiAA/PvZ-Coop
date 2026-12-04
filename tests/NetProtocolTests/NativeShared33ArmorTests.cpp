#include "NativeSnapshotFixture41.h"
#include "NativeShared33ArmorTests.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Net/NetCommon.h"
#include <cstdio>
using namespace LawnFusion;
using LawnNet::NetBuffer;
namespace {
int checks,failures;
#define C(x) do{++checks;if(!(x)){++failures;std::printf("ARMOR33 fail line=%d %s\n",__LINE__,#x);}}while(0)
const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f},{1,false,50,7.5f}};
NativeSnapshotFrame Frame(){
 FusionSeedBank bank;bank.Open(19,1,eligible,1);bank.Choose(19,0,0,false);bank.Choose(19,0,1,false);
 bank.SetReady(19,0,true);bank.CommitIntro(19);bank.BeginPlaying(19);
 NativeSnapshotFrame f;f.epoch=19;f.selectionCommitted=true;f.selection=bank.State();
 for(const auto& p:f.selection.packets){NativePacketData d;d.selectionId=p.id;d.kind=p.kind;d.owner=p.owner;d.price=p.price;d.rechargeSeconds=p.rechargeSeconds;f.packets.push_back({uint16_t(p.id+10),d});}
 NativeSourceZombieData z;z.kind=0;z.instanceToken=0x10029;z.originSpeed=.9f;z.health=270;
 f.sourceZombies={{41,z}};f.zombieIdentities={{41,z.instanceToken}};return f;
}
NetBuffer Encode(const NativeSnapshotFrame& f){NetBuffer b;b.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(f,eligible,b),b);return b;}
void BadFrame(const NativeSnapshotFrame& f){NetBuffer b;b.WriteU32(0x12345678);b.mReadPos=1;const auto before=b.mData;
 C(!NativeSourceZombieDataValid(f.sourceZombies[0].data,2147483647));
 C(!ValidateNativeSnapshotFrame(f,eligible));C(!EncodeNativeSnapshot(f,eligible,b)&&b.mData==before&&b.mReadPos==1);}
void BadWire(NetBuffer b){
 FUSION_REQUIRE_NATIVE_FIXTURE(C,b.Size()>=25&&(b.mData[6]==0));const auto hash=LawnNet::NetFnv1a32(b.Data()+24,b.Size()-24);for(int j=0;j<4;++j)b.mData[20+j]=uint8_t(hash>>(j*8));
 NetBuffer in;in.WriteU8(0x55);in.WriteBytes(b.Data(),b.Size());in.mReadPos=1;const auto before=in.mData;
 auto f=Frame();auto& z=f.sourceZombies[0].data;z.sourceFirstArmorType41=10;z.sourceSecondArmorType41=6;z.sourceFirstArmorPresent41=true;z.sourceSecondArmorPresent41=true;
 NetBuffer body;body.WriteU8(0x42);body.mReadPos=1;
 C(!DecodeNativeSnapshot(in,eligible,19,f,body));const auto& retained=f.sourceZombies[0].data;
 FUSION_REQUIRE_NATIVE_FIXTURE(C,body.Size()>=1&&(in.mData==before&&in.mReadPos==1&&body.Size()==1&&body.mData[0]==0x42&&body.mReadPos==1&&
 retained.instanceToken==0x10029&&retained.sourceFirstArmorType41==10&&retained.sourceSecondArmorType41==6&&retained.sourceFirstArmorPresent41&&retained.sourceSecondArmorPresent41));
}
void CorruptByte(const NativeSnapshotFrame& a,const NativeSnapshotFrame& probe,uint8_t bad){
 auto wire=Encode(a),other=Encode(probe);FUSION_REQUIRE_NATIVE_FIXTURE(C,other.Size()>=25&&wire.Size()>=25&&(wire.Size()==other.Size()&&wire.mData[6]==0&&other.mData[6]==0));
 size_t at=0,n=0;for(size_t j=24;j<wire.Size();++j)if(wire.mData[j]!=other.mData[j]){at=j;++n;}
 C(n==1);if(n==1){wire.mData[at]=bad;BadWire(wire);}
}
}
int RunNativeShared33ArmorTests(int& total){
 checks=failures=0;C(kNativeFusionSnapshotVersion==42&&LawnNet::NET_PROTOCOL_VERSION==89);
 const auto original=Frame();const auto& defaults=original.sourceZombies[0].data;
 C(defaults.sourceFirstArmorType41==0&&defaults.sourceSecondArmorType41==0&&!defaults.sourceFirstArmorPresent41&&!defaults.sourceSecondArmorPresent41);
 // Every mutable enum/presence combination is legal independently of native HP or initial kind facts.
 for(uint8_t first=0;first<=10;++first)for(uint8_t second=0;second<=6;++second)for(uint8_t flags=0;flags<4;++flags){
 auto f=original;auto& z=f.sourceZombies[0].data;z.sourceFirstArmorType41=first;z.sourceSecondArmorType41=second;
 z.sourceFirstArmorPresent41=bool(flags&1);z.sourceSecondArmorPresent41=bool(flags&2);
 C(ValidateNativeSnapshotFrame(f,eligible));auto wire=Encode(f),input=wire;NativeSnapshotFrame got;NetBuffer raw;
 const bool ok=DecodeNativeSnapshot(input,eligible,19,got,raw);FUSION_REQUIRE_NATIVE_FIXTURE(C,raw.Size()>=1&&(ok&&got.sourceZombies.size()==1&&raw.Size()==4&&raw.mData[0]==0x78&&input.Remaining()==0),failures);
 if(ok&&got.sourceZombies.size()==1){const auto& g=got.sourceZombies[0].data;
 C(g.sourceFirstArmorType41==first&&g.sourceSecondArmorType41==second&&g.sourceFirstArmorPresent41==bool(flags&1)&&g.sourceSecondArmorPresent41==bool(flags&2)&&g.instanceToken==z.instanceToken);
 FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(got,eligible,raw)&&raw.mData==wire.mData,failures);}}
 auto balloon=original;balloon.sourceZombies[0].data.kind=25;balloon.sourceZombies[0].data.sourceFirstArmorPresent41=true;
 // Same existing313 fixture construction as FusionZombieBatch313WireTests::Actor.
 if(FindFusionSourceGraph313(25)){NativeSourceGraph313Snapshot graph;C(MakeNative313GraphFixture(25,graph));balloon.sourceGraphs313={{41,graph}};}
 if(NativeHeavyZombie313BKind(25))balloon.heavyZombies313={{41,{}}};
 if(FindFusionExtendedZombie313Profile(25))balloon.extendedZombies313={{41,{}}};
 C(ValidateNativeSnapshotFrame(balloon,eligible));auto input=Encode(balloon);NativeSnapshotFrame got;NetBuffer raw;
 FUSION_REQUIRE_NATIVE_FIXTURE(C,DecodeNativeSnapshot(input,eligible,19,got,raw)&&got.sourceZombies[0].data.kind==25&&got.sourceZombies[0].data.sourceFirstArmorType41==0&&got.sourceZombies[0].data.sourceFirstArmorPresent41,failures);
 for(uint8_t bad:{uint8_t(11),uint8_t(127),uint8_t(255)}){auto f=original;f.sourceZombies[0].data.sourceFirstArmorType41=bad;BadFrame(f);}
 for(uint8_t bad:{uint8_t(7),uint8_t(127),uint8_t(255)}){auto f=original;f.sourceZombies[0].data.sourceSecondArmorType41=bad;BadFrame(f);}
 for(int field=0;field<4;++field){auto probe=original;auto& z=probe.sourceZombies[0].data;
 if(field==0)z.sourceFirstArmorType41=1;if(field==1)z.sourceSecondArmorType41=1;
 if(field==2)z.sourceFirstArmorPresent41=true;if(field==3)z.sourceSecondArmorPresent41=true;
 CorruptByte(original,probe,field==0?11:field==1?7:2);}
 total+=checks;std::printf("FNS33_ARMOR checks=%d failures=%d stubs=0 nativeRuntime=NotExecuted\n",checks,failures);return failures;
}
