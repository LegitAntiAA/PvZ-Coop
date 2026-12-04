#pragma once
#include <cstdint>
namespace LawnFusion {
struct SourceSimpleBulletLand41 {int first=0,lastExclusive=0;bool setMax=false;};
// Actual effective slot18 bodies only. No particle, damage, factory, or
// coroutine call is elided by this finite receiver table.
inline bool FindSourceSimpleBulletLand41(uint16_t kind,SourceSimpleBulletLand41&out)
{switch(kind){
case 54: case 76: case 77: case 112: case 117: case 119: case 121: case 61: case 160: case 201: case 215: case 225:out={98,100,false};return true; // Bullet_kernal 0xB12180
case 12:out={0,3,false};return true; // Bullet_threeSpike 0x436060
case 20: case 228:out={0,3,false};return true; // Bullet_magicTrack 0x41D670
case 28: case 36: case 182: case 235: case 236: case 237: case 238:out={0,3,false};return true; // Bullet_squash 0x42E7E0
case 29:out={0,3,false};return true; // Bullet_kelp 0xB12050
case 32: case 115:out={0,3,false};return true; // Bullet_squashKelp 0x42DC90
case 33: case 37: case 38: case 106: case 253:out={0,3,false};return true; // Bullet_cactus 0xB04050
case 34: case 198:out={0,3,false};return true; // Bullet_iceTrack 0xB10890
case 35:out={0,3,false};return true; // Bullet_fireTrack 0xB0C5E0
case 42:out={0,3,false};return true; // Bullet_cactusStar 0xB03F40
case 47:out={0,3,false};return true; // Bullet_magnetCactus 0x41DB90
case 51:out={0,3,false};return true; // Bullet_sword 0x435EB0
case 58:out={0,0,false};return true; // Bullet_basketball 0xAFDD20
case 85: case 91: case 127: case 128: case 142: case 143: case 151: case 153: case 185: case 193: case 210: case 234: case 240: case 245:out={0,3,true};return true; // Bullet 0xAEA010
case 94: case 136: case 138:out={0,3,false};return true; // Bullet_shulkLeaf 0x428390
case 148: case 149: case 150:out={0,3,false};return true; // Bullet_spruceBallista 0x42CFC0
case 220:out={98,100,false};return true; // Bullet_kernal_jala 0xB124E0
case 244:out={0,3,false};return true; // Bullet_sword_ulti 0x435FA0
default:return false;}}


struct SourceParticleBulletLand41 {uint16_t effect=0;uint8_t route=0;int first=0,lastExclusive=0;bool soundFirst=false,setMax=false,effectAfterDie=false;};
// route0 is a proven presentation-only tail retained in source proof,
// not an alias to another effect. The real sound and Die still execute.
inline bool FindSourceParticleBulletLand41(uint16_t kind,SourceParticleBulletLand41&out)
{switch(kind){
case 9: case 155: case 263:out={17,3,0,3,false};return true; // Bullet_puff 0x4272B0
case 0:out={0,1,0,3,false};return true; // Bullet_pea 0x422BF0
case 1:out={10,0,0,3,false};return true; // Bullet_cherry 0xB06FA0
case 2: case 232:out={7,0,0,3,false};return true; // Bullet_nut 0x421540
case 4: case 5: case 6:out={12,0,0,3,false};return true; // Bullet_zombieBlock 0x43CE20
case 7: case 92:out={15,0,0,3,false};return true; // Bullet_puffPotato 0x4265E0
case 10:out={0,1,0,3,false};return true; // Bullet_puffPea 0x4263A0
case 11: case 90: case 108: case 168: case 204: case 205:out={18,1,0,3,false};return true; // Bullet_ironPea 0xB10A70
case 13:out={17,3,0,3,false};return true; // Bullet_puffRandomColor 0x426BC0
case 15: case 16: case 21: case 97:out={24,3,0,3,false};return true; // Bullet_snowPea 0x42B9D0
case 17: case 18: case 183: case 218:out={24,3,0,3,false};return true; // Bullet_iceSpark 0xB0FD00
case 22:out={26,0,0,3,false};return true; // Bullet_blackPuff 0xAFE440
case 23: case 123: case 124: case 125: case 126: case 194: case 195:out={27,0,0,3,false};return true; // Bullet_doom 0xB080B0
case 25: case 26: case 27: case 50: case 105: case 110: case 154: case 206:out={33,0,59,61,true};return true; // Bullet_firePea 0xB0B4A0
case 30:out={33,0,0,3,false};return true; // Bullet_fireKelp 0xB0ADF0
case 39:out={44,1,0,3,false};return true; // Bullet_star 0x42F390
case 40: case 48:out={44,1,0,3,false};return true; // Bullet_superStar 0x432BA0
case 41:out={17,3,0,3,false};return true; // Bullet_seaStar 0x427C60
case 44:out={45,4,0,3,false};return true; // Bullet_pickaxeStar 0x424C50
case 45:out={46,1,0,3,false};return true; // Bullet_magnetStar 0x41DE30
case 46:out={18,1,0,3,false};return true; // Bullet_ironStar 0xB11500
case 52: case 242:out={0,1,0,3,false};return true; // Bullet_cabbage 0xB01540
case 55: case 113: case 118: case 140:out={44,1,100,101,true};return true; // Bullet_butter 0xAFE9B0
case 56:out={44,1,0,3,false};return true; // Bullet_bigKernal 0xAFE130
case 57:out={44,1,0,3,false};return true; // Bullet_bigButter 0xAFDE00
case 62:out={57,2,100,101,true};return true; // Bullet_garlicButter 0xB0CBD0
case 63:out={57,2,0,3,true};return true; // Bullet_garlicCabbage 0xB0CEA0
case 74: case 75:out={67,0,0,3,false};return true; // Bullet_silverCabbage 0x4295B0
case 87: case 107:out={33,0,59,61,true};return true; // Bullet_firePea_super 0xB0BC40
case 95:out={84,2,0,3,false};return true; // Bullet_sunSpike 0x4318A0
case 98: case 99:out={67,0,0,3,false};return true; // Bullet_silverCoin 0x4298F0
case 100:out={28,0,70,71,false};return true; // Bullet_ultimateCactus 0x4362D0
case 102:out={27,0,0,3,false};return true; // Bullet_doomCactus 0xB079F0
case 104: case 144: case 146: case 191:out={33,0,59,61,true};return true; // Bullet_fireStar 0xB0C120
case 114:out={109,0,0,3,false};return true; // Bullet_portalPea 0x425370
case 122:out={18,1,100,101,false};return true; // Bullet_butter_iron 0xAFF1C0
case 129:out={24,3,0,3,false};return true; // Bullet_icePeach 0xB0FA60
case 132:out={32,0,0,3,false};return true; // Bullet_water 0x43AEF0
case 133: case 135:out={24,3,0,3,false};return true; // Bullet_iceBlock 0xB0E810
case 134:out={32,0,0,3,false};return true; // Bullet_water_big 0x43B150
case 157:out={0,1,0,3,true};return true; // Bullet_cabbage_small 0xB031F0
case 159:out={57,2,0,3,false};return true; // Bullet_ultimatePuff 0x437F80
case 161:out={57,2,100,101,true};return true; // Bullet_butter_ulti 0xB006E0
case 162:out={57,2,0,3,true};return true; // Bullet_cabbage_ulti 0xB03C20
case 163:out={57,2,0,3,false};return true; // Bullet_melon_ulti 0x420D70
case 169:out={24,3,0,3,false};return true; // Bullet_lunarCabbage 0x41CE70
case 170:out={111,1,0,3,false};return true; // Bullet_redLunarCabbage 0x427760
case 171:out={7,0,0,3,false};return true; // Bullet_puffNut 0x4260F0
case 175:out={116,3,0,3,false};return true; // Bullet_pea_jala 0x423BB0
case 177:out={57,2,0,3,true};return true; // Bullet_pea_garlic 0x423890
case 178: case 179:out={10,0,0,3,false};return true; // Bullet_pea_threeCherry 0x424320
case 181:out={27,0,70,71,false};return true; // Bullet_nuclear 0x4211C0
case 200:out={24,3,0,3,false};return true; // Bullet_cabbage_ice 0xB02610
case 202:out={24,3,100,101,true};return true; // Bullet_butter_ice 0xAFEF00
case 208: case 217:out={24,3,0,3,false};return true; // Bullet_smallIceSpark_sp 0x42A770
case 209:out={84,2,0,3,false};return true; // Bullet_sunSpike_sp 0x431EE0
case 211:out={116,3,0,3,false};return true; // Bullet_cabbage_fire 0xB01F50
case 212:out={24,3,0,3,true};return true; // Bullet_cabbage_ulti2 0xB038F0
case 213:out={24,3,0,3,false};return true; // Bullet_melon_ulti2 0x420AD0
case 214:out={24,3,100,101,true};return true; // Bullet_butter_ulti2 0xB00360
case 216:out={24,3,0,3,false};return true; // Bullet_ultimatePuff2 0x437C90
case 219:out={27,0,70,71,true};return true; // Bullet_cabbage_doom 0xB01810
case 226:out={27,0,100,101,true};return true; // Bullet_butter_doom 0xAFEC40
case 227:out={44,1,0,3,false};return true; // Bullet_pea_star 0x424080
case 229:out={152,0,0,3,false};return true; // Bullet_ironPea_curse 0xB11230
case 241:out={18,1,0,3,false};return true; // Bullet_helmetPea_black_big 0xB0DA60
case 243:out={24,3,0,3,false};return true; // Bullet_star_ice 0x430AF0
case 246:out={57,2,0,3,false};return true; // Bullet_star_garlic 0x42FE40
case 248:out={116,3,0,3,false};return true; // Bullet_pea_curse 0x423550
case 250:out={44,1,0,3,false};return true; // Bullet_ultimateStar_solar 0x439DA0
case 251:out={24,3,0,3,false};return true; // Bullet_ultimateStar_lunar 0x439670
case 254:out={33,0,59,61,true};return true; // Bullet_ultimateStar_lunar_fire 0x439BF0
case 255:out={33,0,59,61,true};return true; // Bullet_ultimateStar_solar_fire 0x43A180
case 256:out={116,3,0,3,false};return true; // Bullet_lostMachine_red 0xB12760
case 257:out={168,0,0,3,false};return true; // Bullet_puff_green 0x427500
case 258:out={46,1,0,3,false};return true; // Bullet_cabbage_magnet 0xB02CA0
case 259:out={18,1,0,3,false};return true; // Bullet_cabbage_iron 0xB029D0
case 260:out={97,0,0,3,false};return true; // Bullet_cabbage_portal 0xB02F00
case 261:out={33,0,59,61,false};return true; // Bullet_ultimateJalaPea 0x436D90
case 262:out={33,0,59,61,false};return true; // Bullet_dragonFlame 0xB099D0
case 266:out={0,1,0,3,false};return true; // Bullet_peaCabbage 0x422630
case 93:out={83,0,0,3,false};return true; // steelPea.ParticleType=83; HitLand430D90.
case 239:out={154,0,0,3,false};return true; // steelPea_fire.ParticleType=154; same real virtual slot.
case 156:out={111,1,0,3,false,true};return true; // PS111 then Bullet.HitLand4208B0.
case 164:out={116,3,0,3,false,true};return true; // PS116 then Bullet.HitLand43B3B0.
case 130:case 131:out={102,0,0,3,false,true,true};return true; // Base HitLand returns before PS102421790.
default:return false;}}
}
