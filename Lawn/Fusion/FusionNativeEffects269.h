#ifndef LAWN_FUSION_NATIVE_EFFECTS269_H
#define LAWN_FUSION_NATIVE_EFFECTS269_H
#include "FusionNativeDoom269.h"
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
class Projectile;class Board;class LawnApp;class Zombie;class TodParticleSystem;class TodParticleDefinition;
namespace Sexy {class Graphics;}
namespace LawnNet { struct NetFusionLimbEvent276; }
namespace LawnFusion
{
class NativeWorldParticle269Definition;
// Resource cache only. Native TodParticleSystem owns emitters, particles and clocks.
class NativeSourceEffects269
{
public:
    explicit NativeSourceEffects269(LawnApp*);
    ~NativeSourceEffects269();
    NativeSourceEffects269(const NativeSourceEffects269&)=delete;
    NativeSourceEffects269& operator=(const NativeSourceEffects269&)=delete;
    bool Ensure(Board*,uint16_t sourceKind,std::string& error);
    TodParticleSystem* Create(Board*,uint16_t sourceKind,float x,float y,int order,bool emission=true);
    NativeWorldParticle269Definition* WorldDefinition(Board*,uint16_t,const std::string& path,std::string& error);
    bool EnsureMiasma41(Board*,std::string& error);
    void ReconcileMiasma41(Board*);
    void RetireMiasma41(Projectile*);
    bool EnsureEmbedded(Board*,uint16_t,const std::string& modelPath,std::string& error);
    bool EnsureEmbeddedProjectile(Board*,uint16_t,const std::string& modelPath,std::string& error);
    bool EnsureEmbeddedZombie(Board*,uint16_t,const std::string& modelPath,std::string& error);
    bool EnsureField277(Board*,uint16_t scene,const std::string& model,std::vector<int64_t>& proof,std::string& error);
    void ReconcileField277(Board*,uint16_t scene,bool enabled,float x,float y,int order);
    bool QueryField277(const Board*,uint16_t& resource,uint32_t& system,float& x,float& y) const;
    bool PlayZombieLimbEvent(Board*,const LawnNet::NetFusionLimbEvent276&,bool& newEvent);
    void CapturePlant314(Board*,uint32_t oldPlantUID,uint32_t ownerUID,uint32_t captureToken,uint16_t kind);
    void ReleaseCapturedPlant314(uint32_t ownerUID,uint32_t captureToken);
    void UpdateEmbedded(Board*);
    void DrawSpriteOverlay366(Board*,TodParticleSystem*,Sexy::Graphics*) const;
    bool SetZombieEmission(Zombie*,const char*,bool);
    bool BirthPoints(Board*,uint16_t sourceKind,float x,float y,std::array<NativeDoom269Point,8>&) const;
private:
    bool EnsureSpriteOverlay75(Board*,std::string&);
    struct Impl;std::unique_ptr<Impl> mImpl;
};
// Root owns NativeContext unique_ptr and mode/receiver admission. Both validated
// host and reliable cosmetic receiver may create this resource cache.
NativeSourceEffects269* GetNativeSourceEffects269(Board*,bool create=false);
// Presentation only: invoked by actual native loss callbacks, never hydration.
// Host/offline builds an authoritative birth DTO; clients only use the receiver.
bool PlayNativeSourceZombieLimb276(Zombie*,bool head);
// Exact source AnimLoseActive callback, including Iron-head loss that does not
// change the base native HasHead flag. Caller owns gameplay/status changes.
bool EmitNativeSourceZombiePart313(Zombie*,uint8_t sourcePart);
// Source First/SecondArmorFall, synchronous before destructive retirement.
// False refuses resource admission; acknowledged cosmetic capacity drops do not retry.
bool PlayNativeSourceZombieArmor284(Zombie*,bool firstArmor);
// True acknowledges a valid event, including duplicate/cosmetic capacity drop.
// Full canonical seen-set survives owner deletion and resets with Board/epoch.
bool PlayNativeSourceZombieLimbEvent276(Board*,const LawnNet::NetFusionLimbEvent276&);
bool EnsureNativeField277Resources(Board*,uint16_t scene,const std::string& model,std::vector<int64_t>& proof,std::string& error);
void ReconcileNativeField277Particle(Board*,uint16_t scene,bool enabled,float x,float y,int order);
bool QueryNativeField277Particle(const Board*,uint16_t& resource,uint32_t& system,float& x,float& y);
// Explicit reliable-event mapping; dynamic cache resource IDs never enter the
// native stock array or the network presentation event.
void DrawNativeSourceEffectOverlay366(TodParticleSystem*,Sexy::Graphics*);
int NativeSourceEffectParticle269(uint16_t sourceKind);
bool NativeSourceEffectKind269(int particleEffect,uint16_t& sourceKind);
TodParticleSystem* SpawnNativeSourceEffect269(Board*,uint16_t sourceKind,float x,float y,int order,bool broadcast);
bool EnsureNativeSourceEffect269(Board*,uint16_t sourceKind,std::string* error=nullptr);
// Actual native system creation succeeds before any source birth points publish.
bool CreateNativeIceDoom269Cloud(Plant*,float x,float y,std::array<NativeDoom269Point,8>&);
}
#endif
