#ifndef LAWN_FUSION_NATIVE_EFFECTS269_H
#define LAWN_FUSION_NATIVE_EFFECTS269_H
#include "../../ConstEnums.h"
#include "FusionNativeDoom269.h"
#include "FusionSourceField41.h"
#include "FusionSourceActorParticles41.h"
#include "FusionSourceLobberEffects41.h"
#include <span>
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
class Projectile;class Board;class LawnApp;class Zombie;class TodParticleSystem;class TodParticleDefinition;
namespace Sexy {class Graphics;}
namespace LawnNet { struct NetFusionLimbEvent276; }
namespace LawnFusion
{
// Fixed source41 Ordinary7 presentation scope. Cache identity is separate
// from the ORIGINAL source ParticleType passed to the strict package loader.
struct NativeOrdinary7Effect41Binding
{uint16_t sourceKind,resourceKind;int particleEffect;const char* effect;const char* effectSha256;bool reuseExisting;};
inline constexpr NativeOrdinary7Effect41Binding kNativeOrdinary7Effects41[] = {
    {0,7300,PARTICLE_FUSION_SOURCE41_ORDINARY0,"0/effect.json","295bca3ae123bf60f06f82d9f046c9f63341c60c377c423f09185872c59de034",false},
    {18,7318,PARTICLE_FUSION_SOURCE41_ORDINARY18,"18/effect.json","eb20ec8d2a3b40dff6cf816b5f4a460eaf4455d2d5a031e59ae45ca42307ab10",false},
    {44,44,PARTICLE_FUSION_SOURCE44,"source41/44/effect.json","d2ecd8bdf7761d7d472d186fad93b97fdb0f9b88c9264419178d325193d5c232",true},
    {46,7346,PARTICLE_FUSION_SOURCE41_ORDINARY46,"46/effect.json","a91b82fc78a9466fd094ad1379669ee3a1e166019ee4ea40d7ebd62b25ad63d7",false},
    {111,7411,PARTICLE_FUSION_SOURCE41_ORDINARY111,"111/effect.json","3c269e4c5e8438c650950fff676b9ff2c720fdd59e048abbf74210d81001bf4d",false},
    {123,7423,PARTICLE_FUSION_SOURCE41_ORDINARY123,"123/effect.json","86e31423fbf9dcd25536568ce657c1dfcfbbd0c0d493d15c729da6a1e0b12af7",false},
    {124,7424,PARTICLE_FUSION_SOURCE41_ORDINARY124,"124/effect.json","89e698bf1a2d058473d9a0b1083495b9ae863e9f3f299dfead13817e39c1c783",false},
};
inline constexpr const NativeOrdinary7Effect41Binding* FindNativeOrdinary7Effect41(uint16_t sourceKind)
{for(const auto& row:kNativeOrdinary7Effects41)if(row.sourceKind==sourceKind)return &row;return nullptr;}
inline constexpr const NativeOrdinary7Effect41Binding* FindNativeOrdinary7EffectResource41(uint16_t resourceKind)
{for(const auto& row:kNativeOrdinary7Effects41)if(row.resourceKind==resourceKind)return &row;return nullptr;}
inline constexpr bool TryGetNativeOrdinary7EffectReceiver41(int effect,uint16_t& resourceKind)
{for(const auto& row:kNativeOrdinary7Effects41)if(row.particleEffect==effect){resourceKind=row.resourceKind;return true;}return false;}
inline constexpr bool TryGetNativeOrdinary7PlantEffect41(uint16_t kind,uint16_t& sourceKind)
{switch(kind){case 1209:sourceKind=44;return true;case 1211:case 1490:sourceKind=18;return true;case 1280:sourceKind=111;return true;case 1314:sourceKind=123;return true;case 1315:sourceKind=124;return true;case 1489:sourceKind=46;return true;default:return false;}}
inline constexpr bool TryGetNativeOrdinary7ProjectileEffect41(uint16_t kind,uint16_t& sourceKind,bool& emitted)
{switch(kind){case 117:case 121:emitted=false;sourceKind=0;return true;case 118:sourceKind=44;break;case 122:case 259:sourceKind=18;break;case 156:sourceKind=111;break;case 172:sourceKind=123;break;case 173:sourceKind=124;break;case 258:sourceKind=46;break;default:return false;}emitted=true;return true;}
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
    bool EnsureOrdinary7Effect41(Board*,uint16_t sourceKind,std::string& error);
    bool EnsureLobberEffect41(Board*,uint16_t sourceKind,std::string& error);
    NativeWorldParticle269Definition* WorldActorDefinition41(Board*,uint16_t,const std::string&,std::string&);
    NativeWorldParticle269Definition* WorldFieldDefinition41(Board*,uint16_t,const std::string&,std::string&);
    void ReconcileField41(Board*,uint16_t,std::span<const NativeField41ParticleAnchor>,int order);
    bool EnsureMiasma41(Board*,std::string& error,bool sniper=false);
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
void ReconcileNativeField41Particles(Board*,uint16_t,std::span<const NativeField41ParticleAnchor>,int order);
NativeWorldParticle269Definition* EnsureNativeActor41ParticleResource(Board*,uint16_t,const std::string&,std::string&);
NativeWorldParticle269Definition* EnsureNativeField41ParticleResource(Board*,uint16_t,const std::string&,std::string&);
void ReconcileNativeField277Particle(Board*,uint16_t scene,bool enabled,float x,float y,int order);
bool QueryNativeField277Particle(const Board*,uint16_t& resource,uint32_t& system,float& x,float& y);
// Explicit reliable-event mapping; dynamic cache resource IDs never enter the
// native stock array or the network presentation event.
void DrawNativeSourceEffectOverlay366(TodParticleSystem*,Sexy::Graphics*);
int NativeSourceEffectParticle269(uint16_t sourceKind);
bool NativeSourceEffectKind269(int particleEffect,uint16_t& sourceKind);
TodParticleSystem* SpawnNativeSourceEffect269(Board*,uint16_t sourceKind,float x,float y,int order,bool broadcast);
bool EnsureNativeSourceEffect269(Board*,uint16_t sourceKind,std::string* error=nullptr);
// Source4.1 NPC scope; death11/54 use distinct caches/wire, legacy11/54 unchanged.
bool EnsureNativeNpc41Effect(Board*,uint16_t sourceKind,std::string* error=nullptr);
TodParticleSystem* SpawnNativeNpc41Effect(Board*,uint16_t sourceKind,float x,float y,int order,bool broadcast);
// The scope is fixed by these APIs; unknown source kinds/plants/projectiles
// fail closed and cannot alias a legacy source-effect cache entry.
bool EnsureNativeLobberEffect41(Board*,uint16_t sourceKind,std::string* error=nullptr);
bool EnsureNativeLobberProjectileEffects41(Board*,uint16_t projectileKind,std::string* error=nullptr);
TodParticleSystem* SpawnNativeLobberEffect41(Board*,uint16_t sourceKind,float x,float y,int order,bool broadcast);
bool EnsureNativeOrdinary7Effect41(Board*,uint16_t sourceKind,std::string* error=nullptr);
bool EnsureNativeOrdinary7PlantEffects41(Board*,uint16_t plantKind,std::string* error=nullptr);
bool EnsureNativeOrdinary7ProjectileEffects41(Board*,uint16_t projectileKind,std::string* error=nullptr);
TodParticleSystem* SpawnNativeOrdinary7Effect41(Board*,uint16_t sourceKind,float x,float y,int order,bool broadcast);

// Actual native system creation succeeds before any source birth points publish.
bool CreateNativeIceDoom269Cloud(Plant*,float x,float y,std::array<NativeDoom269Point,8>&);
}
#endif
