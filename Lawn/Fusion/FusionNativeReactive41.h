#pragma once
#include "FusionSourceReactive41Rules.h"
#include <cstdint>
class Plant;class Board;class Zombie;class GridItem;
namespace LawnFusion {
void StepNativeSourceLichenYield41(Plant*);
bool IsNativeSourceSquashDrone41(const Plant*);
bool InitializeNativeSourceSquashDrone41(Plant*);
bool UpdateNativeSourceSquashDrone41(Plant*);
struct NativePlantData;struct SourceAttackTimelinePose41;
bool FeedNativeSourceDoomSea1303_41(Plant*);
bool GetNativeSourceDoomSea1303Pose41(const Plant*,SourceAttackTimelinePose41&);
struct SourceAttackTimelinePose41;
bool GetNativeSourceJalaStar1198Pose41(const Plant*,SourceAttackTimelinePose41&);
bool IsNativeSourceUltimateIceDoom41(const Plant*);
bool CanSelectNativeSourceUltimateIceDoom41(const Plant*);
bool CommitNativeSourceUltimateIceDoomTarget41(Plant*,int boardX,int boardY);
bool CanFeedNativeSourceUltimateIceDoom41(const Plant*,uint16_t incoming);
bool FeedNativeSourceUltimateIceDoom41(Plant*,uint16_t incoming);
bool IsNativeSourceJalaPuff41(const Plant*);
bool CanSelectNativeSourceJalaPuff41(const Plant*);
bool CommitNativeSourceJalaPuffTarget41(Plant*,int boardX,int boardY);
bool TryNativeSourceJalaPuffRescue41(Plant*);
void CaptureNativeSourceJalaPuffReferences41(const Plant*,NativePlantData&);
void NativeSourceUltimateIce2Damage41(Zombie*,int sourceReport,int64_t resolvedDamage);
void CaptureNativeSourceUltimateIceTarget41(const Plant*,NativePlantData&);
void InitializeNativeSourceCrater41(GridItem*,float x,float y);
bool SetNativeSourceCraterEmbered41(Board*,int column,int row,bool value=true);
void UpdateNativeSourceCrater41(GridItem*);
bool CanApplyNativeSourcePotatoArea41(Board*,float x,float y,int row,int raw,int report,float sourceRadius=1.f,int sourceRowRange=0);
using NativeSourcePotatoCallback41=void(*)(Zombie*);
struct NativePoisonRecipient41;
using NativeSourcePotatoAllocatedCallback41=void(*)(const NativePoisonRecipient41&);
bool ApplyNativeSourcePotatoArea41(Board*,float x,float y,int row,int raw,int report,NativeSourcePotatoCallback41 callback=nullptr,float sourceRadius=1.f,NativeSourcePotatoAllocatedCallback41 allocatedCallback=nullptr,int sourceRowRange=0);
void NativeSourceUltimateJalapenoZombieDeath41(Zombie*);
void RemoveNativeSourceBloverMine1426_41(Plant*);
void DispatchNativeSourcePlantDeath19_41(Plant*);
// Only the common native HP-death paths, before Die; true consumes handling.
// Rescue callbacks can retire actors/replace Board, so callers must rebind.
bool TryNativeSourceUltimateJalapenoRescue41(Plant*);
bool IsNativeReactive41(const Plant*);
void NativeReactive41Removing(Plant*,int sourceReason);
// Root binds the one real Board+180 canonical field, not the old raw U8.
bool SetNativeSourceIceDoomFreeze41(Board*,float seconds);
void StepNativeSourceIceDoomFreeze41(Board*);
bool InitializeNativeReactive41(Plant*);
bool UpdateNativeReactive41(Plant*);
bool InitializeNativeReactiveBlast41(Plant*);
bool ApplyNativeReactiveBlast41(Plant*);
bool TryActivateNativeSourceBombSkill41(Plant*);
bool TryActivateNativeSourceGoldIce41(Plant*);
void UpdateNativeSourceSuperHypnoTransform41(Zombie*);
struct SourceDelayedAction41;
struct SourceAttackTimelinePose41;
void ResumeNativeSourceDeathMine983Rise41(Board*,const SourceDelayedAction41&);
bool CrashedNativeSourceDeathMine983_41(Plant*);
bool CrashedNativeSourceIceMine1401_41(Plant*);
bool GetNativeSourceIceMine1401Pose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceDeathMine983Removing41(Plant*,int reason);
bool GetNativeSourceDeathMine983Pose41(const Plant*,SourceAttackTimelinePose41&,bool flash);
void ResumeNativeSourcePeaMine1007Rise41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourcePotatoMineRise41(Board*,const SourceDelayedAction41&);
void ResumeNativeSourcePotatoSquashBody1353_41(Board*,const SourceDelayedAction41&);
bool GetNativeSourcePotatoSquashBody1353Pose41(const Plant*,SourceAttackTimelinePose41&);
bool CrashedNativeSourcePotathisom41(Plant*);
bool NativeSourcePotathisomInvincible41(const Plant*);
bool GetNativeSourcePotathisomPose41(const Plant*,SourceAttackTimelinePose41&,bool flash);
bool CrashedNativeSourcePeaMine1007_41(Plant*);
bool NativeSourcePeaMine1007Invincible41(const Plant*);
void NativeSourcePeaMine1007Removing41(Plant*,int reason);
bool GetNativeSourcePeaMine1007Pose41(const Plant*,SourceAttackTimelinePose41&,bool secondary);
bool CrashedNativeSourceSeaMine41(Plant*);
void ResetNativeSourceGraveRoot41(Plant*);
bool ActivateNativeSourceDoomFume1043_41(Plant*);
bool GetNativeSourceDoomFume1043Pose41(const Plant*,SourceAttackTimelinePose41&);
bool GetNativeSourceCoffee211Pose41(const Plant*,SourceAttackTimelinePose41&);
bool GetNativeSourcePresentZombie250Pose41(const Plant*,SourceAttackTimelinePose41&);
bool GetNativeSourceGravePose41(const Plant*,SourceAttackTimelinePose41&);
void NativeSourceGraveRemoving41(Plant*,int reason);
bool TryCrashedNativeSourceInstantBomb41(Plant*); // Root: after crush protection, before setting generic latch.
bool GetNativeReactive41VisualPose(const Plant*,const char*&,float&);
// Source CreateFreeze488C50 ordinary-world branch, with source duration and
// source null damage maker/report(-1). No caller plant is required or retired.
bool CanApplyNativeSourceGlobalFreeze41(Board*,int ticks);
bool CanApplyNativeSourceGlobalFreeze41(Board*,float x,float y,int ticks);
bool ApplyNativeSourceGlobalFreeze41(Board*,float x,float y,int ticks);
bool ChargeNativeLichen41(Plant*); // Actual WaterLichen.Charge (+1).
void InfluenceNativeLichen41ByIce(Plant*); // Actual Ice-shroom/Bigsnow override (+15).
}
