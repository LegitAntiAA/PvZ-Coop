#ifndef LAWN_FUSION_NATIVE_ZOMBIE_VISUAL_H
#define LAWN_FUSION_NATIVE_ZOMBIE_VISUAL_H

#include <cstdint>
#include <memory>
#include <string>
#include <vector>
#include <array>
#include <span>
#include "FusionMiasmaRootShapes41.h"
#include "../../SexyAppFramework/Rect.h"

class Board;
class LawnApp;
class Zombie;
namespace Sexy { class Graphics; }

namespace LawnFusion
{
struct FusionAnimationBoxCollider303;
struct NativePoisonRecipient41;
struct FusionMask269View;
// Actual current Shadow Transform of the same allocated source recipient.
bool QueryNativeSourceZombieShadowAllocated41(const NativePoisonRecipient41&,float& x,float& y);
// Native files opened by EnsurePreview/LoadParsed: package and every variant PNG.
// Canonical absolute UTF-8 paths, sorted/deduplicated; failure preserves paths.
// Reads metadata only; does not load models/textures or validate preview admission.
bool GetNativeZombiePreviewInputs377(uint16_t kind,std::vector<std::string>& paths,std::string& error);

// Board-owned source body resources only. No actors, simulation or phase clock.
class NativeZombieVisuals
{
public:
    NativeZombieVisuals();
    ~NativeZombieVisuals();
    NativeZombieVisuals(const NativeZombieVisuals&) = delete;
    NativeZombieVisuals& operator=(const NativeZombieVisuals&) = delete;
    bool Ensure(LawnApp* app, uint16_t kind, std::string& error);
    // Presentation-only cache: no Board, gameplay admission, actors or particles.
    bool EnsurePreview(LawnApp* app, uint16_t kind, std::string& error);
    bool DrawPreview(Sexy::Graphics*, uint16_t kind, const Sexy::Rect& bounds, float seconds=0) const;
    bool DrawGravePreview41(Sexy::Graphics*,uint16_t,float x,float y,float pixelsX,float pixelsY,std::span<const FusionMask269View>,uint64_t scope) const;
    void ReleaseUnused(Board* board);
    // Called for the body inside Zombie::Draw, in BeginDraw entity coordinates.
    // Native shadow/ice/butter/attachments/health UI remain in their own passes.
    bool Draw(Sexy::Graphics* graphics, Zombie* zombie) const;
    bool Node(const Zombie*,const char* path,float& x,float& y,bool* active=nullptr,bool actualBodyPose=false) const;
    bool CanQueryRoot(uint16_t kind) const;
    bool ProvesZeroAnimatorRoot41(const Zombie*) const;
    bool SupportsSmall41(uint16_t kind) const;
    bool Box313(const Zombie*,FusionAnimationBoxCollider303&,float* rootX=nullptr,float* rootY=nullptr) const;
    bool MiasmaRootCollider41(const Zombie*,std::array<MiasmaPoint41,8>&,uint8_t&,bool&,bool sourceColOnly=false) const;
    // The source getter may read a retained allocated victim after TakeDamage.
    bool MiasmaRootCore41(const Zombie*,std::array<MiasmaPoint41,8>&,uint8_t&,bool&,bool sourceColOnly,bool allocated) const;
    bool Matrix313(const Zombie*,const char*,std::array<float,6>&) const;

private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};

// Factory admission and validated client preflight, before mutable world work.
// Day273 body packages still require their exact damaged sprites and embedded
// particle resources; a staged body export alone does not satisfy this gate.
bool EnsureNativeSourceZombieVisuals(Board* board, uint16_t kind, std::string* error = nullptr);
// Safe frame boundary after complete metadata restoration/pruning, not Draw.
void ReleaseUnusedNativeSourceZombieVisuals(Board* board);
// False retains native rendering for untyped or unsupported terminal poses.
bool DrawNativeSourceZombie(Sexy::Graphics* graphics, Zombie* zombie);
bool DrawNativeSourceZombiePreview(Board*,Sexy::Graphics*,uint16_t kind,const Sexy::Rect& bounds,float seconds=0);
bool GetNativeSourceZombie269NodePoint(const Zombie*,const char*,float&,float&);
bool GetNativeSourceZombie269NodeActivity(const Zombie*,const char*,bool&);
// Synchronous source loss callback: sample the actual native body track, including
// a lethal hit before PlayDeathAnim changes it. Never select a pose from HP.
bool GetNativeSourceZombieLimbBirthPoint276(const Zombie*,const char*,float&,float&);
bool CanQueryNativeSourceZombieRoot273(Board*,uint16_t kind);
// No actor/fact mutation: current model must support the whole visible operation.
bool CanProjectNativeSourceSmall41(Board*,uint16_t kind);
// SAME sampled runtime options as Draw/Node. Box corners remain source units
// relative to the placed root. Kirov26 genuinely has no BoxCollider2D.
bool GetNativeSourceZombieBox313(const Zombie*,FusionAnimationBoxCollider303&);
// Collider and placed root from the same exact pose/options sample.
bool GetNativeSourceZombieBody313(const Zombie*,FusionAnimationBoxCollider303&,float& rootX,float& rootY);
// Complete source node transform composed once into Board pixels, [a,b,c,d,x,y].
// Local UID and opaque host token remain outside presentation calculations.
bool QueryNativeMiasmaRootCollider41(const Zombie*,std::array<MiasmaPoint41,8>& boardPoints,uint8_t& count,bool& active);
// Actual source col/pose flags only, without Miasma HP/team/status policies.
bool QueryNativeSourceRawRootCollider41(const Zombie*,std::array<MiasmaPoint41,8>& boardPoints,uint8_t& count,bool& active);
// Host read of the actual source Zombie.col bounds: no HP/team/status filter.
// Active follows sampled collider/node state and genuine BaseDie destruction.
bool QueryNativeSourceZombieColCenter41(const Zombie*,float& x,float& y,bool& active);
// Exact Zombie.ColliderCenter715120: raw bounds, or Shadow+Y.5 only when col was destroyed.
bool QueryNativeSourceZombieColliderCenter41(const Zombie*,float& x,float& y);
// Actual ColliderPosition715200: bounds.center.x and source bounds.max.y.
bool QueryNativeSourceZombieColliderPosition41(const Zombie*,float& x,float& y);
// Host-only bounded metadata fallback; false means unknown or authored root motion.
bool ProvesZeroNativeSourceAnimatorRoot41(const Zombie*);
bool GetNativeSourceZombieMatrix313(const Zombie*,const char* nodePath,std::array<float,6>&);
}

#endif
