#include "NativeSnapshotFixture41.h"
#include "NativeSource34Tests.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include "../../Lawn/Net/NetCommon.h"
#include <cstdio>
#include <limits>
using namespace LawnFusion;using LawnNet::NetBuffer;
namespace {
int checks,failures;
#define C(x) do{++checks;if(!(x)){++failures;std::printf("SOURCE34 fail line=%d %s\n",__LINE__,#x);}}while(0)
const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f},{1,false,50,7.5f}};
NativeSnapshotFrame Frame(){
 FusionSeedBank bank;bank.Open(19,1,eligible,1);bank.Choose(19,0,0,false);bank.Choose(19,0,1,false);
 bank.SetReady(19,0,true);bank.CommitIntro(19);bank.BeginPlaying(19);
 NativeSnapshotFrame f;f.epoch=19;f.selectionCommitted=true;f.selection=bank.State();
 for(const auto& p:f.selection.packets){NativePacketData d;d.selectionId=p.id;d.kind=p.kind;d.owner=p.owner;d.price=p.price;d.rechargeSeconds=p.rechargeSeconds;f.packets.push_back({uint16_t(p.id+10),d});}
 NativeSourceZombieData z;z.kind=84;z.instanceToken=0x10029;z.originSpeed=.9f;z.health=270;f.sourceZombies={{41,z}};f.zombieIdentities={{41,z.instanceToken}};
 NativePlantData plant;plant.kind=0;plant.owner=LawnNet::NET_SHARED_OWNER;plant.instanceToken=0x20001;LawnFusion::Test::CaptureNativePlantHealthFixture41(plant);f.plants={{21,plant}};
 NativeProjectileData shot;shot.kind=0;shot.damage=20;f.projectiles={{31,shot}};return f;
}
NetBuffer Encode(const NativeSnapshotFrame& f){NetBuffer b;b.WriteU32(0x12345678);FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(f,eligible,b),b);return b;}
void Bad(const NativeSnapshotFrame& f){NetBuffer b;b.WriteU32(0x12345678);b.mReadPos=1;const auto before=b.mData;
 C(!ValidateNativeSnapshotFrame(f,eligible));C(!EncodeNativeSnapshot(f,eligible,b)&&b.mData==before&&b.mReadPos==1);}
