#include "FusionPlantAttack41Rules.h"
#include "FusionPlantAttack41Timeline.h"
#include "FusionShooterParent41Rules.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace LawnFusion
{
namespace
{
bool Mutable(const SourcePlantAttack41State& s)
{return s.policy==SourcePlantAttack41Policy::GatlingDoom930||s.policy==SourcePlantAttack41Policy::PeaScaredy1425||s.policy==SourcePlantAttack41Policy::Thrower||s.policy==SourcePlantAttack41Policy::PlainPlant||s.policy==SourcePlantAttack41Policy::Shooter;}
bool Finite(float x){return std::isfinite(x);}
int SourceTruncate(float v)
{
    // Actual4CF1D0 cvttss2si, including its INT_MIN result on overflow.
    if(!Finite(v)||v<float((std::numeric_limits<int>::min)())||double(v)>=2147483648.)return (std::numeric_limits<int>::min)();
    return int(v);
}
int Damage(const SourcePlantAttack41State& s)
{
    if(!s.damageCount)return s.baseDamage;
    float sum=1.f;
    for(unsigned i=0;i<s.damageCount;++i)sum=sum+s.damageEntries[i].value;
    return (std::max)(1,SourceTruncate(float(s.baseDamage)*sum));
}
bool GenericModifier41Key(uint8_t key){return key==0||key==15||key==20||key==55||key==56||key==58||key==61;}
bool ModifyDamage(SourcePlantAttack41State& s,uint8_t key,float value,bool add,std::optional<float> maximum={})
{
    if(!Finite(value)||(maximum&&!Finite(*maximum))||(!GenericModifier41Key(key)&&key!=28&&key!=29&&key!=48&&key!=54&&key!=27&&key!=18&&key!=19&&key!=31&&key!=52&&key!=51&&key!=53))return false;
    if(!s.baseDamage)return true; // Actual source early return before dictionary mutation.
    unsigned i=0;while(i<s.damageCount&&s.damageEntries[i].key!=key)++i;
    if(i==s.damageCount){if(i==s.damageEntries.size())return false;s.damageEntries[i].key=key;++s.damageCount;}
    s.damageEntries[i].value=add?s.damageEntries[i].value+value:value;
    if(maximum&&s.damageEntries[i].value>*maximum)s.damageEntries[i].value=*maximum;
    if(!Finite(s.damageEntries[i].value))return false;
    s.damage=Damage(s);return true;
}
bool SpeedSelfAdd(SourcePlantAttack41State& s)
{
    const float previous=s.selfSpeedPresent?s.selfSpeed:0;
    s.selfSpeedPresent=true;s.selfSpeed=previous+.05f;s.speedAdder=s.speedAdder+.05f;
    if(s.selfSpeed>1.5f){const float excess=s.selfSpeed-1.5f;s.selfSpeed=1.5f;s.speedAdder=s.speedAdder-excess;}
    // Source AddSpeed(key,value,max) does NOT change attributeSpeed.
    return Finite(s.speedAdder);
}
bool Finalize(SourcePlantAttack41State& next,SourcePlantAttack41State& out)
{if(!SourcePlantAttack41StateValid(next))return false;out=std::move(next);return true;}
}
bool SourcePlantAttack41StateValid(const SourcePlantAttack41State& s)
{
    if(unsigned(s.policy)>unsigned(SourcePlantAttack41Policy::Shooter)||s.baseDamage<0||s.damage<0||
       !Finite(s.portalBalloonRemaining102)||s.portalBalloonRemaining102<0||s.portalBalloonRemaining102>1||
       !Finite(s.lotusFastRemaining107)||s.lotusFastRemaining107<0||s.lotusFastRemaining107>5||!Finite(s.cherryFastRemaining106)||s.cherryFastRemaining106<0||s.cherryFastRemaining106>5||!Finite(s.externalSpeed)||s.externalSpeed<-.750001f||s.externalSpeed>.000001f||!Finite(s.interval)||!Finite(s.speedAdder)||!Finite(s.attributeSpeed)||!Finite(s.countdown)||!Finite(s.selfSpeed)||!Finite(s.shootSpeed)||
       s.damageCount>s.damageEntries.size()||s.potSpeed41.size()>65535||s.tempDamage41.size()>65535||s.jalaRemaining.size()>65535||s.sunRepairRemaining31.size()>65535||!SourceAttackTimeline41Valid(s.policy,s.timeline)||
       !SourceShooterParent41StateValid(s.parent)||((s.policy==SourcePlantAttack41Policy::Unbound||s.policy==SourcePlantAttack41Policy::PlainPlant)&&!SourceShooterParent41Fresh(s.parent)))return false;
    if(s.policy==SourcePlantAttack41Policy::Unbound)
        return !s.baseDamage&&!s.damage&&s.interval==0&&s.speedAdder==0&&s.externalSpeed==0&&s.portalBalloonRemaining102==0&&s.cherryFastRemaining106==0&&s.lotusFastRemaining107==0&&s.attributeSpeed==0&&s.countdown==0&&
            !s.shootSpeedWritten&&s.shootSpeed==0&&!s.selfSpeedPresent&&s.selfSpeed==0&&!s.damageCount&&
            std::all_of(s.damageEntries.begin(),s.damageEntries.end(),[](const auto& e){return !e.key&&e.value==0;})&&s.jalaRemaining.empty()&&s.sunRepairRemaining31.empty()&&s.tempDamage41.empty()&&s.potSpeed41.empty();
    if(Mutable(s)){if(s.interval<=0||(!s.baseDamage&&s.policy!=SourcePlantAttack41Policy::Thrower))return false;}
    else if(s.interval!=0||s.countdown!=0||s.selfSpeedPresent||s.selfSpeed!=0||s.shootSpeedWritten||s.shootSpeed!=0)return false;
    if(s.shootSpeedWritten?(s.policy==SourcePlantAttack41Policy::Shooter?s.shootSpeed<=0:s.shootSpeed<1):s.shootSpeed!=0)return false;
    // Actual speedAdder retains f32 residue after independent async AddSpeed
    // reversals. It cannot be reconstructed from current waiter counts.
    if(s.policy!=SourcePlantAttack41Policy::PeaScaredy1425&&s.policy!=SourcePlantAttack41Policy::Shooter&&(s.selfSpeedPresent||s.selfSpeed!=0))return false;
    for(const auto& w:s.potSpeed41)if((w.value!=.05f&&w.value!=.1f&&w.value!=.5f)||!Finite(w.remaining)||w.remaining<0||w.remaining>5||w.initialNativeTick<0)return false;
    if(!s.selfSpeedPresent&&s.selfSpeed!=0)return false;
    if(s.selfSpeed<0||s.selfSpeed>(s.policy==SourcePlantAttack41Policy::Shooter?2.f:1.5f))return false;
    bool seen48=false,seen54=false,seen27=false,seen18=false,seen31=false,seen52=false,seen51=false;
    bool seen19=false,seen53=false,seen28=false,seen29=false;
    bool seen0=false,seen15=false,seen20=false,seen55=false,seen56=false,seen58=false,seen61=false;
    for(unsigned i=0;i<s.damageEntries.size();++i)
    {
        const auto& e=s.damageEntries[i];if(!Finite(e.value))return false;
        if(i>=s.damageCount){if(e.key||e.value!=0)return false;continue;}
        if(e.key==48){if(seen48||e.value!=float(s.jalaRemaining.size())*.5f)return false;seen48=true;}
        else if(e.key==54){if(seen54||(s.policy!=SourcePlantAttack41Policy::PeaScaredy1425&&(s.policy!=SourcePlantAttack41Policy::DamageOnly||e.value<0||e.value>11||std::floor(e.value)!=e.value)))return false;seen54=true;}
        else if(e.key==27){if(seen27||e.value<0||e.value>.6000001f)return false;seen27=true;}
        else if(e.key==18){if(seen18||e.value<1.f||e.value>1.f+float((std::numeric_limits<int32_t>::max)())*.3f)return false;seen18=true;}
        else if(e.key==31){if(seen31)return false;seen31=true;}
        else if(e.key==51){if(seen51||(e.value!=-.9f&&e.value!=0.f))return false;seen51=true;}
        else if(e.key==53){if(seen53||e.value!=0)return false;seen53=true;}
        else if(e.key==52){if(seen52||e.value<0)return false;seen52=true;}
        else if(e.key==0){if(seen0)return false;seen0=true;}
        else if(e.key==15){if(seen15)return false;seen15=true;}
        else if(e.key==19){if(seen19||(e.value!=0.f&&e.value!=.1f))return false;seen19=true;}
        else if(e.key==28){if(seen28||(e.value!=0.f&&e.value!=1.f))return false;seen28=true;}
        else if(e.key==29){if(seen29||e.value<0.f)return false;seen29=true;}
        else if(e.key==20){if(seen20)return false;seen20=true;}
        else if(e.key==55){if(seen55)return false;seen55=true;}
        else if(e.key==56){if(seen56)return false;seen56=true;}
        else if(e.key==58){if(seen58)return false;seen58=true;}
        else if(e.key==61){if(seen61)return false;seen61=true;}
        else return false;
    }
    bool refresh0=false,refresh15=false,refresh20=false,refresh55=false,refresh56=false,refresh58=false,refresh61=false;
    for(const auto& w:s.tempDamage41){
        if(!GenericModifier41Key(w.key)||(w.key==0&&!seen0)||(w.key==15&&!seen15)||(w.key==20&&!seen20)||(w.key==55&&!seen55)||(w.key==56&&!seen56)||(w.key==58&&!seen58)||(w.key==61&&!seen61)||!Finite(w.value)||!Finite(w.remaining)||w.remaining<0||w.remaining>float((std::numeric_limits<int>::max)())/1000.f||!Finite(w.refreshDeadline)||w.refreshDeadline<0||w.initialNativeTick<0||w.deadlineWrittenTick<0)return false;
        if(w.refresh){
            if(w.value!=0)return false;
            bool* seen=w.key==0?&refresh0:w.key==15?&refresh15:w.key==20?&refresh20:w.key==55?&refresh55:w.key==56?&refresh56:w.key==58?&refresh58:&refresh61;if(*seen)return false;*seen=true;
        }else if(w.refreshDeadline!=0||w.deadlineWrittenTick!=0)return false;
    }
    if(s.baseDamage&&s.portalBalloonRemaining102>0&&!seen51)return false;
    if(!seen31&&!s.sunRepairRemaining31.empty())return false;
    if(!seen48&&!s.jalaRemaining.empty())return false;
    if(!s.baseDamage&&(s.damageCount||!s.jalaRemaining.empty()||!s.sunRepairRemaining31.empty()||!s.tempDamage41.empty()))return false;
    for(float remaining:s.jalaRemaining)if(!Finite(remaining)||remaining<=0||remaining>6)return false;
    for(float remaining:s.sunRepairRemaining31)if(!Finite(remaining)||remaining<=0||remaining>30)return false;
    // Damage is an actual mutable source backing field. Direct assignment
    // (e.g.1194 ->1042) need not equal the latest ModifyDamage recomputation.
    return true;
}
bool TryInitializeSourcePlantAttack41(SourcePlantAttack41Policy policy,int damage,float interval,float countdown,SourcePlantAttack41State& out)
{
    if(policy==SourcePlantAttack41Policy::Unbound)return false;
    SourcePlantAttack41State s;s.policy=policy;s.baseDamage=s.damage=damage;s.attributeSpeed=1.f;
    if(Mutable(s)){s.attributeSpeed=1.f;s.interval=interval;s.countdown=countdown;if(policy!=SourcePlantAttack41Policy::PlainPlant&&!TryInitializeSourceShooterParent41(s.parent))return false;}
    else if(interval!=0||countdown!=0)return false;
    return Finalize(s,out);
}
bool TryAddSourcePlantSpeed41(SourcePlantAttack41State& s,float delta)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||!Finite(delta))return false;
    auto next=s;next.externalSpeed+=delta;next.speedAdder+=delta;next.attributeSpeed+=delta;
    return Finalize(next,s);
}
bool TryAddSourcePotSpeedLease41(SourcePlantAttack41State& s,float value,int32_t tick)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||tick<0||s.potSpeed41.size()==65535||
    (value!=.05f&&value!=.1f&&value!=.5f))return false;
 auto next=s;next.speedAdder+=value;next.potSpeed41.push_back({value,5.f,tick});return Finalize(next,s);
}
bool TryStepSourcePotSpeedLeases41(SourcePlantAttack41State& s,float delta,int32_t tick)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||!Finite(delta)||delta<0||tick<0)return false;
 if(delta==0||s.potSpeed41.empty())return true;auto next=s;size_t kept=0;
 for(auto w:next.potSpeed41){
  if(w.initialNativeTick==tick){next.potSpeed41[kept++]=w;continue;}
  w.remaining=(std::max)(0.f,w.remaining-delta);
  if(w.remaining>0)next.potSpeed41[kept++]=w;else next.speedAdder-=w.value;
 }
 next.potSpeed41.resize(kept);return Finalize(next,s);
}
bool TrySetSourcePortalBalloon102_41(SourcePlantAttack41State& s)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound)return false;
 if(s.portalBalloonRemaining102>0)return true; // Actual caller HasBuff102; no deadline overwrite.
 auto next=s;next.portalBalloonRemaining102=1.f;
 // ModifyDamage returns before its dictionary write for baseDamage0. The
 // effect still belongs to that real passive plant and still expires.
 return ModifyDamage(next,51,-.9f,false)&&Finalize(next,s);
}
bool TryStepSourcePortalBalloon102_41(SourcePlantAttack41State& s,float delta)
{
 if(!SourcePlantAttack41StateValid(s)||!Finite(delta)||delta<0||delta>1)return false;
 if(s.portalBalloonRemaining102==0||delta==0)return true;
 auto next=s;next.portalBalloonRemaining102-=delta;
 if(next.portalBalloonRemaining102<=0){next.portalBalloonRemaining102=0;if(!ModifyDamage(next,51,0.f,false))return false;}
 return Finalize(next,s);
}
bool TrySetSourceCherryFastShoot106_41(SourcePlantAttack41State& s)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound)return false;
 auto next=s;if(next.cherryFastRemaining106==0)next.speedAdder+=.5f;
 next.cherryFastRemaining106=5.f;return Finalize(next,s);
}
bool TryStepSourceCherryFastShoot106_41(SourcePlantAttack41State& s,float dt)
{
 if(!SourcePlantAttack41StateValid(s)||!Finite(dt)||dt<0||dt>1)return false;
 if(s.cherryFastRemaining106==0)return true;auto next=s;next.cherryFastRemaining106-=dt;
 if(next.cherryFastRemaining106<=0){next.cherryFastRemaining106=0;next.speedAdder-=.5f;}
 return Finalize(next,s);
}
bool TrySetSourceLotusFastShoot107_41(SourcePlantAttack41State& s)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound)return false;
 auto next=s;if(next.lotusFastRemaining107==0)next.speedAdder+=.3f;
 next.lotusFastRemaining107=5.f;return Finalize(next,s);
}
bool TryStepSourceLotusFastShoot107_41(SourcePlantAttack41State& s,float dt)
{
 if(!SourcePlantAttack41StateValid(s)||!Finite(dt)||dt<0||dt>1)return false;
 if(s.lotusFastRemaining107==0)return true;auto next=s;next.lotusFastRemaining107-=dt;
 if(next.lotusFastRemaining107<=0){next.lotusFastRemaining107=0;next.speedAdder-=.3f;}
 return Finalize(next,s);
}
bool TrySetSourceUltimateIce2Modifier52_41(SourcePlantAttack41State& s,float value)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::DamageOnly||!Finite(value)||value<0)return false;
 auto next=s;return ModifyDamage(next,52,value,false)&&Finalize(next,s);
}
bool TrySetSourcePlantAttackModifier27_41(SourcePlantAttack41State& s,float value)
{if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||value<0||value>.6000001f)return false;auto next=s;return ModifyDamage(next,27,value,false)&&Finalize(next,s);}
bool TryGrowSourceSeaShroom54_41(SourcePlantAttack41State& s)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::DamageOnly)return false;
    float value=0;for(unsigned i=0;i<s.damageCount;++i)if(s.damageEntries[i].key==54)value=s.damageEntries[i].value;
    auto next=s;return ModifyDamage(next,54,(std::min)(11.f,value+1.f),false)&&Finalize(next,s);
}
bool TryUseSourcePlantDamageDictionary41(SourcePlantAttack41State& s,const std::array<SourceAttackContribution41,16>& entries,uint8_t count)
{
 if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||!s.baseDamage||count>entries.size())return false;
 auto next=s;next.damageEntries=entries;next.damageCount=count;next.damage=Damage(next);return Finalize(next,s);
}
bool TryAssignSourcePlantDamage41(SourcePlantAttack41State& s,int value)
{
    if(value<0||s.policy==SourcePlantAttack41Policy::Unbound||!SourcePlantAttack41StateValid(s))return false;
    auto next=s;next.damage=value;return Finalize(next,s);
}
bool TryModifySourcePlantDamage41(SourcePlantAttack41State& s,uint8_t key,float value,bool add,std::optional<float> maximum)
{
    if((key!=19&&key!=28&&key!=29&&key!=53&&!GenericModifier41Key(key))||(key==53&&value!=0.f)||(key==19&&value!=0.f&&value!=.1f)||!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound)return false;
    auto next=s;return ModifyDamage(next,key,value,add,maximum)&&Finalize(next,s);
}
namespace {
float RefreshDelay41(float seconds)
{
    // RefreshTempDamage uses ceil((deadline-Time.time)*1000), then max(1,int).
    const float millis=seconds*1000.f;const double rounded=std::ceil(double(millis));
    int count=!std::isfinite(rounded)||rounded>=2147483648.||(rounded< -2147483648.)?(std::numeric_limits<int>::min)():int(rounded);
    if(count<1)count=1;return float(count)/1000.f;
}
}
bool TryModifyTempSourcePlantDamage41(SourcePlantAttack41State& s,uint8_t key,float value,float seconds,bool stack,int32_t tick)
{
    if(!GenericModifier41Key(key)||!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||!Finite(value)||!Finite(seconds)||tick<0)return false;
    auto next=s;
    if(stack){
        // Actual Delay(int(seconds*1000)): reject unsupported negative/overflow
        // durations before a native mutation; no lost reversal on codec overflow.
        const int millis=SourceTruncate(seconds*1000.f);if(millis<0||next.tempDamage41.size()==65535)return false;
        if(!ModifyDamage(next,key,value,true))return false;
        if(next.baseDamage)next.tempDamage41.push_back({key,value,float(millis)/1000.f,0,false,tick,0});
    }else{
        const float duration=(std::max)(0.f,seconds);
        auto waiter=std::find_if(next.tempDamage41.begin(),next.tempDamage41.end(),[&](const auto&w){return w.refresh&&w.key==key;});
        if(waiter==next.tempDamage41.end()&&duration>0&&next.tempDamage41.size()==65535)return false;
        if(!ModifyDamage(next,key,value,false))return false;
        if(waiter!=next.tempDamage41.end()){
            // Source overwrites the deadline, not the active UniTask.Delay.
            waiter->refreshDeadline=duration;waiter->deadlineWrittenTick=tick;
        }else if(duration>0&&next.baseDamage){
            next.tempDamage41.push_back({key,0,RefreshDelay41(duration),duration,true,tick,tick});
        }else if(duration<=0&&!ModifyDamage(next,key,0,false))return false;
    }
    return Finalize(next,s);
}
bool TryStepSourceTempPlantDamage41(SourcePlantAttack41State& s,float delta,int32_t tick,bool* dictionaryWritten)
{
    if(dictionaryWritten)*dictionaryWritten=false;bool wrote=false;
    if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||!Finite(delta)||delta<0||tick<0)return false;
    if(delta==0||s.tempDamage41.empty())return true;
    auto next=s;size_t kept=0;std::vector<float> hypnoReversals20;
    for(auto w:next.tempDamage41){
        if(w.refresh&&w.deadlineWrittenTick!=tick)w.refreshDeadline=(std::max)(0.f,w.refreshDeadline-delta);
        if(w.initialNativeTick==tick){next.tempDamage41[kept++]=w;continue;}
        w.remaining=(std::max)(0.f,w.remaining-delta);
        if(w.remaining>0){next.tempDamage41[kept++]=w;continue;}
        if(w.refresh&&w.refreshDeadline>0){w.remaining=RefreshDelay41(w.refreshDeadline);w.initialNativeTick=tick;next.tempDamage41[kept++]=w;continue;}
        // Actual HypnoZombie DelayAction.Update walks its captured clips from
        // the end. Preserve this order for simultaneous key20 stack reversals.
        if(w.key==20&&!w.refresh)hypnoReversals20.push_back(w.value);
        else {if(!ModifyDamage(next,w.key,w.refresh?0.f:-w.value,!w.refresh))return false;wrote=next.baseDamage!=0;}
    }
    for(auto i=hypnoReversals20.rbegin();i!=hypnoReversals20.rend();++i)
        {if(!ModifyDamage(next,20,-*i,true))return false;wrote=next.baseDamage!=0;}
    next.tempDamage41.resize(kept);if(!Finalize(next,s))return false;if(dictionaryWritten)*dictionaryWritten=wrote;return true;
}
bool TrySetSourceImitateWheat18_41(SourcePlantAttack41State& s,int32_t count)
{
    if(count<0||!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound)return false;
    auto next=s;return ModifyDamage(next,18,1.f+float(count)*.3f,false)&&Finalize(next,s);
}
bool TrySource1425Shot41(SourcePlantAttack41State& s,SourceAttackEmission41& out)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::PeaScaredy1425)return false;
    auto next=s;if(!SpeedSelfAdd(next)||!ModifyDamage(next,54,next.speedAdder,false))return false;
    SourceAttackEmission41 shot;shot.projectile=0;shot.damage=next.damage;
    shot.animatorSpeed=(std::max)(1.f,(.55f/next.interval)*(1.f+next.speedAdder));
    next.shootSpeedWritten=true;next.shootSpeed=shot.animatorSpeed;
    if(!Finite(shot.animatorSpeed)||!Finalize(next,s))return false;out=shot;return true;
}
bool TrySource1425Scared41(SourcePlantAttack41State& s)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::PeaScaredy1425)return false;
    auto next=s;const float delta=0.f-(next.selfSpeedPresent?next.selfSpeed:0.f);
    next.selfSpeedPresent=true;next.selfSpeed=0;next.speedAdder=next.speedAdder+delta;next.attributeSpeed=next.attributeSpeed+delta;
    return Finalize(next,s); // Source damage54 intentionally persists.
}
bool TrySourceMutableAttackReenabled41(SourcePlantAttack41State& s)
{
    if(!SourcePlantAttack41StateValid(s)||!Mutable(s))return false;
    auto next=s;next.countdown=next.interval;return Finalize(next,s);
}
bool TrySource930Shot41(SourcePlantAttack41State& s,uint32_t& counter,SourceAttackEmission41& out)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy!=SourcePlantAttack41Policy::GatlingDoom930||counter>15)return false;
    auto next=s;next.interval=next.interval>.2f?next.interval-.1f:.2f;
    uint32_t count=counter+1;SourceAttackEmission41 shot;
    shot.animatorSpeed=(std::max)(1.f,(.5f/next.interval)*(1.f+next.speedAdder));
    next.shootSpeedWritten=true;next.shootSpeed=shot.animatorSpeed;
    shot.projectile=count<16?23:126;
    const int64_t damage=int64_t(next.damage)*(count<16?1:6);
    if(damage>(std::numeric_limits<int>::max)()||!Finite(shot.animatorSpeed))return false;
    shot.damage=int(damage);
    if(count==16){count=0;shot.bulletStatus=SourceAttackBulletStatus41::DoomBig;shot.countdownOverwritten=true;next.countdown=next.interval*3.f;}
    if(!Finalize(next,s))return false;counter=count;out=shot;return true;
}
bool TryAddSourceJalaCornLease41(SourcePlantAttack41State& s,float seconds)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||(seconds!=3&&seconds!=6))return false;
    if(!s.baseDamage)return true;
    if(s.jalaRemaining.size()==65535)return false; // Encoding capacity refusal, never a dropped contribution.
    auto next=s;next.jalaRemaining.push_back(seconds);
    if(!ModifyDamage(next,48,.5f,true))return false;return Finalize(next,s);
}
bool TryAddSourceSunRepairLease31_41(SourcePlantAttack41State& s)
{
    if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound)return false;
    if(!s.baseDamage)return true;
    if(s.sunRepairRemaining31.size()==65535)return false;
    auto next=s;next.sunRepairRemaining31.push_back(30.f);
    return ModifyDamage(next,31,.1f,true)&&Finalize(next,s);
}
bool TryStepSourcePlantAttack41(SourcePlantAttack41State& s,float delta,float workSpeed,bool advance,bool* dictionaryWritten)
{
    if(dictionaryWritten)*dictionaryWritten=false;bool wrote=false;
    if(!SourcePlantAttack41StateValid(s)||s.policy==SourcePlantAttack41Policy::Unbound||!Finite(delta)||delta<0||
       !Finite(workSpeed)||workSpeed<0||(advance&&!Mutable(s)))return false;
    if(delta==0)return true;auto next=s;
    if(advance)next.countdown=next.countdown-delta*(workSpeed*(1.f+next.speedAdder));
    size_t kept=0;
    for(float remaining:next.jalaRemaining)
    {
        const float after=remaining-delta;
        if(after<=0){if(!ModifyDamage(next,48,-.5f,true))return false;wrote=next.baseDamage!=0;}
        else next.jalaRemaining[kept++]=after;
    }
    next.jalaRemaining.resize(kept);
    kept=0;
    for(float remaining:next.sunRepairRemaining31)
    {
        const float after=remaining-delta;
        if(after<=0){if(!ModifyDamage(next,31,-.1f,true))return false;wrote=next.baseDamage!=0;}
        else next.sunRepairRemaining31[kept++]=after;
    }
    next.sunRepairRemaining31.resize(kept);
    if(!Finalize(next,s))return false;if(dictionaryWritten)*dictionaryWritten=wrote;return true;
}

