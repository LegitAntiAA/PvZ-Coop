#pragma once
class Plant;class Projectile;
namespace LawnFusion {
bool IsNativeSourcePortalNut945_41(const Plant*);
bool InitializeNativeSourcePortalNut945_41(Plant*);
bool UpdateNativeSourcePortalNut945_41(Plant*);
bool CanActivateNativeSourcePortalNut945_41(const Plant*);
bool ActivateNativeSourcePortalNut945_41(Plant*);
bool TryNativeSourcePortalNut945Die41(Plant*,int reason);
bool NativeSourcePortalNut945ShieldDecreased41(Plant*,int value);
int NativeSourcePortalNut945DamageInput41(const Plant*,int raw);
bool OnNativeSourcePortalNut945Bullet41(Projectile*hole,Projectile*bullet);
void RetainNativeSourcePortalNut945Owner41(Plant*);
}
