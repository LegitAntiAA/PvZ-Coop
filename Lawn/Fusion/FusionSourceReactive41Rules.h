#pragma once
#include "FusionAttributeClock41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceMine41Kind(uint16_t k) {return k==4||k==1009||k==1231||k==1422;}
inline bool SourceMine41ProducerKind(uint16_t k) {return k==1009;}
inline bool SourceIceInstant41Kind(uint16_t k) {return k==10||k==1367;}
inline bool SourceReactive41ClockKind(uint16_t k) {return SourceMine41Kind(k)||SourceIceInstant41Kind(k);}
inline bool SourceReactive41BlastKind(uint16_t k) {return k==11||k==16||k==1040;}
inline bool SourceReactive41MainKind(uint16_t k) {return SourceReactive41ClockKind(k)||SourceReactive41BlastKind(k);}
inline bool SourceReactive41ClockValid(uint16_t k,const SourceAttributeClock41& c) {
 const float max=SourceMine41Kind(k)?16.f:SourceIceInstant41Kind(k)?1.5f:-1.f;
 return max>0&&c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=max&&
  c.last>=0&&c.last<=max&&c.maximum==-1.f&&!c.completionPending&&!c.revision;
}
inline bool SourceMine41TriggerTarget(int status,bool sameRow,bool controlled,bool beforeDying) {
 // PotatoMine.PotatoSearchZombie4F1010, then OnTriggerStay4F0F20.
 return sameRow&&!controlled&&!beforeDying&&status!=1&&status!=2&&status!=3&&status!=10&&status!=14&&status!=16;
}
inline bool SourceMine41BombTarget(int status,bool sameRow,bool controlled) {
 // AoeDamage.SmallBombPotato84FE50 -> BombPotato: unlike trigger, no
 // beforeDying/1/2/3 filter. HypnoMine4E04B0 has the same two status rejects.
 return sameRow&&!controlled&&status!=10&&status!=16;
}
}
