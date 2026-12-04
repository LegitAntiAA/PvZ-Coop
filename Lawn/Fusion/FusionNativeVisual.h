#ifndef LAWN_FUSION_NATIVE_VISUAL_H
#define LAWN_FUSION_NATIVE_VISUAL_H

#include "../../SexyAppFramework/Rect.h"
#include <cstdint>
#include <array>
#include <memory>
#include <span>
#include <string>
#include <vector>

class Board;
class Coin;class GridItem;
class LawnApp;
class Plant;
class Projectile;class Zombie;
namespace Sexy { class Graphics; }

namespace LawnFusion
{
enum class FusionCompanion269Family:uint8_t;
enum class NativeWorldRemainder269Family:uint8_t;
struct SourceLaserBall937Key41;
struct FrozenSourcePose314;
struct SourceFrozenBulletVisual41;
struct FusionAnimationMask;
struct FusionAnimationBoxCollider303;
using CapturedMatrix314=std::array<float,6>;
struct NativeFieldView277
{
    uint8_t background=0;
    bool sourceSelected=false,artReady=false;
    uint16_t waterResource=0;
    uint32_t waterSystemId=0;
    float waterX=0,waterY=0;
};
// Board-owned asset cache. It owns no entities, clocks or gameplay.
// Camera queries supply metadata only; native Board/Widget owns movement.
class NativeVisuals
{
public:
    NativeVisuals();
    ~NativeVisuals();
    NativeVisuals(const NativeVisuals&) = delete;
    NativeVisuals& operator=(const NativeVisuals&) = delete;
    bool Load(LawnApp* app, std::string& error);
    // Complete source objects are staged before publication. Native-art kinds
    // deliberately require no source model; an unknown binding fails closed.
    bool Ensure(std::span<const uint16_t> plantKinds, std::span<const uint16_t> projectileKinds, std::string& error);
    bool EnsurePlant(uint16_t kind, std::string& error);
    bool EnsureSourcePlantImage41(uint16_t kind,std::string& error);
    bool DrawSourcePlantImage41(Sexy::Graphics*,uint16_t kind,float x,float y,float scale,float alpha,float seconds,bool materialPreview) const;
    void PrepareSourcePlantImages41(Board*);
    void DrawSourceVisualPlantPairImages41(Sexy::Graphics*,Plant*) const;
    bool EnsureProjectile(uint16_t kind, std::string& error);
    float SourceProjectileAnimationDuration41(uint16_t kind) const;
    bool SourceProjectileRect41(const Projectile*,Sexy::Rect&) const;
    bool EnsurePortrait(uint16_t kind, std::string& error);
    bool EnsureEquipment(uint8_t factoryType,std::string& error,bool source41=false);
    bool DrawEquipment(Sexy::Graphics* graphics,Coin* coin) const;
    bool EnsureSourceCornerTip21941(std::string& error);
    bool DrawSourceCornerTip21941(Sexy::Graphics*) const;
    bool EnsureSourceTimeBomb41(std::string& error);
    bool DrawSourceTimeBomb41(Sexy::Graphics*,Zombie*) const;
    bool EnsureFertilize269(std::string& error);
    bool DrawFertilize269(Sexy::Graphics*,Coin*) const;
    bool EnsureCompanion(FusionCompanion269Family family,bool smallVariant,std::string& error);
    bool DrawCompanion(Sexy::Graphics*,Projectile*) const;
    bool GetCompanionNodePoint(const Projectile*,const char* node,float& x,float& y) const;
    bool EnsureWorldRemainderAux(NativeWorldRemainder269Family,uint8_t type,std::string& error);
    bool DrawWorldRemainderAux(Sexy::Graphics*,Projectile*) const;
    bool GetWorldRemainderNodePoint(const Projectile*,const char*,float&,float&) const;
    bool GetWorldRemainderNodeActivity(const Projectile*,const char*,bool&) const;
    bool LoonNutRootBoxes41(const Projectile*,std::vector<FusionAnimationBoxCollider303>&) const;
    bool GetSourceLittleCabbage41NodePoint(const Projectile*,const char*,float clipSeconds,float&,float&) const;
    bool EnsureBigSpike1487(std::string& error);
    bool DrawBigSpikes1487(Sexy::Graphics*,Plant*,int row) const;
    bool EnsureLaser269(std::string& error);
    bool DrawLaser937BallGO41(Sexy::Graphics*,Board*,SourceLaserBall937Key41) const;
    bool DrawLaser269(Sexy::Graphics*,Plant*,int sortingRow=-1) const;
    bool GetLaser269NodePoint(const Plant*,const char*,float&,float&) const;
    bool GetLaser269NodeActivity(const Plant*,const char*,bool&) const;
    bool GetSourceProjectileNodePoint(const Projectile*,const char*,float&,float&) const;
    bool GetSourceProjectileNodeActivity(const Projectile*,const char*,bool&) const;
    // Call at a safe frame boundary after metadata pruning, never inside Draw.
    // Full generations including dying/impact tails keep their dependencies.
    void ReleaseUnused(Board* board);
    void UpdatePrewarm(Board* board);
    bool BeginWorldFrame(Sexy::Graphics*,Board*);
    void EndWorldFrame(Board*);
    bool PlantOverlayOrder(Plant*,int&) const;
    void ConfirmPlantOverlayQueued(Plant*);
    bool DrawPlantOverlay(Sexy::Graphics*,Plant*) const;
    bool DrawPlant(Sexy::Graphics* graphics, Plant* plant) const;
    bool GetPlantSourceAxis41(const Plant*,float&,float&)const;
    bool DrawPaintingPen210_41(Sexy::Graphics*,const FrozenSourcePose314&,const std::array<float,6>&) const;
    bool CapturePlant314(Plant*,FrozenSourcePose314&,uint16_t& modelKind,bool& nativeArtwork,CapturedMatrix314& world,std::string&);
    void PinCapturedPlant314(uint16_t kind,bool pin);
    bool DrawCapturedPlant314(Sexy::Graphics*,uint16_t,const FrozenSourcePose314&,const CapturedMatrix314&) const;
    bool CapturedPlantNode314(uint16_t,const FrozenSourcePose314&,const CapturedMatrix314&,const char*,float&,float&,bool&) const;
    bool CollectCapturedPlantMasks314(Sexy::Graphics*,uint16_t,const FrozenSourcePose314&,const CapturedMatrix314&,std::vector<FusionAnimationMask>&) const;

