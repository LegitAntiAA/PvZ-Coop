#include "../../Lawn/Fusion/FusionSourcePuff41Rules.h"
#include "FusionSourcePuff41Tests.h"
#include "../../Lawn/Fusion/FusionGeneratedProjectile41Callbacks.h"
#include <cstdio>
#include <limits>
#include <string>
using namespace LawnFusion;
static int checks=0,failed=0;
static void Check(bool v,const char* name){++checks;if(!v){++failed;std::printf("FAILED %s\n",name);}}
struct Ops
{
    bool source=true,live=true,ready=true;std::string sequence;
    bool Source41Origin(){return source;}bool LiveFullUid(){return live;}bool BindingsReady(){return ready;}
    int CapturedDamage(){return 37;}int CapturedReportType(){return 1431;}
    void Damage(int raw,int type,int from,bool fix){Check(raw==37&&type==0&&from==1431&&!fix,"typed damage/from exact");sequence+='D';}
    void SourceEffect(int kind){Check(kind==17,"standalone17 notembedded7004");sequence+='E';}
    void SourceImpactSound(){sequence+='S';}void RetireFullUid(){sequence+='R';}
};
FusionSourcePuff41TestResult RunFusionSourcePuff41Tests()
{
    checks=failed=0;
    for(unsigned way=0;way<18;++way)for(int motion=0;motion<10;++motion)for(bool clear:{false,true})
        Check(SourcePuff41PhaseValid(way,motion==0,motion==5,clear)==(clear&&((way==0&&motion==0)||(way==1&&motion==5))),"way/nativephase exact");
    Ops hit;Check(LawnFusionGenerated41::Projectile9Hit(hit)&&hit.sequence=="DESR","Hit source order");
    Ops land;Check(LawnFusionGenerated41::Projectile9Land(land)&&land.sequence=="ESR","Land noDamage");
    Ops old;old.source=false;Check(!LawnFusionGenerated41::Projectile9Hit(old)&&old.sequence.empty(),"legacy fallthrough noeffects");
    Ops ghost;ghost.live=false;Check(LawnFusionGenerated41::Projectile9Hit(ghost)&&ghost.sequence.empty(),"ghost consumed noeffects");
    Ops unavailable;unavailable.ready=false;Check(!LawnFusionGenerated41::Projectile9Hit(unavailable)&&unavailable.sequence.empty(),"preflight no partialeffects");
    bool expired=false;
    Check(LawnFusionGenerated41::TrySourceBaseLifetime41(1,.75f,expired)&&!expired,"Puff exact .75 live");
    Check(LawnFusionGenerated41::TrySourceBaseLifetime41(1,.75001f,expired)&&expired,"Puff greater .75 dies");
    Check(LawnFusionGenerated41::TrySourceBaseLifetime41(0,.76f,expired)&&!expired,"way0 longrange survivesPuffdeadline");
    Check(LawnFusionGenerated41::TrySourceBaseLifetime41(0,20.f,expired)&&!expired,"way0 exact20 live");
    Check(LawnFusionGenerated41::TrySourceBaseLifetime41(0,20.001f,expired)&&expired,"way0 greater20 dies");
    float seconds=0;
    Check(LawnFusionGenerated41::TrySampleSourceExist41(1,75,{0,0},seconds)&&seconds==.75f,"native75 sourcephase");
    Check(LawnFusionGenerated41::TrySampleSourceExist41(1,76,{0,0},seconds)&&seconds>.75f,"native76 sourcephase");
    Check(LawnFusionGenerated41::TrySampleSourceExist41(1,100,{100,.5f},seconds)&&seconds==.5f,"paused canonicalage no localclock");
    Check(!LawnFusionGenerated41::TrySampleSourceExist41(1,99,{100,.5f},seconds),"invalidage transactional");
    GeneratedKernel41Rect rect{};Check(TrySourcePuff41Rect(100,200,50,60,rect),"exactrootbox");
    Check(std::abs(rect.left-92)<1e-9&&std::abs(rect.right-108)<1e-9,"rootwidth .32");
    Check(std::abs(rect.top-(200+(.08048099-.43096197*.5)*60))<1e-9,"sourceY inverted");
    struct Pt {float x,y;};const Pt touching[]={{95,195},{105,195},{105,205},{95,205}},far[]={{0,0},{5,0},{5,5},{0,5}};
    Check(GeneratedKernel41Touches(rect,std::span<const Pt>(touching)),"realpolygon overlap");
    Check(!GeneratedKernel41Touches(rect,std::span<const Pt>(far)),"far polygon nooverlap");
    auto sentinel=rect;Check(!TrySourcePuff41Rect(1,1,0,60,rect)&&rect.left==sentinel.left,"invalidshape no commit");
    Check(!TrySourcePuff41Rect(std::numeric_limits<double>::quiet_NaN(),1,50,60,rect)&&rect.left==sentinel.left,"nonfinite no commit");
    Check(GeneratedKernel41Target(0,22,0,false,true),"source status22 allowed");
    Check(!GeneratedKernel41Target(0,3,0,false,true),"source airborne rejected");
    Check(!GeneratedKernel41Target(0,0,0,true,true),"controlled rejected");
    Check(!GeneratedKernel41Target(0,0,1,false,true),"other row rejected");
    Check(GeneratedKernel41Target(44,0,1,false,true),"sourceBoss rowexception retained");
    std::printf("PUFF9 %d Passed / %d Failed; native NotExecuted\n",checks-failed,failed);return {checks,failed};
}
