#pragma once
#include <cstdint>
class Plant;class Projectile;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct SourceAttackTimeline41;struct FusionSourceGraph313Parameters;
bool IsNativeSourceUltimateStar909_41(const Plant*);
bool InitializeNativeSourceUltimateStar909_41(Plant*);
bool UpdateNativeSourceUltimateStar909_41(Plant*);
bool GetNativeSourceUltimateStar909Pose41(const Plant*,SourceAttackTimelinePose41&,bool summon=false);
bool ReadNativeSourceUltimateStar909Summon41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceUltimateStar909Summon41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceUltimateStar909Parameters41(const Plant*,FusionSourceGraph313Parameters&);
bool TriggerNativeSourceUltimateStar909Summon41(Plant*);
bool EmitNativeSourceUltimateMeteorite49_41(Board*,float x,float y,float angle);
bool CanInvokeNativeSourceUltimateStar909_41(const Plant*);
bool ShootNativeSourceUltimateStar909_41(Plant*,bool animShoot);
// Actual BulletHelper435240 Air branch, separate from Zombie hit filters.
bool CollideNativeSourceStarAirTargets41(Projectile*);
}