bool Source1425CapturedDamage41(uint16_t kind,int damage,uint8_t fire,int report,bool stamped)
{
    if(report!=1425&&report!=-1)return false;
    if(report==-1&&!stamped)return false;
    if(kind==177)return !fire&&(report==1425?(damage>=30&&damage<=655422):damage==30);
    if(kind==206)return fire==1&&(report==1425?(damage>=60&&damage<=1310844&&damage%2==0):damage==60);
    if(kind==0)
    {
        if(fire==0)return report==1425?(damage>=20&&damage<=655412):damage==20;
        if(!stamped)return false;
        if(fire==1)return damage>=40&&damage<=655432;
        if(fire==2)return report==1425?(damage>=50&&damage<=655462):
            damage==50||(damage>=70&&damage<=655462);
        if(fire==3)return report==1425?(damage>=50&&damage<=655502):
            damage==50||damage==60||(damage>=70&&damage<=655502);
        return false;
    }
    if(fire||!stamped)return false;
    if(kind==15)return report==1425?(damage>=20&&damage<=655412):damage==20;
    if(kind==97)return report==1425?((damage>=20&&damage<=655412)||(damage>=40&&damage<=1310824&&!(damage&1))):(damage==20||damage==40);
    return false;
}
bool Source1425SearchTarget41(int status,bool controlled)
{
    if(status<0||controlled)return false;
    // Actual SearchUniqueZombie4D2790 switch12..24, then ordinary1425 tail.
    switch(status){case 1:case 3:case 7:case 9:case 10:case 12:case 16:
    case 20:case 21:case 22:case 23:case 24:case 44:return false;default:return true;}
}
bool Source1425NearTarget41(int status,bool controlled)
{return status>=0&&!controlled&&!(status>=22&&status<=24)&&status!=44;}
bool TrySource1425NearBox41(double axisX,double axisY,const SourceAttackPoint41* polygon,unsigned count,bool& touches)
{
    if(!Finite(float(axisX))||!Finite(float(axisY))||!polygon||count<3||count>8)return false;
    // Physics2D.OverlapBoxAll(axis+(0,.5),Vector2(2.5,2.5),0,mask).
    const double cx=axisX,cy=axisY+.5,left=cx-1.25,right=cx+1.25,bottom=cy-1.25,top=cy+1.25;
    bool hit=false,inside=false;
    for(unsigned i=0,j=count-1;i<count;j=i++)
    {
        const auto a=polygon[j],b=polygon[i];
        if(!std::isfinite(a.x)||!std::isfinite(a.y)||!std::isfinite(b.x)||!std::isfinite(b.y))return false;
        if(b.x>=left&&b.x<=right&&b.y>=bottom&&b.y<=top)hit=true;
        // Closed segment/rectangle slabs; catches rotated/concave edges exactly.
        double enter=0,exit=1;const double origin[2]={a.x,a.y},delta[2]={b.x-a.x,b.y-a.y};
        const double lo[2]={left,bottom},hi[2]={right,top};bool edge=true;
        for(unsigned k=0;k<2;++k)
        {
            if(delta[k]==0){if(origin[k]<lo[k]||origin[k]>hi[k])edge=false;}
            else {double x=(lo[k]-origin[k])/delta[k],y=(hi[k]-origin[k])/delta[k];if(x>y)std::swap(x,y);
                enter=(std::max)(enter,x);exit=(std::min)(exit,y);if(enter>exit)edge=false;}
        }
        hit=hit||edge;
        if((a.y>cy)!=(b.y>cy))if(cx<(b.x-a.x)*(cy-a.y)/(b.y-a.y)+a.x)inside=!inside;
    }
    touches=hit||inside;return true;
}
}
