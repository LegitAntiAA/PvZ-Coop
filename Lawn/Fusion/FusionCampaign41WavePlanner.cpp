#include "FusionCampaign41WavePlanner.h"
#include "FusionCampaign272Rules.h"
#include "../Net/NetGameplayPolicy.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace LawnFusion
{
namespace
{
using Result=FusionCampaign41WaveResult;
struct Weight {uint16_t kind;int weight,points;uint8_t categories;};
#include "FusionCampaign41Weights.inc"
const Weight* Find(uint16_t kind){for(const auto& w:sourceWeights41)if(w.kind==kind)return &w;return nullptr;}
bool Contains(std::span<const uint16_t> values,uint16_t k){return std::find(values.begin(),values.end(),k)!=values.end();}
bool Draw(const FusionAdventureScheduler273Random& rng,int maximum,int& value)
{
    if(maximum==0){value=0;return true;}
    if(maximum<0||!rng.integer)return false;
    const int n=rng.integer(rng.user,0,maximum);if(n<0||n>=maximum)return false;value=n;return true;
}
bool Budget(const FusionCampaign41WaveInput& in,int wave,int& result)
{
    constexpr int multipliers[]={1,3,5,7,10,10};int count=multipliers[in.sourceDifficulty];
    if(in.towerDefence)count/=2;
    const float multiplied=float(count)*in.settings.zombieCount;
    if(!std::isfinite(multiplied)||multiplied<0||double(multiplied)>double((std::numeric_limits<int>::max)()))return false;
    count=int(multiplied);
    if(in.midMap){const float mid=float(count)*1.5f;if(double(mid)>double((std::numeric_limits<int>::max)()))return false;count=int(mid);}
    int64_t adjusted=count;
    if(FusionCampaign41HasTag(in.settings,FusionCampaign41Field::smallZombie))adjusted*=3;
    const int64_t raw=adjusted*wave;
    const int64_t budget=FusionCampaign41HasTag(in.settings,FusionCampaign41Field::isColumn)?raw*2:(std::max)(int64_t(1),raw/3);
    if(budget>(std::numeric_limits<int>::max)())return false;result=int(budget);
    return true;
}
}
namespace {
struct Prepared41 {const FusionCampaign41Descriptor* descriptor=nullptr;int maximum=0;std::vector<uint16_t> roster,dependencies;};
Result PreparePool41(const FusionCampaign41WaveInput& in,Prepared41& out,std::string& error)
{
    const auto fail=[&](Result result,const std::string& why){error=why;return result;};
    const auto* descriptor=FindFusionCampaign41(in.key);int maximum=0;
    if(!descriptor||in.sourceDifficulty<0||in.sourceDifficulty>5||
       !std::isfinite(in.settings.zombieCount)||in.settings.zombieCount<=0||
       !TryGetFusionCampaign41Waves(in.key,in.cycle,in.coopDifficulty,maximum))return fail(Result::Invalid,"invalid source campaign wave input");
    if((descriptor->registeredLevelData&&!(in.key.mode==8&&in.key.level>=10&&in.key.level<=18))||in.levelDataOverrides)return fail(Result::UnsupportedContext,"registered LevelData spawn windows/overrides require their exact adapter");
    if(in.fruitNinja2||in.rogueShooting||in.playerShooting||in.rogueLevel)
        return fail(Result::UnsupportedContext,"source FruitNinja2/player-shooting/rogue kind mutation helper not bound");
    // SetAllowZombieTypes86DD40 inserts the strategy's List into a HashSet.
    // Repeated authored entries do not duplicate its final-wave tail.
    auto& roster=out.roster;
    for(auto kind:descriptor->roster)if(!Contains(roster,kind))roster.push_back(kind);
    if(in.key.mode==0)
    {
        std::vector<uint16_t> projected;
        if(!BuildFusionCoopAdventureRoster272(in.key.level,in.coopDifficulty,projected))return fail(Result::Invalid,"native main NPC roster projection unavailable");
        roster=std::move(projected);
    }
    auto& dependencies=out.dependencies;dependencies=roster;
    const auto addDependency=[&](uint16_t k){if(!Contains(dependencies,k))dependencies.push_back(k);};
    // Every non-NightSnow final wave emits Flag1, including Star1's eight waves.
    if(descriptor->scene!=40)addDependency(1);
    if(in.key==FusionCampaign41Key{10,22})for(uint16_t kind:{uint16_t(0),uint16_t(2),uint16_t(4),uint16_t(9),uint16_t(15),uint16_t(16),uint16_t(35)})addDependency(kind);
    if(FusionCampaign41HasTag(in.settings,FusionCampaign41Field::snowBoss))addDependency(228);
    if(FusionCampaign41HasTag(in.settings,FusionCampaign41Field::bungiBattle))for(uint16_t child:{uint16_t(0),uint16_t(2),uint16_t(4),uint16_t(33),uint16_t(9),uint16_t(32)})addDependency(child);
    for(const auto kind:roster)
    {
        if(!Find(kind))return fail(Result::Invalid,"missing source ZombieDataAsset "+std::to_string(kind));
        if(Find(kind)->categories&1)addDependency(0);
        if(kind==63)addDependency(45);if(kind==70)addDependency(69);if(kind==254)addDependency(204);
        if(kind==215&&!in.isEndless)addDependency(110);
    }
    if(in.superRandom)addDependency(105);else if(in.key.mode==0)addDependency(0);
    out.descriptor=descriptor;out.maximum=maximum;return Result::Okay;
}
}
Result CollectFusionCampaign41WaveDependencies(const FusionCampaign41WaveInput& in,std::vector<uint16_t>& output,std::string& error)
{
    Prepared41 prepared;const auto result=PreparePool41(in,prepared,error);
    if(result==Result::Okay){output=std::move(prepared.dependencies);error.clear();}return result;
}
Result BuildFusionCampaign41Waves(const FusionCampaign41WaveInput& in,const FusionAdventureScheduler273Random& rng,
    void* user,bool (*ready)(void*,uint16_t),FusionCampaign41WavePlan& output,std::string& error)
{
    const auto fail=[&](Result result,const std::string& why){error=why;return result;};
    if(!ready||!rng.integer)return fail(Result::Invalid,"invalid source campaign wave callbacks");
    Prepared41 prepared;const auto result=PreparePool41(in,prepared,error);if(result!=Result::Okay)return result;
    const auto* descriptor=prepared.descriptor;const int maximum=prepared.maximum;
    const auto& roster=prepared.roster;const auto& dependencies=prepared.dependencies;
    for(auto kind:dependencies)if(!ready(user,kind))return fail(Result::NotReady,"source wave factory "+std::to_string(kind)+" unavailable");
    std::vector<Weight> pool;int total=0;
    // GetDict(Enum.GetValues) inserts resources in source unsigned enum order.
    for(const auto& w:sourceWeights41)if(Contains(roster,w.kind))
    {if(w.weight>(std::numeric_limits<int>::max)()-total)return fail(Result::Invalid,"source weight overflow");pool.push_back(w);total+=w.weight;}
    if(pool.empty())return fail(Result::Invalid,"empty source weighted pool");
    FusionCampaign41WavePlan next;next.key=in.key;next.maximumWaves=maximum;next.waves.resize(size_t(maximum));
    const int sourceLimit=(in.bigMap||in.buff1006?100:in.midMap?75:50)>>(in.buff1007?1:0);
    // Preserve the existing native co-op cap outside authored D1. D1 reproduces
    // source's strict `limit<count` check, permitting limit+1 bodies.
    const int capacity=in.coopDifficulty==1?sourceLimit+1:(std::min)(sourceLimit+1,LawnNet::kGameplayMaximumZombiesPerWave);
    bool permitRetry=true;
    for(int wave=1;wave<=maximum;++wave)
    {
        auto& list=next.waves[size_t(wave-1)];int remaining=0;if(!Budget(in,wave,remaining))return fail(Result::Invalid,"source wave budget overflow");
        const auto append=[&](uint16_t chosen)->int
        {
            const auto* data=Find(chosen);if(!data)return -2;
            uint16_t emitted=chosen;
            if(remaining<data->points){if(in.superRandom)emitted=105;else if(in.key.mode==0)emitted=0;}
            if(int(list.size())>=capacity)return -1;
            list.push_back(emitted);return data->points;
        };
        // Source/native final-wave handling also applies below ten waves
        // and to the extended final wave at higher co-op difficulty.
        const bool huge=wave%10==0||wave==maximum;
        if(huge)
        {
            if(descriptor->scene!=40)append(1);
            for(uint16_t kind:{uint16_t(70),uint16_t(63),uint16_t(254)})if(Contains(roster,kind))append(kind);
            if(remaining>(std::numeric_limits<int>::max)()/2)return fail(Result::Invalid,"huge wave budget overflow");remaining*=2;
            if(wave>=30||in.waveLeaders||in.travel||in.ultimateEndless)
            {
                constexpr std::pair<uint16_t,int> bosses[]={{234,60},{229,60},{243,60},{228,70},{224,100},{223,90},{212,80},{221,70},{222,60},{218,50},{244,90},{220,40},{219,30},{249,50},{259,80}};
                for(const auto& [kind,minimum]:bosses)if(Contains(roster,kind))
                {
                    const int gate=in.treasure&&!in.ultimateSuperRandom?minimum/2+15:minimum;
                    if(!in.ultimateSuperRandom&&!in.treasure||wave>=gate)append(kind);
                }
            }
        }
        const int64_t scaled=int64_t(remaining)+(int64_t(remaining)*(in.coopDifficulty-1)*35+99)/100;
        if(scaled>(std::numeric_limits<int>::max)())return fail(Result::Invalid,"co-op wave budget overflow");
        remaining=LawnNet::DifficultyWavePoints(remaining,in.coopDifficulty);
        while(remaining>0)
        {
            int attempts=1000;uint16_t selected=0;
            for(;;)
            {
                int draw=0;if(!Draw(rng,total,draw))return fail(Result::RandomFailed,"source weighted RNG out of range");
                selected=pool.front().kind;for(const auto& w:pool){if(draw<w.weight){selected=w.kind;break;}draw-=w.weight;}
                if(--attempts<0){permitRetry=false;break;}
                if(Find(selected)->categories&1)selected=0;
                if(selected==63)selected=45;else if(selected==70)selected=69;else if(selected==254)selected=204;
                else if(selected==215&&wave<maximum*3/10&&!in.isEndless)selected=110;
                if(!permitRetry)break;
                const auto categories=Find(selected)->categories;
                const bool reject=in.shooting||in.single?
                    wave<10?bool(categories&(2|4)):wave<30?bool(categories&4):false:
                    in.wheatProtection?wave<10?bool(categories&(2|4)):wave<20?bool(categories&4):wave<=39&&selected==207:
                    wave<10&&in.sourceDifficulty!=5&&bool(categories&2);
                if(!reject)break;
            }
            const int cost=append(selected);if(cost==-2)return fail(Result::Invalid,"transformed source kind missing data");if(cost<0)break;
            remaining-=cost;
        }
        if(wave==maximum)for(auto kind:roster)if(!(Find(kind)->categories&1))
        {remaining=20;const int cost=append(kind);if(cost==-2)return fail(Result::Invalid,"final source kind missing data");}
        if(list.empty())return fail(Result::UnsupportedContext,"source zero-budget empty wave needs native empty-wave clock admission");
    }
    output=std::move(next);error.clear();return Result::Okay;
}
}
