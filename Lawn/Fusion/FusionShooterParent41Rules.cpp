#include "FusionShooterParent41Rules.h"
#include <bit>
#include <cmath>
namespace LawnFusion
{
namespace
{
int32_t Increment(int32_t x){return std::bit_cast<int32_t>(std::bit_cast<uint32_t>(x)+1u);} // Actual unchecked i32 inc.
bool Delta(float x){return std::isfinite(x)&&x>=0&&x<=1;}
}
bool TryInitializeSourceShooterParent41(SourceShooterParent41State& s)
{s={.1f,0,0,false};return true;}
bool SourceShooterParent41StateValid(const SourceShooterParent41State& s)
{return std::isfinite(s.dreamTime)&&s.dreamTime>=0&&std::isfinite(s.fastShootTimer)&&
    s.fastShootTimer>=0&&s.fastShootTimer<=1&&(s.fastShoot?s.fastShootTimer>0:s.fastShootTimer==0);}
bool SourceShooterParent41Fresh(const SourceShooterParent41State& s)
{return SourceShooterParent41StateValid(s)&&s.dreamTime==0&&s.onShootTimes==0&&!s.fastShoot;}
bool SourceShooterParent41NeedsTalentQuery(const SourceShooterParent41State& s,bool throwing)
{return !s.fastShoot&&Increment(s.onShootTimes)>(throwing?25:50);}
bool TrySourceShooterParent41(SourceShooterParent41State& s,bool throwing,bool talent,bool travel,bool anim,SourceShooterParent41Plan& out)
{
    if(!SourceShooterParent41StateValid(s))return false;auto next=s;SourceShooterParent41Plan plan;plan.shoot1=anim;
    if(!next.fastShoot)
    {
        next.onShootTimes=Increment(next.onShootTimes);
        if(next.onShootTimes>(throwing?25:50)&&(talent||travel))
        {next.fastShootTimer=1;next.fastShoot=true;next.onShootTimes=0;}
        plan.event5=true;
    }
    if(!SourceShooterParent41StateValid(next))return false;s=next;out=plan;return true;
}
bool TryBeginSourceShooterFixed41(SourceShooterParent41State& s,float dt,bool active,bool& anim)
{
    if(!SourceShooterParent41StateValid(s)||!Delta(dt))return false;
    auto next=s;const bool due=active&&next.fastShoot&&dt>0;
    if(due){next.fastShootTimer=next.fastShootTimer-dt;if(next.fastShootTimer<=0){next.fastShootTimer=0;next.fastShoot=false;}}
    if(!SourceShooterParent41StateValid(next))return false;s=next;anim=due;return true;
}
bool TryFinishSourceShooterFixed41(SourceShooterParent41State& s,float dt,bool active)
{
    if(!SourceShooterParent41StateValid(s)||!Delta(dt))return false;
    auto next=s;if(active&&next.dreamTime>0){next.dreamTime=next.dreamTime-dt;if(next.dreamTime<0)next.dreamTime=0;}
    if(!SourceShooterParent41StateValid(next))return false;s=next;return true;
}
bool TryPlanSource930Scared41(const SourcePlantAttack41State& s,bool eve,bool shooting,Source930Scared41Plan& out)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::GatlingDoom930)return false;
    out={s.interval==.2f&&!eve,!shooting};return true; // Actual equality, never <= or epsilon.
}
bool TryApplySource930ScaredReset41(SourcePlantAttack41State& s)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::GatlingDoom930)return false;
    auto next=s;next.interval=1.5f;if(!SourcePlantAttack41StateValid(next))return false;s=std::move(next);return true;
}
}
