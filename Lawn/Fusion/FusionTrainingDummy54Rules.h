#pragma once
#include <cmath>
#include <cstdint>
namespace LawnFusion {
// Only values read by the actual TrainingDummy.UpdateHealthText. Damage
// accumulates in unchecked source LONGs; neither wire nor drawing clamps it.
struct FusionTrainingDummy54View {
 int64_t lastDamage=0,totalDamage=0;float average10SecDps=0;
 bool operator==(const FusionTrainingDummy54View&)const=default;
};
inline bool FusionTrainingDummy54ViewValid(const FusionTrainingDummy54View&v)
{return std::isfinite(v.average10SecDps);}
}
