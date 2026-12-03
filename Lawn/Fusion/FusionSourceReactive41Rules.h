#pragma once
#include "FusionAttributeClock41Rules.h"
#include "FusionSourcePumpinerChest41Rules.h"
#include "FusionSourceVisualPlantPair41Rules.h"
#include "FusionSourceTreasureMine1296_41Rules.h"
#include "FusionSourceCornFume41Rules.h"
#include "FusionSourceSpring940_41Rules.h"
#include "FusionSourceDoomSea1303_41Rules.h"
#include "FusionSourceJalaStar1198_41Rules.h"
#include "FusionSourceLichen41Rules.h"
#include "FusionSourceSeaMine41State.h"
#include "FusionSourceGrave41Rules.h"
#include "FusionSourcePresentZombie250_41Rules.h"
#include "FusionSourceCoffee211_41Rules.h"
#include "FusionSourceLotusAloes1227_41Rules.h"
#include "FusionSourceDoomFume1043_41Rules.h"
#include <cmath>
#include <cstdint>
namespace LawnFusion {
inline bool SourceMine41Kind(uint16_t k) {return k==1232||k==1401||k==983||k==4||k==1364||k==1007||k==1009||k==1231||k==1422||SourceSeaMine41Kind(k);}
inline bool SourceMine41ProducerKind(uint16_t k) {return k==1009;}
inline bool SourceUltimateIceDoom41PhaseValid(int stage,uint8_t mode,uint32_t events,uint16_t column,uint16_t row,float seconds,int columns,int rows) {
 return stage>=0&&stage<=2&&(mode==0||mode==5)&&events<2&&column<columns&&row<rows&&
  (mode?(std::isfinite(seconds)&&seconds>=0.f&&seconds<=1.666667f):(events==0&&seconds==-1.f));
}
inline bool SourceIceInstant41Kind(uint16_t k) {return k==10||k==1367||k==1368;}
inline bool SourceUltimateIce41PhaseValid(uint8_t mode,uint32_t count,uint16_t limit,float seconds,float speed) {
 return count<60&&limit<=50&&(mode==0||mode==3||mode==4)&&std::isfinite(speed)&&speed>=1.f&&speed<=3.f&&
  (mode?(std::isfinite(seconds)&&seconds>=0.f&&seconds<=.95f):seconds==-1.f);
}
inline bool SourceGoldIce41PhaseValid(uint8_t mode,uint32_t shots,float seconds) {
 return mode<=1&&(mode?(shots<=4&&std::isfinite(seconds)&&seconds>=0.f&&seconds<=1.01f):(shots==0&&seconds==-1.f));
}
inline bool SourceSeedEffect41Kind(uint16_t k){return k==238||k==241||k==1230;}
inline bool SourceDoomLeaf41Kind(uint16_t k){return k==1239||k==1242;}
inline bool SourceInstantBomb41Kind(uint16_t k){return k==959||k==1214||k==1317;}
inline bool SourceBombExtra41Kind(uint16_t k){return k==1002||k==1252||k==1308||k==1332||k==5007||k==5006||SourceInstantBomb41Kind(k);}
inline bool SourceReactive41ClockKind(uint16_t k) {return k==940||k==991|| k==1198||k==1227||k==211||k==4000||k==4001||k==1426||k==1353||k==1043||k==1173||k==41||k==1465||k==1466||k==1468||k==1475||SourceLichen41Kind(k)||SourceSeedEffect41Kind(k)||k==228||k==364||k==1277||k==981||k==305||k==990||k==995||k==992||k==1249||SourceMine41Kind(k)||SourceIceInstant41Kind(k);}
inline bool SourceReactive41BlastKind(uint16_t k) {return SourceDoomLeaf41Kind(k)||k==2||k==11||k==16||k==40||k==1040||k==1336||k==1384||SourceBombExtra41Kind(k)||SourceSeedEffect41Kind(k);}
inline bool SourceContactMine41Kind(uint16_t k) {return k==1162||k==1163;}
inline bool SourceContactReactive41Kind(uint16_t k) {return k==1036||k==1044||k==1451||SourceContactMine41Kind(k);}
// Source typed ancestry, not an admission list: property setter requires a
// real canonical PotatoMine clock for these possible world-factory results.
inline bool SourceContactMine41FuturePotato(uint16_t k) {
 switch(k){case 4:case 983:case 1007:case 1009:case 1231:case 1232:case 1339:case 1340:case 1364:case 1401:case 1422:return true;default:return false;}
}
inline bool SourceReactive41MainKind(uint16_t k) {return k==219||SourceVisualPlantPair41Kind(k)||SourcePumpinerChest41Kind(k)||k==1296||k==940|| SourceCornFume41Kind(k)|| k==1369||k==1303||k==250||SourceGrave41Kind(k)||k==977||k==1212||SourceReactive41ClockKind(k)||SourceReactive41BlastKind(k)||SourceContactReactive41Kind(k);}
inline bool SourceReactive41ClockValid(uint16_t k,const SourceAttributeClock41& c) {
 const float max=(k==940||k==991)?1.f:k==1198?1.f:k==1227?5.f:k==211?1.5f:(k==4000||k==4001)?1.f:k==983?30.f:k==1426?10.f:k==1353?15.f:k==1043?30.f:(k==1173||k==41||k==1465||k==1466||k==1468||k==1475)?1.f:k==228?15.f:k==238?2.f:k==241?1.f:k==1230?.5f:SourceLichen41BladeKind(k)?1.5f:SourceLichen41Kind(k)?1.f:SourceSeaMine41Kind(k)?31.f:SourceMine41Kind(k)?16.f:(k==364||k==1277)?3.f:(k==305||SourceIceInstant41Kind(k))?1.5f:k==981?10.f:k==990?.5f:k==995?.1f:k==992?1.f:k==1249?30.f:-1.f;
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
