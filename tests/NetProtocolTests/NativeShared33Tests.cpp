#include "NativeSnapshotFixture41.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Net/NetCommon.h"
#include <cstdio>
#include <limits>
#include <algorithm>
using namespace LawnFusion;
using LawnNet::NetBuffer;
namespace {
int checks,failures;
#define C(x) do{++checks;if(!(x)){++failures;std::printf("FNS33 failed line=%d %s\n",__LINE__,#x);}}while(0)
const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f},{1,false,50,7.5f}};
NativeSnapshotFrame Frame(){
 FusionSeedBank bank;bank.Open(19,1,eligible,1);bank.Choose(19,0,0,false);bank.Choose(19,0,1,false);
 bank.SetReady(19,0,true);bank.CommitIntro(19);bank.BeginPlaying(19);
 NativeSnapshotFrame f;f.epoch=19;f.selectionCommitted=true;f.selection=bank.State();
 for(const auto& p:f.selection.packets){NativePacketData d;d.selectionId=p.id;d.kind=p.kind;d.owner=p.owner;d.price=p.price;d.rechargeSeconds=p.rechargeSeconds;f.packets.push_back({uint16_t(p.id+10),d});}
 NativeSourceZombieData z;z.kind=0;z.instanceToken=0x10029;z.originSpeed=.9f;z.health=270;
 f.sourceZombies={{41,z}};f.zombieIdentities={{41,z.instanceToken}};
 return f;
}
NetBuffer Encode(const NativeSnapshotFrame& f){NetBuffer b;b.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(f,eligible,b),b);return b;}
void BadFrame(const NativeSnapshotFrame& f){NetBuffer b;b.WriteU32(0x12345678);b.mReadPos=1;auto old=b.mData;
 if(ValidateNativeSnapshotFrame(f,eligible))std::printf("DIAG Shared33 bad unexpectedly valid actions=%zu miasmas=%zu beams=%zu layer=%d\n",f.zombieActions.size(),f.worldMiasmas41.size(),f.worldBeams269.size(),int(f.sourceZombies.empty()?MiasmaSourceLayer41::Zombie:f.sourceZombies[0].data.collisionLayer41));C(!ValidateNativeSnapshotFrame(f,eligible));C(!EncodeNativeSnapshot(f,eligible,b)&&b.mData==old&&b.mReadPos==1);}
