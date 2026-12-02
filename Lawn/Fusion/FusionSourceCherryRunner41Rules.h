#pragma once
#include "FusionAttributeClock41Rules.h"
#include <cstdint>
namespace LawnFusion {
inline bool SourceCherryRunner41Kind(uint16_t kind){return kind==222||kind==1179;}
inline bool SourceCherryRunner41Excluded(uint16_t kind)
{
 // Actual4DEB10 uses TEST(kind-44,0xFFFFFFFD), rejecting44/46.
 // Its generated ISIL incorrectly describes that TEST as a comparison.
 return kind==44||kind==46||kind==231||kind==260||kind==261||kind==339;
}
inline bool SourceCherryRunner41ClockValid(const SourceAttributeClock41& c)
{return SourceAttributeClock41Valid(c)&&c.ready&&c.remaining>=0&&c.remaining<=1&&c.last>=0&&c.last<=1&&c.maximum==-1;}
}
