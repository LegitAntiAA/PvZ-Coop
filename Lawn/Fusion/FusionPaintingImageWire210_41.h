#pragma once
#include "FusionSourcePainting210_41Rules.h"
#include "../Net/NetCommon.h"
#include <algorithm>
namespace LawnNet {
enum class SourcePaintImageMessage210_41:uint8_t {Data=0,Ack=1};
struct SourcePaintImagePacket210_41 {
 SourcePaintImageMessage210_41 kind=SourcePaintImageMessage210_41::Data;
 uint32_t epoch=0,openingSequence=0;uint16_t target=0;uint32_t token=0;
 LawnFusion::SourcePaintingHash210_41 hash{};uint32_t total=0,offset=0;
 std::vector<uint8_t>bytes;
 bool Canonical()const{return !openingSequence&&!target&&!token;}
 bool Upload()const{return openingSequence&&target&&token;}
};
inline bool SourcePaintImagePacketShape210_41(const SourcePaintImagePacket210_41&p){
 if(!p.epoch||(!p.Canonical()&&!p.Upload()))return false;
 if(p.kind==SourcePaintImageMessage210_41::Ack)return !p.total&&!p.offset&&p.bytes.empty();
 return p.kind==SourcePaintImageMessage210_41::Data&&p.total&&p.total<=393216&&p.total%6==0&&!p.bytes.empty()&&p.bytes.size()<=32768&&p.offset<p.total&&p.bytes.size()<=p.total-p.offset;
}
inline bool EncodeSourcePaintImagePacket210_41(const SourcePaintImagePacket210_41&p,NetBuffer&out){if(!SourcePaintImagePacketShape210_41(p))return false;NetBuffer b;
 b.WriteU8(uint8_t(p.kind));b.WriteU32(p.epoch);b.WriteU32(p.openingSequence);b.WriteU16(p.target);b.WriteU32(p.token);b.WriteBytes(p.hash.data(),p.hash.size());
 if(p.kind==SourcePaintImageMessage210_41::Data){b.WriteU32(p.total);b.WriteU32(p.offset);b.WriteU16(uint16_t(p.bytes.size()));b.WriteBytes(p.bytes.data(),p.bytes.size());}
 if(b.Size()+1>NET_MAX_FRAME)return false;out=std::move(b);return true;
}
inline bool DecodeSourcePaintImagePacket210_41(NetBuffer&b,SourcePaintImagePacket210_41&out){SourcePaintImagePacket210_41 p;uint8_t kind=0;
 if(b.Size()+1>NET_MAX_FRAME||!b.ReadU8(&kind)||kind>1||!b.ReadU32(&p.epoch)||!b.ReadU32(&p.openingSequence)||!b.ReadU16(&p.target)||!b.ReadU32(&p.token)||!b.ReadBytes(p.hash.data(),p.hash.size()))return false;p.kind=SourcePaintImageMessage210_41(kind);
 if(p.kind==SourcePaintImageMessage210_41::Data){uint16_t count=0;if(!b.ReadU32(&p.total)||!b.ReadU32(&p.offset)||!b.ReadU16(&count)||!count||count>32768||b.Remaining()!=count)return false;p.bytes.resize(count);if(!b.ReadBytes(p.bytes.data(),count))return false;}
 if(b.Remaining()||!SourcePaintImagePacketShape210_41(p))return false;out=std::move(p);return true;
}
struct SourcePaintImageAssembly210_41 {
 SourcePaintImagePacket210_41 header;std::vector<uint8_t>encoded;
 void Clear(){header={};encoded.clear();}
 bool Feed(const SourcePaintImagePacket210_41&p,bool&complete){complete=false;if(p.kind!=SourcePaintImageMessage210_41::Data||!SourcePaintImagePacketShape210_41(p))return false;
  if(p.offset==0){header=p;header.bytes.clear();encoded.clear();encoded.reserve(p.total);}
  if(header.epoch!=p.epoch||header.openingSequence!=p.openingSequence||header.target!=p.target||header.token!=p.token||header.hash!=p.hash||header.total!=p.total||p.offset!=encoded.size())return false;
  encoded.insert(encoded.end(),p.bytes.begin(),p.bytes.end());complete=encoded.size()==p.total;return true;
 }
};
}
