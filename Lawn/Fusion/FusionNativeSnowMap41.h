#pragma once
#include <array>
#include <cstdint>
class Board;
namespace LawnFusion {
struct SourceSnowLegion41Host {uint32_t uid=0;float remaining=0;bool started=false,waiting=false;};
// Actual Board-owned SnowMap/registered-LevelData tasks. Host callbacks only;
// NPC, plant, frozen-grid and bank effects use their existing canonical state.
struct SourceSnowMap41Host {
 bool started=false,bigSnow=false,blizzard=false,ramping=false;
 float timer=0,emission=30,rampRemaining=0,rampTick=0,nextEmission=50,elapsed=0;
 std::array<SourceSnowLegion41Host,6> legions{};
};
bool StartNativeSourceBigSnow41(Board*,bool quick=false);
bool NativeSourceSnowMap41Present(const Board*);
bool NativeSourceBlizzard41(const Board*);
bool StepNativeSourceSnowMap41(Board*);
}
