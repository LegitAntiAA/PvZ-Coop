#pragma once
#include <cstdint>
class Board;class LawnApp;class Zombie;
namespace LawnFusion {
// Host-only result of the existing native NPC update. Full generation belongs
// to NativeContext::sourceZombieKinematics41, which is destroyed with its Board.
struct NativeSourceZombieKinematics41 {
 uint32_t token=0;float velocityX=0,velocityY=0; // Board pixels/second, Y down.
};
// Put one scope at Zombie::Update entry. Native100Hz is the sole clock; this
// measures completed native root motion, including actual native constraints.
// It is the explicit Unity Rigidbody/Animator -> native kinematics adapter.
class NativeSourceZombieKinematicsScope41 {
public:
 explicit NativeSourceZombieKinematicsScope41(Zombie*);
 ~NativeSourceZombieKinematicsScope41();
 NativeSourceZombieKinematicsScope41(const NativeSourceZombieKinematicsScope41&)=delete;
 NativeSourceZombieKinematicsScope41& operator=(const NativeSourceZombieKinematicsScope41&)=delete;
private:
 LawnApp* app=nullptr;Board* board=nullptr;
 uint32_t uid=0,token=0,epoch=0;uint64_t lifetime=0;
 float x=0,y=0;
};
bool QueryNativeSourceZombieKinematics41(const Zombie*,float& velocityX,float& velocityY);
void RemoveNativeSourceZombieKinematics41(Zombie*);
}
