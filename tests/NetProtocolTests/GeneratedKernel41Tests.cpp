#include "../../Lawn/Fusion/FusionGeneratedKernel41Rules.h"
#include "../../Lawn/Fusion/FusionGeneratedProjectile41Callbacks.h"
#include <array>
#include <cstdio>
#include <limits>
#include <string>
namespace {
using namespace LawnFusion;
struct Point {double x,y;};
int passed=0,failed=0;
void Check(bool value,const char* message){if(value)++passed;else{++failed;std::printf("FAIL %s\n",message);}}
struct Native {
 bool origin=true,live=true,ready=true;std::string ops;
 bool Source41Origin(){return origin;}bool LiveFullUid(){return live;}bool BindingsReady(){return ready;}
 int CapturedDamage(){return 80;}int CapturedReportType(){return 1211;}
 void SourceSoundRange(int first,int last){Check(first==98&&last==100,"exact source sound range");ops+='S';}
 void Damage(int damage,int type,int from,bool fix){Check(damage==80&&type==4&&from==1211&&!fix,"source typed Shieldless/report");ops+='D';}
 void RetireFullUid(){ops+='R';live=false;}
};
}
int RunGeneratedKernel41Tests(int& total){
 passed=failed=0;
 for(unsigned k:{54,76,77,112,117,119,121}){
  Check(FindGeneratedKernel41(k)!=nullptr,"all seven exact class profiles");
  GeneratedKernel41Rect r{};Check(TryGeneratedKernel41Rect(k,100,200,72./1.35,100./1.67,r),"finite composed root collider");
  const auto* p=FindGeneratedKernel41(k);
  Check(std::abs((r.right-r.left)-double(p->width)*p->scale*(72./1.35))<1e-9,"size composes source prefab scale");
  std::array<Point,4> inside{{{r.left+.001,r.top+.001},{r.right-.001,r.top+.001},{r.right-.001,r.bottom-.001},{r.left+.001,r.bottom-.001}}};
  Check(GeneratedKernel41Touches(r,std::span<const Point>(inside)),"polygon inside box");
  for(auto& x:inside)x.x+=1000;
  Check(!GeneratedKernel41Touches(r,std::span<const Point>(inside)),"separated polygon");
 }
 Check(!FindGeneratedKernel41(61)&&!FindGeneratedKernel41(155)&&!FindGeneratedKernel41(263),"partial related callbacks do not admit whole actors");
 GeneratedKernel41Rect a{},b{};TryGeneratedKernel41Rect(54,0,0,1,1,a);TryGeneratedKernel41Rect(112,0,0,1,1,b);
 Check(std::abs((a.right-a.left)*.5-(b.right-b.left))<1e-8,"112 retains actual half scale");
 TryGeneratedKernel41Rect(119,0,0,1,1,b);Check(b.bottom-b.top>a.bottom-a.top,"119 retains different root box");
 GeneratedKernel41Rect box{0,0,2,2};
 std::array<Point,4> encloses{{{-2,-2},{4,-2},{4,4},{-2,4}}};
 Check(GeneratedKernel41Touches(box,std::span<const Point>(encloses)),"box inside polygon without crossing");
 std::array<Point,4> cross{{{-1,.9},{3,.9},{3,1.1},{-1,1.1}}};
 Check(GeneratedKernel41Touches(box,std::span<const Point>(cross)),"edges crossing without inside vertices");
 std::array<Point,6> concave{{{-2,-2},{4,-2},{4,4},{3,4},{3,-1},{-2,-1}}};
 Check(!GeneratedKernel41Touches(box,std::span<const Point>(concave)),"concave notch is not convex-hull collision");
 cross[0].x=std::numeric_limits<double>::quiet_NaN();Check(!GeneratedKernel41Touches(box,std::span<const Point>(cross)),"nonfinite polygon refuses");
 const GeneratedKernel41Rect sentinel{1,2,3,4};auto out=sentinel;
 Check(!TryGeneratedKernel41Rect(54,0,0,-1,1,out)&&out.left==1&&out.bottom==4,"invalid geometry transactional");
 double rotation=0;for(int tick=1;tick<=100;++tick)rotation+=GeneratedKernel41RotationStep(tick,1,8);
 Check(std::abs(rotation+300.*3.14159265358979323846/180.)<1e-6,"50 Fixed callbacks per100 native ticks, minus300deg");
 double split=0;for(int tick=1;tick<=40;++tick)split+=GeneratedKernel41RotationStep(tick,1,8);for(int tick=41;tick<=100;++tick)split+=GeneratedKernel41RotationStep(tick,1,8);
 Check(rotation==split,"partition retains Board clock phase");
 Check(GeneratedKernel41RotationStep(2,-1,8)>0&&GeneratedKernel41RotationStep(2,-1,0)<0&&GeneratedKernel41RotationStep(3,1,8)==0,"actual velocity/way direction and odd phase");
 for(int status=0;status<=25;++status){const bool expected=status==0||status==1||status==2||status==4||status==5||status==6||status==8||status==11||status==14||status==15||status==17||status==18||status==19||status==22||status==25;Check(GeneratedKernel41GroundStatus(status)==expected,"actual InLandStatus switch");}
 Check(!GeneratedKernel41GroundStatus(44)&&GeneratedKernel41GroundStatus(26),"actual outside switch status44 exception");
 Check(!GeneratedKernel41Target(0,0,1,false,true)&&GeneratedKernel41Target(44,0,1,false,true)&&GeneratedKernel41Target(46,0,-1,false,true),"SameRowOnly real ZombieBoss hierarchy exception");
 Check(!GeneratedKernel41Target(0,0,0,true,true)&&!GeneratedKernel41Target(0,7,0,false,true)&&!GeneratedKernel41Target(0,0,0,false,false),"team/status/health filters");
 Native n;Check(LawnFusionGenerated41::Projectile54Hit(n)&&n.ops=="SDR","source sound then damage then retire");
 Check(LawnFusionGenerated41::Projectile54Hit(n)&&n.ops=="SDR","retired native UID cannot execute twice");
 Native land;Check(LawnFusionGenerated41::Projectile54Land(land)&&land.ops=="SR","land has no invented damage/particle");
 Native unavailable;unavailable.ready=false;Check(!LawnFusionGenerated41::Projectile54Hit(unavailable)&&unavailable.ops.empty(),"all operation preflight before first effect");
 Native legacy;legacy.origin=false;Check(!LawnFusionGenerated41::Projectile54Hit(legacy)&&legacy.ops.empty(),"legacy origin fallthrough preserved");
 Native replaced;replaced.live=false;Check(LawnFusionGenerated41::Projectile54Hit(replaced)&&replaced.ops.empty(),"retired/replaced fullUID handled without effects");
 std::printf("Kernel7 pure checks %d Passed / %d Failed; native runtime NotExecuted\n",passed,failed);total+=passed+failed;return failed;
}
