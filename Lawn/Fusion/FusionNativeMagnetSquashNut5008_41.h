#pragma once
class Plant;class Projectile;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
bool IsNativeSourceMagnetNut5008_41(const Plant*);
bool InitializeNativeSourceMagnetNut5008_41(Plant*);
bool UpdateNativeSourceMagnetNut5008_41(Plant*);
void RemoveNativeSourceMagnetNut5008_41(Plant*);
void ReplaceNativeSourceMagnetNut5008_41(Plant*);
bool GetNativeSourceMagnetNut5008Pose41(const Plant*,SourceAttackTimelinePose41&);
bool UpdateNativeSourceMagnetNutVisual5008_41(Projectile*);
void PruneNativeSourceMagnetSquashFlights41(Board*);
}
