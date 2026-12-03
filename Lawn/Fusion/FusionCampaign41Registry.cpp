#include "FusionCampaign41Registry.h"
#include "../Net/NetGameplayPolicy.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace LawnFusion
{
namespace
{
using Field=FusionCampaign41Field;
using Operation=FusionCampaign41Operation;
#include "FusionCampaign41Data.inc"
bool Valid(const FusionCampaign41Settings& s)
{
    return s.redLineColumn>=0&&s.redLineColumn<=10&&s.sun>=0&&s.money>=0&&s.seedCount>=-1&&s.seedCount<=13&&s.adventureBuff>=-1&&
        std::isfinite(s.conveyorInterval)&&s.conveyorInterval>0&&std::isfinite(s.firstWave)&&s.firstWave>=0&&
        std::isfinite(s.waveInterval)&&s.waveInterval>0&&std::isfinite(s.zombieHealth)&&s.zombieHealth>0&&
        std::isfinite(s.zombieDamage)&&s.zombieDamage>0&&std::isfinite(s.zombieSpeed)&&s.zombieSpeed>0&&
        std::isfinite(s.zombieCount)&&s.zombieCount>0&&(s.tags&~((1U<<15)-1))==0;
}
bool IntOp(int& value,Operation operation,float operand)
{
    if(!std::isfinite(operand)||std::trunc(operand)!=operand)return false;
    const double result=operation==Operation::Assign?double(operand):operation==Operation::Add?
        double(value)+operand:operation==Operation::Half?double(value/2):-1;
    if(result<0||result>(std::numeric_limits<int>::max)())return false;
    value=int(result);return true;
}
}
std::span<const FusionCampaign41Descriptor> FusionCampaign41Descriptors(){return descriptors;}
const FusionCampaign41Descriptor* FindFusionCampaign41(FusionCampaign41Key key)
{
    for(const auto& d:descriptors)if(d.key==key)return &d;
    return nullptr;
}
uint32_t FusionCampaign41TagBit(Field f)
{
    const auto n=unsigned(f),first=unsigned(Field::bungiBattle),last=unsigned(Field::snowBoss);
    return n>=first&&n<=last?1U<<(n-first):0;
}
bool FusionCampaign41HasTag(const FusionCampaign41Settings& s,Field f)
{const auto bit=FusionCampaign41TagBit(f);return bit&&(s.tags&bit)!=0;}
bool ApplyFusionCampaign41Setup(const FusionCampaign41Descriptor& d,
    const FusionCampaign41Settings& before,FusionCampaign41Settings& after)
{
    if(FindFusionCampaign41(d.key)!=&d||!Valid(before))return false;
    auto next=before;
    for(const auto& op:d.setup)
    {
        if(!std::isfinite(op.value))return false;
        if(const auto bit=FusionCampaign41TagBit(op.field))
        {
            if(op.operation!=Operation::Assign||(op.value!=0&&op.value!=1))return false;
            if(op.value==1)next.tags|=bit;else next.tags&=~bit;
            continue;
        }
        if(op.field==Field::CardBank||op.field==Field::SeedRainPool)
        {
            if(op.operation!=Operation::Assign||(op.value!=0&&op.value!=1))return false;
            (op.field==Field::CardBank?next.cardBank:next.seedRainPool)=op.value!=0;
            continue;
        }
        int* integer=nullptr;float* real=nullptr;
        switch(op.field)
        {
        case Field::Sun:integer=&next.sun;break;case Field::Money:integer=&next.money;break;
        case Field::SeedCount:integer=&next.seedCount;break;
        case Field::RedLineColumn:integer=&next.redLineColumn;next.redLineVisible=true;break;case Field::AdventureBuff:integer=&next.adventureBuff;break;
        case Field::ConveyorInterval:real=&next.conveyorInterval;break;
        case Field::FirstWave:real=&next.firstWave;break;case Field::WaveInterval:real=&next.waveInterval;break;
        case Field::ZombieCount:real=&next.zombieCount;break;case Field::ZombieHealth:real=&next.zombieHealth;break;
        case Field::ZombieDamage:real=&next.zombieDamage;break;case Field::ZombieSpeed:real=&next.zombieSpeed;break;
        default:return false;
        }
        if(integer){if(!IntOp(*integer,op.operation,op.value))return false;}
        else if(op.operation==Operation::Assign)*real=op.value;
        else if(op.operation==Operation::Add)*real+=op.value;
        else return false;
    }
    if(!Valid(next))return false;
    after=next;return true;
}
bool FusionCampaign41InitialSettings(FusionCampaign41Key key,FusionCampaign41Settings&output)
{
 const auto*d=FindFusionCampaign41(key);if(!d||(d->scene>4&&d->scene!=18&&d->scene!=20&&d->scene!=21&&d->scene!=40))return false;
 FusionCampaign41Settings before;
 constexpr int initialSun[]={500,150,300,150,300};before.sun=d->scene==40?150:d->scene>=18?300:initialSun[d->scene];
 if(!ApplyFusionCampaign41Setup(*d,before,output))return false;
 // NightSnow6.OnBoardAwake: actual conveyor interval6/disableSelect/CardBankfalse.
 if(key==FusionCampaign41Key{8,15}){output.cardBank=false;output.conveyorInterval=6;
  output.tags|=FusionCampaign41TagBit(Field::isConvey)|FusionCampaign41TagBit(Field::disableSelectCard);}
 return true;
}
bool TryGetFusionCampaign41Waves(FusionCampaign41Key key,int cycle,int coop,int& output)
{
    const auto* d=FindFusionCampaign41(key);
    if(!d||cycle<1||coop<1||coop>10)return false;
    const int count=d->firstCycleWaves+(key.mode==0&&cycle>1?10:0);
    output=LawnNet::DifficultyWaveCount(count,coop,LawnNet::kGameplayMaximumWaves);return true;
}
bool TryGetFusionCampaign41WaveBudget(const FusionCampaign41Settings& s,int difficulty,
    int wave,bool huge,int coop,int& output)
{
    if(!Valid(s)||difficulty<0||difficulty>5||wave<1||wave>LawnNet::kGameplayMaximumWaves||coop<1||coop>10)return false;
    constexpr int multiplier[]={1,3,5,7,10,10};
    int count=multiplier[difficulty];
    // Source BoardTag.isTowerDefence / isMidMap / smallZombie are separate
    // capabilities; the first two are not selected by these 72 Setup methods.
    const double scaled=double(float(count)*s.zombieCount);
    if(scaled>double((std::numeric_limits<int>::max)()/3))return false;
    count=int(float(count)*s.zombieCount);
    if(FusionCampaign41HasTag(s,Field::smallZombie))count*=3;
    const int64_t raw=int64_t(count)*wave;
    const int64_t budget=FusionCampaign41HasTag(s,Field::isColumn)?raw*2:(std::max)(int64_t(1),raw/3);
    if(budget>(std::numeric_limits<int>::max)()/(huge?2:1))return false;
    output=LawnNet::DifficultyWavePoints(int(budget)*(huge?2:1),coop);return true;
}
bool PreflightFusionCampaign41(const FusionCampaign41Descriptor& d,const FusionCampaign41Settings& settings,
    const FusionCampaign41Readiness& ready,std::string& error)
{
    if(FindFusionCampaign41(d.key)!=&d||!Valid(settings)||!ready.zombie||!ready.plant)
    {error="source campaign descriptor/readiness invalid";return false;}
    for(const auto kind:d.roster)if(!ready.zombie(ready.user,kind))
    {error="source campaign zombie "+std::to_string(kind)+" unavailable";return false;}
    if(d.firstCycleWaves>=10&&d.scene!=40&&!ready.zombie(ready.user,1))
    {error="source campaign tenth-wave Flag1 unavailable";return false;}
    for(const auto kind:d.conveyor)if(!ready.plant(ready.user,kind))
    {error="source campaign conveyor plant "+std::to_string(kind)+" unavailable";return false;}
    for(unsigned n=unsigned(Field::bungiBattle);n<=unsigned(Field::snowBoss);++n)
        if(FusionCampaign41HasTag(settings,Field(n))&&(!ready.tag||!ready.tag(ready.user,Field(n))))
        {error="source campaign tag "+std::to_string(n)+" unavailable";return false;}
    if(settings.adventureBuff>=0&&(!ready.tag||!ready.tag(ready.user,Field::AdventureBuff)))
    {error="source campaign TravelMgr.GetNormalBuff capability unavailable";return false;}
    error.clear();return true;
}
}
