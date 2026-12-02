#pragma once
#include "FusionSourceRandomRoster41.h"
#include <cstdint>
namespace LawnFusion {
inline constexpr bool SourceMoneyHypno41Kind(uint16_t kind)
{return kind==1449||kind==1450;}
inline constexpr bool SourceHypnoBite41Kind(uint16_t kind)
{return kind==1365||SourceMoneyHypno41Kind(kind);}
inline constexpr uint16_t SourceHypnoBite41MoneyItem(uint16_t kind)
{return kind==1449?34:kind==1450?35:0xffff;}
inline bool SourceMoneyHypno41Candidate(uint16_t kind)
{
    // MoneyHypnoShroom.SuperSkill: !BossZombies, !UltimateZombie,
    // !UselessHypnoZombie. Air/Snow/Banned/Water are not extra filters.
    const auto* fact=FindSourceRandomNpc41Fact(kind);
    return fact&&!(fact->flags&(4|16|32));
}
}
