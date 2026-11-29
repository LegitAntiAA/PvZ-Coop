#pragma once
#include <cstdint>
namespace LawnFusionGenerated41 {
template<class Native> bool Projectile9Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.Damage(n.CapturedDamage(),0,n.CapturedReportType(),false);
    n.SourceEffect(17);n.SourceImpactSound();n.RetireFullUid();return true;
}
template<class Native> bool Projectile9Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceEffect(17);n.SourceImpactSound();n.RetireFullUid();return true;
}
template<class Native> bool Projectile54Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceSoundRange(98,100);
    n.Damage(n.CapturedDamage(),4,n.CapturedReportType(),false);
    n.RetireFullUid();return true;
}
template<class Native> bool Projectile54Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceSoundRange(98,100);n.RetireFullUid();return true;
}
// Source55/201/202/220. The facade re-resolves both full generations at
// every operation; ready/preflight precedes all sound/RNG/effect mutations.
template<class Native> bool Projectile55Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceFixedSound(100);n.SourceEffect(44);
    n.Damage(n.CapturedDamage(),4,n.CapturedReportType(),false);
    n.Butter(400,true);n.RetireFullUid();return true;
}
template<class Native> bool Projectile55Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceFixedSound(100);n.SourceEffect(44);n.RetireFullUid();return true;
}
template<class Native> bool Projectile201Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceSoundRange(98,100);
    n.Damage(n.FrozenDamage(),5,n.CapturedReportType(),false);
    n.FreezeLevel(10);n.RetireFullUid();return true;
}
template<class Native> bool Projectile202Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceFixedSound(100);n.SourceEffect(24);
    n.Damage(n.FrozenDamage(),5,n.CapturedReportType(),false);
    n.SetFreeze(400,0);n.RetireFullUid();return true;
}
template<class Native> bool Projectile202Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceFixedSound(100);n.SourceEffect(24);n.RetireFullUid();return true;
}
template<class Native> bool Projectile220Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceSoundRange(98,100);n.Jalaed();
    n.Damage(n.CapturedDamage(),4,n.CapturedReportType(),false);
    n.RetireFullUid();return true;
}
template<class Native> bool Projectile175Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.Jalaed();
    n.Damage(n.CapturedDamage(),n.SourceMovingWay()==7?4:0,n.CapturedReportType(),false);
    n.SourceEffect(116);n.SourceImpactSound();n.RetireFullUid();return true;
}
template<class Native> bool Projectile175Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceEffect(116);n.SourceImpactSound();n.RetireFullUid();return true;
}
template<class Native> bool Projectile177Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    return n.ClosedGarlic177Impact();
}
template<class Native> bool Projectile177Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    return n.ClosedGarlic177Impact();
}
template<class Native> bool Projectile227Hit(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.Damage(n.CapturedDamage(),0,n.CapturedReportType(),false);
    n.SourceEffect(44);n.SourceImpactSound();n.RetireFullUid();return true;
}
template<class Native> bool Projectile227Land(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    n.SourceEffect(44);n.SourceImpactSound();n.RetireFullUid();return true;
}
template<class Native> bool SharedSource41MovePhases(Native& n) {
    if(!n.Source41Origin())return false;
    if(!n.LiveFullUid())return true;
    if(!n.BindingsReady())return false;
    switch(n.NativePhase()) {
    case 0:case 1:case 2:case 3:case 4:return n.ClosedSource41Move();
    default:return false;
    }
}
template<class Native> bool DispatchGeneratedKernel41Hit(uint16_t kind,Native& n) {
    switch(kind){case 55:return Projectile55Hit(n);case 201:return Projectile201Hit(n);case 202:return Projectile202Hit(n);case 220:return Projectile220Hit(n);
    case 54:case 76:case 77:case 112:case 117:case 119:case 121:return Projectile54Hit(n);default:return false;}
}
template<class Native> bool DispatchGeneratedKernel41Land(uint16_t kind,Native& n) {
    switch(kind){case 55:return Projectile55Land(n);case 202:return Projectile202Land(n);
    case 54:case 76:case 77:case 112:case 117:case 119:case 121:case 201:case 220:return Projectile54Land(n);default:return false;}
}
template<class Native> bool DispatchProjectileHit41(uint16_t kind,Native& n) {
    switch(kind){case 9:return Projectile9Hit(n);case 54:return Projectile54Hit(n);case 76:return Projectile54Hit(n);case 77:return Projectile54Hit(n);case 112:return Projectile54Hit(n);case 117:return Projectile54Hit(n);case 119:return Projectile54Hit(n);case 121:return Projectile54Hit(n);case 155:return Projectile9Hit(n);case 175:return Projectile175Hit(n);case 177:return Projectile177Hit(n);case 227:return Projectile227Hit(n);case 263:return Projectile9Hit(n);default:return false;}
}
template<class Native> bool DispatchProjectileLand41(uint16_t kind,Native& n) {
    switch(kind){case 9:return Projectile9Land(n);case 54:return Projectile54Land(n);case 61:return Projectile54Land(n);case 76:return Projectile54Land(n);case 77:return Projectile54Land(n);case 112:return Projectile54Land(n);case 117:return Projectile54Land(n);case 119:return Projectile54Land(n);case 121:return Projectile54Land(n);case 155:return Projectile9Land(n);case 160:return Projectile54Land(n);case 175:return Projectile175Land(n);case 177:return Projectile177Land(n);case 201:return Projectile54Land(n);case 215:return Projectile54Land(n);case 225:return Projectile54Land(n);case 227:return Projectile227Land(n);case 263:return Projectile9Land(n);default:return false;}
}
}