void Corrupt(const NativeSnapshotFrame& f,const NativeSnapshotFrame& probe,uint8_t invalid,bool conditionalSourceRevision=false){
 auto wire=Encode(f),other=Encode(probe);FUSION_REQUIRE_NATIVE_FIXTURE(C,other.Size()>=25&&wire.Size()>=25&&wire.mData[6]==0&&other.mData[6]==0);
 size_t at=0,n=0;
 if(conditionalSourceRevision){
  // FNS42 adds real weak-AUX/blocked fields only after sourceRevision=true.
  // Its Bool is the first changed payload byte; later bytes intentionally move.
  C(other.Size()>wire.Size());
  for(size_t j=24;j<wire.Size()&&j<other.Size();++j)if(wire.mData[j]!=other.mData[j]){at=j;break;}
  FUSION_REQUIRE_NATIVE_FIXTURE(C,at>=24&&wire.mData[at]==0&&other.mData[at]==1);
 }else{
  FUSION_REQUIRE_NATIVE_FIXTURE(C,wire.Size()==other.Size());
  for(size_t j=24;j<wire.Size();++j)if(wire.mData[j]!=other.mData[j]){at=j;++n;}
  C(n==1);if(n!=1)return;
 }
 wire.mData[at]=invalid;
 const auto hash=LawnNet::NetFnv1a32(wire.Data()+24,wire.Size()-24);for(int i=0;i<4;++i)wire.mData[20+i]=uint8_t(hash>>(8*i));
 NetBuffer input;input.WriteU8(0x55);input.WriteBytes(wire.Data(),wire.Size());input.mReadPos=1;const auto before=input.mData;
 auto retained=Frame();retained.money=123;NetBuffer body;body.WriteU8(0x42);body.mReadPos=1;
 C(!DecodeNativeSnapshot(input,eligible,19,retained,body));FUSION_REQUIRE_NATIVE_FIXTURE(C,body.Size()>=1&&(input.mData==before&&input.mReadPos==1&&retained.money==123&&retained.sourceZombies.size()==1&&body.Size()==1&&body.mReadPos==1&&body.mData[0]==0x42));
}
}
int RunNativeSource34Tests(int& total){checks=failures=0;C(kNativeFusionSnapshotVersion==42&&LawnNet::NET_PROTOCOL_VERSION==89);
 NativePlantData pot;pot.kind=27;pot.instanceToken=0x330001;pot.sourceAbilityCooldown41=50;
 NativePlantData captured;
 C(NativePlantHasSourcePotCooldown41(27)&&NativePlantAbilityCooldown41Valid(pot));
 C(TryCaptureNativePlantAbilityCooldown41(pot,pot.instanceToken,49,captured)&&captured.sourceAbilityCooldown41==49);
 C(!TryCaptureNativePlantAbilityCooldown41(pot,pot.instanceToken,51,captured)&&captured.sourceAbilityCooldown41==49);
 const auto legacy=Frame();C(ValidateNativeSnapshotFrame(legacy,eligible));auto f=legacy;
 // Actual Bullet+C4 is distinct from team/fromEnemy and survives capture/wire.
 {
  const auto original=Frame();C(!original.projectiles[0].data.sourceShootByZombie41);
  auto source=original;auto& q=source.projectiles[0].data;
  q.sourceRevision41=true;q.sourceFromType41=0;q.sourceShootByZombie41=true;
  C(!q.isZombieBullet&&NativeProjectileMetadataValid(q,PROJECTILE_PEA,MOTION_STRAIGHT));
  C(ValidateNativeSnapshotFrame(source,eligible));auto wire=Encode(source),input=wire;
  NativeSnapshotFrame decoded;NetBuffer body;FUSION_REQUIRE_NATIVE_FIXTURE(C,DecodeNativeSnapshot(input,eligible,19,decoded,body),failures);
  FUSION_REQUIRE_NATIVE_FIXTURE(C,decoded.projectiles.size()==1&&decoded.projectiles[0].data.sourceShootByZombie41&&!decoded.projectiles[0].data.isZombieBullet,failures);
  FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(decoded,eligible,body)&&body.mData==wire.mData,failures);
  auto without=source;without.projectiles[0].data.sourceShootByZombie41=false;
  Corrupt(without,source,2); // Real Bool decoder rejects malformed canonical byte transactionally.
  auto stale=original;stale.projectiles[0].data.sourceShootByZombie41=true;Bad(stale);
  auto enemy=original;auto& c=enemy.projectiles[0].data;c.kind=58;c.damage=60;c.specialType=13;c.isZombieBullet=true;
  c.sourceRevision41=true;c.sourceMovingWay41=8;C(!c.sourceShootByZombie41);
  C(NativeProjectileMetadataValid(c,PROJECTILE_BASKETBALL,MOTION_LOBBED)&&ValidateNativeSnapshotFrame(enemy,eligible));
 }

 {
  auto spruce=legacy;auto& shot=spruce.projectiles[0].data;
  shot.kind=127;shot.damage=20;shot.sourceRevision41=true;shot.sourceFromType41=36;
  C(ValidateNativeSnapshotFrame(spruce,eligible));
  auto wire=Encode(spruce),input=wire;NativeSnapshotFrame got;NetBuffer body;
  const bool decoded=DecodeNativeSnapshot(input,eligible,19,got,body);FUSION_REQUIRE_NATIVE_FIXTURE(C,decoded&&input.Remaining()==0,failures);
  if(decoded&&got.projectiles.size()==1){const auto& q=got.projectiles[0].data;
   C(q.kind==127&&q.damage==20&&q.sourceRevision41&&q.sourceFromType41==36&&q.sourceMovingWay41==0);
   FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(got,eligible,body)&&body.mData==wire.mData,failures);}
  for(int i=0;i<5;++i){auto invalid=spruce;auto& q=invalid.projectiles[0].data;
   if(i==0){q.sourceRevision41=false;q.sourceFromType41=-1;}
   if(i==1)q.damage=21;if(i==2)q.sourceFromType41=0;if(i==3)q.sourceMovingWay41=2;if(i==4)q.effectVariant=1;
   Bad(invalid);}
 }
 auto& p=f.projectiles[0].data;p.sourceRevision41=true;p.sourceFromType41=0;p.sourceMovingWay41=0;p.sourceNativeAge41=150;p.sourceExistAnchorAge41=100;p.sourceExistBaseSeconds41=.25f;
 auto& z=f.sourceZombies[0].data;z.sourceTakeDamageMultiplier41=1.5f;z.sourceFragileValue41=2;z.sourceArmor41=123;z.sourceFragile41=true;
 auto& a=f.plants[0].data;a.sourceTagsReady41=true;a.sourceTags41=0x7ffff;a.sourceDamage41.ready=true;a.sourceDamage41.defence=.75f;a.sourceDamage41.shield=32;a.sourceDamage41.undead=true;
 for(size_t i=0;i<8;++i)a.sourceDamage41.timers[i]=float(i)/4;a.sourceDamage41.jigsawMask=0xa5;a.sourceDamage41.hasEffect101=true;a.sourceDamage41.effect101=1.5f;
 C(ValidateNativeSnapshotFrame(f,eligible));auto encoded=Encode(f),input=encoded;NativeSnapshotFrame got;NetBuffer raw;
 const bool ok=DecodeNativeSnapshot(input,eligible,19,got,raw);FUSION_REQUIRE_NATIVE_FIXTURE(C,ok&&input.Remaining()==0&&raw.Size()==4&&got.plants.size()==1&&got.projectiles.size()==1&&got.sourceZombies.size()==1,failures);
 if(ok&&got.plants.size()==1&&got.projectiles.size()==1&&got.sourceZombies.size()==1){const auto& x=got.projectiles[0].data;const auto& y=got.sourceZombies[0].data;
 C(x.sourceRevision41&&x.sourceFromType41==0&&x.sourceMovingWay41==0&&x.sourceNativeAge41==150&&x.sourceExistAnchorAge41==100&&x.sourceExistBaseSeconds41==.25f);
 C(y.sourceTakeDamageMultiplier41==1.5f&&y.sourceFragileValue41==2&&y.sourceArmor41==123&&y.sourceFragile41);
 C(got.plants[0].data.sourceTagsReady41&&got.plants[0].data.sourceTags41==0x7ffff&&got.plants[0].data.sourceDamage41==a.sourceDamage41);
 FUSION_REQUIRE_NATIVE_FIXTURE(C,EncodeNativeSnapshot(got,eligible,raw)&&raw.mData==encoded.mData,failures);}
 for(unsigned way=0;way<=17;++way){auto valid=f;valid.projectiles[0].data.sourceMovingWay41=uint8_t(way);C(ValidateNativeSnapshotFrame(valid,eligible));}
 for(int v=0;v<15;++v){auto bad=f;auto& q=bad.projectiles[0].data;auto& npc=bad.sourceZombies[0].data;
 if(v==0)q.sourceRevision41=false;if(v==1)q.sourceFromType41=-2;if(v==2)q.sourceFromType41=99999;if(v==3)q.sourceMovingWay41=18;
 if(v==4)q.sourceNativeAge41=0x80000000u;if(v==5)q.sourceExistAnchorAge41=151;if(v==6)q.sourceExistBaseSeconds41=std::numeric_limits<float>::quiet_NaN();if(v==7)q.sourceExistBaseSeconds41=-1;
 if(v==8)npc.sourceTakeDamageMultiplier41=std::numeric_limits<float>::infinity();if(v==9)npc.sourceFragileValue41=std::numeric_limits<float>::quiet_NaN();if(v==10)npc.sourceArmor41=std::numeric_limits<float>::infinity();
  if(v==11)npc.kind=65000;if(v==12)bad.plants[0].data.sourceTagsReady41=false;if(v==13)bad.plants[0].data.sourceTags41=1u<<19;if(v==14)bad.plants[0].data.kind=65000;Bad(bad);}
 for(int v=0;v<7;++v){auto bad=f;auto& s=bad.plants[0].data.sourceDamage41;
 if(v==0)s.ready=false;if(v==1)s.defence=std::numeric_limits<float>::infinity();if(v==2)s.shield=-1;if(v==3)s.timers[2]=-1;if(v==4)s.timers[5]=std::numeric_limits<float>::quiet_NaN();if(v==5)s.hasEffect101=false;if(v==6)s.effect101=std::numeric_limits<float>::infinity();Bad(bad);}
 // NPC5 and plant2 are real admitted Source4.1 actors. Retain the old
 // unsupported-kind negatives above using an actually unknown ID, and prove
 // these formerly held IDs survive the full wire transaction instead.
 for(bool plant:{false,true}){auto admitted=f;
  if(plant){C(FusionUsesSource41Plant(2));admitted.plants[0].data.kind=2;}
  else{C(FusionUsesSource41Zombie(5));admitted.sourceZombies[0].data.kind=5;}
  C(ValidateNativeSnapshotFrame(admitted,eligible));auto bytes=Encode(admitted);NativeSnapshotFrame restored;NetBuffer body;
  FUSION_REQUIRE_NATIVE_FIXTURE(C,DecodeNativeSnapshot(bytes,eligible,19,restored,body)&&bytes.Remaining()==0,failures);
  C(restored.plants[0].data.kind==admitted.plants[0].data.kind&&restored.sourceZombies[0].data.kind==admitted.sourceZombies[0].data.kind);
 }
 auto probe=legacy;probe.projectiles[0].data.sourceRevision41=true;Corrupt(legacy,probe,2,true);
 probe=legacy;probe.sourceZombies[0].data.sourceFragile41=true;Corrupt(legacy,probe,2);
 probe=legacy;probe.plants[0].data.sourceTagsReady41=true;Corrupt(legacy,probe,2);
 total+=checks;std::printf("FNS34_SOURCE checks=%d failures=%d stubs=0 nativeRuntime=NotExecuted\n",checks,failures);return failures;
}
