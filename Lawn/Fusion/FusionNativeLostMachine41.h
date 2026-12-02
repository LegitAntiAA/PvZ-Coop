#pragma once
#include <cstdint>
class Board;class Zombie;
namespace LawnFusion {
bool NativeSourceLostMachineStarted41(const Zombie*);
bool StartNativeSourceLostMachine41(Zombie*);
// Actual Event20: an explicit future SnowMap writer may call this receiver.
// Board freezes and Blizzard do not emit this source event.
bool TriggerNativeSourceBigSnow20_41(Board*);
bool ApplyNativeSourceLostMachineBigSnow41(Zombie*);
bool FallNativeSourceLostMachine41(Zombie*);
bool NativeSourceLostMachineBodyImmune41(const Zombie*);
bool ApplyNativeSourceLostMachineArmor41(Zombie*,bool first,int damage,int& remaining);
bool BreakDownNativeSourceLostMachine41(Zombie*);
bool CanShootNativeSourceLostMachine99_41(Zombie*);
}
