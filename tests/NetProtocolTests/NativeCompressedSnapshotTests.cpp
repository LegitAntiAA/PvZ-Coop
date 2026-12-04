#include "NativeSnapshotFixture41.h"
#include "NativeCompressedSnapshotTests.h"
#include "../../Lawn/Fusion/FusionNativeWire.h"
#include "../../Lawn/Net/NetCommon.h"
#include "../../include/zlib/zlib.h"
#include <cstdio>
#include <chrono>
#include <algorithm>
#include <cstring>
#include <limits>
using namespace LawnFusion;
using LawnNet::NetBuffer;
namespace {
int checks=0,failed=0;
#define CHECK(x) do{++checks;if(!(x)){++failed;std::printf("FAIL line=%d expression=%s\n",__LINE__,#x);}}while(0)
const std::vector<FusionBankEligibleCard> eligible={{0,false,100,7.5f},{1,false,50,7.5f}};
NativeSnapshotFrame Frame(size_t count){
 FusionSeedBank bank;bank.Open(19,1,eligible,1);bank.Choose(19,0,0,false);bank.Choose(19,0,1,false);
 bank.SetReady(19,0,true);bank.CommitIntro(19);bank.BeginPlaying(19);
 NativeSnapshotFrame f;f.epoch=19;f.selectionCommitted=true;f.selection=bank.State();
 for(const auto& p:f.selection.packets){NativePacketData d;d.selectionId=p.id;d.kind=p.kind;d.owner=p.owner;d.price=p.price;d.rechargeSeconds=p.rechargeSeconds;f.packets.push_back({uint16_t(p.id+10),d});}
 for(size_t i=0;i<count;++i){NativeSourceZombieData d;d.kind=0;d.instanceToken=uint32_t(0x10001+i);d.originSpeed=.9f;d.health=270;
  f.sourceZombies.push_back({uint16_t(1001+i),d});f.zombieIdentities.push_back({uint16_t(1001+i),d.instanceToken});}
 return f;
}
uint32_t U32(const NetBuffer& b,size_t p){return uint32_t(b.mData[p])|(uint32_t(b.mData[p+1])<<8)|(uint32_t(b.mData[p+2])<<16)|(uint32_t(b.mData[p+3])<<24);}
void Put(NetBuffer& b,size_t p,uint32_t v){for(size_t j=0;j<4;++j)b.mData[p+j]=uint8_t(v>>(8*j));}
NetBuffer Body(size_t n){NetBuffer b;for(size_t i=0;i<n;++i)b.WriteU8(uint8_t(i%251));return b;}
void Reject(const NetBuffer& forged){
 NetBuffer input;input.WriteU16(0x1234);input.WriteBytes(forged.Data(),forged.Size());input.mReadPos=2;
 const auto original=input.mData;auto f=Frame(1);f.epoch=777;f.money=123;f.sourceZombies[0].data.health=77.25f;
 NetBuffer b;b.WriteU32(0x99887766);b.mReadPos=1;const auto bytes=b.mData;
 CHECK(!DecodeNativeSnapshot(input,eligible,19,f,b));
 CHECK(input.mData==original&&input.mReadPos==2&&b.mData==bytes&&b.mReadPos==1&&f.epoch==777&&f.money==123&&f.sourceZombies.size()==1&&f.sourceZombies[0].data.health==77.25f&&f.zombieIdentities.size()==1);
}
NetBuffer Repack(const NetBuffer& header,const std::vector<uint8_t>& raw){
 NetBuffer out=header;out.mData.resize(24);out.mData[6]=1;
 std::vector<uint8_t> compressed(compressBound(uLong(raw.size())));uLongf n=uLongf(compressed.size());
 CHECK(compress2(compressed.data(),&n,raw.data(),uLong(raw.size()),Z_BEST_SPEED)==Z_OK);
 Put(out,16,uint32_t(n));Put(out,20,LawnNet::NetFnv1a32(raw.data(),raw.size()));out.WriteBytes(compressed.data(),n);return out;
}
}
int RunNativeCompressedSnapshotTests(int& total){
 checks=failed=0;CHECK(kNativeFusionSnapshotVersion==42&&kNativeFusionSnapshotHeaderBytes==24);
 NetBuffer compressed;
 for(size_t count:{size_t(1),size_t(500),size_t(1024)}){
  auto f=Frame(count);CHECK(ValidateNativeSnapshotFrame(f,eligible));auto b=Body(count*100);const auto original=b.mData;
  const auto begin=std::chrono::steady_clock::now();FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(f,eligible,b),failed);
  const auto us=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-begin).count();
  CHECK(b.Size()<=size_t(LawnNet::NET_MAX_FRAME-8));FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,b.Size()>=25&&(b.mData[6]==(count==1?0:1)),failed);
  NativeSnapshotFrame restored;NetBuffer native,wire=b;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(wire,eligible,19,restored,native),failed);
  CHECK(wire.Remaining()==0&&native.mData==original&&restored.sourceZombies.size()==count&&restored.zombieIdentities.size()==count);
  for(size_t i=0;i<count&&restored.sourceZombies.size()==count;++i)CHECK(restored.sourceZombies[i].id==1001+i&&restored.sourceZombies[i].data.instanceToken==0x10001+i&&restored.sourceZombies[i].data.health==270);
  FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,native)&&native.mData==b.mData,failed);
  std::printf("SCALE377 count=%zu rawBody=%zu metadata=%u encoded=%zu encode_us=%.3f codec_fixture_only=1\n",count,original.size(),U32(b,8),b.Size(),us);
  if(count==1024)compressed=b;
 }
 { // Explicit u32 metadata length as well as the u32 body length tested above.
  auto f=Frame(1024);for(const auto& actor:f.sourceZombies)f.zombieActions.push_back({actor.id,{}});
  CHECK(ValidateNativeSnapshotFrame(f,eligible));auto b=Body(100);const auto original=b.mData;
  FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(f,eligible,b),failed);FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,b.Size()>=25&&(b.mData[6]==1&&U32(b,8)>65535),failed);
  NativeSnapshotFrame restored;NetBuffer native,input=b;FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,DecodeNativeSnapshot(input,eligible,19,restored,native),failed);
  CHECK(restored.sourceZombies.size()==1024&&restored.zombieActions.size()==1024&&native.mData==original&&input.Remaining()==0);
  FUSION_REQUIRE_NATIVE_FIXTURE(CHECK,EncodeNativeSnapshot(restored,eligible,native)&&native.mData==b.mData,failed);
  std::printf("SCALE377 wide_metadata=%u encoded=%zu actors=1024 actions=1024 codec_fixture_only=1\n",U32(b,8),b.Size());
 }
 CHECK(!compressed.mData.empty());if(compressed.Size()<24){total+=checks;return failed;}
 for(size_t n=0;n<compressed.Size();++n){auto cut=compressed;cut.mData.resize(n);Reject(cut);}
 for(size_t p:{size_t(0),size_t(4),size_t(6),size_t(7),size_t(8),size_t(12),size_t(16),size_t(20),size_t(24),compressed.Size()/2,compressed.Size()-1}){auto bad=compressed;bad.mData[p]^=0x80;Reject(bad);}
 auto bad=compressed;bad.mData[6]=2;Reject(bad);bad=compressed;bad.mData[7]=1;Reject(bad);
 bad=compressed;Put(bad,8,uint32_t(kNativeFusionSnapshotMaximumDecodedBytes+1));Reject(bad);
 bad=compressed;Put(bad,8,uint32_t(kNativeFusionSnapshotMaximumDecodedBytes));Put(bad,12,1);Reject(bad);
 bad=compressed;Put(bad,8,1);Reject(bad); // Bounded output is smaller than stream: no zip-bomb expansion.
 bad=compressed;bad.mData.pop_back();Put(bad,16,U32(bad,16)-1);Reject(bad); // Internal truncation with exact outer length.
 bad=compressed;bad.WriteU8(0x77);Put(bad,16,U32(bad,16)+1);Reject(bad); // Trailing compressed input must be consumed exactly.
 std::vector<uint8_t> raw(size_t(U32(compressed,8))+U32(compressed,12));uLongf rawSize=uLongf(raw.size());
 CHECK(uncompress(raw.data(),&rawSize,compressed.Data()+24,uLong(compressed.Size()-24))==Z_OK&&rawSize==raw.size());
 raw[4]=255;bad=Repack(compressed,raw);Reject(bad); // Valid compression/hash but invalid semantic background.
 auto f=Frame(1024);NetBuffer entropy;uint32_t rng=0x12345678;
 for(size_t i=0;i<160000;++i){rng^=rng<<13;rng^=rng>>17;rng^=rng<<5;entropy.WriteU8(uint8_t(rng));}
 const auto saved=entropy.mData;CHECK(!EncodeNativeSnapshot(f,eligible,entropy)&&entropy.mData==saved&&entropy.mReadPos==0);
 auto over=Body(kNativeFusionSnapshotMaximumDecodedBytes+1);const auto oversized=over.mData;CHECK(!EncodeNativeSnapshot(f,eligible,over)&&over.mData==oversized);
 auto invalid=f;invalid.sourceZombies[0].data.health=std::numeric_limits<float>::quiet_NaN();auto untouched=Body(20);const auto savedBody=untouched.mData;
 CHECK(!EncodeNativeSnapshot(invalid,eligible,untouched)&&untouched.mData==savedBody);
 std::printf("SCALE377 checks=%d failures=%d\n",checks,failed);total+=checks;return failed;
}
#ifdef SCALE377_STANDALONE
int main(){int total=0;const int failures=RunNativeCompressedSnapshotTests(total);return failures?1:0;}
#endif
