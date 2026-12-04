#pragma once
#include "FusionSourceRigMesh41.h"
#include <memory>
#include <string>
#include <vector>
class LawnApp;
namespace Sexy {class Graphics;}
namespace LawnFusion {
struct NativeRigVertex41 {double x=0,y=0,u=0,v=0;};
struct NativeRigMeshDraw41 {
 uint16_t attachment=0;
 bool additive=false;
 std::array<float,4>light{1,1,1,1};
 std::array<float,3>dark{0,0,0};
 std::vector<NativeRigVertex41>vertices;
 std::vector<uint16_t>indices;
};
struct NativeRigFrame41 {
 std::vector<NativeRigMeshDraw41>draws;
};
// Independent implementation of the finite, inspected source JSON format.
// No Spine SDK/runtime implementation or binary is linked or embedded.
class NativeSourceRigMesh41 {
public:
 NativeSourceRigMesh41();
 ~NativeSourceRigMesh41();
 NativeSourceRigMesh41(const NativeSourceRigMesh41&)=delete;
 NativeSourceRigMesh41&operator=(const NativeSourceRigMesh41&)=delete;
 bool Load(LawnApp*,const std::string&manifestPath,std::string&error);
 bool IsLoaded()const;
 // Host simulation only. Transactional on failure, no callbacks or clocks.
 bool Advance(const SourceRigInput41&,float sourceDelta,SourceRigHistory41&,std::string&error)const;
 // Draw/adopt samples the supplied history without stepping it.
 bool Evaluate(const SourceRigInput41&,const SourceRigHistory41&,NativeRigFrame41&,std::string&error)const;
 bool BoneTransform(const char*,const SourceRigInput41&,const SourceRigHistory41&,std::array<double,6>&,std::string&error)const;
 // worldToDestination projects source-world XY; Graphics translation/scale
 // is applied once here, just like the existing native triangle renderer.
 bool Draw(Sexy::Graphics*,const NativeRigFrame41&,const std::array<double,6>&worldToDestination,float alpha,std::string&error)const;
private:
 struct Impl;
 std::unique_ptr<Impl>mImpl;
};
}
