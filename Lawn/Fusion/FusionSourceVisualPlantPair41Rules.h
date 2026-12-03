#pragma once
#include "FusionSourcePlantGraph41.h"
#include "FusionShooterParent41Rules.h"
#include "FusionCatalog.h"
#include "FusionSourceTravelPlantInfo41Data.h"
#include "FusionSourceSetPlantMix41Data.h"
#include <vector>
#include <map>
#include <cmath>
namespace LawnFusion {
inline bool SourceVisualPlantPair41Kind(uint16_t k){return k==217||k==221;}
struct SourceMixedMaterial221_41 {uint16_t kind=0xffff;float angle=0,radius=0;};
struct SourceVisualPlantPair41State {
 bool started=false;int32_t holographicType=-1;std::vector<uint16_t> holographicImages;
 float mixedElapsed=-1,centerX=0,centerY=0;int32_t column=-1,row=-1,result=-1;
 std::vector<SourceMixedMaterial221_41> materials;
};
struct SourceMixedBase221_41 {uint16_t kind;uint8_t count;uint16_t material[6];};
inline constexpr SourceMixedBase221_41 sourceMixedBase221_41[]={
 {900,2, {8,8}},
 {907,5, {0,0,0,0,11}},
 {905,3, {3,1,3}},
 {906,4, {10,16,1060,1060}},
 {919,4, {14,16,16,16}},
 {908,6, {0,0,0,0,10,6}},
 {936,3, {1,31,27}},
 {916,2, {30,31}},
 {926,0, {}},
 {928,0, {}},
 {932,0, {}},
 {937,0, {}},
 {942,0, {}},
 {944,0, {}},
 {956,0, {}},
 {959,0, {}},
 {970,0, {}},
 {935,0, {}},
 {979,0, {}},
 {992,0, {}},
 {993,0, {}},
 {994,0, {}},
 {5002,0, {}},
 {5008,0, {}},
 {971,0, {}},
 {963,0, {}},
 {987,0, {}},
 {999,0, {}},
 {5006,0, {}},
 {903,0, {}},
 {901,0, {}},
 {904,0, {}},
 {902,0, {}},
 {909,0, {}},
 {910,0, {}},
 {914,0, {}},
 {915,0, {}},
 {913,0, {}},
 {924,0, {}},
 {927,0, {}},
 {934,0, {}},
 {911,0, {}},
 {940,0, {}},
 {941,0, {}},
 {943,0, {}},
 {947,0, {}},
 {951,0, {}},
 {953,0, {}},
 {954,0, {}},
 {957,0, {}},
 {958,0, {}},
 {960,0, {}},
 {977,0, {}},
 {984,0, {}},
 {985,0, {}},
 {997,0, {}},
 {998,0, {}},
 {5004,0, {}},
};
inline const std::map<uint16_t,std::vector<uint16_t>>& SourceMixedMaterialDictionary221_41(){
 static const auto data=[](){std::map<uint16_t,std::vector<uint16_t>>r;
  for(const auto&v:sourceMixedBase221_41)r.emplace(v.kind,std::vector<uint16_t>(v.material,v.material+v.count));
  // MixData.HandleSubUlti4E9410, same actual PlantInfo nullable subType and parentNodes.
  for(const auto&v:sourceTravelPlantInfo41)if(v.subType>=0){auto i=r.find(v.kind);if(i==r.end())continue;auto copy=i->second;const auto sub=uint16_t(v.subType);
   if(const auto*p=FindSourceSetSplit41(sub)){if(p->first==v.kind)copy.push_back(p->second);else if(p->second==v.kind)copy.push_back(p->first);}r[sub]=std::move(copy);}
  for(auto[k,v]:{std::pair<uint16_t,uint16_t>{976,23},{969,16},{901,2},{939,2},{940,224},{988,1},{988,6},{916,30},{923,30}})r.at(k).push_back(v);
  return r;}();return data;
}
inline bool SourceMixedGetMaterials221_41(int32_t&result,std::vector<uint16_t>&out){const auto&d=SourceMixedMaterialDictionary221_41();auto i=result>=0&&result<=65535?d.find(uint16_t(result)):d.end();if(i==d.end()){out={1,0};result=1000;}else out=i->second;return !out.empty();}
inline bool SourceVisualPlantPairFresh41(const SourceVisualPlantPair41State&s){return !s.started&&s.holographicType==-1&&s.holographicImages.empty()&&s.mixedElapsed==-1&&!s.centerX&&!s.centerY&&s.column==-1&&s.row==-1&&s.result==-1&&s.materials.empty();}
inline bool SourceVisualPlantPairShape41(uint16_t k,const SourceVisualPlantPair41State&s){
 if(s.holographicImages.size()>65535||!std::isfinite(s.mixedElapsed)||!std::isfinite(s.centerX)||!std::isfinite(s.centerY))return false;
 if(k==217){if(s.mixedElapsed!=-1||s.centerX||s.centerY||s.column!=-1||s.row!=-1||s.result!=-1||!s.materials.empty())return false;
  if(s.holographicImages.empty())return s.holographicType==-1;for(auto id:s.holographicImages)if(!FusionFindPlant(id))return false;return s.holographicType==s.holographicImages.back();}
 if(k!=221||s.holographicType!=-1||!s.holographicImages.empty())return false;
 if(!s.started)return s.mixedElapsed==-1&&!s.centerX&&!s.centerY&&s.column==-1&&s.row==-1&&s.result==-1&&s.materials.empty();
 if(s.mixedElapsed<0||s.mixedElapsed>1.010001f||std::abs(s.centerX)>100000||std::abs(s.centerY)>100000||s.column<0||s.column>9||s.row<0||s.row>5)return false;
 int32_t result=s.result;std::vector<uint16_t>expected;if(!SourceMixedGetMaterials221_41(result,expected)||result!=s.result||s.materials.size()!=expected.size())return false;
 for(size_t i=0;i<expected.size();++i){const auto&m=s.materials[i];if(m.kind!=expected[i]||!std::isfinite(m.angle)||!std::isfinite(m.radius)||std::abs(m.angle)>3.141593f||m.radius<.99999f||m.radius>1.00001f)return false;}return true;
}
inline bool SourceVisualPlantPairFields41(uint16_t kind,bool source,const SourceVisualPlantPair41State&s){return source&&SourceVisualPlantPair41Kind(kind)?SourceVisualPlantPairShape41(kind,s):SourceVisualPlantPairFresh41(s);}
namespace SourceVisualPlantPairGraph41 {
inline constexpr FusionSourceGraph313State state={"idle","idle",2.0f,1,true,1,false,nullptr,0,nullptr,0,-1};
inline constexpr uint8_t indices[]={0};inline constexpr FusionSourceGraph313Layer layer={0,indices,1,nullptr,0,false};
inline constexpr FusionSourceGraph313 graph={217,&state,1,&layer,1};inline constexpr SourceAttackPhase41 phases[]={SourceAttackPhase41::ShooterEmpty};
inline constexpr SourcePlantGraph41Profile profile={&graph,phases,false,"idle",1};
}
inline bool SourceVisualPlantPairAttack41(const SourcePlantAttack41State&s,uint32_t events){return s.policy==SourcePlantAttack41Policy::DamageOnly&&!s.interval&&!s.baseDamage&&SourceShooterParent41Fresh(s.parent)&&(s.timeline.ready?SourcePlantGraph41TimelineValid(SourceVisualPlantPairGraph41::profile,s.timeline,events,false):!events);}
}
