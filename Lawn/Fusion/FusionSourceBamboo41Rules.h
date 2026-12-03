#pragma once
#include "FusionAttributeClock41Rules.h"
#include <cstdint>
namespace LawnFusion {
inline bool SourceBamboo41Kind(uint16_t k) {return k==980||k==39||k==1258||k==1259||k==1264||k==1402;}
inline bool SourceBamboo41Type(uint16_t k) {return SourceBamboo41Kind(k)||k==980;}
inline bool SourceBamboo41ClockKind(uint16_t k) {return k==980||k==1258||k==1264;}
inline bool SourceBamboo41CompleteMain(uint16_t k) {return SourceBamboo41Kind(k);}
inline bool SourceBamboo41ClockValid(const SourceAttributeClock41& c) {
 return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0.f&&c.remaining<=1.5f&&c.last>=0.f&&c.last<=1.5f&&
  c.maximum==-1.f&&!c.completionPending&&!c.revision;
}
inline bool SourceBamboo41ImmuneKind(int k) {return k==44||k==46||k==97||k==231||k==244||k==247||k==260||k==261||k==339;}
inline bool SourceBamboo41LandStatus(int s) {
 return s!=3&&s!=7&&s!=9&&s!=10&&s!=12&&s!=13&&s!=16&&s!=20&&s!=21&&s!=23&&s!=24&&s!=44;
}
inline uint8_t SourceBamboo41Crack(int hp,int max) {
 // Core.ValueBetweenB16D90 is min<value<=max, including upper only.
 const float v=float(hp),f=float(max);return v>(f+f)/3.f?0:v>f/3.f?1:2;
}
}
