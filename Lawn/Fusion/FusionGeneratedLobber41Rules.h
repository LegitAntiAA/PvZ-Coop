#pragma once
#include "FusionGeneratedKernel41Rules.h"
#include <algorithm>
#include <initializer_list>
#include <cmath>
#include <cstdint>
#include <limits>

namespace LawnFusion
{
// Source HitZombie/HitLand and BulletHelper.OnTriggerStay2D. The native
// projectile owns position, velocity, unique-hit history and pierce capacity.
struct GeneratedLobber41Profile
{
    uint16_t kind,hitEffect,landEffect;
    uint8_t damageType,splashMode;
    bool pierces,sunRotation;
};
inline constexpr GeneratedLobber41Profile generatedLobber41Profiles[]={
    {58,65535,65535,0,255,false,false},{135,24,24,3,255,false,false},
    {169,0,0,4,255,false,false},{170,111,111,4,255,false,false},{188,0,0,4,255,false,false},
    {212,24,24,5,255,true,true},{213,24,24,5,255,false,false},{214,24,24,5,255,false,false},{215,65535,65535,5,255,false,false},
    {216,24,24,5,255,false,false},{222,150,150,6,5,false,false},
    {72,58,58,4,2,false,false},{252,58,58,4,2,false,false},
    {159,57,57,4,255,false,false},{160,65535,65535,4,255,false,false},
    {161,57,57,4,255,false,false},{162,57,57,4,255,true,true},{163,57,57,4,255,false,false},
    {111,105,105,6,5,false,false},
    {137,0,24,4,255,false,false},
    {264,55,55,1,0,false,false},
    {265,55,55,1,0,false,false},
    {267,0,0,1,0,false,false},
    {266,0,0,1,255,false,false},
    {268,55,55,1,0,false,false},
    {120,65535,65535,4,255,false,false},
    {141,65535,65535,4,255,false,false},
    {203,65535,65535,11,255,true,false},
    {260,97,97,4,255,true,false},
    {186,65535,65535,11,255,false,false},
    {196,65535,65535,11,255,false,false},
    {197,65535,65535,11,255,false,false},
    {200,24,24,5,255,true,true},
    {242,0,0,4,255,false,false},
    {176,56,56,3,255,false,false},
    {158,112,112,1,6,false,false},
    {157,0,0,4,255,true,true},
    {211,116,116,4,255,false,false},
    {223,27,27,10,255,false,false},
    {71,55,55,4,0,false,false},
    {103,55,55,1,0,false,false},
    {174,125,125,1,255,false,false},
    {219,27,27,1,255,false,false},
    {221,44,44,4,255,false,false},

    {56,44,44,4,255,true,true},
    {57,44,44,4,255,true,true},
    {70,55,55,4,5,true,true},
    {74,67,67,4,255,false,false},
    {75,44,44,4,255,false,false},
    {76,65535,65535,4,255,false,false},
    {77,65535,65535,4,255,false,false},
    {78,67,67,4,255,false,false},
    {79,44,44,4,255,false,false},
    {81,70,70,4,0,false,false},
    {82,71,71,4,0,false,false},

    {52,0,0,4,255,false,false},
    {53,84,84,4,255,true,true},
    {59,55,55,1,0,false,false},
    {60,56,56,3,4,false,false},
    {61,65535,65535,4,255,false,false},
    {62,57,57,4,255,false,false},
    {63,57,57,4,255,true,true},
    {64,58,58,1,2,false,false},
    {66,60,60,4,0,false,false},
    {67,61,61,4,1,false,false},
    {86,74,74,4,3,false,false},
};
inline constexpr const GeneratedLobber41Profile* FindGeneratedLobber41(uint16_t kind)
{for(const auto& p:generatedLobber41Profiles)if(p.kind==kind)return &p;return nullptr;}

// Source C# int arithmetic is unchecked; preserve its signed32 interpretation.
inline int32_t GeneratedLobber41Signed(uint32_t bits)
{return bits&0x80000000U?int32_t(int64_t(bits)-0x100000000LL):int32_t(bits);}
inline int32_t GeneratedLobber41PoisonDamage(int32_t damage,int32_t poison,int32_t factor)
{return GeneratedLobber41Signed(uint32_t(damage)+uint32_t(poison)*uint32_t(factor));}

// Melon.AttackOtherZombie41E4D0 divides by ALL physics overlaps, before its
// zombie/status/primary filters. Current source uses float32 .33/.67 factors.
inline bool TryGeneratedLobber41Splash(int damage,int colliderCount,bool enhanced,int& out)
{
    if(damage<0||colliderCount<=0||colliderCount>50)return false;
    float value=0;
    if(enhanced)value=float(damage)*.67f;
    else
    {
        const int divided=GeneratedLobber41Signed(uint32_t(damage)*8U)/colliderCount;
        value=(std::min)((std::max)(float(divided),1.f),float(damage)*.33f);
    }
    if(!std::isfinite(value)||double(value)<double((std::numeric_limits<int>::min)())||
       double(value)>double((std::numeric_limits<int>::max)()))return false;
    out=int(value);return true;
}
inline bool TryGeneratedLobber41CabbageSplash(int raw,int targets,bool enhanced,int& out)
{
 if(raw<0||targets<=0)return false;
 const int divided=GeneratedLobber41Signed(uint32_t(raw)*8U)/targets;
 const float result=enhanced?float(raw)*.6666667f:(std::min)(float((std::max)(divided,1)),float(raw)*.33333334f);
 if(!std::isfinite(result)||result<0.f||double(result)>(std::numeric_limits<int>::max)())return false;out=int(result);return true;
}
inline bool TryGeneratedLobber41ButterSeconds(int colliderCount,float& out)
{if(colliderCount<=0||colliderCount>50)return false;out=(std::max)(float(4/colliderCount),.5f);return true;}

// SunCabbage/GarlicCabbage observe the pre-callback count. BulletHelper
// increments it AFTER HitZombie and retires only after that increment.
inline bool ApplyGeneratedLobber41Bounce(int priorHits,float& vx,float& vy)
{
    if(priorHits<0||!std::isfinite(vx)||!std::isfinite(vy))return false;
    if(vy<0)
    {
        if(priorHits<3){vx*=.4f;vy*= -.5f;}
        else vy*= -1.f;
    }
    return true;
}
inline bool GeneratedLobber41SplashTarget(int status,int rowDelta,bool controlled)
{
    if(controlled||rowDelta< -1||rowDelta>1||status==3||status==44)return false;
    switch(status)
    {
    case 9:case 10:case 12:case 13:case 20:case 21:case 22:case 23:case 24:return false;
    default:return true;
    }
}
// Bullet_melon.cctor allocates BOTH Physics2D query and target arrays at50.
inline constexpr int kGeneratedLobber41OverlapCapacity=50;
inline int GeneratedLobber41InitialLimit(uint16_t kind,int wallet)
{return kind==53?(std::clamp)(wallet/200+1,2,6):kind==63||kind==56||kind==57||kind==157||kind==162||kind==212?3:kind==70?2:1;}
inline bool TryGeneratedLobber41AfterCallback(int prior,int currentCapacity,bool& retire)
{if(prior<0||currentCapacity<1)return false;retire=int64_t(prior)+1>=currentCapacity;return true;}
template<class Ready> bool PrepareGeneratedLobber41Sounds(uint16_t kind,Ready ready)
{
 if(!FindGeneratedLobber41(kind))return false;
 if(kind==58)return true;
 if(kind==188)return ready(40);
 if(kind==222)return ready(40)&&ready(59)&&ready(60);
 if(kind==160||kind==215)return ready(98)&&ready(99);
 if(kind==161||kind==214)return ready(100);
 if(kind==72||kind==252)return ready(40)&&ready(104)&&ready(105);
 if(kind==135||kind==169||kind==170||kind==159||kind==162||kind==163||kind==212||kind==213||kind==216){for(unsigned id:{0U,1U,2U,12U,13U,14U,15U})if(!ready(uint16_t(id)))return false;return true;}
 if(kind==120||kind==141)return ready(95)&&ready(100)&&ready(40);
 if(kind==186||kind==196||kind==197||kind==203)return ready(74)&&ready(75);
 if(kind==211){for(unsigned id:{0U,1U,2U,12U,13U,14U,15U})if(!ready(uint16_t(id)))return false;return true;}
 if(kind==219)return ready(70);
 if(kind==221)return ready(100);
 if(kind==137||kind==267||kind==266||kind==52||kind==53||kind==56||kind==57||kind==74||kind==75||kind==157||kind==200||kind==242||kind==260){for(unsigned id:{0U,1U,2U,12U,13U,14U,15U})if(!ready(uint16_t(id)))return false;return true;}
 if(kind==61||kind==76||kind==77)return ready(98)&&ready(99);
 if(kind==62||kind==78||kind==79)return ready(100);
 if(kind==63)return ready(0)&&ready(1)&&ready(2);
 return ready(104)&&ready(105);
}
struct GeneratedLobber41Shape {uint16_t kind;float scale,width,height,offsetX,offsetY;const char* prefab;float circleRadius=0;float rootX=0,rootY=0;const char*rotatingNode="Sprite";};
inline constexpr GeneratedLobber41Shape generatedLobber41Shapes[]={
    {58,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_basketball.prefab",0,0.f,0.f,"Sprite"},
    {135,0.4f,1.2623625f,1.2836785f,0.02765736f,0.03315091f,"Resources/bullet/prefabs/Bullet_iceBlock_big.prefab",0,0.804f,1.89f,"Sprite"},
    {169,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_lunarCabbage.prefab",0,0.f,0.f,"Sprite"},
    {170,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_redLunarCabbage.prefab",0,0.f,0.f,"Sprite"},
    {188,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_cabbage_explode.prefab",0,0.f,0.f,"Sprite"},
    {212,0.3f,1.f,1.f,0.f,0.f,"Resources/bullet/prefabs/Bullet_cabbage_ulti2.prefab",0,1.311f,0.974f,"Sprite"},
    {213,0.3f,1.f,1.f,0.f,0.f,"Resources/bullet/prefabs/Bullet_melon_ulti2.prefab",0,0.94f,0.966f,"Sprite"},
    {214,0.3f,1.f,1.f,0.f,0.f,"Resources/bullet/prefabs/Bullet_butter_ulti2.prefab",0,1.682f,0.963f,"Sprite"},
    {215,0.3f,1.f,1.f,0.f,0.f,"Resources/bullet/prefabs/Bullet_corn_ulti2.prefab",0,2.116f,1.017f,"Sprite"},
    {216,0.3f,1.f,1.f,0.f,0.f,"Resources/bullet/prefabs/Bullet_ultimatePuff2.prefab",0,0.424f,0.981f,"Sprite"},
    {222,0.54f,1.5247226f,1.2702997f,0.023409933f,-0.0037617683f,"Resources/bullet/prefabs/Bullet_springMelon_obsidian.prefab",0,1.064f,1.115f,"Sprites"},
    {72,.4f,2.2239718f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_ultimateMelon.prefab"},
    {252,.4f,2.2239718f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_ultimateMelon1.prefab",0,0,0,"sprite"},
    {159,.3f,1,1,0,0,"Resources/bullet/prefabs/Bullet_ultimatePuff.prefab",0,.424f,.981f},
    {160,.3f,1,1,0,0,"Resources/bullet/prefabs/Bullet_corn_ulti.prefab",0,2.116f,1.017f},
    {161,.3f,1,1,0,0,"Resources/bullet/prefabs/Bullet_butter_ulti.prefab",0,1.682f,0.963f},
    {162,.3f,1,1,0,0,"Resources/bullet/prefabs/Bullet_cabbage_ulti.prefab",0,1.311f,0.974f},
    {163,.3f,1,1,0,0,"Resources/bullet/prefabs/Bullet_melon_ulti.prefab",0,0.94f,0.966f},
    {111,.54f,1.5247226f,1.2702997f,.023409933f,-.0037617683f,"Resources/bullet/prefabs/Bullet_springMelon.prefab",0,1.064f,1.115f,"Sprites"},
    {137,1.f,.4067508f,.3553408f,-.011647761f,.0046491474f,"Resources/bullet/prefabs/Bullet_iceBlock_recover.prefab"},
    {265,1.f,.64f,.64f,0,0,"Resources/bullet/prefabs/Bullet_peaMelonHead.prefab",.32f},
    {267,1.f,.64f,.64f,0,0,"Resources/bullet/prefabs/Bullet_peaCabbageHead.prefab",.32f},
    {264,1.f,.36f,.36f,0,0,"Resources/bullet/prefabs/Bullet_peaMelon.prefab",.18f},
    {266,1.f,.36f,.36f,0,0,"Resources/bullet/prefabs/Bullet_peaCabbage.prefab",.18f},
    {268,.4f,2.2239718f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_scaredyMelon.prefab"},
    {120,.4f,1.0787985f,1.1213596f,-.012087107f,-.022978932f,"Resources/bullet/prefabs/Bullet_butter_portal.prefab"},
    {141,1.f,.6453918f,.6715841f,0.f,0.f,"Resources/bullet/prefabs/Bullet_BlackHole_gold.prefab",0,1.208f,.311f,"Bullet_BlackHole_gold"},
    {203,.54f,1.5719006f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_squashCabbage.prefab"},
    {260,.4f,2.0175073f,1.3134866f,-.012087107f,-.07117817f,"Resources/bullet/prefabs/Bullet_cabbage_portal.prefab"},
    {186,.54f,1.5719006f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_squashMelon.prefab"},
    {196,.54f,1.5719006f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_kernal_squash.prefab"},
    {197,.54f,1.5719006f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_butter_squash.prefab"},
    {200,.4f,2.0175073f,1.3134866f,-.012087107f,-.07117817f,"Resources/bullet/prefabs/Bullet_cabbage_ice.prefab"},
    {242,.4f,2.0175073f,1.3134866f,-.012087107f,-.07117817f,"Resources/bullet/prefabs/Bullet_cabbage_three.prefab"},
    {176,.4f,2.2239718f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_winterMelon_ultimate.prefab"},
    {158,.4f,2.2239718f,1.7006075f,-.003484249f,-.07547948f,"Resources/bullet/prefabs/Bullet_melon_hypno.prefab"},
    {157,0.35f,1.0f,1.0f,0.0f,0.0f,"Resources/bullet/prefabs/Bullet_cabbage_small.prefab"},
    {211,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_cabbage_fire.prefab"},
    {223,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_doomMelon.prefab"},
    {71,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_superMelon.prefab"},
    {221,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_butter_jala.prefab"},

    {219,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_cabbage_doom.prefab"},

    {174,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_melon_portal.prefab"},

    {103,0.54f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_bigMelon.prefab"},

    {56,.4f,1.6900997f,1.1213596f,-0.012087107f,-0.022978932f,"Resources/bullet/prefabs/Bullet_bigKernal.prefab"},
    {57,.4f,1.6900997f,1.1213596f,-0.012087107f,-0.022978932f,"Resources/bullet/prefabs/Bullet_bigButter.prefab"},
    {70,.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_cabbageMelon.prefab"},
    {74,.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_silverCabbage.prefab"},
    {75,.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_goldCabbage.prefab"},
    {76,.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,"Resources/bullet/prefabs/Bullet_silverKernal.prefab"},
    {77,.4f,1.2586598f,0.51232433f,-0.012087107f,-0.022978932f,"Resources/bullet/prefabs/Bullet_goldKernal.prefab"},
    {78,.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_silverButter.prefab"},
    {79,.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_goldButter.prefab"},
    {81,.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_silverMelon.prefab"},
    {82,.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_goldMelon.prefab"},
    {52,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_cabbage.prefab"},
    {53,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_sunCabbage.prefab"},
    {59,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_melon.prefab"},
    {60,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_winterMelon.prefab"},
    {61,0.4f,1.319509f,0.51232433f,-0.012087107f,-0.022978932f,"Resources/bullet/prefabs/Bullet_garlicKernal.prefab"},
    {62,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_garlicButter.prefab"},
    {63,0.4f,2.0175073f,1.3134866f,-0.012087107f,-0.07117817f,"Resources/bullet/prefabs/Bullet_garlicCabbage.prefab"},
    {64,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_garlicMelon.prefab"},
    {66,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_cornMelon.prefab"},
    {67,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_butterMelon.prefab"},
    {86,0.4f,2.2239718f,1.7006075f,-0.003484249f,-0.07547948f,"Resources/bullet/prefabs/Bullet_fireMelon.prefab"},
};
inline const GeneratedLobber41Shape* FindGeneratedLobber41Shape(uint16_t kind)
{for(const auto& s:generatedLobber41Shapes)if(s.kind==kind)return &s;return nullptr;}
inline bool TryGeneratedLobber41Rect(uint16_t kind,double x,double y,double px,double py,GeneratedKernel41Rect& out,float rootScaleMultiplier=1.f)
{
 const auto* s=FindGeneratedLobber41Shape(kind);
 if(!s||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(px)||!std::isfinite(py)||px<=0||py<=0||!std::isfinite(rootScaleMultiplier)||rootScaleMultiplier<=0)return false;
 const float scale=s->scale*rootScaleMultiplier;
 const GeneratedKernel41Rect r{x+(s->offsetX-s->width*.5)*scale*px,y-(s->offsetY+s->height*.5)*scale*py,
  x+(s->offsetX+s->width*.5)*scale*px,y-(s->offsetY-s->height*.5)*scale*py};
 if(!std::isfinite(r.left)||!std::isfinite(r.right)||!std::isfinite(r.top)||!std::isfinite(r.bottom))return false;
 out=r;return true;
}
inline bool TryGeneratedLobber41NativeBounce(int priorHits,float& vx,float& nativeVy)
{
 float sourceVy=-nativeVy,x=vx;
 if(!ApplyGeneratedLobber41Bounce(priorHits,x,sourceVy))return false;
 vx=x;nativeVy=-sourceVy;return true;
}
// Cabbage and Sun rotate child visuals; collider root remains unrotated.
// Filled from exact PE constants by prepare_source41.py, not guessed names.
inline float GeneratedLobber41RotationStep(uint16_t kind,int boardTick,float vx,unsigned sourceWay)
{
 if(boardTick<0||boardTick%2)return 0;
 if(kind==161||kind==163||kind==213||kind==214||kind==264||kind==265||kind==266||kind==186||kind==196||kind==197||kind==203)return 0; // Actual plain Bullet inheritance; no cabbage RotateUpdate.
 if(const auto* p=FindGeneratedLobber41(kind);p&&p->sunRotation)return -500.f*.02f*float(3.14159265358979323846/180.);
 return GeneratedKernel41RotationStep(boardTick,vx,sourceWay);
}

// Ordered source operations. The facade re-resolves Board lifetime and full
// projectile/target generations at EVERY operation; no shadow runtime/state.
template<class Native> bool RunGeneratedLobber41Hit(uint16_t kind,Native& n)
{
 if(!n.Ready())return false;
 switch(kind)
 {
 case 56:n.Damage(4,n.Base());n.MaterialSound();n.Effect(44);n.HalfBounce();break;
 case 57:n.Damage(4,n.Base());n.MaterialSound();n.Butter(4.f,true);n.Effect(44);n.HalfBounce();break;
 case 70:n.Effect(55);n.Damage(4,n.Base());n.Splash(5);n.Sound(104,2);n.HalfBounce();break;
 case 74:case 75:n.Damage(4,n.Base());n.Effect(kind==74?67:44);n.MaterialSound();n.Retire();break;
 case 76:case 77:n.Sound(98,2);n.Damage(4,n.Base());n.Retire();break;
 case 78:case 79:n.Sound(100,1);n.Effect(kind==78?67:44);n.Money(kind==78?38:39);n.Damage(4,n.Base());n.Butter(4.f,true);n.Retire();break;
 case 81:case 82:n.Effect(kind==81?70:71);n.Damage(4,n.Base());n.Splash(0);n.Sound(104,2);n.Retire();break;
 case 223:break; // HitZombie decrements hitCount, cancelling helper increment. Ground owns the blast.
 case 211:n.Jala();n.Damage(4,n.Base());n.FireCabbageChildren();n.Effect(116);n.MaterialSound();n.Retire();break;
 case 157:n.SmallCabbagePrefix();n.Damage(4,n.Base());n.MaterialSound();n.Effect(0);n.Bounce();break;
 case 71:n.Effect(55);n.Effect(60);n.Damage(4,n.Base());n.Splash(0);n.Sound(104,2);n.SuperMelonChildren();n.Retire();break;
 case 103:n.Effect(55);n.Damage(1,n.Base());n.Splash(0);n.Sound(104,2);n.Retire();break;
 case 174:n.Effect(125);n.PortalMelon();n.Sound(104,2);n.Retire();break;
 case 219:n.Sound(70,1);n.Damage(1,n.Base());n.DoomCabbage();n.Retire();break;
 case 221:n.Jala();n.JalaRow();n.Butter(4.f,true);n.Sound(100,1);n.Effect(44);n.Retire();break;
 case 137:
 case 52:n.Damage(4,n.Base());n.Effect(0);n.MaterialSound();n.Retire();break;
 case 53:n.Damage(4,n.Base());n.MaterialSound();n.Bounce();n.Sun();n.Effect(84);break;
 case 158:n.Effect(112);n.Damage(1,n.Base());n.Hypno(n.target);n.Splash(6);n.Sound(104,2);n.Retire();break;
 case 264:case 268:case 59:n.Effect(55);n.Damage(1,n.Base());n.Splash(0);n.Sound(104,2);n.Retire();break;
 case 60:{const int raw=n.FrozenDamage();n.Effect(56);n.Damage(3,raw);n.Cold(50);n.Splash(4);n.Sound(104,2);n.Retire();break;}
 case 61:n.Sound(98,2);n.Damage(4,n.PoisonDamage(20));n.PoisonAdd();n.Retire();break;
 case 62:n.Sound(100,1);n.Effect(57);n.Damage(4,n.PoisonDamage(20));n.Butter(4.f,false);n.PoisonSet();n.Retire();break;
 case 63:n.ExtendForPoison();n.Sound(0,3);n.Effect(57);n.Damage(4,n.PoisonDamage(20));n.PoisonAdd();n.Bounce();break;
 case 64:n.Effect(58);n.Damage(1,n.PoisonDamage(20));n.PoisonAdd();n.Splash(2);n.Sound(104,2);n.Retire();break;
 case 66:n.Effect(60);n.Damage(4,n.Base());n.Splash(0);n.Sound(104,2);n.Retire();break;
 case 67:n.Effect(61);n.Damage(4,n.Base());n.Butter(4.f,true);n.Splash(1);n.Sound(104,2);n.Retire();break;
 case 86:n.Effect(74);n.Damage(4,n.Base());n.Jala();n.Splash(3);n.Sound(104,2);n.Retire();break;
 default:return false;
 }
 return true;
}
template<class Native> bool RunGeneratedLobber41Land(uint16_t kind,Native& n)
{
 if(!n.Ready())return false;
 switch(kind)
 {
 case 56:case 57:n.Effect(44);n.Sound(0,3);break;
 case 70:n.Effect(55);n.Splash(5);n.Sound(104,2);break;
 case 74:case 75:n.Effect(kind==74?67:44);n.Sound(0,3);break;
 case 76:case 77:n.Sound(98,2);break;
 case 78:case 79:n.Sound(100,1);n.Effect(kind==78?67:44);n.Money(kind==78?38:39);break;
 case 81:case 82:n.Effect(kind==81?70:71);n.Splash(0);n.Sound(104,2);break;
 case 223:n.DoomMelon();break;
 case 211:n.Effect(116);n.Sound(0,3);break;
 case 157:n.Sound(0,3);n.Effect(0);break;
 case 71:n.Effect(55);n.Effect(60);n.Splash(0);n.Sound(104,2);break;
 case 103:n.Effect(55);n.Splash(0);n.Sound(104,2);break;
 case 174:n.Effect(125);n.PortalMelon();n.Sound(104,2);break;
 case 219:n.Effect(27);n.Sound(70,1);break;
 case 221:n.JalaRow();n.Sound(100,1);n.Effect(44);break;
 case 52:n.Effect(0);n.Sound(0,3);break;
 case 53:n.Effect(84);n.Sun();n.Sound(0,3);break;
 case 61:n.Sound(98,2);break;
 case 62:n.Sound(100,1);n.Effect(57);break;
 case 63:n.Sound(0,3);n.Effect(57);break;
 case 158:n.Effect(112);n.Splash(6);n.Sound(104,2);break;
 case 264:case 268:case 59:n.Effect(55);n.Splash(0);n.Sound(104,2);break;
 case 60:n.Effect(56);n.Splash(4);n.Sound(104,2);break;
 case 64:n.Effect(58);n.Splash(2);n.Sound(104,2);break;
 case 66:n.Effect(60);n.Splash(0);n.Sound(104,2);break;
 case 67:n.Effect(61);n.Splash(1);n.Sound(104,2);break;
 case 86:n.Effect(74);n.Splash(3);n.Sound(104,2);break;
 default:return false;
 }
 n.Retire();return true;
}

}
