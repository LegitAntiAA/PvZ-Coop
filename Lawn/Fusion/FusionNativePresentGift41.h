#pragma once
#include <cstdint>
#include <vector>
class Board;
class Plant;
namespace LawnFusion {
struct SourceAttackTimelinePose41;
enum class NativeSourcePresent41Result : uint8_t { Unavailable, SourceNull, Plant };
bool IsNativeSourcePresentGift41(const Plant*);
bool InitializeNativeSourcePresentGift41(Plant*);
bool StartNativeSourcePresentGift41(Plant*);
bool UpdateNativeSourcePresentGift41(Plant*);
bool GetNativeSourcePresentGiftPose41(const Plant*,SourceAttackTimelinePose41&);
// Actual Present fields. They may be written between SetPlant and Unity Start.
bool SetNativeSourcePresent256Fields41(Plant*,bool buff,int32_t minCost,bool ulti);
// AnimEvent: FX11, virtual Die(0), then RandomPlant. The returned null is a
// genuine source outcome; an unavailable receiver is never a replacement card.
NativeSourcePresent41Result OpenNativeSourcePresent256_41(Plant*,Plant*& result);
// Actual SuperRandomPlant(free), available to real source callers separately
// from ordinary Board.isEveStarted=false. Happy/PvP worlds are outside this API.
NativeSourcePresent41Result SuperRandomNativeSourcePresent256_41(Plant*,bool free,Plant*& result);
bool CanOpenNativeSourcePresent256At41(Board*,int column,int row,const Plant* retiring=nullptr);
bool GetNativeSourcePresentPlantTypes41(Board*,std::vector<uint16_t>&);
bool GetNativeSourcePresentPlants41(const Plant*,std::vector<uint16_t>&);
bool CaptureNativeSourceAllPlantTypes41(Board*,std::vector<uint16_t>&);
bool CaptureNativeSourceRandomPlantPool41(Board*,std::vector<uint16_t>&);
// Source static LuckyBlover.lucky survives Board destruction. A client reads
// its adopted board witness; only the authoritative source callbacks write it.
bool GetNativeSourceLuckyBlover229_41(Board*);
}
