#pragma once
class Plant;
namespace LawnFusion {
bool InitializeNativeSnowLotus41(Plant*);
bool UpdateNativeSnowLotus41(Plant*);
// Real Charge virtual receivers; callers may invoke once per actual snow hit.
bool ChargeNativeSnowBasic41(Plant*);
void InfluenceNativeSnowBasic41ByIce(Plant*);
}
