#pragma once
#include <bit>
#include <cstdint>
namespace LawnFusion {
enum class SourceFirstArmorBroken41:uint8_t {
 Unsupported,Ret,FreshCrack,IntegerSticky,FloatSticky,FloatStickyUnlessFlying,
 FloatRangeRetain,IntegerRangeFresh,IntegerRangeRetain,SnowBucket
};
inline SourceFirstArmorBroken41 SourceFirstArmorBrokenPolicy41(uint16_t kind)
{
 switch(kind){
 // Effective slot69 RVA3ED8E0.
 case 0: case 1: case 3: case 5: case 6: case 7: case 8: case 10: case 14: case 15: case 16: case 17: case 18: case 19: case 20: case 24: case 25: case 26: case 27: case 28: case 31: case 32: case 33: case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42: case 44: case 45: case 46: case 47: case 49: case 50: case 51: case 52: case 53: case 54: case 56: case 57: case 59: case 60: case 62: case 63: case 64: case 65: case 67: case 68: case 69: case 70: case 71: case 72: case 73: case 74: case 76: case 77: case 81: case 83: case 86: case 88: case 89: case 90: case 95: case 96: case 97: case 98: case 100: case 101: case 102: case 104: case 108: case 112: case 113: case 115: case 116: case 117: case 120: case 122: case 123: case 124: case 125: case 130: case 131: case 132: case 133: case 135: case 200: case 201: case 203: case 205: case 206: case 207: case 208: case 210: case 211: case 213: case 214: case 217: case 219: case 221: case 222: case 224: case 226: case 228: case 229: case 231: case 232: case 234: case 235: case 236: case 237: case 238: case 239: case 240: case 242: case 243: case 244: case 245: case 247: case 249: case 252: case 254: case 255: case 258: case 259: case 260: case 261: case 300: case 301: case 302: case 307: case 308: case 309: case 310: case 311: case 312: case 313: case 314: case 321: case 322: case 323: case 327: case 328: case 329: case 330: case 331: case 332: case 336: case 337: case 338: case 339: return SourceFirstArmorBroken41::Ret;
 // Effective slot69 RVA674480.
 case 11: case 12: case 13: case 43: case 55: case 58: case 61: case 75: case 78: case 79: case 80: case 82: case 84: case 87: case 91: case 105: case 110: case 121: case 134: case 212: case 215: case 220: case 227: case 230: case 233: case 246: case 248: case 250: case 251: case 253: case 256: case 257: case 262: case 318: case 319: case 320: case 324: case 325: case 326: return SourceFirstArmorBroken41::FreshCrack;
 // Effective slot69 RVA676110.
 case 204: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA676360.
 case 103: case 126: case 127: case 128: case 129: case 303: case 304: case 305: case 306: case 315: case 316: case 317: return SourceFirstArmorBroken41::FreshCrack;
 // Effective slot69 RVA678EC0.
 case 106: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA679470.
 case 4: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA67DB60.
 case 107: return SourceFirstArmorBroken41::FloatSticky;
 // Effective slot69 RVA67E690.
 case 2: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA67FA80.
 case 21: case 22: case 23: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA684B80.
 case 216: case 333: case 334: case 335: return SourceFirstArmorBroken41::IntegerRangeRetain;
 // Effective slot69 RVA68B8A0.
 case 66: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA68DCB0.
 case 202: case 218: return SourceFirstArmorBroken41::IntegerRangeRetain;
 // Effective slot69 RVA690330.
 case 118: case 225: return SourceFirstArmorBroken41::IntegerRangeRetain;
 // Effective slot69 RVA697AA0.
 case 29: case 119: return SourceFirstArmorBroken41::FloatStickyUnlessFlying;
 // Effective slot69 RVA6A9F10.
 case 48: return SourceFirstArmorBroken41::IntegerRangeFresh;
 // Effective slot69 RVA6B9200.
 case 85: return SourceFirstArmorBroken41::SnowBucket;
 // Effective slot69 RVA6C0A30.
 case 114: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA6C4D30.
 case 30: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA6C7CA0.
 case 34: case 209: return SourceFirstArmorBroken41::FloatRangeRetain;
 // Effective slot69 RVA6C8E70.
 case 111: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA6C9600.
 case 109: return SourceFirstArmorBroken41::IntegerSticky;
 // Effective slot69 RVA72ED00.
 case 9: return SourceFirstArmorBroken41::IntegerSticky;
 default:return SourceFirstArmorBroken41::Unsupported;
 }
}
inline bool TrySourceFirstArmorBrokenStage41(SourceFirstArmorBroken41 policy,int hp,int maximum,
 int status,uint8_t previous,uint8_t& output)
{
 if(policy==SourceFirstArmorBroken41::Unsupported)return false;
 if(policy==SourceFirstArmorBroken41::Ret){output=previous;return true;}
 if(hp<0||maximum<=0||hp>maximum||previous>2)return false;
 uint8_t next=previous;
 const int twice=std::bit_cast<int32_t>(uint32_t(maximum)*2U);
 switch(policy){
 case SourceFirstArmorBroken41::FreshCrack:
  // 8847D0: f32(full+full)/3; ValueBetween is lower<value<=upper.
  {const float m=float(maximum),h=float(hp);next=h>(m+m)/3.f?0:h>m/3.f?1:2;}break;
 case SourceFirstArmorBroken41::IntegerSticky:
  if(hp<twice/3&&next<1)next=1;
  if(hp<maximum/3&&next<2)next=2;break;
 case SourceFirstArmorBroken41::FloatStickyUnlessFlying:
  if(status==10)break;
  [[fallthrough]];
 case SourceFirstArmorBroken41::FloatSticky:
  if(float(hp)<float(twice)/3.f&&next<1)next=1;
  if(float(hp)<float(maximum)/3.f&&next<2)next=2;break;
 case SourceFirstArmorBroken41::FloatRangeRetain:
  if(float(maximum)*.33333334f<float(hp)&&float(hp)<=float(maximum)*.6666667f)next=1;
  else if(float(hp)<float(maximum)/3.f)next=2;break;
 case SourceFirstArmorBroken41::IntegerRangeFresh:
  next=0;[[fallthrough]];
 case SourceFirstArmorBroken41::IntegerRangeRetain:
  if(maximum/3<hp&&hp<=twice/3)next=1;
  else if(hp<maximum/3)next=2;break;
 default:return false; // SnowBucket has the existing compound appearance encoding.
 }
 output=next;return true;
}
}
