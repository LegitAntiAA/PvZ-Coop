#pragma once
class Plant;class Projectile;class Board;class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct NativeSourceUmbrellaSquash1495Batch41;
bool IsNativeSourceSquashRemainder41(const Plant*);
bool IsNativeSourceUmbrellaSquash1495_41(const Plant*);
bool InitializeNativeSourceSquashRemainder41(Plant*);
bool UpdateNativeSourceSquashRemainder41(Plant*);
void RemoveNativeSourceSquashRemainder41(Plant*);
bool NativeSourceSquashRemainderInvincible41(const Plant*);
bool NativeSourceUmbrellaSquash1495CanBlock41(const Plant*);
bool ApplyNativeSourceUmbrellaKnockBack1495_41(Zombie*,float);
bool BlockNativeSourceUmbrellaSquash1495_41(Plant*,Projectile*);
bool GetNativeSourceSquashRemainderPose41(const Plant*,SourceAttackTimelinePose41&);
bool UpdateNativeSourceUmbrellaSquash1495Projectile41(Projectile*);
void PruneNativeSourceUmbrellaSquash1495Batches41(Board*);
}