    bool PlantRootBoxes41(const Plant*,std::vector<FusionAnimationBoxCollider303>&) const;
    bool PlantBoxById41(const Plant*,int64_t,FusionAnimationBoxCollider303&) const;
    bool GetPlantNodePoint(const Plant* plant,const char* path,float& x,float& y) const;
    bool GetPlantNodeActivity(const Plant*,const char* path,bool& active) const;
    bool GetPlantNodeTransform(const Plant* plant,const char* path,std::array<float,6>& out) const;
    bool AdvanceHypnoCattailRig993_41(Plant*,float,std::string&);
    bool QueryHypnoCattailRigSkillLocal993_41(const Plant*,float,float,float&,float&)const;
    bool DrawPumpkinBack(Sexy::Graphics* graphics, Plant* pumpkin) const;
    bool DrawProjectile(Sexy::Graphics* graphics, Projectile* projectile) const;
    bool BuildProjectilePose41(Projectile*,SourceFrozenBulletVisual41&,float&centerX,float&centerY) const;
    bool CaptureProjectileVisual41(Projectile*,SourceFrozenBulletVisual41&,float&rootX,float&rootY) const;
    bool DrawFrozenProjectileVisual41(Sexy::Graphics*,const SourceFrozenBulletVisual41&,float x,float y,float sx,float sy,float alpha,float radians=0) const;
    bool SnowBall363Box(const Projectile*,FusionAnimationBoxCollider303&) const;
    bool SourceProjectileBox41(const Projectile*,FusionAnimationBoxCollider303&) const;
    bool SourceProjectilePlantOverlap41(const Projectile*,const Plant*,bool&) const;
    bool SourceProjectileBoxOverlap41(const Projectile*,const FusionAnimationBoxCollider303&,bool&) const;
    bool SourceProjectileUniformRootScale41(const Projectile*,float&) const;
    bool SourceProjectileBoxById41(const Projectile*,int64_t,FusionAnimationBoxCollider303&) const;
    bool SourceProjectileCircle41(const Projectile*,float x,float y,float sourceRadius,bool&hit) const;
    bool DrawPortrait(Sexy::Graphics* graphics, uint16_t kind, const Sexy::Rect& bounds, int grayness, bool preserveTint = false) const;
    bool EnsureScaryPotGoldGrid220_41(std::string&);
    bool DrawScaryPotGoldGrid220_41(Sexy::Graphics*,GridItem*) const;
    bool EnsureGraveItem41(std::string&);
    bool DrawGraveItem41(Sexy::Graphics*,GridItem*) const;
    bool DrawField(Sexy::Graphics* graphics, Board* board, bool useClassicArt);
    void UpdateChooserPreview(Board* board);
    void DrawChooserPreview(Sexy::Graphics* graphics, Board* board) const;
    void ReconcileField(Board*);
    bool QueryField(const Board*,NativeFieldView277&) const;
    bool FieldCameraRange377(Board*,int& minimum,int& maximum);

private:
    struct Impl;
    std::unique_ptr<Impl> mImpl;
};

bool InitializeNativeVisuals(Board* board, std::string* error = nullptr);
// Host calls before allocation/parent effects; client calls after full body/FNS
// validation and before any mutable snapshot decode. These consume no game RNG.
bool EnsureNativeVisuals(Board* board, std::span<const uint16_t> plantKinds,
    std::span<const uint16_t> projectileKinds, std::string* error = nullptr);
bool EnsureNativePlantVisuals(Board* board, uint16_t kind, std::string* error = nullptr);
// Bounded source resources reject states whose particle system is not yet native-supported.
bool NativePlantVisualStateSupported(const Plant*,std::string* error=nullptr);
bool EnsureNativeProjectileVisuals(Board* board, uint16_t kind, std::string* error = nullptr);
bool InitializeNativeSource41ProjectileAnimation(Projectile*,uint16_t kind);
bool GetNativeSource41ProjectileRect(const Projectile*,Sexy::Rect&);
bool GetNativeSnowBall363Box(const Projectile*,FusionAnimationBoxCollider303&);
bool GetNativeSourceProjectileBox41(const Projectile*,FusionAnimationBoxCollider303&);
bool QueryNativeSourceProjectilePlantOverlap41(const Projectile*,const Plant*,bool&);
// Target corners are BOARD PIXELS; actual collider enabled/nodeActive are authoritative.
bool QueryNativeSourceProjectileBoxOverlap41(const Projectile*,const FusionAnimationBoxCollider303&,bool&);
// Runtime disable writers only; callers still query actual geometry/activity.
bool NativeSourceProjectileColliderRuntimeEnabled41(const Projectile*);
bool GetNativeSourceProjectileUniformRootScale41(const Projectile*,float&);
bool EnsureNativePortraitVisuals(Board* board, uint16_t kind, std::string* error = nullptr);
// Main resource thread, once per rendered frame, outside Draw/snapshot mutation.
// Intro/paused only: one complete resource per call, selected directed recipes only.
// Speculative failures never veto ordinary synchronous resource admission.
void UpdateNativeVisualPrewarm(Board* board);
void ReleaseUnusedNativeVisuals(Board* board);
// False delegates to the existing native Plant/SeedPacket renderer. Only the
// registered source plants are handled here; remaining native art stays native.
bool DrawNativeFusionPlant(Sexy::Graphics* graphics, Plant* plant);
bool DrawNativeFertilize269(Sexy::Graphics*,Coin*);
// Board DrawGameObjects owns this scope. Begin before constructing its native
// render list; End with a stack guard on every exit. Existing MAGNET_ITEMS can
// carry the filtered source overlay at the returned native render order.
bool BeginNativeFusionWorldFrame(Sexy::Graphics*,Board*);
void EndNativeFusionWorldFrame(Board*);
bool GetNativeFusionPlantOverlayOrder(Plant*,int& order);
// Call only after the native render item was actually appended.
void ConfirmNativeFusionPlantOverlayQueued(Plant*);
bool DrawNativeFusionPlantOverlay(Sexy::Graphics*,Plant*);
// Board coordinates from the actual current source pose, shared with Draw.
// Native world-pixel corners from the actual root Collider2D components.
bool GetNativeSourcePlantRootBoxes41(const Plant*,std::vector<FusionAnimationBoxCollider303>&);
// Exact sampled root/child component, same Board-pixel projection as root boxes.
bool GetNativeSourcePlantBoxById41(const Plant*,int64_t,FusionAnimationBoxCollider303&);
bool QueryNativeSourceLoonNutRootBoxes41(const Projectile*,std::vector<FusionAnimationBoxCollider303>&);
bool GetNativeSourcePlantNodePoint(const Plant* plant,const char* path,float& x,float& y);
bool GetNativeSourcePlantNodeActivity(const Plant*,const char* path,bool& active);
// Board=(a*x+c*y+tx,b*x+d*y+ty), input is parent-local source units.
bool GetNativeSourcePlantNodeTransform(const Plant* plant,const char* path,std::array<float,6>& out);
float GetNativeSourcePixelsPerWorldUnit();
bool AdvanceNativeSourceHypnoCattailRig993_41(Plant*,float);
bool QueryNativeSourceHypnoCattailRigSkillLocal993_41(const Plant*,float,float,float&,float&);
bool DrawNativeFusionEquipment(Sexy::Graphics* graphics,Coin* coin);
bool EnsureNativeCompanion269Visual(Board*,FusionCompanion269Family,bool smallVariant,std::string* error=nullptr);
bool DrawNativeCompanion269(Sexy::Graphics*,Projectile*);
bool GetNativeCompanion269NodePoint(const Projectile*,const char* node,float& x,float& y);
// Derived external source LightBall; Draw uses native Plant-local Graphics.
bool EnsureNativeLaser269Visuals(Board*,std::string* error=nullptr);
bool DrawNativeLaser269Visuals(Sexy::Graphics*,Plant*,int sortingRow=-1);
// Source components0=ball+two connectors,1..8=target segments. Deduplicate
// returned rows in the native render list, then Draw(...,row) once per row.
bool GetNativeLaser269VisualRow(const Plant*,unsigned component,int& sortingRow);
bool GetNativeLaser269NodePoint(const Plant*,const char*,float&,float&);
uint16_t GetNativeEmbedded269DerivedPlantModelKey(const Plant*);
bool GetNativeSourceDerivedPlant269NodePoint(const Plant*,const char*,float&,float&);
bool GetNativeSourceDerivedPlant269NodeActivity(const Plant*,const char*,bool&);
bool EnsureNativeWorldRemainder269AuxVisual(Board*,NativeWorldRemainder269Family,uint8_t type,std::string* error=nullptr);
bool DrawNativeWorldRemainder269Aux(Sexy::Graphics*,Projectile*);
bool GetNativeWorldRemainder269Source91Rect(const Projectile*,Sexy::Rect&);
bool NativeWorldRemainder269Source91Touches(const Projectile*,const Sexy::Rect&);
uint16_t GetNativeEmbedded269ProjectileModelKey(const Projectile*);
bool GetNativeSourceProjectile269NodePoint(const Projectile*,const char*,float&,float&);
bool GetNativeSourceProjectile269NodeActivity(const Projectile*,const char*,bool&);
// Called in the native back-owner pass, with graphics local to this pumpkin.
bool DrawNativeFusionPumpkinBack(Sexy::Graphics* graphics, Plant* pumpkin);
bool DrawNativeFusionProjectile(Sexy::Graphics* graphics, Projectile* projectile);
bool DrawNativeFusionPortrait(Sexy::Graphics* graphics, uint16_t kind,
    const Sexy::Rect& bounds, int grayness = 255, bool preserveTint = false);
// DrawBackdrop supplies the existing native Board transform. Night/Pool use
// genuine source art only; the proven Day10 native/source choice is retained.
// This adds no camera or world.
bool DrawNativeFusionField(Sexy::Graphics* graphics, Board* board, bool useClassicArt);
// Per-peer source-art projection of the existing native Widget camera.
int ProjectNativeFusionFieldCamera377(Board*,int canonicalX);
// Main-thread presentation staging; one source model per Board update.
void UpdateNativeFusionChooserPreview377(Board*);
// Board-local coordinates, after backdrop and before actors/UI. No loads here.
void DrawNativeFusionChooserPreview377(Sexy::Graphics*,Board*);
void ReconcileNativeFusionField277(Board*);
bool QueryNativeFusionField277(const Board*,NativeFieldView277&);
}

#endif
