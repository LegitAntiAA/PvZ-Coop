#pragma once
#include "FusionCapturedAttack41Rules.h"
#include <vector>
#include <algorithm>
namespace LawnFusion {
// Actual root MonoBehaviour inheritance from pinned Source4.1 Bullet bindings.
// This is only a finite candidate domain. Every class payload must additionally
// pass its existing strict metadata validator on a SHAPE-only factory witness.
inline bool SourceActualBulletClass41(uint16_t kind)
{switch(kind){case 0:case 1:case 2:case 3:case 4:case 5:case 6:case 7:case 8:case 9:case 10:case 11:case 12:case 13:case 14:case 15:case 16:case 17:case 18:case 20:case 21:case 22:case 23:case 24:case 25:case 26:case 27:case 28:case 29:case 30:case 32:case 33:case 34:case 35:case 36:case 37:case 38:case 39:case 40:case 41:case 42:case 43:case 44:case 45:case 46:case 47:case 48:case 49:case 50:case 51:case 52:case 53:case 54:case 55:case 56:case 57:case 58:case 59:case 60:case 61:case 62:case 63:case 64:case 65:case 66:case 67:case 68:case 69:case 70:case 71:case 72:case 73:case 74:case 75:case 76:case 77:case 78:case 79:case 80:case 81:case 82:case 83:case 84:case 85:case 86:case 87:case 89:case 90:case 91:case 92:case 93:case 94:case 95:case 96:case 97:case 98:case 99:case 100:case 101:case 102:case 103:case 104:case 105:case 106:case 107:case 108:case 109:case 110:case 111:case 112:case 113:case 114:case 115:case 116:case 117:case 118:case 119:case 120:case 121:case 122:case 123:case 124:case 125:case 126:case 127:case 128:case 129:case 130:case 131:case 132:case 133:case 134:case 135:case 136:case 137:case 138:case 139:case 140:case 141:case 142:case 143:case 144:case 145:case 146:case 147:case 148:case 149:case 150:case 151:case 152:case 153:case 154:case 155:case 156:case 157:case 158:case 159:case 160:case 161:case 162:case 163:case 164:case 165:case 166:case 167:case 168:case 169:case 170:case 171:case 172:case 173:case 174:case 175:case 176:case 177:case 178:case 179:case 180:case 181:case 182:case 183:case 184:case 185:case 186:case 187:case 188:case 189:case 190:case 191:case 192:case 193:case 194:case 195:case 196:case 197:case 198:case 199:case 200:case 201:case 202:case 203:case 204:case 205:case 206:case 207:case 208:case 209:case 210:case 211:case 212:case 213:case 214:case 215:case 216:case 217:case 218:case 219:case 220:case 221:case 222:case 223:case 224:case 225:case 226:case 227:case 228:case 229:case 230:case 231:case 232:case 233:case 234:case 235:case 236:case 237:case 238:case 239:case 240:case 241:case 242:case 243:case 244:case 245:case 246:case 247:case 248:case 249:case 250:case 251:case 252:case 253:case 254:case 255:case 256:case 257:case 258:case 259:case 260:case 261:case 262:case 263:case 264:case 265:case 266:case 267:case 268:return true;default:return false;}}
inline const std::vector<int>& SourceBulletClass41Reports(uint16_t kind)
{
 static const auto registry=[] {
  size_t largest=0;for(size_t i=0;i<FusionBulletCount();++i)if(const auto*b=FusionBulletAt(i))largest=(std::max)(largest,size_t(b->id));
  std::vector<std::vector<int>> all(largest+1);
  for(size_t i=0;i<FusionBulletCount();++i){const auto*b=FusionBulletAt(i);if(!b||!SourceActualBulletClass41(b->id))continue;
   auto&reports=all[b->id];reports.push_back(-1); // Actual null owner/NPC factory shape, still strictly validated.
   for(size_t j=0;j<FusionPlantCount();++j){const auto*p=FusionPlantAt(j);if(!p||!FusionUsesSource41Plant(p->id))continue;
    if(SourceCapturedAttack41Origin(p->id,b->id)||SourceCapturedAttack41Report(p->id,b->id,1,1))reports.push_back(p->id);
   }
  }return all;
 }();
 static const std::vector<int> empty;return kind<registry.size()?registry[kind]:empty;
}
// Finite real MoveWay enum values used by the existing admitted source shapes.
// They describe validation witnesses, never a projectile's previous movement.
inline constexpr uint8_t sourceBulletClass41WitnessWays[]={0,8,2,5,6,3,7,9,10,12,13,14,15,16,1,4,11,17};
struct SourceBulletRootCircleFact41 {uint16_t kind;float radius;int64_t fileId;const char*prefab;const char*prefabSha;const char*radiusLine;};
inline const SourceBulletRootCircleFact41*SourceBulletRootCircle41(uint16_t kind)
{
 static constexpr SourceBulletRootCircleFact41 circles[]={
  {263,0.1f,58703437598541787LL,"Resources/bullet/prefabs/Bullet_floatingFumeSpore.prefab","b006215273c921e03c818ef841518e1aa6bf302d69116604ac6c21d1cefe992e","m_Radius: 0.1\n"},
  {264,0.18f,58703437598541787LL,"Resources/bullet/prefabs/Bullet_peaMelon.prefab","730bdf5e868876ea12d82460991ac6121cf2f4a4f141d666da91c75ceb9497bf","m_Radius: 0.18\n"},
  {265,0.32f,58061268324235159LL,"Resources/bullet/prefabs/Bullet_peaMelonHead.prefab","597c66b6c4d447835684de6f2285603a3fd6ff439bcff2c82292a0ac09178c5b","m_Radius: 0.32\n"},
  {266,0.18f,58703437598541787LL,"Resources/bullet/prefabs/Bullet_peaCabbage.prefab","15badf5eb2019b4fb82089fe9d214cc8380060342084350f261e03cb0f87826f","m_Radius: 0.18\n"},
  {267,0.32f,58243736805655561LL,"Resources/bullet/prefabs/Bullet_peaCabbageHead.prefab","ff0380c27ea0b340fe2e8fb7baf6dba112f9564468c627c1c8f9224596e0c215","m_Radius: 0.32\n"},
 };
 for(const auto&circle:circles)if(circle.kind==kind)return &circle;return nullptr;
}

enum class SourceBulletHitPlant41:uint8_t {Unavailable,NoOp,Pea,Cherry,SuperCherry,Iron,Snow,Doom,Star,Basketball,Portal,IceSword,Hypno,DoomUlti,Curse,BlackJack,Red};
inline SourceBulletHitPlant41 SourceBulletHitPlantClass41(uint16_t kind)
{switch(kind){
 case 54:case 76:case 77:case 112:case 117:case 119:case 121:case 9:case 155:case 263:case 2:case 4:case 5:case 6:case 7:case 10:case 12:case 13:case 14:case 17:case 18:case 20:case 22:case 24:case 25:case 26:case 27:case 28:case 29:case 30:case 32:case 33:case 34:case 35:case 36:case 37:case 38:case 47:case 50:case 51:case 52:case 53:case 55:case 56:case 57:case 59:case 60:case 61:case 62:case 63:case 64:case 65:case 66:case 67:case 68:case 69:case 70:case 71:case 72:case 73:case 74:case 75:case 78:case 79:case 80:case 81:case 82:case 83:case 84:case 85:case 86:case 87:case 89:case 91:case 92:case 93:case 94:case 95:case 96:case 98:case 99:case 100:case 101:case 102:case 103:case 105:case 106:case 107:case 110:case 111:case 113:case 115:case 116:case 118:case 120:case 122:case 127:case 128:case 129:case 130:case 131:case 132:case 133:case 134:case 135:case 136:case 137:case 138:case 139:case 140:case 141:case 142:case 148:case 149:case 150:case 151:case 152:case 154:case 156:case 157:case 158:case 159:case 160:case 161:case 162:case 163:case 164:case 165:case 166:case 167:case 169:case 170:case 171:case 172:case 173:case 174:case 175:case 176:case 177:case 178:case 179:case 180:case 181:case 182:case 183:case 184:case 185:case 186:case 187:case 188:case 192:case 193:case 196:case 197:case 198:case 200:case 201:case 202:case 203:case 206:case 207:case 208:case 209:case 210:case 211:case 212:case 213:case 214:case 215:case 216:case 217:case 218:case 219:case 220:case 221:case 222:case 223:case 224:case 225:case 226:case 227:case 228:case 230:case 231:case 232:case 234:case 235:case 236:case 237:case 238:case 239:case 240:case 241:case 242:case 244:case 245:case 247:case 248:case 252:case 253:case 257:case 258:case 259:case 260:case 261:case 262:case 264:case 265:case 266:case 267:case 268:return SourceBulletHitPlant41::NoOp;
 case 0:case 8:case 109:return SourceBulletHitPlant41::Pea;
 case 1:return SourceBulletHitPlant41::Cherry;
 case 3:case 145:return SourceBulletHitPlant41::SuperCherry;
 case 11:case 90:case 108:case 168:case 204:case 205:return SourceBulletHitPlant41::Iron;
 case 15:case 16:case 21:case 97:return SourceBulletHitPlant41::Snow;
 case 23:case 123:case 124:case 125:case 126:return SourceBulletHitPlant41::Doom;
 case 39:case 40:case 41:case 42:case 43:case 44:case 45:case 46:case 48:case 49:case 104:case 144:case 146:case 147:case 189:case 190:case 191:case 199:case 243:case 246:case 249:case 250:case 251:case 254:case 255:return SourceBulletHitPlant41::Star;
 case 58:return SourceBulletHitPlant41::Basketball;
 case 114:return SourceBulletHitPlant41::Portal;
 case 143:return SourceBulletHitPlant41::IceSword;
 case 153:return SourceBulletHitPlant41::Hypno;
 case 194:case 195:return SourceBulletHitPlant41::DoomUlti;
 case 229:return SourceBulletHitPlant41::Curse;
 case 233:return SourceBulletHitPlant41::BlackJack;
 case 256:return SourceBulletHitPlant41::Red;
 default:return SourceBulletHitPlant41::Unavailable;}}

}
