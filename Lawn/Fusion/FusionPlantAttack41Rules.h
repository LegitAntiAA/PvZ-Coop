#pragma once
#include <array>
#include <cstdint>
#include <vector>
#include <optional>
namespace LawnFusion
{
enum class SourcePlantAttack41Policy:uint8_t { Unbound,DamageOnly,GatlingDoom930,PeaScaredy1425,Thrower,PlainPlant,Shooter };
struct SourceAttackContribution41 {uint8_t key=0;float value=0;};
enum class SourceAttackPhase41:uint8_t {Idle,Shoot,Scared,ScaredIdle,ScaredGrow,CattailIdle,CattailShoot,ThrowerIdle,ThrowerShoot,ThrowerShoot2,ThrowerGrow,PumpkinIdle,PumpkinAction,PeaPumpkinEmpty,PeaPumpkinShoot,DroneIdle,DroneShoot,ShooterEmpty,ShooterShoot,GatlingShooting,GatlingShoot2,ShooterGrowIdle,ShooterGrowShoot,ShooterGrowShoot2,TowerIdle41,TowerShoot41,TowerAction2_41,TowerAction3_41,PuffGather=28,PuffGatherIdle=29,PuffDisgather=30,HamburgerIdle4_41=31,HamburgerIdle2_41,HamburgerIdle3_41,HamburgerIdle41,HamburgerShoot41,HamburgerShoot4_41,HamburgerShoot2_41,HamburgerShoot3_41};
struct SourceAttackTimeline41
{
    bool ready=false;
    SourceAttackPhase41 phase=SourceAttackPhase41::Idle;
    uint32_t loops=0;float seconds=0; // Integrated CLIP seconds, never wall age * latest parameter.
    bool shootQueued=false,nearZombie=false,shotConsumed=false;
    bool shoot2Queued=false; // Actual independent Corn Animator trigger; policyThrower only.
    bool blending=false;SourceAttackPhase41 outgoing=SourceAttackPhase41::Idle;
    uint32_t outgoingLoops=0;float outgoingSeconds=0,fadeElapsed=0,fadeDuration=0;
};
struct SourceShooterParent41State
{
    float dreamTime=0;int32_t onShootTimes=0;float fastShootTimer=0;bool fastShoot=false;
};
// One real async waiter. Refresh retains its outstanding wait when its source
// deadline is overwritten; a stack waiter subtracts its original value once.
struct SourceTempDamage41Waiter
{
    uint8_t key=0;float value=0,remaining=0,refreshDeadline=0;
    bool refresh=false;int32_t initialNativeTick=0,deadlineWrittenTick=0;
};
struct SourceTempSpeed41Waiter {float value=0,remaining=0;int32_t initialNativeTick=0;};
struct SourcePlantAttack41State
{
    SourcePlantAttack41Policy policy=SourcePlantAttack41Policy::Unbound;
    int baseDamage=0,damage=0;
    float interval=0,speedAdder=0,attributeSpeed=0,countdown=0;
    float portalBalloonRemaining102=0; // Actual Effect102 membership: positive remaining, no refresh while present.
    float cherryFastRemaining106=0; // Effect106: one +.5 attack-only contribution, refreshed5s lease.
    float lotusFastRemaining107=0; // Actual LotusFastShoot107, one refreshed5s +.3 attack-only contribution.
    float externalSpeed=0; // Actual external AddSpeed contributions, independent of keySelf.
    bool shootSpeedWritten=false;float shootSpeed=0; // Actual last Animator.SetFloat, never idle speed.
    bool selfSpeedPresent=false;float selfSpeed=0;
    uint8_t damageCount=0;
    std::array<SourceAttackContribution41,16> damageEntries{}; // Actual insertion order, including Pot56/58/61 and Star28/29.
    SourceAttackTimeline41 timeline;
    SourceShooterParent41State parent; // Exact source Shooter +270/+274/+278/+27C.
    std::vector<SourceTempSpeed41Waiter> potSpeed41; // Independent actual Jala/Dragon AddSpeed async waiters.
    std::vector<SourceTempDamage41Waiter> tempDamage41; // Same canonical attack state; canceled with actual owner destruction.
    std::vector<float> jalaRemaining; // Each entry is one independent +.5 contribution.
    std::vector<float> sunRepairRemaining31; // Independent30s +.1 callbacks; preserve accumulated f32 residue.
};
enum class SourceAttackBulletStatus41:int32_t {Default=0,DoomBig=6}; // Actual BulletStatus, NOT MoveWay or seconds.
struct SourceAttackEmission41
{
    uint16_t projectile=0;int damage=0;float animatorSpeed=1;SourceAttackBulletStatus41 bulletStatus=SourceAttackBulletStatus41::Default;
    bool countdownOverwritten=false;
};
bool SourcePlantAttack41StateValid(const SourcePlantAttack41State&);
bool TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy,int baseDamage,float interval,float countdown,SourcePlantAttack41State&);
bool TryAddSourcePlantSpeed41(SourcePlantAttack41State&,float);
bool TryAddSourcePotSpeedLease41(SourcePlantAttack41State&,float value,int32_t nativeTick);
bool TryStepSourcePotSpeedLeases41(SourcePlantAttack41State&,float sourceDelta,int32_t nativeTick);
bool TrySetSourcePortalBalloon102_41(SourcePlantAttack41State&);
bool TryStepSourcePortalBalloon102_41(SourcePlantAttack41State&,float sourceDelta);
bool TrySetSourceCherryFastShoot106_41(SourcePlantAttack41State&);
bool TrySetSourceLotusFastShoot107_41(SourcePlantAttack41State&);
bool TryStepSourceLotusFastShoot107_41(SourcePlantAttack41State&,float);
bool TryStepSourceCherryFastShoot106_41(SourcePlantAttack41State&,float);
bool TrySetSourceUltimateIce2Modifier52_41(SourcePlantAttack41State&,float value);
bool TrySetSourcePlantAttackModifier27_41(SourcePlantAttack41State&,float value);
bool TryGrowSourceSeaShroom54_41(SourcePlantAttack41State&);
bool TrySetSourceImitateWheat18_41(SourcePlantAttack41State&,int32_t effectCount);
bool TryUseSourcePlantDamageDictionary41(SourcePlantAttack41State&,const std::array<SourceAttackContribution41,16>&,uint8_t count);
bool TryAssignSourcePlantDamage41(SourcePlantAttack41State&,int value);
// Generic actual ModifyDamage keys, including HypnoPumpkin key20; specialized owners remain intact.
bool TryModifySourcePlantDamage41(SourcePlantAttack41State&,uint8_t key,float value,bool add=false,std::optional<float> maximum={});
bool TryModifyTempSourcePlantDamage41(SourcePlantAttack41State&,uint8_t key,float value,float seconds,bool stack,int32_t nativeTick);
bool TryStepSourceTempPlantDamage41(SourcePlantAttack41State&,float sourceDelta,int32_t nativeTick,bool* dictionaryWritten=nullptr);
bool TrySource1425Shot41(SourcePlantAttack41State&,SourceAttackEmission41&);
bool TrySource1425Scared41(SourcePlantAttack41State&);
bool TrySourceMutableAttackReenabled41(SourcePlantAttack41State&); // ActualTryBeActive154->1E8, noRNG.
bool TrySource930Shot41(SourcePlantAttack41State&,uint32_t& doomTimes,SourceAttackEmission41&); // Ordinary world: no Travel2/3.
bool TryAddSourceJalaCornLease41(SourcePlantAttack41State&,float sourceSeconds); // Exactly3 or6; value+.5, key48.
bool TryAddSourceSunRepairLease31_41(SourcePlantAttack41State&);
bool TryStepSourcePlantAttack41(SourcePlantAttack41State&,float sourceDelta,float workSpeed,bool advanceAttackCountdown,bool* dictionaryWritten=nullptr);

// Source1425's immutable captured damage domain. The complete reachable f32
// ledger is20..655412; transforms preserve exact finite source arithmetic.
// report=-1 is the actual NEW ThreeTorch child default, not recovered ancestry.
bool Source1425CapturedDamage41(uint16_t kind,int damage,uint8_t fire,int report,bool stamped);
bool Source1425SearchTarget41(int status,bool controlled);
bool Source1425NearTarget41(int status,bool controlled);
struct SourceAttackPoint41 {double x=0,y=0;};
bool TrySource1425NearBox41(double axisX,double axisY,const SourceAttackPoint41* polygon,unsigned count,bool& touches);
}
