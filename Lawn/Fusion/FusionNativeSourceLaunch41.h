#pragma once
#include "FusionSourceLaunch41Rules.h"
class Zombie;
namespace LawnFusion {
// True includes the actual source immune/dead/already-launched no-op. False
// means an unsupported body/operation, never permission for a generic AI alias.
bool CanApplyNativeSourceLaunch41(Zombie*);
bool ApplyNativeSourceLaunch41(Zombie*);
// Root calls once from the existing authoritative100Hz zombie update, after
// source poison/HP callbacks. Clients only adopt altitude and launch41 fields.
void UpdateNativeSourceLaunch41(Zombie*);
// Clamp only ordinary horizontal Rigidbody movement; do not replace AI/status.
bool NativeSourceLaunch41BlocksHorizontal(const Zombie*);
// Source disables the SpriteRenderer on Entity.axis, preserving Animator.
bool NativeSourceLaunch41HideAxisRenderer(const Zombie*);
void ClearNativeSourceLaunch41(Zombie*);
}
