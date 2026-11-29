#pragma once
#include "FusionGeneratedKernel41Rules.h"
#include <cstdint>

namespace LawnFusion {
// Bullet_spruce.SetPenetrationTime428A00 writes2 after Bullet.InitData.
// The counter is Projectile::mNumPierced on the authoritative host only.
inline bool TrySpruce41AcceptedHit(int before,int& after,bool& retire)
{
    if(before<0||before>=2)return false;
    after=before+1;retire=after>=2;return true;
}
inline bool Spruce41Target(int status,int rowDelta,bool friendly,bool healthPositive)
{
    // BulletMovement.UpdateHitFilter installs SameRowOnly0/GroundFilter3.
    return !rowDelta&&!friendly&&healthPositive&&GeneratedKernel41GroundStatus(status);
}
inline bool TrySpruce41Box(double x,double y,double px,double py,GeneratedKernel41Rect& out)
{
    // Exact root BoxCollider2D61703437598541787, identity root linear TRS.
    // CreateBullet.SetBullet overwrites the editor root translation.
    if(!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(px)||!std::isfinite(py)||px<=0||py<=0)return false;
    const GeneratedKernel41Rect next={x+(0.0059798956-0.96707606*.5)*px,y-(0.011886999+0.10142982*.5)*py,
         x+(0.0059798956+0.96707606*.5)*px,y-(0.011886999-0.10142982*.5)*py};
    if(!std::isfinite(next.left)||!std::isfinite(next.top)||!std::isfinite(next.right)||!std::isfinite(next.bottom))return false;
    out=next;return true;
}
}
