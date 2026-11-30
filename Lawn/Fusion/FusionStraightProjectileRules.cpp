#include "FusionCatalog.h"
#include "FusionStraightProjectileRules.h"
#include "FusionCherryShooterRules.h"
#include <cmath>

namespace LawnFusion
{
namespace
{
constexpr double pixelsX = 72.0/1.35, pixelsY = 100.0/1.67;
constexpr FusionStraightProjectileProfile profiles[] = {
    {0, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, false, 0, 0, 0, 0, true, 0},
    // Preserve the exact old Cherry expressions and double arithmetic.
    {1, PROJECTILE_PEA, 60, kFusionCherryProjectilePixelsPerTick, 2000, true,
        2.13*0.2*pixelsX, 1.9312102*0.2*pixelsY, 0, 0.025604904*0.2*pixelsY, true, 0},
    {10, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        0.24274449*pixelsX, 0.35107538*pixelsY,
        0.0007451102*pixelsX, 0.051929936*pixelsY, true, 0},
    {15, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .32*1.5062028*pixelsX, .43096197*1.5062028*pixelsY,
        0, .08048099*1.5062028*pixelsY, true, 0},
    {21, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .32*pixelsX, .43096197*pixelsY, 0, .08048099*pixelsY, false, 0},
    {22, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .32*pixelsX, .43096197*pixelsY, 0, .08048099*pixelsY, false, 0},
    {24, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        3.68*.2*pixelsX, 1.7*.2*pixelsY, 0, 0, false, 0},
    {97, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .48764962*1.7*pixelsX, .19262436*1.7*pixelsY,
        -.0044807494*1.7*pixelsX, -.007438913*1.7*pixelsY, true, 0},
    // Exact source root BoxCollider2D .4x.4, identity TRS. Field-Y projection
    // is applied by the native query on6-row terrain, as for the other source boxes.
    {177, PROJECTILE_PEA, 30, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, true, 0},
    {153, PROJECTILE_PEA, 30, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, true, 0},
    {154, PROJECTILE_PEA, 60, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, true, 0},
    {110, PROJECTILE_PEA, 50, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, true, 0},
    {206, PROJECTILE_PEA, 60, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, true, 0},
    {175, PROJECTILE_PEA, 30, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, true, 0},
    {227, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        .4*pixelsX, .4*pixelsY, 0, 0, false, 0},
    // Spruce127: source InitData normalSpeed6 then Shoot1 doubles it.
    {127, PROJECTILE_PEA, 20, float(12*.01*pixelsX), 2000, true,
        .96707606*pixelsX,.10142982*pixelsY,.0059798956*pixelsX,.011886999*pixelsY,false,1},
    {18, PROJECTILE_PEA, 20, kFusionCherryProjectilePixelsPerTick, 2000, true,
        3.5532758*.10968053*pixelsX, 1.4299067*.10968053*pixelsY,
        -.036273837*.10968053*pixelsX, .07308346*.10968053*pixelsY, false, 2}
};
}

bool FusionSource41SharedProjectile(uint16_t kind)
{
    if(kind==110)return FusionUsesSource41Plant(1199);
    if(kind==177)return FusionUsesSource41Plant(1385)||FusionUsesSource41Plant(1386)||FusionUsesSource41Plant(1387)||FusionUsesSource41Plant(1388)||FusionUsesSource41Plant(1328);
    return kind==175 ? FusionUsesSource41Plant(1319)||FusionUsesSource41Plant(1320)||FusionUsesSource41Plant(1321)||FusionUsesSource41Plant(1322) :
        kind==227 && FusionUsesSource41Plant(1412);
}
bool FusionSource41SharedProjectilePhaseValid(uint16_t kind,uint8_t phase,ProjectileMotion motion)
{
    if(kind==177||kind==110)return ((phase==0||phase==2)&&motion==MOTION_STRAIGHT)||
        (phase==1&&motion==MOTION_BACKWARDS)||((phase==3||phase==4)&&motion==MOTION_THREEPEATER);
    if(kind==175)return ((phase==0||phase==2)&&motion==MOTION_STRAIGHT)||
        (phase==1&&motion==MOTION_BACKWARDS);
    return kind==227&&phase==0&&motion==MOTION_STRAIGHT;
}
bool TryGetFusionSource41StarBurst(int tick,int age,unsigned& burst)
{
    if(tick<0 || age<0 || (tick&1))return false;
    const int64_t birth=int64_t(tick)-age;
    const auto half=[](int64_t value){return value>=0?value/2:-((-value+1)/2);};
    const int64_t callbacks=half(tick)-half(birth);
    if(callbacks<10 || callbacks>110 || (callbacks-10)%25)return false;
    burst=unsigned((callbacks-10)/25);return true;
}
bool TryGetFusionSource41StarBurstAngle(unsigned ray,float& radians)
{
    if(ray>=5)return false;
    radians=float(-36+72*int(ray))*.017453292f;return true;
}
const FusionStraightProjectileProfile* FindFusionStraightProjectileProfile(uint16_t kind)
{
    if(kind==127&&!FusionUsesSource41Plant(36))return nullptr;
    if ((kind==175 || kind==177 || kind==227) && !FusionSource41SharedProjectile(kind)) return nullptr;
    for (const auto& profile : profiles) if (profile.kind == kind) return &profile;
    return nullptr;
}

bool FusionStraightProjectileMetadataValid(uint16_t kind, ProjectileType nativeType, int damage, int sunOnHit)
{
    const auto* profile = FindFusionStraightProjectileProfile(kind);
    const bool source41 = (kind==0 && damage==40 && FusionUsesSource41Plant(1058)) ||
        (kind==1 && damage==40 && FusionUsesSource41Plant(1017)) ||
        (kind==21 && damage==40 && FusionUsesSource41Plant(1038)) ||
        (kind==15 && damage==40 && FusionUsesSource41Plant(1182)) ||
        (kind==97 && (damage==40||damage==80) && FusionUsesSource41Plant(1182));
    return profile && profile->nativeType == nativeType && (profile->damage == damage || source41) && sunOnHit == 0;
}

bool TryMakeFusionStraightProjectileRect(const FusionStraightProjectileProfile& profile,
    double centerX, double centerY, FusionStraightProjectileRect& result)
{
    if (!profile.sourceCollider || !std::isfinite(centerX) || !std::isfinite(centerY)) return false;
    result = {centerX+profile.offsetX-profile.width/2, centerY+profile.offsetY-profile.height/2,
        profile.width, profile.height};
    return true;
}

bool FusionStraightProjectileCanHit(int sourceStatus, bool sameRow, bool mindControlled, float bodyHealth)
{
    // Existing Pea/Cherry and fresh PuffPea share Bullet.CheckZombie. Keep
    // native dead phases separate from this source-status predicate.
    return FusionCherryProjectileCanHit(sourceStatus, sameRow, mindControlled, bodyHealth);
}

bool FusionStraightProjectileExpired(const FusionStraightProjectileProfile& profile,
    double x, double y, int ageTicks, double minX, double maxX, double minY, double maxY, uint8_t specialType)
{
    if(profile.kind==177&&(specialType==3||specialType==4))specialType=0; // right2 shares ordinary MoveDie boundaries.
    if (!std::isfinite(x+y+minX+maxX+minY+maxY) || minX >= maxX || minY >= maxY || ageTicks < 0 ||
        specialType > 2 || (specialType && !profile.supportsSplitPhases)) return true;
    // Source Bullet.maxX=Board.maxX+1. Ordinary MoveDie permits one more unit;
    // outbound/returned Split phases do not. Returned shots have no lower-X death.
    return ageTicks > profile.maximumAgeTicks || (specialType == 0 && x < minX-2.0) ||
        x > maxX+(specialType == 0 ? 2.0 : 1.0) || y < minY || y > maxY;
}

bool TryGetFusionPuffPeaMuzzle(uint16_t plantKind, float& sourceX, float& sourceY)
{
    struct Muzzle { uint16_t kind; float x, y; };
    constexpr Muzzle muzzles[] = {{1018,.2695f,.084f},{1019,.27025f,.084f},{1065,.28802f,.09911f}};
    for (const auto& muzzle : muzzles)
        if (muzzle.kind == plantKind) { sourceX = muzzle.x; sourceY = muzzle.y; return true; }
    return false;
}
}
