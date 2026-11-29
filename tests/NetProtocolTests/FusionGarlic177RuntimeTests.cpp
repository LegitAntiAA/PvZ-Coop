#include "../../Lawn/Fusion/FusionNativeProjectileMetadata.h"
#include "../../Lawn/Fusion/FusionCherryShooterRules.h"
#include "../../Lawn/Fusion/FusionEatEffect41Rules.h"
#include <cstdio>
#include <cmath>
#include <limits>
using namespace LawnFusion;
namespace {int checks,failures;
#define C(x) do{++checks;if(!(x)){++failures;std::printf("177CHECK line=%d %s\n",__LINE__,#x);}}while(0)
}
int RunFusionGarlic177RuntimeTests(int& total){
 checks=failures=0;
 SourceEatReaction41 biteReaction;
 C(TryFindSourceEatReaction41(1024,false,biteReaction)&&biteReaction==SourceEatReaction41::NoEffect);
 C(TryFindSourceEatReaction41(1048,false,biteReaction)&&biteReaction==SourceEatReaction41::Reflect50);
 C(TryFindSourceEatReaction41(1235,false,biteReaction)&&biteReaction==SourceEatReaction41::Fire20);
 C(TryFindSourceEatReaction41(1278,false,biteReaction)&&biteReaction==SourceEatReaction41::PoisonGarlic);
 C(!TryFindSourceEatReaction41(1026,false,biteReaction));
 C(!TryFindSourceEatReaction41(1045,false,biteReaction));
 C(!TryFindSourceEatReaction41(65535,false,biteReaction));
 const bool active=FusionUsesSource41Plant(1385)||FusionUsesSource41Plant(1386)||FusionUsesSource41Plant(1387)||FusionUsesSource41Plant(1388)||FusionUsesSource41Plant(1328);
 C(FusionSource41SharedProjectile(177)==active);C(bool(FindFusionStraightProjectileProfile(177))==active);
 for(uint8_t phase=0;phase<5;++phase){
  const auto motion=phase==1?MOTION_BACKWARDS:phase>=3?MOTION_THREEPEATER:MOTION_STRAIGHT;
  C(FusionSource41SharedProjectilePhaseValid(177,phase,motion));
  for(auto wrong:{MOTION_STRAIGHT,MOTION_BACKWARDS,MOTION_THREEPEATER,MOTION_LOBBED,MOTION_STAR})C(FusionSource41SharedProjectilePhaseValid(177,phase,wrong)==(wrong==motion));
  NativeProjectileData data;data.kind=177;data.damage=30;data.specialType=phase;
  C(NativeProjectileMetadataMotion(data)==motion);
  C(NativeProjectileMetadataValid(data,PROJECTILE_PEA,motion)==active);
  C(!NativeProjectileMetadataValid(data,PROJECTILE_PUFF,motion));
  C(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_LOBBED));
  for(int bad=0;bad<13;++bad){auto d=data;
   if(bad==0)d.damage=29;if(bad==1)d.damage=31;if(bad==2)d.sunOnHit=5;if(bad==3)d.fireState=1;
   if(bad==4){d.lastTorchId=1;d.lastTorchToken=0x10001;}if(bad==5)d.melonEnhanced=true;if(bad==6)d.effectVariant=1;
   if(bad==7)d.isZombieBullet=true;if(bad==8)d.hitLatched=true;if(bad==9)d.umbrellaed=true;if(bad==10)d.goldAttracted=true;
   if(bad==11)d.specialType=5;if(bad==12)d.specialType=255;
   // The shared GoldMagnet override legitimately reuses phase4/THREEPEATER;
   // ordinary177 core still rejects that flag before the global adaptation.
   if(bad==10)C(!NativeProjectileMetadataValidCore(d,PROJECTILE_PEA,motion));
   C(NativeProjectileMetadataValid(d,PROJECTILE_PEA,motion)==(active&&bad==10&&phase==4));}
 }
 for(uint8_t bad:{uint8_t(5),uint8_t(6),uint8_t(255)})C(!FusionSource41SharedProjectilePhaseValid(177,bad,MOTION_STRAIGHT));
 for(uint16_t kind:{uint16_t(175),uint16_t(227)})for(uint8_t phase=0;phase<5;++phase){
  C(FusionSource41SharedProjectilePhaseValid(kind,phase,MOTION_STRAIGHT)==(phase==0||(kind==175&&phase==2)));
  C(FusionSource41SharedProjectilePhaseValid(kind,phase,MOTION_BACKWARDS)==(kind==175&&phase==1));
  C(!FusionSource41SharedProjectilePhaseValid(kind,phase,MOTION_THREEPEATER));
  NativeProjectileData d;d.kind=kind;d.damage=kind==175?30:20;d.specialType=phase;
  C(NativeProjectileMetadataValid(d,PROJECTILE_PEA,MOTION_STRAIGHT)==(phase==0&&FusionSource41SharedProjectile(kind)));
 }
 C(!FusionSource41SharedProjectilePhaseValid(0,0,MOTION_STRAIGHT));
 // Exact source collider from audited177 root(.4,.4), identity TRS. This tests
 // intrinsic pure geometry without activating a catalog/model/actor in tests.
 const FusionStraightProjectileProfile shape={177,PROJECTILE_PEA,30,kFusionCherryProjectilePixelsPerTick,2000,true,.4*(72./1.35),.4*(100./1.67),0,0,true,0};
 FusionStraightProjectileRect rect;C(TryMakeFusionStraightProjectileRect(shape,400,250,rect));
 C(std::abs(rect.x-(400-.2*(72./1.35)))<1e-9&&std::abs(rect.y-(250-.2*(100./1.67)))<1e-9&&rect.width==shape.width&&rect.height==shape.height);
 for(uint8_t phase=0;phase<5;++phase){
  C(!FusionStraightProjectileExpired(shape,0,0,0,-10,9,-5,6.5,phase));
  C(FusionStraightProjectileExpired(shape,0,0,2001,-10,9,-5,6.5,phase));
  C(FusionStraightProjectileExpired(shape,0,7,100,-10,9,-5,6.5,phase));
  C(FusionStraightProjectileExpired(shape,12,0,100,-10,9,-5,6.5,phase));
 }
 for(uint8_t phase:{uint8_t(0),uint8_t(3),uint8_t(4)}){
  C(!FusionStraightProjectileExpired(shape,-12,0,100,-10,9,-5,6.5,phase));
  C(FusionStraightProjectileExpired(shape,-12.001,0,100,-10,9,-5,6.5,phase));
 }
 C(!FusionStraightProjectileExpired(shape,-20,0,100,-10,9,-5,6.5,1));
 C(!FusionStraightProjectileExpired(shape,-20,0,100,-10,9,-5,6.5,2));
 C(FusionStraightProjectileExpired(shape,10.001,0,100,-10,9,-5,6.5,1));
 C(FusionStraightProjectileExpired(shape,0,0,100,-10,9,-5,6.5,5));
 auto oldShape=shape;oldShape.kind=175;oldShape.supportsSplitPhases=false;
 C(FusionStraightProjectileExpired(oldShape,0,0,0,-10,9,-5,6.5,3));
 // Reuse the actual shared split transition. The turn integrates the already
 // selected negative velocity once; only the next native update becomes right.
 uint8_t next=99;C(TryAdvanceFusionSplitProjectilePhase(-10,-10,1,next)&&next==1);
 C(TryAdvanceFusionSplitProjectilePhase(-10.01,-10,1,next)&&next==2);
 double x=-10.01;const double oldVelocity=-shape.pixelsPerTick;x+=oldVelocity;C(x< -10.01);
 C(TryAdvanceFusionSplitProjectilePhase(x,-10,next,next)&&next==2);x+=shape.pixelsPerTick;C(std::abs(x+10.01)<1e-6);
 next=77;C(!TryAdvanceFusionSplitProjectilePhase(0,-10,3,next)&&next==77);
 // Both Three directions run the existing MoveWay_right2 feedback to their
 // actual target row; no new timer/trajectory curve is introduced.
 for(float target:{150.f,350.f}){float y=250;for(int tick=0;tick<100;++tick){float step=999;C(TryGetFusionSource41ThreeStep(target,y,6,step));const float before=y;y+=step;C((target>before&&y>=before&&y<=target)||(target<before&&y<=before&&y>=target)||target==before);}C(std::abs(y-target)<.21f);}
 float step=123;C(!TryGetFusionSource41ThreeStep(0,0,0,step)&&step==123);
 C(!TryGetFusionSource41ThreeStep(std::numeric_limits<float>::quiet_NaN(),0,6,step)&&step==123);
 // Existing legacy phase behavior is unchanged by the new intrinsic table.
 C(FusionSplitProjectilePhaseValid(1,1,MOTION_BACKWARDS));C(FusionSplitProjectilePhaseValid(1,2,MOTION_STRAIGHT));
 C(!FusionSplitProjectilePhaseValid(1,3,MOTION_THREEPEATER));
 total+=checks;std::printf("SOURCE177 checks=%d failures=%d cohortActive=%d stubs=0 nativeRuntime=NotExecuted\n",checks,failures,active?1:0);return failures;
}
