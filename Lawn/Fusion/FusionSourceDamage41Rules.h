#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
namespace LawnFusionGenerated41 {
enum class SourceDamage41WorldProfile:uint8_t {Unbound=0,OrdinaryAdventureDefault=1,ExplicitResolved=2};
struct SourceDamage41MutableFacts {
    float takeMultiplier=1,fragileValue=1,armor=0;bool fragile=false;
};
inline bool SourceDamage41MutableFactsValid(const SourceDamage41MutableFacts& s)
{return std::isfinite(s.takeMultiplier)&&std::isfinite(s.fragileValue)&&std::isfinite(s.armor);}
struct SourceDamage41Inputs {
    SourceDamage41WorldProfile profile=SourceDamage41WorldProfile::Unbound;
    bool mindControlled=false,fix=false,calculatorIdentity=true,fragile=false,jala=false,ember=false,ultiEmbered=false;
    bool allowControlledZeroMaximum=false; // Local source override admission; no canonical state or wire.
    bool advancedJala9=false,ultimateHalfProtection=false,advanced1007=false,controlledReduction1000=false;
    bool travel=false,travel10005Protected=false,travel10006=false,travel10039=false;
    int fromType=-1,travelChosenPlant=-1,travelRank=0,difficulty=2;
    int64_t calculatorDamage=0,health=270,maximumHealth=270,firstHealth=0,firstMaximum=0;
    float takeMultiplier=1,fragileValue=1,armor=0,criticalRoll=0;
    float jalaPlayerBonus=0,criticalChance=0,criticalDamageBonus=0,playerDamageBonus=0,plantDamageBonus=0,armorPenetration=0;
    float boardDamageMultiplier=1;
};
inline bool SourceDamage41InputsValid(const SourceDamage41Inputs& s)
{
    if(s.profile==SourceDamage41WorldProfile::Unbound||unsigned(s.profile)>2||s.difficulty<0||s.difficulty>5)return false;
    const float values[]={s.takeMultiplier,s.fragileValue,s.armor,s.criticalRoll,s.jalaPlayerBonus,s.criticalChance,s.criticalDamageBonus,s.playerDamageBonus,s.plantDamageBonus,s.armorPenetration,s.boardDamageMultiplier};
    for(float v:values)if(!std::isfinite(v))return false;
    if(s.allowControlledZeroMaximum&&(!s.mindControlled||s.maximumHealth!=0))return false;
    if(s.criticalRoll<0||s.criticalRoll>1||s.maximumHealth<0||(s.maximumHealth==0&&!s.allowControlledZeroMaximum)||s.maximumHealth>(std::numeric_limits<int>::max)()||
       s.firstMaximum<0||s.firstMaximum>(std::numeric_limits<int>::max)()||
       s.health<-(int64_t((std::numeric_limits<int>::max)()))||s.health>(std::numeric_limits<int>::max)()||
       s.firstHealth<-(int64_t((std::numeric_limits<int>::max)()))||s.firstHealth>(std::numeric_limits<int>::max)())return false;
    if(s.profile==SourceDamage41WorldProfile::OrdinaryAdventureDefault&&
       (!s.calculatorIdentity||s.jalaPlayerBonus!=0||s.criticalChance!=0||s.criticalDamageBonus!=0||
        s.playerDamageBonus!=0||s.plantDamageBonus!=0||s.armorPenetration!=0||s.boardDamageMultiplier!=1||
        s.advancedJala9||s.ultimateHalfProtection||s.advanced1007||s.controlledReduction1000||s.travel||
        s.travel10005Protected||s.travel10006||s.travel10039))return false;
    return true;
}
// Source70B6B0 numeric pipeline. Query/event callbacks, exact virtual admission
// and the authoritative RNG draw happen outside this pure function. Caller must
// consume one float draw for every positive hostile ordinary hit even at crit0.
template<class Integer> inline bool TrySourceBaseDamage41Value(int raw,const SourceDamage41Inputs& s,Integer& out)
{
    if(raw<0||!SourceDamage41InputsValid(s))return false;
    if(raw==0){out=0;return true;}
    float value=float(raw);
    const float effectiveArmor=(std::max)(0.f,(1.f-s.armorPenetration)*s.armor);
    const float armorMultiplier=100.f/(effectiveArmor+100.f);
    if(!s.mindControlled){
        value=float(s.calculatorIdentity?int64_t(raw):s.calculatorDamage)*s.takeMultiplier*s.fragileValue;
        if(s.fragile){
            const int64_t denominator=s.maximumHealth+s.firstMaximum;
            // The actual source performs integer division before the float
            // conversion. Do not replace this with a continuous HP ratio.
            const int64_t quotient=(s.health+s.firstHealth)/denominator;
            const float missing=(std::max)(0.f,(std::min)(1.f,float(1-quotient)));
            value*=missing+0.f+1.f;
        }
        if(s.jala){float multiplier=s.ember?(s.ultiEmbered?2.f:1.6f):1.5f;if(s.advancedJala9)multiplier+=1.f;value*=multiplier+s.jalaPlayerBonus;}
        if(s.criticalRoll<s.criticalChance)value*=s.criticalDamageBonus+1.f;
        value=(s.plantDamageBonus+1.f)*(s.playerDamageBonus+1.f)*value;
        if(!s.fix){
            value=armorMultiplier*value*s.boardDamageMultiplier;
            if(s.difficulty==4)value*=.7f;else if(s.difficulty==5)value*=.4f;
            if(s.ultimateHalfProtection)value*=.5f;
        }
        if(s.advanced1007&&value>1800.f)value+=1800.f;
        if(s.travel){
            if(s.travel10005Protected)value=1.f;
            if(s.travel10006)value*=s.fromType==s.travelChosenPlant?.7f:1.1f;
            if(s.travel10039){
                switch(s.travelRank){case 1:value*=.6f;break;case 2:value*=.7f;break;case 3:value*=.8f;break;case 4:value*=.9f;break;case 5:value*=1.f;break;case 0:value*=.5f;break;default:value*=1.05f;break;}
            }
        }
    }else{
        if(s.controlledReduction1000)value*=.2f;
        value*=armorMultiplier;
    }
    value=(std::max)(1.f,value);
    if(!std::isfinite(value))return false;
    if constexpr(sizeof(Integer)==8){if(double(value)>=9223372036854775808.)return false;}
    else if(double(value)>double((std::numeric_limits<int>::max)()))return false;
    out=Integer(value);return true;
}
inline bool TrySourceBaseDamage41(int raw,const SourceDamage41Inputs&s,int&out){return TrySourceBaseDamage41Value(raw,s,out);}
inline bool TrySourceBaseDamageLong41(int raw,const SourceDamage41Inputs&s,int64_t&out){return TrySourceBaseDamage41Value(raw,s,out);}

template<class Draw> bool TryResolveSourceBaseDamage41(int raw,SourceDamage41Inputs s,Draw&& draw,int& out)
{
    if(raw<0||!SourceDamage41InputsValid(s))return false;
    // This is a real source RNG operation even when lucky-strike chance is0.
    // Callers supply only the authoritative game's existing RNG operation.
    if(raw>0&&!s.mindControlled)s.criticalRoll=draw();
    return TrySourceBaseDamage41(raw,s,out);
}
}
