#pragma once
#include <cstdint>
class Plant;class Projectile;class Board;class Zombie;
namespace LawnFusion {
struct SourceAttackTimeline41;struct SourceAttackTimelinePose41;struct SourceDelayedAction41;struct FusionSourceGraph313Parameters;
bool IsNativeSourceHolyStar311_41(const Plant*);
bool InitializeNativeSourceHolyStar311_41(Plant*);
bool UpdateNativeSourceHolyStar311_41(Plant*);
bool CanInvokeNativeSourceHolyStar311_41(const Plant*);
bool ShootNativeSourceHolyStar311_41(Plant*,bool animShoot);
bool GetNativeSourceHolyStar311Pose41(const Plant*,bool skill,SourceAttackTimelinePose41&);
bool ReadNativeSourceHolyStar311Skill41(const Plant*,SourceAttackTimeline41&,uint32_t&);
bool WriteNativeSourceHolyStar311Skill41(Plant*,const SourceAttackTimeline41&,uint32_t);
bool ReadNativeSourceHolyStar311Parameters41(const Plant*,FusionSourceGraph313Parameters&);
void ResumeNativeSourceHolyStar311Award41(Board*,const SourceDelayedAction41&);
bool TrackNativeSourceHolyStar249_41(Projectile*);
bool HitNativeSourceHolyStar249_41(Projectile*,Zombie*);
}
