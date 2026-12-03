#pragma once
class Board;
namespace LawnFusion {
// CreateItem.SetCoin44D130 suppresses ONLY source0/1/2/13/53/54 when
// isIndestructible && !freeSet. Money, equipment, Fertilize and DroppedCard
// keep their real factories. A null result is never a successful Coin birth.
bool NativeSourceIndestructible45World41(const Board*);
bool NativeSourceSetCoinSunNull41(const Board*,bool sourceFreeSet41=false);
bool NativeSourceSunCoinCanFit41(const Board*,int count,bool sourceFreeSet41=false);
int NativeSourceSetCoinSunPeak41(const Board*,int count);
bool NativeSourceIndestructible45Rest41(const Board*);
}
