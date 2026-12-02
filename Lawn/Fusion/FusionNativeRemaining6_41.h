#pragma once
#include "FusionSourceGraph313.h"
#include <cstdint>
#include <string>
class Board;class Zombie;class Plant;class Projectile;
namespace LawnFusion {
constexpr bool SourceRemaining6Kind41(uint16_t k)
{return k==73||k==135||k==234||k==235||k==260||k==261;}
bool ApplyNativeRemaining6Body41(Zombie*,int damage);
bool NativeRemaining6RawDamage41(Zombie*,int raw,int& damage);
bool NativeRemaining6EventReady41(Zombie*,FusionSourceGraph313Event);
bool NativeRemaining6Parameters41(Zombie*,uint8_t layer,FusionSourceGraph313Parameters&);
bool NativeRemaining6OwnLayerParameters41(Zombie*,uint8_t layer);
bool NativeRemaining6LayerActive41(Zombie*,uint8_t layer);
bool NativeRemaining6Death41(Zombie*,int reason);
bool NativeRemaining6OverRange41(Zombie*);
bool NativeRemaining6Caltrop41(Zombie*);
bool NativeRemaining6Effect41(Zombie*,int effect);
bool CanNativeRemaining6Effect41(Zombie*,int effect);
bool GetNativeLockedTarget6_41(Zombie*,Plant*&,Zombie*&);
bool CanNativeUltimateJacksonTurnSummon41(Zombie*,std::string* error=nullptr);
bool NativeUltimateJacksonTurnSummon41(Zombie*);
bool UpdateNativeFootballFlag26041(Projectile*);
}
