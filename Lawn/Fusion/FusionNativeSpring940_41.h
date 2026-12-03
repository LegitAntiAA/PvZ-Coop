#pragma once
class Plant;class Board;class Projectile;class Zombie;
namespace LawnFusion {
struct NativePlant41Key;struct SourceDelayedAction41;struct SourceAttackTimelinePose41;
Projectile* EmitNativeSourceThrowerBase940_41(Plant*);
Zombie* FindNativeSourceSpring940Target41(Plant*);
Projectile* PublicShootNativeSourceSpring940_41(Plant*);
bool InitializeNativeSourceSpring940_41(Plant*);
bool UpdateNativeSourceSpring940_41(Plant*);
bool CanAimNativeSourceSpring940_41(const Plant*);
bool ShootByMouseNativeSourceSpring940_41(const NativePlant41Key&,float x,float y);
bool AimNativeSourceSpring940_41(Plant*,float x,float y);
bool GetNativeSourceSpring940Pose41(const Plant*,SourceAttackTimelinePose41&);
bool InitializeNativeSourceMagma991_41(Plant*);
bool UpdateNativeSourceMagma991_41(Plant*);
bool ActivateNativeSourceMagma991_41(Plant*);
void ResumeNativeSourceMagma991_41(Board*,const SourceDelayedAction41&);
void RemoveNativeSourceMagma991Tasks41(Plant*);
}
