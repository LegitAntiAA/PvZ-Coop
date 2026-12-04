#ifndef LAWN_FUSION_NATIVE_STAR_269_H
#define LAWN_FUSION_NATIVE_STAR_269_H
#include "FusionStar269Rules.h"
#include "FusionSourceStar41Rules.h"
#include "FusionNativeBloverFamily3_41.h"
#include <vector>
#include "FusionNativeBloverRemainder41.h"
#include "FusionShooterTiming.h"
#include "FusionSourceUltimateTorch41Rules.h"
#include "FusionNativeAirProjectile41.h"
#include "../../SexyAppFramework/Rect.h"
#include <array>
#include <cmath>
#include <span>
class Board;class Plant;class Projectile;class Zombie;
namespace LawnFusion
{
// Actual star.Update tail; physical movement stays with the current-way driver.
bool StepNativeSourceStarClass41(Projectile*);
bool StepNativeSourceIceStarSpiral41(Projectile*);
bool StepNativeSourceUltimateStar41(Projectile*);
bool CollideNativeSourceStarAirTargets41(Projectile*);
bool MoveNativeSourceLunarStar41(Projectile*);
// Actual Bullet.targetProjectiles(+80), null at InitData. Only a genuine
// caller that writes that list may bind it; it is not the Board candidate list.
bool SetNativeSourceStarAirTargets41(Projectile*,const std::vector<NativeSourceAirProjectile41Key>&);
bool QueryNativeSourceStarHitFilters41(const Projectile*,std::span<const uint8_t>&);
bool CanNativeSourceStarHitZombie41(const Projectile*,Zombie*,bool targetSearch=false);
void InitializeNativeSourceStarHitFilters41(Projectile*);
void UpdateNativeSourceStarMovingWayFilters41(Projectile*,uint8_t actualWay);
struct NativeStar269Reference {uint16_t id=0;uint32_t token=0;};
struct NativeStar269PlantState
{
    bool attracting=false;
    uint16_t sourceMaxBullets41=0;
    float sourceAccelerateTime92041=0,sourceCenterX41=0,sourceCenterY41=0;
    // Only the first profile.storageSlots entries exist in the source backing array.
    std::array<NativeStar269Reference,240> slots{};
};
struct NativeStar269ProjectileState
{
    uint32_t instanceToken=0;
    uint16_t ownerId=0,ownerSlot=0;
    uint32_t ownerToken=0;
    bool accelerated=false,colliderEnabled=true,movingToCircle=true;
    bool backwardShot41=false; // Source Bullet_star.backwardShot(0x168), retained through Blover release.
    bool sourceIceSpiral41=false; // Actual IceStar.BulletUpdate continuation, stopped permanently when way leaves5.
    float elapsed=0,angularSpeed=-3,angle=0,trackSpeed=5;
    float targetX=0,targetY=0; // Source targetPosition, not another actor transform.
    uint16_t targetZombieId=0;
    uint32_t targetZombieToken=0;
    int sourceClassTick41=-1,sourceLunarMoveTick41=-1; // Host execution guards, no IO/animation clock.
    std::vector<uint8_t> sourceHitFilters41,sourceBeforeHitFilters41; // Actual D0 / copied158 List, with order and duplicates.
};
inline bool NativeSourceStarHitFilterLists41Valid(const NativeStar269ProjectileState&s,bool source)
{
 if(!source)return s.sourceHitFilters41.empty()&&s.sourceBeforeHitFilters41.empty();
 // Encoding capacity only. The runtime list is never trimmed or clamped.
 if(!s.ownerId&&!s.sourceBeforeHitFilters41.empty())return false;
 for(const auto*v:{&s.sourceHitFilters41,&s.sourceBeforeHitFilters41})for(uint8_t filter:*v)if(filter>6)return false;return true;
}
inline bool NativeStar269PlantStateValid(uint16_t kind,const NativeStar269PlantState& s,bool source41=false)
{
    const auto* profile=FindFusionStar269Profile(kind);if(!profile||!profile->storageSlots)return false;
    if(!std::isfinite(s.sourceAccelerateTime92041)||!std::isfinite(s.sourceCenterX41)||!std::isfinite(s.sourceCenterY41)||std::abs(s.sourceCenterX41)>40||std::abs(s.sourceCenterY41)>40)return false;
    if(source41){if(kind==1084?(s.sourceMaxBullets41!=20&&s.sourceMaxBullets41!=80):(s.sourceMaxBullets41!=20&&s.sourceMaxBullets41!=60&&s.sourceMaxBullets41!=240))return false;
        if(kind==920?(s.sourceAccelerateTime92041!=0&&s.sourceAccelerateTime92041!=1.5f):s.sourceAccelerateTime92041!=0)return false;}
    else if(s.sourceMaxBullets41||s.sourceAccelerateTime92041||s.sourceCenterX41||s.sourceCenterY41)return false;
    for(std::size_t i=0;i<s.slots.size();++i)
    {
        const auto ref=s.slots[i];if(source41&&ref.id&&i>=s.sourceMaxBullets41)return false;if((ref.id==0)!=(ref.token==0))return false;
        if(i>=profile->storageSlots&&ref.id)return false;
        if(ref.id){if(!s.attracting)return false;for(std::size_t j=0;j<i;++j)if(s.slots[j].id==ref.id||s.slots[j].token==ref.token)return false;}
    }
    return true;
}
// Root provides Context full-generation maps. create is host-only; client snapshot
// adoption writes its validated map directly and never initializes another clock.
NativeStar269PlantState* EditNativeStar269PlantState(Plant*,bool create=false);
const NativeStar269PlantState* GetNativeStar269PlantState(const Plant*);
NativeStar269ProjectileState* EditNativeStar269ProjectileState(Projectile*,bool create=false);
const NativeStar269ProjectileState* GetNativeStar269ProjectileState(const Projectile*);
// Root owns the actual shared equipment magnetCount and Board meteorite subsystem.
int GetNativeStar269MagnetCount(const Plant*);
bool TryActivateNativeStar269Meteorite(Plant*);
// Root extends its source10 adapter to arbitrary damage, preserving source
// burn/armor/MC/terrain policy; the Star module owns only circle/row admission.
bool ApplyNativeSourceExplosionDamage(Zombie*,int damage);
// Only real typed NPC26/205/206 use this source49 object/status callback.
// Unimplemented recipient scripts return false and remain an explicit gate.
bool TryApplyNativeStar269UltimateRecipient(Zombie*,bool& objectBroken);
inline bool NativeStar269ProjectileStateValid(uint16_t kind,uint8_t way,const NativeStar269ProjectileState& s,bool source41=false)
{
    if(!FusionStar269ProjectileClass(kind)||!s.instanceToken||((s.ownerId==0)!=(s.ownerToken==0))||
       ((s.targetZombieId==0)!=(s.targetZombieToken==0))||!std::isfinite(s.elapsed)||s.elapsed<0||s.elapsed>(kind==243?20.02f:6.02f)||
       (s.sourceIceSpiral41&&kind!=243)||
       !std::isfinite(s.angularSpeed)||s.angularSpeed< -6||s.angularSpeed> -3||!std::isfinite(s.angle)||(!source41&&(s.angle< -50||s.angle>6.283186f))||
       !std::isfinite(s.trackSpeed)||(source41?(kind==249?(s.trackSpeed!=8&&s.trackSpeed!=12&&s.trackSpeed!=16):kind==144||kind==104?(s.trackSpeed!=5&&s.trackSpeed!=7.5f&&s.trackSpeed!=8&&s.trackSpeed!=10&&s.trackSpeed!=12&&s.trackSpeed!=16):SourceUltimateStarClass41(kind)?(s.trackSpeed!=8&&s.trackSpeed!=11&&s.trackSpeed!=12&&s.trackSpeed!=16&&s.trackSpeed!=16.5f&&s.trackSpeed!=22):(s.trackSpeed!=5&&s.trackSpeed!=7.5f&&s.trackSpeed!=10)):(kind==49?(s.trackSpeed!=8&&s.trackSpeed!=16):(s.trackSpeed!=5&&s.trackSpeed!=10)))||
       !std::isfinite(s.targetX)||!std::isfinite(s.targetY)||std::abs(s.targetX)>40||std::abs(s.targetY)>40)return false;
    if(s.ownerId)return way==10&&s.accelerated&&!s.colliderEnabled&&s.ownerSlot<240;
    return !s.ownerSlot&&way!=10;
}
void InitializeNativeSourceStarHitFilters41(Projectile*);
void UpdateNativeSourceStarMovingWayFilters41(Projectile*,uint8_t actualWay);
bool ConvertNativeSourceTorchStar41(Plant*,Projectile*);
bool NativeSourceStar41WorldSupported(const Board*);
Zombie* FindNativeSourceStarTarget41(Plant*);
bool EmitNativeSourceScaredyStar41(Plant*);
bool EmitNativeSourceNutStars41(Board*,int row,int order,float x,float y,int raw);
struct NativePlant41Key;
bool EmitNativeSourceJalaStar146_41(const NativePlant41Key&,int raw,float x,float y,float angle,int row);
bool EmitNativeSourceTowerNutStar39_41(const NativePlant41Key&,int raw,float x,float y,uint8_t way,float degrees);
bool EmitNativeSourceFumeStars41(Board*,int row,int order,float x,float y,int raw,int report);
bool EmitNativeSourceHypnoStars41(Board*,int row,int order,float x,float y,int raw,uint8_t volley);
bool EmitNativeSourceSniperStars41(Plant*,int row,int order,float x,float y,int raw,uint32_t targetFullUid);
bool IsNativeStar269Plant(const Plant*);
const FusionShooterTimingProfile* GetNativeStar269Timing(const Plant*);
bool InitializeNativeStar269Plant(Plant*);
bool UpdateNativeStar269Plant(Plant*);
// Once per host native tick after native shooting counter decrement and before
// sampling animated source nodes; callers must not also advance legacy phase.
void UpdateNativeStar269PlantPhase(Plant*);
bool DispatchNativeStar269Shot(Plant*);
bool GetNativeStar269VisualPose(const Plant*,const char*& state,float& seconds);
void NativeStar269PlantRemoving(Plant*,int sourceReason);
bool NativeStar269Invulnerable(const Plant*);
// Call after AttachNativeProjectile for every proven StarBullet-derived source
// payload39..49 except47. Factory47=MagnetCactusBullet:Bullet is not a Star.
// Idempotent; existing real projectiles are retained.
bool NativeStar269ProjectileCreated(Projectile*);
void NativeStar269ProjectileRemoving(Projectile*);
bool IsNativeStar269Projectile(const Projectile*);
bool NativeStar269ProjectileColliderEnabled(const Projectile*);
bool MoveNativeStar269Projectile(Projectile*);
bool GetNativeStar269ProjectileCenter(const Projectile*,float& x,float& y);
bool GetNativeStar269ProjectileRect(const Projectile*,Sexy::Rect&);
bool HandleNativeStar269ProjectileCollision(Projectile*);
bool ApplyNativeStar269ProjectileImpact(Projectile*,Zombie*);
bool CanInvokeNativeSourceStarLand41(const Projectile*);
bool InvokeNativeSourceStarLand41(Projectile*);
}
#endif
