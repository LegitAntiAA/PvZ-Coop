#pragma once
#include <cstdint>
class Plant;class Board;namespace Sexy {class Graphics;}
namespace LawnFusion {
enum class FusionCommandKind:uint8_t;
bool IsNativeSourceTowerCommand41(FusionCommandKind);
bool ApplyNativeSourceTowerCommand41(Plant*,FusionCommandKind);
bool HandleNativeTower41Pointer(Board*,int button,int x,int y);
void UpdateNativeTower41Menu(Board*);
void DrawNativeTower41Menu(Board*,Sexy::Graphics*);
bool CloseNativeTower41MenuFromKey(Board*);
struct SourceAttackTimelinePose41;struct SourceDelayedAction41;
bool IsNativeSourceTower41(const Plant*);
bool InitializeNativeSourceTower41(Plant*);
bool UpdateNativeSourceTower41(Plant*);
bool SetNativeSourceTower41Towards(Plant*,uint8_t);
bool TryNativeSourceTowerNutDamage41(Plant*,int damage,int sourceType);
bool NativeSourceTowerNut367ColliderEnabled41(const Plant*);
bool NativeSourceTowerMineInvincible41(const Plant*);
bool CrashedNativeSourceTower368_41(Plant*);
struct NativePlantData;
void CaptureNativeSourceTowerReferences41(const Plant*,NativePlantData&);
void ResumeNativeSourceTowerMine41(Board*,const SourceDelayedAction41&);
bool AddNativeSourceTower41Damage(Plant*,float);
bool SetNativeSourceTower41Speed(Plant*,float);
bool CanNativeSourceTower41Upgrade(const Plant*,uint8_t type,int&price);
bool UpgradeNativeSourceTower41(Plant*,uint8_t type);
bool ShootNativeSourceTower41(Plant*);
bool ChargeNativeSourceTower351_41(Plant*,int value);
void ResumeNativeSourceTowerSun41(Board*,const SourceDelayedAction41&);
bool GetNativeSourceTower41Pose(const Plant*,SourceAttackTimelinePose41&,bool& additive);
bool GetNativeSourceTower368ShootPose41(const Plant*,SourceAttackTimelinePose41&);
}
