#pragma once
#include <cstdint>
class Plant;class Board;class Projectile;class Zombie;
namespace LawnFusion {
struct SourceDelayedAction41;
bool IsNativeSourceGoldTorch932_41(const Plant*);
bool InitializeNativeSourceGoldTorch932_41(Plant*);
bool UpdateNativeSourceGoldTorch932_41(Plant*);
void RemoveNativeSourceGoldTorch932_41(Plant*);
// Actual CreateBullet.SetBullet constructor for Bullet_silverCoin (98/99).
Projectile* EmitNativeSourceCoinBullet932_41(Plant*,uint16_t kind,int row,float offset,int raw,float normalSpeed,uint8_t way);
void ResumeNativeSourceGoldTorch932Row41(Board*,const SourceDelayedAction41&);
bool IsNativeSourceCoin932_41(const Projectile*);
bool MoveNativeSourceCoin932_41(Projectile*);
bool NativeSourceCoin932Target41(const Projectile*,Zombie*);
bool GetNativeSourceCoin932Rect41(const Projectile*,int&x,int&y,int&w,int&h);
bool HitNativeSourceCoin932_41(Projectile*,Zombie*);
bool CollideNativeSourceCoin932_41(Projectile*);
}
