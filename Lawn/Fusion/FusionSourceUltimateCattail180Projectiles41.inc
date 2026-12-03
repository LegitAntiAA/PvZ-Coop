// Bullet_ultimateCattail436B20/436BD0. Movement/search remain the genuine
// shared Bullet.TrackUpdate implementation; these are its own virtual impacts.
bool UltimateCattail180Hit41(Projectile*p,Zombie*z){
 const auto*d=GetNativeProjectileData(p);if(!d||!d->sourceRevision41||d->kind!=180)return false;
 if(p->mDead||p->mNetGhost||p->mApp->NetIsClient()||!NativeSourceDamage41WorldSupported(p->mBoard))return true;
 if(d->hitLatched)return true;SourceTrackKey41 key(p);NativePoisonRecipient41 target;
 if(z&&!CaptureNativePoisonRecipient41(z,target))return true;GetNativeProjectileData(p)->hitLatched=true;
 if(z){
  (void)SetNativeSourceJalaedAllocated41(target);z=ResolveNativePoisonRecipient41(target);if(!key.Same()||!z)return true;
  (void)ApplyNativeSourceKnockBackAllocated41(target,GetNativeFusionZombieStatus(z)==10?.3f:.2f,2);
 }
 p=key.P(true);if(!p)return true;d=GetNativeProjectileData(p);int row=p->mRow;if(z){z=ResolveNativePoisonRecipient41(target);if(!z)return true;row=z->mRow;}
 const float x=p->mPosX+20,y=p->mPosY+p->mPosZ+20;const int raw=d->damage,report=d->sourceFromType41;
 (void)ApplyNativeSourceCherry269ExplosionAt(key.board,x,y,row,5,report,raw);
 if((p=key.P(true))&&!p->mDead)p->Die();return true;
}
