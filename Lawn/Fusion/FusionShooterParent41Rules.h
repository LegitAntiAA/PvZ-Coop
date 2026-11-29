#pragma once
#include "FusionPlantAttack41Rules.h"
namespace LawnFusion
{
struct SourceShooterParent41Plan {bool event5=false;bool shoot1=false;};
bool TryInitializeSourceShooterParent41(SourceShooterParent41State&); // BOTH actual prefabs serialize dreamTime=.1.
bool SourceShooterParent41StateValid(const SourceShooterParent41State&);
bool SourceShooterParent41Fresh(const SourceShooterParent41State&);
bool SourceShooterParent41NeedsTalentQuery(const SourceShooterParent41State&,bool isThrower);
// OnShoot body and AnimShoot's identical inline block. AnimShoot ALWAYS reaches
// virtual Shoot1; fastShoot bypasses only counter/talent/Event5. No event sink here.
bool TrySourceShooterParent41(SourceShooterParent41State&,bool isThrower,bool talent43,bool travel2004,bool animShoot,SourceShooterParent41Plan&);
// Shooter.FixedUpdate source order: baseFixed -> Active -> timer/clear ->
// conditional real AnimShoot -> dreamTime tick. Split lets callbacks retire or
// mutate the same full generation before the final dreamTime read/write.
bool TryBeginSourceShooterFixed41(SourceShooterParent41State&,float fixedDelta,bool active,bool& animShoot);
bool TryFinishSourceShooterFixed41(SourceShooterParent41State&,float fixedDelta,bool active);
struct Source930Scared41Plan {bool explode=false,resetInterval=false;};
bool TryPlanSource930Scared41(const SourcePlantAttack41State&,bool eveBalanced,bool boardIsShooting,Source930Scared41Plan&);
bool TryApplySource930ScaredReset41(SourcePlantAttack41State&); // After actual SetDoom/Die callback if generation remains usable.
}
