#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
struct SourceCattailLourFly926_41State {bool ready=false,onion=false;float moveSpeed=0,timer=0;int32_t shootCount=0;float childX=0,childY=0;};
inline bool SourceCattailLourFly926Fresh41(const SourceCattailLourFly926_41State&s){return !s.ready&&!s.onion&&!s.moveSpeed&&!s.timer&&!s.shootCount&&!s.childX&&!s.childY;}
inline bool SourceCattailLourFly926Valid41(const SourceCattailLourFly926_41State&s){return s.ready&&(s.moveSpeed==5||s.moveSpeed==10)&&std::isfinite(s.timer)&&s.timer>=0&&s.timer<=.211f&&s.shootCount>=0&&s.shootCount<=63&&std::isfinite(s.childX)&&std::isfinite(s.childY)&&std::abs(s.childX)<=.100001f&&std::abs(s.childY)<=.100001f;}
}
