namespace {
bool CanSourceSquashResidue41(const LobberOps41&n)
{return n.P()&&n.kind==186&&n.report==1343&&CanEmitNativeSourceLobberCopy41(n.board,59,n.report,n.base,n.enhanced)&&
 EnsureNativeWorldRemainder269Assets(n.board,NativeWorldRemainder269Family::SquashResidue41,0)&&
 n.board->mProjectiles.mSize<n.board->mProjectiles.mMaxSize;}
Projectile* CreateSourceSquashResidue41(const LobberOps41&n)
{
 if(!CanSourceSquashResidue41(n))return nullptr;
 // The exact prefab child0 Sprite has localPosition(0,0,0). Its clone keeps
 // that world root; only its sprite Y-scale is flattened by.25 (visual tail).
 auto*p=CreateNativeAuxiliary269Carrier(n.board,n.row,n.x,n.y);if(!p)return nullptr;
 auto*s=EditNativeWorldRemainder269AuxState(p,true);if(!s){p->Die();return nullptr;}
 *s={};s->family=NativeWorldRemainder269Family::SquashResidue41;
 s->instanceToken=n.board->mProjectiles.DataArrayGetID(p);s->squashResidue41={true,n.base,n.report,n.enhanced};return p;
}
}
bool UpdateNativeSourceSquashResidue41(Projectile*p)
{
 const auto*s=GetNativeWorldRemainder269AuxState(p);
 if(!s||s->family!=NativeWorldRemainder269Family::SquashResidue41)return false;
 if(p->mDead||p->mNetGhost||!p->mApp||p->mApp->NetIsClient()||p->mApp->mBoard!=p->mBoard||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return true;
 const auto*c=GetNativeContext(p->mBoard);if(!c||c->adventureTeardown||s->instanceToken!=p->mBoard->mProjectiles.DataArrayGetID(p)||!SourceSquashResidue41Valid(s->squashResidue41)||!s->squashResidue41.ready)return true;
 EditNativeWorldRemainder269AuxState(p)->ageTicks=p->mProjectileAge;if(p->mProjectileAge<100)return true;
 // AUX deliberately has no NativeProjectileData/BulletID.
 auto*app=p->mApp;auto*b=p->mBoard;const auto serial=GetNativeContextLifetimeSerial41(b);const auto epoch=c->epoch;
 const auto captured=s->squashResidue41;
 const float x=p->mPosX+20,y=p->mPosY+20,baseline=y;const int row=p->mRow;
 // Consume the one native generation before any recursive damage callback.
 p->Die();if(app->mBoard!=b||GetNativeContextLifetimeSerial41(b)!=serial||!GetNativeContext(b)||GetNativeContext(b)->epoch!=epoch)return true;
 FusionLobberLaunch launch;launch.spawn={x,y-.7*GetNativeFusionPixelsY(b)};
 auto*q=EmitNativeSourceLobberCopy41(b,row,baseline,launch,59,captured.damage,captured.report,captured.melonSputter);
 if(q){LobberOps41 child(q,nullptr);(void)ApplyNativeGeneratedLobber41Impact(q,nullptr);
  if(auto*remaining=child.P())remaining->Die();} // Source calls HitLand immediately; no moving echo survives.
 return true;
}
