#ifndef LAWN_FUSION_NATIVE_BUTTER_H
#define LAWN_FUSION_NATIVE_BUTTER_H

class Zombie;

namespace LawnFusion
{
struct NativePoisonRecipient41;
// Exact source virtual SetButter on an already captured full generation.
bool ApplyNativeSourceButterAllocated41(const NativePoisonRecipient41&,int ticks,bool showSprite=true);
bool ApplyNativeFusionButter(Zombie* zombie, int ticks, bool showSprite = true);
bool ShouldDrawNativeButter(const Zombie* zombie);
// Actual shared butterSpeed field. Immediate allocated generation only, never a new speed timer.
bool SetNativeSourceButterSpeed41(Zombie*,float);
}
#endif