void BadWire(NetBuffer b){
 FUSION_REQUIRE_NATIVE_FIXTURE(C,b.Size()>=25&&(b.mData[6]==0));const auto hash=LawnNet::NetFnv1a32(b.Data()+24,b.Size()-24);
 for(int j=0;j<4;++j)b.mData[20+j]=uint8_t(hash>>(j*8));
 NetBuffer in;in.WriteU8(0x55);in.WriteBytes(b.Data(),b.Size());in.mReadPos=1;const auto saved=in.mData;
 auto f=Frame();f.money=99;f.sourceZombies[0].data.health=44.5f;NetBuffer body;body.WriteU8(0x42);body.mReadPos=1;
 C(!DecodeNativeSnapshot(in,eligible,19,f,body));
 FUSION_REQUIRE_NATIVE_FIXTURE(C,body.Size()>=1&&(in.mData==saved&&in.mReadPos==1&&f.money==99&&f.sourceZombies[0].data.health==44.5f&&body.Size()==1&&body.mData[0]==0x42&&body.mReadPos==1));
}
// Locate a source field by a valid single-byte probe, avoiding format-offset duplication.
void CorruptByte(const NativeSnapshotFrame& before,const NativeSnapshotFrame& probe,uint8_t bad){
 auto a=Encode(before),b=Encode(probe);FUSION_REQUIRE_NATIVE_FIXTURE(C,a.Size()>=25&&b.Size()>=25&&(a.Size()==b.Size()&&a.mData[6]==0&&b.mData[6]==0));
 size_t at=0,n=0;for(size_t j=24;j<a.Size();++j)if(a.mData[j]!=b.mData[j]){at=j;++n;}
 C(n==1);if(n==1){a.mData[at]=bad;BadWire(a);}
}
}
int RunNativeShared33Tests(int& total){
 checks=failures=0;C(kNativeFusionSnapshotVersion==42&&LawnNet::NET_PROTOCOL_VERSION==89);
 auto legacy=Frame();C(ValidateNativeSnapshotFrame(legacy,eligible));
 auto f=legacy;NativeZombieActionData a;a.poisonSource41=true;a.poisonLevel=9;a.poisonRemaining41=5.125f;a.poisonPulseRemaining41=.375f;
 C(TryGetFusionPoison41Mirrors({a.poisonLevel,a.poisonRemaining41,a.poisonPulseRemaining41},a.poisonTicks,a.poisonDamageTicks));
 a.sourceUltiEmbered41=true;a.sourceEmberActive41=true;a.sourceEmberRemaining41=1;a.sourceIsSmall41=true;a.sourceSmallFactor41=.7f;f.zombieActions={{41,a}};
 f.sourceZombies[0].data.collisionLayer41=MiasmaSourceLayer41::Plant;
 GarlicActionState g;g.policy=FusionGarlicPolicy::Source41;g.phase=GarlicActionPhase::Waiting;g.waitTicks=100;f.garlicZombies={{41,g}};
 f.worldMiasmas41={{501,{0x20001,87,.25f,2.5f}}};C(ValidateNativeSnapshotFrame(f,eligible));
 auto wire=Encode(f),input=wire;NativeSnapshotFrame got;NetBuffer body;FUSION_REQUIRE_NATIVE_FIXTURE(C,DecodeNativeSnapshot(input,eligible,19,got,body),failures);
 C(input.Remaining()==0&&body.Size()==4&&got.zombieActions.size()==1&&got.worldMiasmas41.size()==1);
 if(got.zombieActions.size()==1&&got.worldMiasmas41.size()==1){const auto& d=got.zombieActions[0].data;
 C(d.poisonSource41&&d.poisonLevel==9&&d.poisonTicks==513&&d.poisonDamageTicks==38&&d.poisonRemaining41==5.125f&&d.poisonPulseRemaining41==.375f);
 C(d.sourceUltiEmbered41&&d.sourceEmberActive41&&d.sourceIsSmall41&&d.sourceSmallFactor41==.7f);
 C(got.sourceZombies[0].data.collisionLayer41==MiasmaSourceLayer41::Plant&&got.garlicZombies[0].data.policy==FusionGarlicPolicy::Source41);
 C(got.worldMiasmas41[0].id==501&&got.worldMiasmas41[0].data.instanceToken==0x20001&&got.worldMiasmas41[0].data.ageTicks==87&&got.worldMiasmas41[0].data.pulseRemaining==.25f&&got.worldMiasmas41[0].data.lifeSeconds==2.5f);
 auto again=body;FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(got,eligible,again)&&again.mData==wire.mData,failures);}
 for(int v=0;v<16;++v){auto bad=f;auto& d=bad.zombieActions[0].data;
 if(v==0)++d.poisonTicks;if(v==1)++d.poisonDamageTicks;if(v==2)d.poisonSource41=false;
 if(v==3)d.poisonRemaining41=-1;if(v==4)d.poisonPulseRemaining41=1.1f;
 if(v==5)d.sourceIsSmall41=false;if(v==6)d.sourceSmallFactor41=0;if(v==7)d.sourceSmallFactor41=1.01f;
 if(v==8)d.sourceSmallFactor41=std::numeric_limits<float>::quiet_NaN();
 if(v==9)bad.sourceZombies.clear();if(v==10)bad.zombieIdentities.clear();if(v==11)++bad.zombieIdentities[0].data;
 if(v==12)bad.sourceZombies[0].data.collisionLayer41=static_cast<MiasmaSourceLayer41>(2);
 if(v==13)bad.garlicZombies[0].data.policy=static_cast<FusionGarlicPolicy>(2);
 if(v==14)bad.garlicZombies[0].id=42;if(v==15)bad.zombieActions[0].id=42;BadFrame(bad);}
 for(float factor:{.5f,.7f,1.f}){auto ok=f;ok.zombieActions[0].data.sourceSmallFactor41=factor;C(ValidateNativeSnapshotFrame(ok,eligible));}
 auto noTraits=legacy;noTraits.zombieActions={{41,{}}};C(ValidateNativeSnapshotFrame(noTraits,eligible));
 auto probe=noTraits;probe.zombieActions[0].data.sourceIsSmall41=true;CorruptByte(noTraits,probe,2);
 probe=legacy;probe.sourceZombies[0].data.collisionLayer41=MiasmaSourceLayer41::Plant;CorruptByte(legacy,probe,2);
 probe=f;probe.garlicZombies[0].data.policy=FusionGarlicPolicy::Reference231;CorruptByte(f,probe,2);
 for(int v=0;v<9;++v){auto bad=f;auto& m=bad.worldMiasmas41[0].data;
 if(v==0)m.ageTicks=-1;if(v==1)m.instanceToken=0;if(v==2)m.lifeSeconds=6.01f;if(v==3)m.pulseRemaining=-.01f;
 if(v==4)m.lifeSeconds=std::numeric_limits<float>::quiet_NaN();if(v==5)bad.worldMiasmas41.push_back(bad.worldMiasmas41[0]);
 if(v==6)bad.worldMiasmas41.push_back({502,m});
 if(v==7){NativeProjectileData q;q.kind=0;bad.projectiles={{501,q}};}
 if(v==8){NativeWorld269BeamState q;q.instanceToken=m.instanceToken;q.ownerId=7;q.ownerToken=0x10007;bad.worldBeams269={{601,q}};}BadFrame(bad);}
 // Each collision test starts with two independently valid real AUX metadata domains.
 auto domains=f;NativeWorld269BeamState beam;beam.instanceToken=0x30001;beam.ownerId=7;beam.ownerToken=0x10007;
 domains.worldBeams269={{601,beam}};C(ValidateNativeSnapshotFrame(domains,eligible));
 auto alias=domains;alias.worldBeams269[0].id=501;BadFrame(alias);
 alias=domains;alias.worldBeams269[0].data.instanceToken=0x20001;BadFrame(alias);
 NativeWorldRemainder269AuxState aux;aux.family=NativeWorldRemainder269Family::Meteorite;aux.instanceToken=0x40001;
 domains.worldRemainder269Aux={{701,aux}};C(ValidateNativeSnapshotFrame(domains,eligible));
 alias=domains;alias.worldRemainder269Aux[0].id=501;BadFrame(alias);
 alias=domains;alias.worldRemainder269Aux[0].data.instanceToken=0x20001;BadFrame(alias);
 NativeProjectileData pea;domains.projectiles={{801,pea}};C(ValidateNativeSnapshotFrame(domains,eligible));
 alias=domains;alias.projectiles[0].id=501;BadFrame(alias);
 auto six=legacy;for(int j=0;j<6;++j)six.worldMiasmas41.push_back({uint16_t(501+j),{uint32_t(0x20001+j),1000000,1,0}});
 C(ValidateNativeSnapshotFrame(six,eligible));
 // FNS42 represents up to30 additional managed clouds plus the actual row
 // count, with an absolute vector encoding bound36. Six is no longer the cap.
 const int capacity=30+NativeFusionRowsForBackground(six.background);
 for(int j=6;j<capacity;++j)six.worldMiasmas41.push_back({uint16_t(501+j),{uint32_t(0x20001+j),0,1,0}});
 C(ValidateNativeSnapshotFrame(six,eligible));six.worldMiasmas41.push_back({uint16_t(501+capacity),{0x30001,0,1,0}});BadFrame(six);
 auto age=f;age.worldMiasmas41[0].data.ageTicks=(std::numeric_limits<int>::max)();C(ValidateNativeSnapshotFrame(age,eligible));
 auto forged=wire;const auto meta=uint32_t(forged.mData[8])|(uint32_t(forged.mData[9])<<8)|(uint32_t(forged.mData[10])<<16)|(uint32_t(forged.mData[11])<<24);
 NetBuffer prefix;prefix.WriteU16(501);prefix.WriteU32(0x20001);prefix.WriteI32(87);prefix.WriteF32(.25f);prefix.WriteF32(2.5f);
 const auto end=forged.mData.begin()+24+meta;
 const auto actual=std::search(forged.mData.begin()+24,end,prefix.mData.begin(),prefix.mData.end());
 FUSION_REQUIRE_NATIVE_FIXTURE(C,actual!=end,failures);
 C(std::search(actual+1,end,prefix.mData.begin(),prefix.mData.end())==end);
 // id2/token4 precede the actual signed age I32, including its sign byte.
 forged.mData[size_t(actual-forged.mData.begin())+6+3]=0x80;BadWire(forged);
 NativeWorld269Miasma41State out{9,9,.9f,5},src{0x20001,2,.5f,1};
 C(TryCaptureNativeMiasma41(src,0x20001,321,0,0,0,0,out)&&out.ageTicks==321&&out.instanceToken==src.instanceToken);
 for(int v=0;v<7;++v){out={9,9,.9f,5};const auto before=out;
 C(!TryCaptureNativeMiasma41(src,v==0?0x20002:0x20001,v==1?-1:321,v==2?1.f:0.f,v==3?1.f:0.f,v==4?1.f:0.f,v==5?1.f:v==6?std::numeric_limits<float>::quiet_NaN():0.f,out));
 C(out.instanceToken==before.instanceToken&&out.ageTicks==before.ageTicks&&out.pulseRemaining==before.pulseRemaining&&out.lifeSeconds==before.lifeSeconds);}
 for(int v=0;v<14;++v){const bool ok=NativeMiasma41RawValid(v==0?4:6,v==1?6:3,v==2?PROJECTILE_SNOWPEA:PROJECTILE_PEA,v==3?MOTION_STRAIGHT:MOTION_STAR,
 v==4?3000:400,v==5?std::numeric_limits<float>::quiet_NaN():250,v==6?1:0,v==7?269:270,v==8?1:0,v==9?1:0,v==10?2:1,v==11?998:999,999);C(ok==(v>=12));}
 uint8_t rows=0;for(int row=0;row<6;++row)C(TryRegisterNativeMiasma41Row(row,6,rows));C(rows==63);C(!TryRegisterNativeMiasma41Row(3,6,rows)&&rows==63);C(!TryRegisterNativeMiasma41Row(-1,6,rows)&&rows==63);
 total+=checks;std::printf("FNS33_SHARED checks=%d failures=%d stubs=0 nativeRuntime=NotExecuted\n",checks,failures);return failures;
}
