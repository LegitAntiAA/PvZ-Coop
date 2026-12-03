#pragma once
#include <cstdint>
class Board;class Zombie;class Plant;
namespace Sexy {class Graphics;}
namespace LawnFusion {
struct FusionCommand;
bool NativeSourceHammer19_41World(const Board*);
bool PreflightNativeSourceHammer19Wave41(Board*);
bool SpawnNativeSourceHammer19Wave41(Board*,int wave);
void NativeSourceHammer19Born41(Zombie*);
bool ApplyNativeSourceHammer19Drop41(Zombie*);
bool HandleNativeSourceHammer19Command41(Board*,int slot,const FusionCommand&);
bool HandleNativeSourceHammer19Pointer41(Board*,int button,int x,int y);
void DrawNativeSourceHammer19_41(Board*,Sexy::Graphics*);
bool FinishNativeSourceHammer19Gravebuster41(Plant*,bool& handled);
}
