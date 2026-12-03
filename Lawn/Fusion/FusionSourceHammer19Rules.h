#pragma once
#include <cstdint>
namespace LawnFusion {
inline constexpr uint16_t sourceHammer19Cards41[]={4,1002,239,239,10};
inline bool SourceHammer19Effect41Valid(uint8_t mode,uint16_t level,uint8_t effect)
{return mode==10&&level==19?(effect==0||effect==2||effect==10||effect==16):!effect;}
}
