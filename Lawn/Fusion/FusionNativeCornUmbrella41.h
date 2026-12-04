#pragma once
#include "FusionSourceCornUmbrella41Rules.h"
class Plant;class Board;class Projectile;class Zombie;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct SourceDelayedAction41;struct FusionLobberLaunch;
Projectile* EmitNativeSourceDoomThrow152_41(Board*,int row,const FusionLobberLaunch&,int raw,int report,const Plant* actualEmitter=nullptr);
struct SourceCornUmbrellaHost41;
bool IsNativeSourceCornUmbrella41(const Plant*);
bool ScanNativeSourceCornUmbrellaParentContact41(Plant*,bool(*effect)(Plant*,Zombie*),void(*trigger)(Plant*));
bool InitializeNativeSourceCornUmbrella41(Plant*);
bool UpdateNativeSourceCornUmbrella41(Plant*);
bool GetNativeSourceCornUmbrellaPose41(const Plant*,SourceAttackTimelinePose41&,bool secondary=false);
void NativeSourceCornUmbrellaRemoving41(Plant*);
void PrefixNativeSourceUmbrellaFumeDamage41(Plant*,int&);
void NativeSourceCornUmbrellaBlock41(Plant*,Projectile*,bool start);
void TriggerNativeSourceCornUmbrellaBlock41(Plant*);
int GetNativeSourceIceUmbrellaLight41(const Plant*);
bool NativeSourceCornUmbrellaGridMoved41(Plant*,int originalColumn,int originalRow);
void ResumeNativeSourceCornUmbrella41(Board*,const SourceDelayedAction41&);
bool UpdateNativeSourceUmbrellaDoom15241(Projectile*);
bool ApplyNativeSourceUmbrellaDoom152Impact41(Projectile*);
}
