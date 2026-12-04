#pragma once
#include <cstdint>
namespace LawnFusion {
struct SourceBlackHoleTorch313State41 {bool startPending=false;int32_t lastFrame=0,count=0;};
inline bool SourceBlackHoleTorch313Fresh41(const SourceBlackHoleTorch313State41&s)
{return !s.startPending&&!s.lastFrame&&!s.count;}
inline bool SourceBlackHoleTorch313Fields41(uint16_t kind,bool source,const SourceBlackHoleTorch313State41&s)
{return source&&kind==313?true:SourceBlackHoleTorch313Fresh41(s);}
}
