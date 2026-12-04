Projectile* CreateNativeSourceSetBulletChild41(Board*b,int row,float x,float y,uint16_t kind,int raw)
{
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||
    row<0||row>=GetNativeFusionRowCount(b)||raw<0||!std::isfinite(x)||!std::isfinite(y))return nullptr;
 FusionLobberLaunch launch{};launch.spawn={x,y};
 // Bootstrap only: the source caller immediately performs its actual SetSpeed.
 launch.accelerationY=9.81*GetNativeFusionPixelsY(b)*.0001;
 if(FindGeneratedLobber41(kind)||FindGeneratedKernel41(kind)||FindFusionSource41LobberProjectileProfile(kind))
    return EmitLobberChild(b,row,NativeSourceLobberShadowY41(b,x,row),launch,kind,raw,false,0,true,-1,nullptr,.4f,true);
 if(kind==247)return CreateNativeSourceLunarEssence247_41(b,row,x,y,raw,8);
 if(kind==166)return CreateNativeSourceDefault166Way8_41(b,row,x,y,raw);
 Projectile*p=nullptr;
 if(kind==152)p=EmitNativeSourceDoomThrow152_41(b,row,launch,raw,-1);
 else if(kind==143)p=CreateNativeIceSword14341(b,row,x,y,x,y,raw,false);
 else if(kind==101)p=CreateNativeSourceSnowBall41(b,row,x,y,raw,8,false);
 else return CreateNativeSourceSetBulletSpecial1369_41(b,row,x,y,kind,raw);
 if(!p)return nullptr;
 // These exact existing class factories already use fromType−1 and no owner.
 // Native copied-damage provenance prevents a second source attack modifier.
 auto*d=GetNativeProjectileData(p);if(!d||d->kind!=kind||d->sourceFromType41!=-1||d->sourceMovingWay41!=8){p->Die();return nullptr;}
 d->sourceCapturedAttack41=true;return p;
}
