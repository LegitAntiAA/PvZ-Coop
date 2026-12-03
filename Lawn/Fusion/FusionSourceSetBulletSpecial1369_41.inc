// Fresh SetBullet actual classes only; no emitter-kind substitution.
Projectile* CreateNativeSourceDefault187Way8_41(Board*,int,float,float,int);
Projectile* CreateNativeSourceDefault224Way8_41(Board*,int,float,float,int);
Projectile* CreateNativeSourceSetBulletSpecial1369_41(Board*b,int row,float x,float y,uint16_t kind,int raw){
 if(kind==187)return CreateNativeSourceDefault187Way8_41(b,row,x,y,raw);
 if(kind==224)return CreateNativeSourceDefault224Way8_41(b,row,x,y,raw);
 switch(kind){case 1:case 3:case 7:case 29:case 115:case 164:case 263:break;default:return nullptr;}
 if(!b||!b->mApp||b->mApp->mBoard!=b||b->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(b)||row<0||row>=GetNativeFusionRowCount(b)||raw<0||!std::isfinite(x)||!std::isfinite(y)||b->mProjectiles.mSize>=b->mProjectiles.mMaxSize)return nullptr;
 NativeProjectileData data;data.kind=kind;data.damage=raw;
 if(!PrepareNativeProjectileSource41(data,-1,8))return nullptr;data.sourceCapturedAttack41=true;
 if(!NativeProjectileMetadataValid(data,PROJECTILE_PEA,MOTION_LOBBED)||!EnsureNativeProjectileVisuals(b,kind))return nullptr;
 auto*p=b->AddProjectile(int(x-20),int(y-20),Board::MakeRenderOrder(RENDER_LAYER_PROJECTILE,row,0),row,PROJECTILE_PEA);if(!p)return nullptr;
 p->mMotionType=MOTION_LOBBED;p->mPosX=x-20;p->mPosY=y-20;p->mPosZ=p->mVelZ=0;p->mVelX=p->mVelY=0;p->mAccZ=14.715f*float(GetNativeFusionPixelsY(b))*.0001f;
 p->mRotation=p->mRotationSpeed=0;p->mNumPierced=0;p->mShadowY=GetNativeSourceBulletLandY41(b,x,row);p->mX=int(p->mPosX);p->mY=int(p->mPosY);
 if(kind==115)p->mVelX=RandRangeFloat(1.8f,2.f)*float(kFusionBasePixelsX)*.01f;
 if(!AttachNativeProjectile(b,p,data)){p->Die();return nullptr;}return p;
}
bool ApplyNativeSourceCabbagePuffPotato7Hit1369_41(Projectile*p,Zombie*z){
 const auto*d=GetNativeProjectileData(p);if(!d||d->kind!=7||!NativeCabbageFume1369Copy41(*d))return false;
 if(NativeSourceCabbageFume1369HitBlocked41(p,z))return true;NativeSourceThrowHit1369Scope41 scope(p,z);
 if(!Host(p)||p->mDead)return true;SourcePuffShooter41Call call(p,z);FusionSource41ImpactSoundPlan sounds;
 if(z&&(!SourcePlainPeaSound41(z,8,sounds)||!CanApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false)))return true;
 if(z)(void)ApplyNativeSourceProjectileDamage41(p,z,0,call.raw,call.report,false);if(!call.Same())return true;
 // Exact PS15 has no pinned4.1 binding here; pure particle tail is deferred.
 if(z){for(unsigned i=0;i<sounds.groups;++i)LawnNet::NetPlaySourceSound284(call.app,uint16_t(sounds.first[i]+RandRangeInt(0,sounds.count[i]-1)),.5f,1.f);}
 else LawnNet::NetPlaySourceSound284(call.app,uint16_t(RandRangeInt(0,2)),.5f,1.f);
 if(auto*q=call.P())Retire(q);return true;
}
