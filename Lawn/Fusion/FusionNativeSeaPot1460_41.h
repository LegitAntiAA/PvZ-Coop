#pragma once
#include <cstdint>
#include <utility>
#include <vector>
class Board;class Plant;
namespace LawnFusion {
// Host-only actual affectedGrids and lastWaterState; native full generation is
// the map key. WaterLevel is projected from these unique contributions.
struct NativeSeaPot1460State41 {
 uint32_t token=0;bool lastWaterState=false,retired=false;int column=0,row=0;
 std::vector<std::pair<int,int>> affectedGrids;
 std::vector<int> moveYields; // Native frame stamps, no second gameplay clock.
};
int GetNativeSourceGridWaterLevel41(const Board*,int column,int row);
bool NativeSourceSeaPot1460Moist41(const Plant*);
void UpdateNativeSourceSeaPot1460_41(Plant*);
void StepNativeSourceSeaPot1460Yields41(Board*);
void NativeSourceSeaPot1460Moved41(Plant*);
void RemoveNativeSourceSeaPot1460_41(Plant*);
}
