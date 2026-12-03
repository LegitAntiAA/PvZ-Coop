#include "FusionSourceVector219_41Rules.h"
#include "FusionSourceAbyssSword300_41Rules.h"
#include "FusionSourceCattailLour926_41Rules.h"
#include "FusionSourceIFVBlover961_41Rules.h"
#include "FusionSourceSolarLunar41Rules.h"
#include "FusionSourceSquashRemainder41Rules.h"
#include "FusionSourceMagnetSquashNut5008_41Rules.h"
#include "FusionSourceSubMelon41Rules.h"
#include "FusionSourceFireOcean41Rules.h"
#include "FusionSourceCannonExplodeSplat41Rules.h"
#include "FusionSourceGoldSquashShadow41Rules.h"
#ifndef LAWN_FUSION_NATIVE_WORLD_REMAINDER269_H
#define LAWN_FUSION_NATIVE_WORLD_REMAINDER269_H
#include "FusionWorldRemainder269Rules.h"
#include "FusionSourceNuclear41Rules.h"
#include "FusionSourceConnectPortal41Rules.h"
#include "FusionSourceWinterMelon41Rules.h"
#include "FusionSourceSquashResidue41Rules.h"
#include "FusionSourceLittleCabbage41Rules.h"
#include "FusionSourcePortalCornHole41Rules.h"
#include "FusionSourceTentacle960_41Rules.h"
#include "FusionSourceFlyingDragon979_41Rules.h"
#include "FusionSourcePotatoSeed41Rules.h"
#include "FusionSourceLoonNut41Rules.h"
#include "FusionSourceLittleSquash41Rules.h"
#include <vector>
class Board;class Plant;class Projectile;class Zombie;
namespace LawnFusion
{
struct NativePlant41Key;
bool CanCreateNativeSourcePotatoSeed41(const NativePlant41Key&,int column,int row);
Projectile* CreateNativeSourcePotatoSeed41(const NativePlant41Key&,int column,int row,float x,float y,int sourceOrderRow);
bool CanCreateNativeSourceDoomMeteorite41(Board*);
Projectile* CreateNativeSourceDoomMeteorite41(const NativePlant41Key&);
struct NativeWorldRemainder269Reference {uint16_t id=0;uint32_t token=0;};
struct NativeWorldRemainder269Pending {int deadline=0;uint8_t type=0;};
struct NativeWorldRemainder269BoardState
{
    bool initialized=false;
    int passiveDeadline=0,activeDeadline=0,ultimateDeadline=0;
    std::vector<NativeWorldRemainder269Pending> pending;
};
enum class NativeWorldRemainder269Family:uint8_t {LourFly,Meteorite,JumpSun41,Radiation41,ConnectPortal41,WinterCloud41,SquashResidue41,LittleCabbageSquash41,PortalCornBlackHole41,Tentacle960_41,FlyingDragon979_41,PotatoSeed41,LoonNut41,LittleSquash41,SubMelon41,GoldSquashShadow41=15,FireOcean41=16,MagnetSquashNutVisual5008_41=17,CannonExplodeSplat41=18,UmbrellaSquashProjectile1495_41=20,SolarLunar41=21,CattailLourFly41=22,IFVWingman961_41=23,BigSword300_41=24,Corner219_41=30};
struct NativeWorldRemainder269AuxState
{
    NativeWorldRemainder269Family family=NativeWorldRemainder269Family::LourFly;
    uint32_t instanceToken=0;NativeWorldRemainder269Reference parent;
    float targetX=0,targetY=0; // Fixed source targetPosition/minY in Board coordinates.
    bool sourceSniperMeteorite41=false;int32_t sourceMeteoriteFromType41=-1;
    int parentDamage=0; // Source managed owner.damage survives Unity destruction.
    int ageTicks=0,nextShotAge=0; // age mirrors real Projectile.mProjectileAge.
    uint8_t shots=0,type=0;bool ready=false,sun=false,impacted=false;
    std::vector<NativeWorldRemainder269Reference> jumpTargets41;
    uint16_t jumpCursor41=0;
    uint8_t jumpLive41=0;
    float jumpSpeed41=0;
    SourceRadiation41State radiation41;
    SourceConnectPortal41State connectPortal41;
    SourceWinterCloud41State winterCloud41;
    SourceSquashResidue41State squashResidue41;
    SourceLittleCabbage41State littleCabbage41;
    SourcePortalCornHole41State portalCornHole41;
    SourceGoldBlackHole141_41State goldBlackHole141_41;
    SourceTentacle960_41State tentacle960_41;
    SourceFlyingDragon979_41State flyingDragon979_41;
    SourcePotatoSeed41State potatoSeed41;
    SourceLoonNut41State loonNut41;
    SourceLittleSquash41State littleSquash41;
    SourceSubMelon41State subMelon41;
    SourceFireOcean41State fireOcean41;
    SourceCannonExplodeSplat41State cannonExplodeSplat41;
    SourceSolarLunar41State solarLunar41;
    SourceCattailLourFly926_41State lourFly926_41;
    SourceIFVWingman961_41State ifvWingman961_41;
    SourceBigSword300State41 bigSword300_41;
    SourceCorner219State41 corner219_41;
    SourceGoldSquashShadow41State goldSquashShadow41;
    SourceMagnetNutVisual5008_41 magnetNutVisual5008_41;
    SourceUmbrellaSquash1495Projectile41 umbrellaSquash1495_41;
};
struct NativeWorldRemainder269ShotState
{NativeWorldRemainder269Reference parent;int ageTicks=0;};
NativeWorldRemainder269BoardState* EditNativeWorldRemainder269BoardState(Board*,bool create=false);
const NativeWorldRemainder269BoardState* GetNativeWorldRemainder269BoardState(const Board*);
NativeWorldRemainder269AuxState* EditNativeWorldRemainder269AuxState(Projectile*,bool create=false);
const NativeWorldRemainder269AuxState* GetNativeWorldRemainder269AuxState(const Projectile*);
NativeWorldRemainder269ShotState* EditNativeWorldRemainder269ShotState(Projectile*,bool create=false);
const NativeWorldRemainder269ShotState* GetNativeWorldRemainder269ShotState(const Projectile*);
// Root owns actual assets/typed AUX renderer/FX49,51,98 and Solar existence.
bool EnsureNativeWorldRemainder269Assets(Board*,NativeWorldRemainder269Family,uint8_t type);
bool QueryNativeWorldRemainder269Solar(const Board*,bool& present);
bool CreateNativeWorldRemainder269ImpactEffect(Board*,uint16_t sourceEffect,float x,float y,int row);
// Source item0: actual native Sun coins with the source random birth offsets.
bool EmitNativeWorldRemainder269MeteoriteSun(Board*,float x,float y,int count);
bool GetNativeWorldRemainder269AuxNodePoint(const Projectile*,const char*,float& x,float& y);
enum class NativeWorldRemainder269Trait:uint8_t {Ultimate8,Ultimate9,Advanced19,Advanced34,Advanced35,Advanced45,Debuff19};
bool HasNativeWorldRemainder269Trait(const Board*,NativeWorldRemainder269Trait);
bool NativeWorldRemainder269ShootingBoard(const Board*);
// Proven source Bullet.TrackUpdate/GetNearestZombie for movingWay6, implemented
// by this module; raw target is the real native Projectile.mTargetZombieID.
bool MoveNativeWorldRemainder269GenericHoming(Projectile*,float sourceTrackSpeed);
// Actual source geometry supplied by the registered source91 package, not the
// native SPIKE carrier rectangle. Collision dispatch may call the impact hook.
bool IsNativeWorldRemainder269Plant(const Plant*);
bool InitializeNativeWorldRemainder269Plant(Plant*);
bool UpdateNativeWorldRemainder269Plant(Plant*);
void UpdateNativeWorldRemainder269PlantPhase(Plant*);
bool DispatchNativeWorldRemainder269Shot(Plant*);
bool GetNativeWorldRemainder269VisualPose(const Plant*,const char*& base,float& seconds,const char*& additive,float& additiveSeconds);
bool GetNativeWorldRemainder269SummonPose(const Plant*,const char*& state,float& seconds);
bool InitializeNativeWorldRemainder269Board(Board*);
void UpdateNativeWorldRemainder269Board(Board*);
bool ActivateNativeWorldRemainder269Meteorite(Board*);
Projectile* CreateNativeWorldRemainder269Meteorite(Board*,uint8_t type);
// Exact source965 continuation operands; survive its water Die8.
struct NativeSourceNuclearSquash41Birth {float x=0,y=0,life=0;int row=0,order=0,damage=0,column=-1;};
bool CaptureNativeSourceNuclearSquash41(Plant*,const NativePlant41Key&,float x,float y,int raw,NativeSourceNuclearSquash41Birth&);
bool EmitNativeSourceNuclearSquash41(const NativePlant41Key&,const NativeSourceNuclearSquash41Birth&);
bool CaptureNativeSourceNuclearCherry41(Plant*,const NativePlant41Key&,int raw,NativeSourceNuclearSquash41Birth&);
bool EmitNativeSourceNuclear41(const NativePlant41Key&,const NativeSourceNuclearSquash41Birth&);
bool CanCreateNativeSourceRadiation41(Board*,int raw,int report,float life);
Projectile* CreateNativeSourceRadiation41(Board*,float x,float y,int row,int raw,int report,float life);
// Source ConnectPortal.CreatePortalGroups: actual own Portal/PortalBall
// objects, four-second lifetime, no BulletID or effect-kind substitution.
bool CanCreateNativeSourceConnectPortal41(Board*,int portalCount,int shootCount,int raw);
// Actual Tentacle current target and persistent Zombie.tentacle references.
bool IsNativeSourceTentacle960Holding41(const Zombie*);
Projectile* CreateNativeSourceTentacle960_41(const NativePlant41Key&,uint8_t mode,int damage,float x,float y,float homeX,float homeY,int row);
struct NativeSnapshotFrame;
void ProjectNativeSourceTentacle960Frame41(NativeSnapshotFrame&);
void NativeSourceFlyingDragon979Removing41(Projectile*);
bool CanCreateNativeSourceFlyingDragon979_41(const NativePlant41Key&);
Projectile* CreateNativeSourceFlyingDragon979_41(const NativePlant41Key&);
bool HasNativeSourceWinterCloud41(const Board*);
bool CanSetNativeSourceWinterCloud41(Board*);
Projectile* SetNativeSourceWinterCloud41(const NativePlant41Key&,bool melonSputter,uint8_t sourceStatus);
Projectile* CreateNativeSourceConnectPortal41(Board*,int portalCount,int shootCount,float sourceX,int raw,const NativePlant41Key* continuation=nullptr);
// Root binds the actual DoomType1/2 factory and source Particle27 separately.
// Nuclear2 must honor GameConfig.distablexplodeFlash; Nuclear1 is unconditional.
bool EnsureNativeSourceNuclearDoom41(Board*,uint8_t doomType);
bool EmitNativeSourceNuclearDoom41(Board*,uint8_t doomType,float x,float y,int row);
bool EmitNativeSourceNuclear181Land41(Board*,float x,float y,int row);
bool IsNativeSourceNuclear181(const Projectile*);
bool MoveNativeSourceNuclear181(Projectile*);
bool HandleNativeSourceNuclear181Collision(Projectile*);
bool ApplyNativeSourceNuclear181Impact(Projectile*,Zombie*);
bool CanCreateNativeSourceSniperMeteorite41(Board*,int capturedDamage);
Projectile* CreateNativeSourceSniperMeteorite41(Board*,int capturedDamage,int sourceFromType);
bool SummonNativeWorldRemainder269LourFly(Plant*);
Projectile* CreateNativeSourceJumpSun41(Board*,float rootX,float rootY,int row,int actualDamage);
bool IsNativeWorldRemainder269Aux(const Projectile*);
bool UpdateNativeWorldRemainder269Aux(Projectile*);
bool MoveNativeWorldRemainder269Source91(Projectile*);
bool ApplyNativeWorldRemainder269Source91Impact(Projectile*,Zombie*);
bool NativeWorldRemainder269BoardStateValid(const NativeWorldRemainder269BoardState&);
bool NativeWorldRemainder269AuxStateValid(const NativeWorldRemainder269AuxState&);
bool NativeWorldRemainder269ShotStateValid(const NativeWorldRemainder269ShotState&);
}
#endif
