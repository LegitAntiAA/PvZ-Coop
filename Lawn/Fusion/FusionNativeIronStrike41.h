#pragma once
#include <cstdint>
#include <memory>
#include <vector>
class Plant;class Coin;class Zombie;
namespace LawnFusion {
struct NativePlant41Key;struct SourceIronVector41;
bool NativeSourceIronStrikeTarget41(Zombie*);
bool NativeSourceIronStrikeCenter41(Zombie*,SourceIronVector41&);
struct NativeSourceIronBatch41;
struct NativeSourceIronItem41 {uint16_t id=0;uint32_t token=0;float sourceZ=0;};
bool CollectNativeSourceMagnetSquashIron1494_41(Plant*,std::vector<NativeSourceIronItem41>&);
bool LaunchNativeSourceMagnetSquashIron1494_41(const NativePlant41Key&,int raw,const std::vector<NativeSourceIronItem41>&);
bool UpdateNativeSourceIronStrike41(Coin*);
float NativeSourceIronStrike41Alpha(const Coin*);
void RemoveNativeSourceIronStrikeCoin41(Coin*);
Coin* DropNativeSourceNutArmorBucket41(Zombie*);
}
