#pragma once
class Plant;class Projectile;class Board;
namespace LawnFusion {
struct SourceAttackTimelinePose41;struct FusionLobberLaunch;
bool IsNativeSourceUltimateMelon914_41(const Plant*);
bool InitializeNativeSourceUltimateMelon914_41(Plant*);
bool UpdateNativeSourceUltimateMelon914_41(Plant*);
bool CanInvokeNativeSourceUltimateMelon914_41(const Plant*);
bool InvokeNativeSourceUltimateMelon914_41(Plant*,bool animShoot,Projectile*&);
bool GetNativeSourceUltimateMelon914Pose41(const Plant*,SourceAttackTimelinePose41&);
Projectile* EmitNativeSourceUltimateMelon914Projectile41(Board*,int row,float baseline,const FusionLobberLaunch&,
 unsigned short kind,int raw,int report,bool enhanced=false,unsigned char status=0,int butterP=0,const Plant*owner=nullptr);
}
