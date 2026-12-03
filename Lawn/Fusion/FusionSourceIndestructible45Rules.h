#pragma once
#include <cstdint>
namespace LawnFusion {
// Zero is the source initial NextWave button; foreign sessions stay zero.
enum SourceIndestructible45Phase41:uint8_t {
 SourceIndestructible45Initial41=0,SourceIndestructible45Running41=1,
 SourceIndestructible45Wait41=2,SourceIndestructible45Ready41=3
};
inline bool SourceIndestructible45PhaseValid41(bool enabled,uint8_t mode,int level,int wave,int maximum,uint8_t phase)
{
 if(!enabled||mode!=10||level!=45)return phase==0;
 if(phase>3)return false;
 if(phase==0)return wave==0;
 return phase==1||(wave>0&&wave%10==0&&wave<maximum);
}
}
