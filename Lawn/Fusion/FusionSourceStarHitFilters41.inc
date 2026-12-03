// Actual BulletMovement.UpdateHitFilter lists, including their order. Stable
// is RET: switching to11 preserves D0. Solar appends duplicates separately.
namespace SourceStarHitFiltersNative41 {
void Set(NativeStar269ProjectileState&s,uint8_t way)
{
 if(way==11)return;
 auto&f=s.sourceHitFilters41;f.clear();
 switch(way){
 case 3:f={3,4,2,1};break;
 case 4:f={0,4};break;
 case 5:case 13:case 16:f={3};break;
 case 8:case 10:f={0,3,5};break;
 case 9:break;
 case 12:f={3,2,1};break;
 case 15:f={0,3,6,5};break;
 default:f={0,3};break;
 }
}
}
void InitializeNativeSourceStarHitFilters41(Projectile*p)
{
 const auto*d=GetNativeProjectileData(p);auto*s=EditNativeStar269ProjectileState(p);
 if(!d||!d->sourceRevision41||!s)return;
 s->sourceBeforeHitFilters41.clear();SourceStarHitFiltersNative41::Set(*s,d->sourceMovingWay41);
}
void UpdateNativeSourceStarMovingWayFilters41(Projectile*p,uint8_t way)
{
 const auto*d=GetNativeProjectileData(p);auto*s=EditNativeStar269ProjectileState(p);
 if(d&&d->sourceRevision41&&s)SourceStarHitFiltersNative41::Set(*s,way);
}
