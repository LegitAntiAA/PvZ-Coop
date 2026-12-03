#pragma once
#include "FusionSourcePumpinerChest41Rules.h"
class Plant;class Board;class Coin;
namespace Sexy {class Graphics;}
namespace LawnFusion {
struct FusionCommand;struct SourceAttackTimelinePose41;
bool InitializeNativeSourcePumpinerChest41(Plant*);
bool UpdateNativeSourcePumpinerChest41(Plant*);
bool SaveNativeSourcePumpinerChestCard41(Plant*,Coin*);
bool StoreNativeSourcePumpinerChestAt41(Board*,int column,int row,Coin*);
void StepNativeSourcePumpinerChestWaits41(Board*);
void NativeSourcePumpinerChestOwnerRemoving41(Plant*);
bool GetNativeSourcePumpinerChestPose41(const Plant*,SourceAttackTimelinePose41&);
bool HandleNativeSourcePumpinerChestCommand41(Board*,int slot,const FusionCommand&);
bool HandleNativeSourcePumpinerChestPointer41(Board*,int button,int x,int y);
bool CloseNativeSourcePumpinerChestFromKey41(Board*);
void ReconcileNativeSourcePumpinerChestMenu41(Board*);
void DrawNativeSourcePumpinerChest41(Board*,Sexy::Graphics*);
}
