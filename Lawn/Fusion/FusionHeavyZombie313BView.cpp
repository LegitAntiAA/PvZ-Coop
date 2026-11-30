#include "FusionLateZombie363Rules.h"
#include "FusionNativeHeavyZombie313B.h"
#include "FusionNextZombie343Rules.h"
#include <cmath>
namespace LawnFusion
{
bool NativeHeavyZombie313BKind(uint16_t k){return k==28||FusionCatapult343Kind(k)||k==32||FusionLadder313BKind(k)||FusionBigPogoShared41Kind(k)||k==45||k==203||k==223;}
bool ValidateFusionHeavyZombie313BView(uint16_t k,const FusionHeavyZombie313BView& s)
{
 if(!NativeHeavyZombie313BKind(k)||s.ammo>25||s.armorStage>2||s.pogoWait>2||!std::isfinite(s.jumpSpeed)||s.catapultFlags343>7||(!FusionDrownCatapult343Kind(k)&&s.catapultFlags343))return false;
 FusionHeavyZombie313BView canonical;
 if(k==28){if(s.status!=0&&s.status!=1&&s.status!=12&&s.status!=13)return false;canonical.status=s.status;canonical.axePresent=s.axePresent;canonical.lookBack=s.lookBack;}
 else if(FusionCatapult343Kind(k)){if(s.status||(!FusionDrownCatapult343Kind(k)&&s.armorStage>1)||(FusionDrownCatapult343Kind(k)&&(s.ammo>2||((s.catapultFlags343&2)&&s.ammo==2)||((s.catapultFlags343&4)&&s.ammo!=0))))return false;canonical.ammo=s.ammo;canonical.shooting=s.shooting;canonical.caltropDying=s.caltropDying;canonical.armorStage=s.armorStage;canonical.catapultFlags343=s.catapultFlags343;}
 else if(FusionLadder313BKind(k)){if(s.status!=0&&s.status!=1&&s.status!=18)return false;if(s.status==18&&!s.ladderVisible)return false;canonical.status=s.status;canonical.ladderVisible=s.ladderVisible;canonical.armorStage=s.armorStage;}
 else if(FusionPogoShared41Kind(k))
 {
  if(!FusionPogo313BViewValid(k,{s.status,s.pogoWait,s.pogoPaused,s.pogoStarted,s.jumped,s.shadowEnabled,s.lostJumper})||s.jumpSpeed<1.1f||s.jumpSpeed>1.4f)return false;
  canonical.status=s.status;canonical.pogoWait=s.pogoWait;canonical.pogoPaused=s.pogoPaused;canonical.pogoStarted=s.pogoStarted;
  canonical.jumped=s.jumped;canonical.lostJumper=s.lostJumper;canonical.shadowEnabled=s.shadowEnabled;canonical.jumpSpeed=s.jumpSpeed;
  if(FusionBigPogoShared41Kind(k)||FusionJackboxJump41Kind(k))canonical.armorStage=s.armorStage;
 }
 else if(k==45){if(s.status!=s.bungee.status||!FusionBungee313BViewValid(s.bungee,10,6)||s.bungee.setZombie)return false;canonical.status=s.status;canonical.bungee=s.bungee;}
 // Gold source4/5/6/status/armor/award uses gold269, validated separately.
 return canonical==s;
}
}
