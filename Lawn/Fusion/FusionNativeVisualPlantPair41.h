#pragma once
#include "FusionSourceVisualPlantPair41Rules.h"
class Plant;class Board;class Zombie;
namespace LawnFusion {
class NativeVisuals;
bool InitializeNativeSourceVisualPlantPair41(Plant*);
bool UpdateNativeSourceVisualPlantPair41(Plant*);
void StepNativeSourceVisualPlantPair41(Board*);
bool SetNativeSourceHolographicType217_41(Plant*,uint16_t kind);
bool TryNativeSourceVisualPlantDamage41(Plant*,int raw,int damageType,Zombie*actualMaker=nullptr);
bool NativeSourceVisualPlantCrushImmune41(const Plant*);
bool GetNativeSourceVisualPlantPairPose41(const Plant*,SourceAttackTimelinePose41&);
}
