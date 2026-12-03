#pragma once
#include "FusionCatalog.h"
#include "FusionDayZombie273Rules.h"
#include "FusionExtendedZombie313Rules.h"
#include "FusionWaterZombie313Rules.h"
#include "FusionBoss361Rules.h"
#include "FusionJackbox300Rules.h"
#include "SpecialZombie269Rules.h"
#include <cstdint>
class Zombie;
namespace LawnFusion {
bool NativeHeavyZombie313BKind(uint16_t);
// These families already own the real status field in their existing view.
// Other source actors use the single new canonical base field, independently
// of their Animator phase/native carrier phase. No override or stale fallback.
inline bool SourceBaseStatus41Owner(uint16_t kind)
{return !FindFusionDayZombie273Profile(kind)&&!FusionWaterZombie313Kind(kind)&&!NativeHeavyZombie313BKind(kind)&&!FindFusionExtendedZombie313Profile(kind)&&!FusionBoss361Kind(kind);}
inline bool SourceBaseStatus41FieldsValid(uint16_t kind,uint8_t status)
{
 if(!FusionUsesSource41Zombie(kind)||!SourceBaseStatus41Owner(kind))return !status;
 if(status<=2)return true;
 if(kind==60)return status==10;
 if(FusionJackbox300Kind(kind))return status==11;
 if(kind==313)return status==7;
 if(SpecialZombie269PaperKind(kind))return kind==242?(status==5||status==6):kind==104?status==6:status==4||status==5||status==6;
 return false;
}
// Exact base Zombie.ChangeStatus: status1 is absorbing; no source override exists.
// This receiver is bounded to actual Tentacle.GrabOver's literal2 writer.
bool ApplyNativeSourceZombieChangeStatus2_41(Zombie*);
// Actual Tanglekelp direct theStatus=0 writer; not virtual ChangeStatus.
bool ApplyNativeSourceZombieStatus0_41(Zombie*);
}
