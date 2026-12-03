#pragma once
#include <cstdint>
class Board;
namespace LawnFusion {
struct NativePacketData;
bool NativeSourceCardUI41World(const Board*);
bool InitializeNativeSourceBankCardCost41(Board*,NativePacketData&,const NativePacketData* previous);
// Coffee.AnimDie525800 invokes this only AFTER its actual Die0 and world rebind.
// It visits current Get1x1Plant(cell), then every active CardMgr.Cards matching
// each plant's true PlantType. This API does not wake Classic mushrooms.
bool ApplyNativeSourceCoffeeCardCosts211_41(Board*,int column,int row);
bool ApplyNativeSourceStarCardDiscount49_41(Board*);
// Actual Board.GetMoney4783D0 for the admitted ordinary source profile. It
// preserves the source default efficiency1/maxMoney99999 and lessSun writer.
bool CreditNativeSourceMoney41(Board*,float value);
}
