// Included by NativeVisual.cpp in namespace LawnFusion. Gameplay never uses
// these stock/native pictures as a source ParticleType or DoomType identity.
namespace {
bool NuclearPresentation41World(Board*b)
{return b&&b->mApp&&b->mApp->mBoard==b&&!b->mApp->NetIsClient()&&IsNativeFusionBoard(b)&&NativeSourcePlantDamage41WorldSupported(b);}
bool NuclearPresentation41Point(float x,float y)
{return std::isfinite(x)&&std::isfinite(y)&&std::abs(x)<=4096&&std::abs(y)<=4096;}
}
bool EnsureNativeSourceNuclearDoom41(Board*b,uint8_t type)
{
 // Exact builtin10905/sprit/PS source artwork remains a disclosed visual
 // tail. Availability of that cosmetic mesh cannot suppress the real blast.
 return NuclearPresentation41World(b)&&(type==1||type==2)&&LawnNet::NetSourceSound284Ready(b->mApp,41);
}
bool EmitNativeSourceNuclearDoom41(Board*b,uint8_t type,float x,float y,int row)
{
 if(!EnsureNativeSourceNuclearDoom41(b,type)||!NuclearPresentation41Point(x,y)||row<0||row>=GetNativeFusionRowCount(b))return false;
 // Actual Doom.SetDoom source sound41(.5,1) and the existing native shake.
 // "particle11" is its SortingLayer name, NOT source ParticleType11.
 // Native Doom pictures adapt the missing exact prefab. No builtin white
 // flash is drawn: distablexplodeFlash/playerShooting sprite visibility is
 // deferred with that missing source sprite, not mapped to an invented flag.
 const int order=Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,100);
 b->mApp->AddTodParticle(x,y,order,PARTICLE_DOOM);
 LawnNet::NetBroadcastParticle(b->mApp,x,y,order,PARTICLE_DOOM);
 b->ShakeBoard(3,-4);LawnNet::NetPlaySourceSound284(b->mApp,41,.5f,1.f);return true;
}
bool EmitNativeSourceNuclear181Land41(Board*b,float x,float y,int row)
{
 if(!NuclearPresentation41World(b)||!NuclearPresentation41Point(x,y)||row<0||row>=GetNativeFusionRowCount(b)||!LawnNet::NetSourceSound284Ready(b->mApp,70))return false;
 // Actual HitLand source sound70(.5,1). Source Particle27's unregistered
 // exact prefab remains visual debt; this stock Powie is only presentation.
 const int order=Board::MakeRenderOrder(RENDER_LAYER_PARTICLE,row,1);
 b->mApp->AddTodParticle(x,y,order,PARTICLE_POWIE);
 LawnNet::NetBroadcastParticle(b->mApp,x,y,order,PARTICLE_POWIE);
 LawnNet::NetPlaySourceSound284(b->mApp,70,.5f,1.f);return true;
}
