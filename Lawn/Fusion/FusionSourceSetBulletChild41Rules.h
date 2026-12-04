#pragma once
#include "FusionGeneratedLobber41Rules.h"
#include "FusionGeneratedKernel41Rules.h"
#include "FusionLobberRules.h"
namespace LawnFusion {
// These class-only constructors currently enter through the exact copied SDK.
inline bool SourceSetBulletChild41CopiedOnly41(uint16_t kind)
{return kind==58||kind==135||kind==169||kind==170||kind==188||kind==222;}
inline bool SourceSetBulletChild41Standalone41(uint16_t kind)
{switch(kind){case 1:case 3:case 7:case 29:case 101:case 115:case 143:case 152:case 164:case 166:case 187:case 224:case 263:case 247:return true;default:return false;}}
// Exact existing CreateNativeSourceSetBulletChild41 dispatch domain. This is
// constructor capability, not a blanket Bullet/way8 or nominal-damage alias.
inline bool SourceSetBulletChild41Payload(uint16_t kind)
{return FindGeneratedLobber41(kind)||FindGeneratedKernel41(kind)||FindFusionSource41LobberProjectileProfile(kind)||SourceSetBulletChild41Standalone41(kind);}
}
