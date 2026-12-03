#ifndef LAWN_FUSION_NATIVE_PRODUCER_H
#define LAWN_FUSION_NATIVE_PRODUCER_H

#include "FusionProducerRules.h"
class Plant;class Board;class Coin;class Projectile;class Zombie;
namespace LawnFusion
{
// Source CoinSun.Start consults collectors only for MoveType0. MoveType2
// immediately becomes0 without that scan; this is a birth call frame, no clock.
class NativeSourceSunBirth41Scope {
 uint8_t previous=0;
public:
 explicit NativeSourceSunBirth41Scope(uint8_t actualMoveType);
 ~NativeSourceSunBirth41Scope();
 NativeSourceSunBirth41Scope(const NativeSourceSunBirth41Scope&)=delete;
 NativeSourceSunBirth41Scope&operator=(const NativeSourceSunBirth41Scope&)=delete;
};
bool IsNativeProducer(const Plant* plant);
SourceProducer41State* EditNativeSourceProducer41(Plant*);
const SourceProducer41State* GetNativeSourceProducer41(const Plant*);
bool NativeSourceProducer41WorldSupported(const Board*);
bool InitializeNativeSourceProducer41(Plant*);
bool UpdateNativeSourceProducer41(Plant*);
bool StartNativeSourceSunRepair41(Plant*);
bool AddNativeSourceFireFly41(Zombie*,int count);
void NativeSourceFireFly41TakingDamage(Zombie*);
void NativeSourceFireFly41Dying(Zombie*);
void NativeSourceProducer41PlantRemoving(Plant*,int sourceReason);
bool ApplyNativeSourceProducerCallback41(Plant*);
bool BindNativeSourceProducerSun41(Coin*,Plant*);
void NativeSourceProducerSunBorn41(Coin*);
bool UpdateNativeSourceProducerSun41(Coin*);
bool DispatchNativeSourceProducerSun41(Coin*,int actualValue);
Projectile* SpawnNativeSourceUltimateSun41(Plant*,int actualDamage);
bool UpdateNativeSourceProducerProjectile41(Projectile*);
bool ApplyNativeSourceProducerProjectile41(Projectile*,Zombie*);
bool TryActivateNativeSourceProducer41(Plant*);
bool ChargeNativeSourceProducer41(Plant*,int actualValue);
void InitializeNativeProducer(Plant* plant);
// A bound producer is always handled, including clients and blocked gates.
bool UpdateNativeProducer(Plant* plant);
// Shared native Coin callback. All coins use the actor's current cell; a full
// native array rejects the entire batch before allocating any coin.
bool EmitNativeSunBatch(Plant* plant, int count, bool sound);
bool EmitNativeSourceSun(Plant* plant, uint16_t sourceItem, bool sound = true);
Coin* CreateNativeSourceSunItemAt41(Board*,uint16_t sourceItem,float x,float y,uint8_t actualMoveType=0,bool sourceFreeSet41=false);
void NativeProducerHealthChanged(Plant* plant);
// Called by the first actual Plant.Die before mDead is set, not ghost cleanup.
void NativeProducerDying(Plant* plant);
}

#endif
