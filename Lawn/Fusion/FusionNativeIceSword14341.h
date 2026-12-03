#pragma once
class Board;class Projectile;class Zombie;
namespace LawnFusion {
bool CanCreateNativeIceSword14341(Board*,int row,int damage,bool enemy);
Projectile* CreateNativeIceSword14341(Board*,int row,float x,float y,float targetX,float targetY,int damage,bool enemy);
bool IsNativeIceSword14341(const Projectile*);
bool UpdateNativeIceSword14341(Projectile*);
bool ConfigureNativeSourceThrowToPoint22841(Projectile*,float targetX,float targetY,float seconds);
bool ApplyNativeIceSword143Impact41(Projectile*,Zombie*);
}
