#pragma once
#include <cstdint>
#include <utility>
#include <vector>
class Board;class Zombie;
namespace LawnFusion {
struct NativeDisablePlant53State41 {
 uint32_t epoch=0;
 std::vector<std::pair<uint32_t,uint16_t>> plants; // full UID/instance token + network ID.
};
bool UpdateNativeDisablePlant53_41(Zombie*);
void PruneNativeDisablePlant53_41(Board*);
}
