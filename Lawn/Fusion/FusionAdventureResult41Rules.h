#pragma once

namespace LawnFusion {
// AdvantureData.GetResult818AE0 reads raw GameAPP.theBoardType before the
// mission ledger. This does not synthesize a ledger for StarAdvanture10.
// False leaves output unchanged, including unknown native/source contexts.
inline bool TryFusionAdventureResult41Default(int sourceLevelType,bool& result)
{
    if(sourceLevelType < -1 || sourceLevelType > 11 || sourceLevelType==10)return false;
    result=false;return true;
}
}
