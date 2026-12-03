#pragma once
class Plant;class Coin;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceUltimateMagnet944_41(const Plant*);
bool InitializeNativeSourceUltimateMagnet944_41(Plant*);
bool UpdateNativeSourceUltimateMagnet944_41(Plant*);
bool GetNativeSourceUltimateMagnet944Pose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceUltimateMagnet944Removing41(Plant*);
void NativeSourceUltimateMagnet944CoinRemoving41(Coin*);
// Existing real Coin parent transform and position; no second mover/clock.
bool SetNativeSourceUltimateMagnet944ItemPosition41(Coin*,float boardX,float boardY);
bool GetNativeSourceUltimateMagnet944ItemDirection41(const Coin*,float&cosine,float&sine);
}
