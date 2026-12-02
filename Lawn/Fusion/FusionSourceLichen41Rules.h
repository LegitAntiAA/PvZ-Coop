#pragma once
#include <cmath>
#include <cstdint>
#include <vector>
namespace LawnFusion {
inline bool SourceLichen41Kind(uint16_t kind){return kind==44||kind==1479;}
struct SourceLichen41Target {uint16_t id=0;uint32_t token=0;};
struct SourceLichen41State {
 bool ready=false,shooting=false;
 float seconds=0; // Actual shoot layer clip cursor; its event is at .083333336.
 std::vector<SourceLichen41Target> targets; // Actual Plant.theList, replaced by AttributeEvent.
};
inline bool SourceLichen41StateValid(const SourceLichen41State&s)
{
 if(!std::isfinite(s.seconds)||s.seconds<0||s.seconds>.5f||s.targets.size()>1024)return false;
 if(!s.ready)return !s.shooting&&!s.seconds&&s.targets.empty();
 if(!s.shooting&&s.seconds!=0)return false;
 for(const auto&r:s.targets)if(!r.id||!r.token)return false;
 return true;
}
}
