#pragma once
#include <cmath>
#include <cstdint>
#include <limits>
#include "FusionAttributeClock41Rules.h"
namespace LawnFusion {
inline bool SourceTower41Kind(uint16_t kind)
{return (kind>=350&&kind<=360)||kind==362||kind==365||kind==367||kind==368;}
// TowerPlant's actual independent fields. +284 interval has exactly one
// writer: Start copies the immutable DataAsset interval; it is derived by kind.
struct SourceTower41State {
 uint8_t towards=1,upgradeType=0;
 float basicDamage=1,attackSpeed=1,attackTimer=0;
};
inline bool SourceTower41Fresh(const SourceTower41State&s)
{return s.towards==1&&!s.upgradeType&&s.basicDamage==1&&s.attackSpeed==1&&s.attackTimer==0;}
inline bool SourceTower41StateValid(const SourceTower41State&s)
{return s.towards<=1&&s.upgradeType<=3&&std::isfinite(s.basicDamage)&&s.basicDamage>0&&
 std::isfinite(s.attackSpeed)&&s.attackSpeed>0&&std::isfinite(s.attackTimer);}
inline bool SourceTower41Damage(const SourceTower41State&s,int currentPlantDamage,int&out)
{
 if(!SourceTower41StateValid(s)||currentPlantDamage<0)return false;
 const float value=float(currentPlantDamage)*s.basicDamage;
 // Actual cvttss2si. The existing typed damage receiver admits nonnegative
// raw damage; negative overflow is an explicit existing capability boundary.
 if(!std::isfinite(value)||double(value)>=2147483648.)return false;out=int(value);return true;
}
inline bool StepSourceTower41Timer(SourceTower41State&s,float delta,bool active,bool&due)
{
 due=false;if(!SourceTower41StateValid(s)||!std::isfinite(delta)||delta<0||delta>1)return false;
 if(!active)return true;const float after=s.attackTimer-delta*s.attackSpeed;if(!std::isfinite(after))return false;
 s.attackTimer=after;due=after<=0;return true;
}
inline bool ResetSourceTower41Timer(SourceTower41State&s,float interval,float draw)
{
 if(!SourceTower41StateValid(s)||!std::isfinite(interval)||interval<0||!std::isfinite(draw)||draw<=0)return false;
 const float value=interval*draw;if(!std::isfinite(value))return false;s.attackTimer=value;return true;
}
inline bool AddSourceTower41BasicDamage(SourceTower41State&s,float value)
{if(!SourceTower41StateValid(s)||!std::isfinite(value))return false;auto next=s;next.basicDamage+=value;if(!SourceTower41StateValid(next))return false;s=next;return true;}
inline bool SetSourceTower41Speed(SourceTower41State&s,float value)
{if(!SourceTower41StateValid(s)||!std::isfinite(value)||value<=0)return false;s.attackSpeed=value;return true;}
inline bool SourceTower41DefaultClockKind(uint16_t kind)
{return SourceTower41Kind(kind)&&kind!=353&&kind!=354&&kind!=359&&kind!=368;}
inline bool SourceTower41DefaultClockValid(const SourceAttributeClock41&c)
{return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining==0&&c.maximum==-1&&c.last==0&&!c.completionPending&&!c.revision;}
inline bool SourceTower41UpgradeTransition(uint8_t current,uint8_t next)
{return current==0?next==1:current==1&&(next==2||next==3);}
inline bool SourceTower41UpgradeCost(int cost,uint8_t current,uint8_t next,int&price)
{if(cost<0||!SourceTower41UpgradeTransition(current,next))return false;price=next==1?(cost/25)*10:cost;return true;}
inline bool UpgradeSourceTower41Simple(uint16_t kind,uint8_t type,SourceTower41State&s)
{
 if(!SourceTower41StateValid(s)||type>3)return false;auto next=s;
 if(kind==350||kind==365){
  if(type==1){next.basicDamage+=.2f;next.attackSpeed+=.2f;}
  else if(type==2)next.basicDamage+=2.f;else if(type==3)next.attackSpeed+=1.f;
 }else if(kind==352){
  if(type==1)next.basicDamage+=.5f;else if(type==2)next.basicDamage+=1.f;else if(type==3)next.attackSpeed+=2.f;
 }else if(kind==358){
  if(type==1)next.basicDamage+=.5f;else if(type==2)next.basicDamage+=1.f;else if(type==3)next.basicDamage+=2.f;
 }else if(kind==351||kind==359||kind==355){if(type==1)next.attackSpeed+=.5f;if(kind==351&&type==2)next.attackSpeed+=2.f;}
 else if(kind==360){if(type==1)next.basicDamage+=.5f;else if(type==2)next.basicDamage+=2.f;else if(type==3)next.attackSpeed+=1.f;}
 else if(kind==353){/* Health/clock writes are the actual leaf Upgrade, below. */}
 else if(kind==367){if(type==1)next.basicDamage+=.5f;}
 else if(kind==354){if(type==1)next.basicDamage+=.5f;else if(type==3)next.basicDamage+=1.f;}
 else if(kind==356){if(type==1)next.basicDamage+=.2f;else if(type==2)next.basicDamage+=1.f;}
 else if(kind==357){if(type==1)next.basicDamage+=.5f;else if(type==3)next.basicDamage+=3.f;}
 else if(kind==368){if(type==1)next.basicDamage+=.5f;else if(type==2)next.basicDamage+=2.f;}
 else if(kind==362){if(type==1){next.basicDamage+=.2f;next.attackSpeed+=.2f;}else if(type==2)next.basicDamage+=2.f;else if(type==3)next.basicDamage+=1.f;}
 else return false;
 next.upgradeType=type;if(!SourceTower41StateValid(next))return false;s=next;return true;
}
}
