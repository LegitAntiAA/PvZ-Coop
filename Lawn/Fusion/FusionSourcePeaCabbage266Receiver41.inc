namespace {
// Actual Bullet_peaCabbage: full-generation CheckZombie HashSet and one
// descending bounce; get_Ignore is literal false, not a penetration alias.
bool PeaCabbage266Impact41(Projectile*p,Zombie*z)
{
 if(!p||p->mDead||p->mNetGhost||p->mApp->NetIsClient())return true;
 LobberOps41 n(p,z);if(!n.Preflight())return true;
 if(!z){n.Effect(0);n.Sound(0,3);n.Retire();return true;}
 auto*c=GetNativeContext(n.board);if(!c||!RememberFusionRollingHit(c->rollingHits,n.uid,n.target.uid))return true;
 GetNativeProjectileData(p)->hitLatched=true;n.Damage(1,n.base);if(!n.P())return true;
 n.Effect(0);n.MaterialSound();if(!(p=n.P()))return true;auto*d=GetNativeProjectileData(p);
 if(!d->sourcePeaCabbageBounced41&&p->mVelZ>0){d->sourcePeaCabbageBounced41=true;p->mVelX*=.4f;p->mVelZ/= -3.f;d->hitLatched=false;return true;}
 p->Die();return true;
}
}
