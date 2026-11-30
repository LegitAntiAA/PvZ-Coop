#ifndef LAWN_FUSION_EQUIPMENT_RULES_H
#define LAWN_FUSION_EQUIPMENT_RULES_H
#include "FusionAttributeClock41Rules.h"
#include <cstddef>
#include <cstdint>
#include <vector>
namespace LawnFusion
{
enum class FusionEquipmentType : uint8_t
{Bucket,Helmet,Jackbox,Pickaxe,Machine,SuperMachine,Jumper,Ladder,IronHead,RedIronHead,Door,PortalHeart,None=255};
enum class FusionEquipmentFamily : uint8_t {Capture,Pumpkin,Defender,Producer};
struct FusionEquipmentProfile
{
    uint16_t kind;FusionEquipmentFamily family;
    int maximumHealth,attackDamage,sunCost,rechargeTicks;
    float initialAttributeSeconds,attributeSeconds;
};
struct FusionMagnetCaptureProfile
{float radius=4,cooldownSeconds=15,initialSeconds=15;int rowRange=2;bool wholeWorld=false,waterOnly=false,dropHeldOnDeath=true,lightBurst=false;};
struct FusionBucketReceiverEffect
{uint16_t replacementKind=65535;int recoverHealth=0,sunValue=0;};
enum class FusionEquipmentCaptureCommit : uint8_t {Helmet,Door,Ladder,Jackbox,Pogo,Pickaxe,IronHead,MachineObject};
struct FusionEquipmentCapturePlan
{FusionEquipmentType type=FusionEquipmentType::None;FusionEquipmentCaptureCommit commit=FusionEquipmentCaptureCommit::Helmet;bool preserveReturnedBucket=false;};
// Ephemeral query facts: source uses its current mutable PlantTag, legacy
// callers retain their original immutable membership table and constructors.
struct FusionMagnetGraphNode {uint16_t kind;int column,row;bool live=true;bool sourceMemberBound=false,sourceMember=false;};
// Source Magnetshroom family, distinct from the SunMagnet Producer/Portal11 path.
inline bool SourceMagnetCapture41Kind(uint16_t k){return k==25||k==1100||k==1101||k==1102||k==1166;}
inline bool SourceSunMagnet41ClockValid(const SourceAttributeClock41& c)
{return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=30&&c.last>=0&&c.last<=30&&c.maximum==-1&&!c.completionPending&&!c.revision;}
inline bool SourceMagnetCapture41ClockValid(const SourceAttributeClock41& c){return c.ready&&SourceAttributeClock41Valid(c)&&c.remaining>=0&&c.remaining<=15&&c.last>=0&&c.last<=15&&c.maximum==-1&&!c.completionPending&&!c.revision;}
inline bool SourceMagnetPumpkin41Kind(uint16_t k){return k==1092||k==1097||k==1098||k==1099||k==1169;}
inline bool SourceMagnetPumpkin41Metal(int first,int second,int k){
 if(first==2||first==4||first==7||first==8||second==1||second==3||second==6)return true;
 switch(k){case 14:case 16:case 18:case 38:case 39:case 40:case 108:case 200:case 201:case 210:case 219:case 221:case 222:case 237:case 310:case 311:case 312:case 313:case 314:case 321:case 322:case 323:return true;default:return false;}
}
bool FusionEquipmentTypeValid(int type);
const FusionEquipmentProfile* FindFusionEquipmentProfile(uint16_t kind);
std::size_t FusionEquipmentProfileCount();
const FusionEquipmentProfile* FusionEquipmentProfileAt(std::size_t index);
// Source light0 changes radius/CD, retaining the previous rowRange.
bool TryGetFusionMagnetCaptureProfile(uint16_t kind,int light,bool seaGrown,int previousRowRange,FusionMagnetCaptureProfile& out);
bool FusionEquipmentMagnetMember(uint16_t kind);
bool FusionEquipmentGraphAdjacent(int columnA,int rowA,int columnB,int rowB);
bool TryGetFusionMagnetComponentSizes(const FusionMagnetGraphNode* nodes,std::size_t count,std::vector<uint32_t>& sizes);
// Slots0/1/2 are first/second/unique armor. Controller retains source search order.
bool TryGetFusionEquipmentArmorCapture(int sourceSlot,int sourceType,FusionEquipmentCapturePlan& out);
bool TryGetFusionEquipmentPrefabIndex(int type,int& index);
bool FusionMagnetPumpkinMetalTarget(int firstArmor,int secondArmor,int uniqueArmor,int sourceZombieKind);
// IMUL -> float32 -> MULSS speed -> CVTTSS2SI -> integer Water*2.
bool TryGetFusionMagnetPumpkinDamage(int baseDamage,int magnetCount,float sourceSpeed,bool water,int& damage);
// Source Plant.UseItem46A080: Bucket0 maps Pea0->1020 and WallNut3->1029.
// A replacement is a fresh SetPlant(Default), not a fusion or health recovery.
// Rejection leaves out unchanged; existing receiver item types remain distinct.
bool TryGetFusionBucketReceiverEffect(uint16_t kind,int type,int health,int maximum,FusionBucketReceiverEffect& out,bool source41=false);
bool TryGetFusionBucketDeathRecovery(int type,int superMachineCount,int machineCount,uint16_t& receiverKind,int& amount);
bool TryGetFusionBucketLifetime(float seconds,bool disappear,bool tutor,bool cursorHeld,bool alreadyFlashing,bool& startFlash,bool& expire);
// RNG belongs to the caller; supplied draw is Random.Range(0,10).
bool TryGetFusionSunMagnetWeightedItem(int draw,int& itemKind,FusionEquipmentType& type);
bool TryGetFusionSourceSunMagnetItem41(int draw,FusionEquipmentType& type);
bool TryGetFusionSunMagnetPeriodicSeconds(int integerJitter,float& seconds);
constexpr float kFusionEquipmentPullSeconds=.3f;
constexpr float kFusionSunMagnetInitialAttributeSeconds=10;
constexpr float kFusionSunMagnetAttributeSeconds=30;
constexpr float kFusionSunMagnetCallbackSeconds=.5f;
constexpr float kFusionSunMagnetPeriodicInitialMinimum=4;
constexpr float kFusionSunMagnetPeriodicInitialMaximum=7;
}
#endif
