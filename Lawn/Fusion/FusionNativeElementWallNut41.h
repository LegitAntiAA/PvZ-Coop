#pragma once
#include "FusionSourceElementWallNut41Rules.h"
class Plant;class Zombie;class Board;
namespace LawnFusion {
struct NativePlant41Key;struct SourceDelayedAction41;struct SourceAttackTimelinePose41;
bool IsNativeSourceElementWallNut41(const Plant*);
bool InitializeNativeSourceElementWallNut41(Plant*);
bool UpdateNativeSourceElementWallNut41(Plant*);
void RemoveNativeSourceElementWallNut41(Plant*);
bool TryNativeSourceElementWallNutDamage41(Plant*,int raw,int sourceType);
bool NativeSourceSeaNut1293Rolling41(const Plant*);
bool NativeSourceSeaNut1293Ground41(const Plant*,float&,float&);
bool NativeSourceSeaNut1293ContactBounds41(const Plant*,float& left,float& top,float& right,float& bottom); // Handled native contact-rect adapter.
void NativeSourceSeaNut1293Moved41(Plant*);
bool GetNativeSourceElementWallNutPose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceHugeNut997PlantHealth41(Plant*,int value,bool recovery,bool real);
void NativeSourceHugeNut997ZombieDamage41(Plant*,Zombie*,int report);
bool InfluenceNativeSourceHugeNut997_41(Plant*);
void ResumeNativeSourceHugeNut997_41(Board*,const SourceDelayedAction41&);
bool TryUseNativeSourceHugeNut997Energy41(Plant*,float x,float y,bool hasCD=true);
void NativeSourceWallNutRecoverSprite41(Plant*);
}
