#pragma once
#include <cstdint>
#include <vector>
class Board;
class LawnApp;
class Plant;
class Zombie;
namespace LawnFusion
{
// Root supplies this from the monotonic host-local NativeContext lifetime.
// It is not a network epoch, simulation clock, save field or source variable.
uint64_t GetNativeContextLifetimeSerial41(const Board*);
// Source Plant.getActive4D63B0. In ordinary worlds get_workSpeed4D7C00 is1;
// attackSpeedAdder is a different field and must not stop non-attack work.
bool NativeSourcePlantActiveOrdinary41(const Plant*);
// Callback-scoped identities, never pointers retained across native callbacks.
struct NativePlant41Key
{
    LawnApp* app=nullptr;
    Board* board=nullptr;
    uint32_t fullUid=0,instanceToken=0,epoch=0;
    uint64_t lifetimeSerial=0;
    uint16_t kind=0;
};
struct NativePlant41Facts
{
    uint32_t fullUid=0,instanceToken=0;
    uint16_t kind=0;
    int row=0,column=0,health=0,maxHealth=0,team=0;
    int nativeOriginX=0,nativeOriginY=0; // Authoritative native GameObject origin.
    bool dead=false,rootBoardPointAvailable=false;
    float rootBoardX=0,rootBoardY=0; // Current model projection in Board pixels, NOT Unity Transform.position.
};
bool TryBindNativePlant41(const Plant*,NativePlant41Key&);
bool TryReadNativePlant41(const NativePlant41Key&,NativePlant41Facts&);
bool CaptureNativeSourcePlantListOrder41(Board*,std::vector<NativePlant41Key>&,bool listedOnly=true);
void RemoveNativeSourcePlantListOrder41(Plant*);
bool CaptureNativeSourcePlantGridCellOrder41(Board*,int column,int row,std::vector<NativePlant41Key>&);
// Actual Lawnf.Get3x3Plants882E50: column outer, row inner, cell Values order.
bool CaptureNativeSource3x3PlantOrder41(Board*,int column,int row,std::vector<NativePlant41Key>&);
void NativeSourcePlantGridMoved41(Plant*,int originalColumn,int originalRow);
// Source Team is int32 Player0/AI1; owner/packet IDs have no role here.
// Current normal Adventure supports friendly plants. AI-team mutation is held.
bool TrySetNativePlantTeam41(const NativePlant41Key&,int sourceTeam);
bool TryReadNativeZombieTeam41(const Zombie*,int& sourceTeam);

// Constructor-core is a real pre-PlantInitialize write phase, not a full
// actor/default-container capability certificate.
struct NativePlant41CtorCoreResult
{
    bool nativeVitals=false,nativeAnimation=false,canonicalDamageDefaults=false;
    bool fullSourceConstructor=false; // Ref/remaining scalar bindings still explicit.
};
struct NativePlant41InitialFields
{
    bool setCell=false,setVitals=false;
    int row=0,column=0,health=0,maxHealth=0;
};
// Only Board::NewPlant can create this stack permit, after typed attachment
// and BEFORE PlantInitialize/source DataAsset application/public birth hooks.
// Runtime gameplay handlers and test fixtures cannot mint an HP-write permit.
class NativePlant41ConstructionPermit
{
    friend class ::Board;
    NativePlant41ConstructionPermit(Board*,uint32_t allocatedFullUid);
    NativePlant41Key mKey;
public:
    NativePlant41ConstructionPermit(const NativePlant41ConstructionPermit&)=delete;
    NativePlant41ConstructionPermit& operator=(const NativePlant41ConstructionPermit&)=delete;
    bool Apply(const NativePlant41InitialFields&) const;
    bool ApplySourceBaseCore41(NativePlant41CtorCoreResult&) const;
    bool AppliesToSourceKind41(uint16_t) const;
};
// Source Plant.FixedUpdate mechanical subphase only; Root invokes once from
// the existing native100Hz Plant update. Existing source admission intersects
// generated, body-pinned FixedUpdate base-phase certificates; unknown overrides
// remain held. This does not implement the rest of a subclass FixedUpdate.
// Returns true only when the damage callback retired/replaced the actor.
bool ApplyNativeSource41BaseFixedBlood41(Plant*);
}
