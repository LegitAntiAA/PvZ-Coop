#pragma once
#include "FusionNativeCapturedSourcePlant314.h"
#include <cmath>
namespace LawnFusion {
// An actual cloned source Bullet GameObject after all MonoBehaviour/Collider/
// Rigidbody/Animator components were disabled/removed. The current authored
// pose and sprite choices are owned values, not another Bullet or idle replay.
struct SourceFrozenBulletLayer41 {
 uint16_t modelKind=0;
 FrozenSourcePose314 pose;
 CapturedMatrix314 placement{1,0,0,1,0,0}; // Board basis and offset relative to cloned root.
 std::vector<FusionAnimationDrawOptions::NodeLocalScale> localScales;
 std::vector<FusionAnimationDrawOptions::NodeLocalRotation> localRotations;
 std::vector<FusionAnimationDrawOptions::SpriteColor> spriteColors;
 float brightness=1,shootSpeed=1,potShootSpeed=1,rollSpeed=1;
 uint8_t maskInteraction=255;
};
struct SourceFrozenBulletVisual41 {
 std::array<float,4> rootBasis{};
 std::vector<SourceFrozenBulletLayer41> layers;
};
inline bool SourceFrozenBulletVisual41Fresh(const SourceFrozenBulletVisual41&s)
{if(!s.layers.empty())return false;for(auto f:s.rootBasis)if(f)return false;return true;}

inline bool SourceFrozenBulletVisual41Valid(const SourceFrozenBulletVisual41&s)
{
 if(s.layers.empty()||s.layers.size()>2)return false;for(auto f:s.rootBasis)if(!std::isfinite(f))return false;
 if(std::abs(double(s.rootBasis[0])*s.rootBasis[3]-double(s.rootBasis[1])*s.rootBasis[2])<1e-12)return false;
 const auto text=[](const std::string&s){return s.size()<=512&&s.find('\0')==std::string::npos;};
 for(const auto&l:s.layers){if(l.pose.rig||!l.pose.options.nodeWorldTransforms41.empty()||!FrozenSourcePose314Valid(l.pose)||!CapturedMatrix314Valid(l.placement)||l.localScales.size()>2048||l.localRotations.size()>2048||l.spriteColors.size()>2048||
   !std::isfinite(l.brightness)||l.brightness<0||!std::isfinite(l.shootSpeed)||l.shootSpeed<=0||!std::isfinite(l.potShootSpeed)||l.potShootSpeed<=0||!std::isfinite(l.rollSpeed)||l.rollSpeed<=0||(l.maskInteraction>2&&l.maskInteraction!=255))return false;
  for(const auto&n:l.localScales){if(!text(n.nodePath))return false;for(float f:n.scale)if(!std::isfinite(f))return false;}
  for(const auto&n:l.localRotations){if(!text(n.nodePath))return false;float length=0;for(float f:n.quaternion){if(!std::isfinite(f))return false;length+=f*f;}if(length<1e-12f)return false;}
  for(const auto&n:l.spriteColors){if(!text(n.nodePath))return false;for(float f:n.rgba)if(!std::isfinite(f))return false;}
 }return true;
}
}
