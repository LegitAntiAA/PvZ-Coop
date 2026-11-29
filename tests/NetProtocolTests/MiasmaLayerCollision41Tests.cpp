#include "../../Lawn/Fusion/FusionMiasmaCollision41.h"
#include <cstdio>
#include <limits>
using namespace LawnFusion;
namespace {int checks=0,failures=0;void Check(bool v,const char* s){++checks;if(!v){++failures;std::printf("FAIL %s\n",s);}}}
int RunMiasmaLayerCollision41Tests(int& total)
{
    // Expected effective bodies come from pinned source inventory, not MC flag.
    int base=0,noop=0,iron=0;MiasmaSourceLayer41 after=MiasmaSourceLayer41::Zombie;
    for(auto shape:kMiasmaRootShapes41)
    {
        if(!MiasmaLegacyConversionKind41(shape.id))continue; // Published98 callback regression; new239 geometry has its own suite.
        const auto id=shape.id;const bool noBase=id==41||id==42||id==43||id==44||id==46||id==212||(id>=218&&id<=224);
        const bool positive=id==38||id==39;const bool defaultBase=!noBase&&!positive;
        noBase?++noop:positive?++iron:++base;
        auto points=FindMiasmaRootShape41(id);Check(points.size()==shape.count&&points.size()>=3,"all98 exact source paths resolve");
        for(int flags=0;flags<8;++flags)
        {
            bool mc=(flags&1)!=0,buff=(flags&2)!=0;int status=(flags&4)?1:0;
            Check(TryMiasmaLayerEvent41(id,MiasmaSourceLayer41::Zombie,MiasmaLayerEvent41::FriendlyFactory,mc,status,buff,0,after)&&after==MiasmaSourceLayer41::Plant,"factory explicitly setsPlant EVEN precontrolled/noopIron/default");
            Check(TryMiasmaLayerEvent41(id,MiasmaSourceLayer41::Plant,MiasmaLayerEvent41::OrdinaryFactory,mc,status,buff,0,after)&&after==MiasmaSourceLayer41::Zombie,"ordinary new generation resets to actual prefabZombie");
            Check(TryMiasmaLayerEvent41(id,MiasmaSourceLayer41::Zombie,MiasmaLayerEvent41::Convert,mc,status,buff,0,after)&&
                after==((defaultBase&&!mc&&!buff&&status!=1)?MiasmaSourceLayer41::Plant:MiasmaSourceLayer41::Zombie),"default conversion obeys actual virtual+base early return");
            Check(TryMiasmaLayerEvent41(id,MiasmaSourceLayer41::Zombie,MiasmaLayerEvent41::Convert,mc,status,buff,1,after)&&
                after==((!noBase&&!mc&&!buff&&status!=1)?MiasmaSourceLayer41::Plant:MiasmaSourceLayer41::Zombie),"positive controlLevel invokesIron base but not noops");
            Check(TryMiasmaLayerEvent41(id,MiasmaSourceLayer41::Plant,MiasmaLayerEvent41::Convert,mc,status,buff,0,after)&&after==MiasmaSourceLayer41::Plant,"early return never restores prefab layer");
        }
        bool hit=false;Check(TryMiasmaCirclePolygon41(points[0].x,points[0].y,.001,points,hit)&&hit,"all98 actual collider vertex contacts");
    }
    Check(base==83&&noop==13&&iron==2,"98body membership:77base+2Jackson+3Kirov+Flag,13noops,2Iron");
    after=MiasmaSourceLayer41::Plant;
    Check(!TryMiasmaLayerEvent41(65535,MiasmaSourceLayer41::Zombie,MiasmaLayerEvent41::Convert,false,0,false,1,after)&&after==MiasmaSourceLayer41::Plant,"unknownsource rejected without mutation");
    Check(!TryMiasmaLayerEvent41(0,static_cast<MiasmaSourceLayer41>(2),MiasmaLayerEvent41::Convert,false,0,false,1,after)&&after==MiasmaSourceLayer41::Plant,"unknown layer rejected transactionally");
    Check(!TryMiasmaLayerEvent41(0,MiasmaSourceLayer41::Zombie,static_cast<MiasmaLayerEvent41>(3),false,0,false,1,after)&&after==MiasmaSourceLayer41::Plant,"unknown mutation rejected transactionally");
    const MiasmaPoint41 box[]={{-1,-1},{1,-1},{1,1},{-1,1}};bool hit=false;
    Check(TryMiasmaCirclePolygon41(0,0,.1,box,hit)&&hit,"contained circle");
    Check(TryMiasmaCirclePolygon41(2,0,1,box,hit)&&hit,"tangent edge included");
    Check(TryMiasmaCirclePolygon41(2.001,0,1,box,hit)&&!hit,"outside tangent excluded");
    const MiasmaPoint41 diamond[]={{0,-1},{1,0},{0,1},{-1,0}};
    Check(TryMiasmaCirclePolygon41(.9,.9,.1,diamond,hit)&&!hit,"rotated box AABB falsepositive rejected");
    const MiasmaPoint41 concave[]={{0,0},{3,0},{3,1},{1,1},{1,3},{0,3}};
    Check(TryMiasmaCirclePolygon41(2,2,.25,concave,hit)&&!hit,"concave polygon notch remains empty");
    Check(TryMiasmaCirclePolygon41(.5,2,.25,concave,hit)&&hit,"concave polygon arm remains solid");
    const MiasmaPoint41 reflected[]={{0,0},{-3,0},{-3,1},{-1,1},{-1,3},{0,3}};
    Check(TryMiasmaCirclePolygon41(-.5,2,.25,reflected,hit)&&hit,"root reflection reverses winding without losing solid");
    MiasmaPoint41 invalid[]={{-1,-1},{1,-1},{1,1},{0,(std::numeric_limits<float>::quiet_NaN)()}};hit=false;
    Check(!TryMiasmaCirclePolygon41(-1,-1,1,invalid,hit)&&!hit,"late invalidvertex rejected before early touch can commit");
    hit=true;Check(!TryMiasmaCirclePolygon41(0,0,-1,box,hit)&&hit,"invalid radius preserves caller output");
    Check(!TryMiasmaCirclePolygon41(0,0,1,{box,2},hit)&&hit,"incomplete polygon preserves caller output");
    std::printf("[Miasma layer/collider41] checks=%d failures=%d sourcePrefabs=98 nativeRuntime=NotExecuted\n",checks,failures);
    total+=checks;return failures;
}
