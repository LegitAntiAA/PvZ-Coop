#pragma once
#include <cmath>
#include <cstdint>
#include <limits>

namespace LawnFusion
{
// Source ApplyDamage702FB0;1/3/14 keep full first/body damage after the independent
// second-armor callback. IceAll3 invokes virtual SetCold10 before all armor.
inline bool SourceTypedDamage315Supported(int type)
{return type==0||type==1||type==2||type==3||type==4||type==5||type==6||type==10||type==11||type==12||type==14;}
inline bool SourceTypedDamage315ColdBeforeArmor(int type){return type==3||type==5;}
inline bool SourceTypedDamage315FirstConsumes(int type){return SourceTypedDamage315Supported(type)&&type!=6;}
// Source5 SetCold10,level0 then first/body only, as Source4.
inline bool SourceTypedDamage315SecondDamages(int type){return SourceTypedDamage315Supported(type)&&type!=4&&type!=5;}
inline bool SourceTypedDamage315SecondConsumes(int type){return type==0||type==2;}

// Source ApplyDamage702FB0 case11 precedes ALL armor callbacks. Equality
// follows ordinary independent-second/consuming-first/body dispatch.
inline bool SourceType11Crush315(float body,int first,int resolved)
{return std::isfinite(body)&&resolved>0&&double(body)+double(first)<double(resolved);}

// Zombie.Charred380E60 checks float body HP before virtual GetDamage/armor.
// The current ordinary source world uses D2. D4/5 thresholds are kept explicit
// so callers cannot silently reuse D2 when those worlds are admitted later.
inline bool SourceCharred315Direct(float body,int first,int damage,int difficulty)
{
    if(!std::isfinite(body)||first<0||damage<0||difficulty<1||difficulty>5)return false;
    if(difficulty==4)return body+float(first)<=float(damage)*.7f;
    if(difficulty==5)return body+float(first)<=float(damage)*.4f;
    return body<=float(damage);
}
// Genuine ordinary D2 GetDamage3854C0: jalaed affects hostile NPCs, including
// fixed damage. The source212 Board counter protects hostile actors only for
// non-fixed damage. Travel/buff/enhanced difficulty worlds have their own gate.
inline bool TrySourceBaseDamage315(int damage,bool controlled,bool jalaed,int& out,bool ultimateProtection=false,bool fix=false,
    bool advanced11=false,bool advanced15=false,bool advanced28=false)
{
    if(damage<0)return false;
    float value=float(damage);
    if(!controlled&&advanced11)value*=1.2f;
    if(!controlled&&jalaed)value*=advanced15?2.5f:1.5f;
    if(!controlled&&!fix&&ultimateProtection)value*=.1f;
    if(!controlled&&advanced28&&value>1800.f)value+=1800.f;
    if(!std::isfinite(value)||double(value)>double((std::numeric_limits<int>::max)()))return false;
    out=value<=0?0:int(value<1?1:value);return true;
}
inline bool SourceType12Charred315(float body,int remaining)
{return std::isfinite(body)&&remaining>0&&float(remaining)>body;}
}
