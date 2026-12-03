#pragma once
#include "FusionSourceVector219_41Rules.h"
class Board;class Plant;class Zombie;class LawnApp;
namespace LawnFusion {
bool IsNativeSourceVector219_41(const Plant*);
bool InitializeNativeSourceVector219_41(Plant*);
bool UpdateNativeSourceVector219_41(Plant*);
bool CanAimNativeSourceVector219_41(const Plant*);
bool AimNativeSourceVector219_41(Plant*,int column,int row);
void RemoveNativeSourceVector219_41(Plant*);
void StepNativeSourceVector219_41(Board*);
// Actual scene/loader receiver, preserving authored jump/turn/road and links.
SourceCorner219Ref41 CreateNativeSourceCorner219_41(Board*,int column,int row,bool jump=false,bool turn=false,int road=0);
bool SetNativeSourceCorner219Next41(Board*,SourceCorner219Ref41,SourceCorner219Ref41);
bool NativeSourceCorner219Moving41(const Zombie*);
class NativeSourceCorner219MoveScope41 {
 Zombie*z=nullptr;Board*board=nullptr;LawnApp*app=nullptr;uint64_t lifetime=0;uint32_t epoch=0,uid=0,token=0;float x=0,y=0,pixelX=0;bool active=false;
public: explicit NativeSourceCorner219MoveScope41(Zombie*);~NativeSourceCorner219MoveScope41();
};
}
