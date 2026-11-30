namespace {
void StartSourceFloatingRain41(Plant*p)
{
 auto*d=GetNativePlantData(p);int attack=0;float rootX=0,rootY=0,shootX=0,shootY=0;
 if(!GetNativeSourceAttackDamage41(p,attack)||!GetNativeSourcePlantNodePoint(p,"",rootX,rootY)||!GetNativeSourcePlantNodePoint(p,"Body/Mouth/Shoot",shootX,shootY)||d->sourceFumeRain41.size()>=65535)return;
 // Mathf.RoundToInt(float(currentAttack)*.25): midpoint-to-even, then max(0).
 const float value=float(attack)*.25f,base=std::floor(value),fraction=value-base;
 if(!std::isfinite(value)||base<0||base>=float((std::numeric_limits<int>::max)()))return;
 int raw=int(base);if(fraction>.5f||(fraction==.5f&&(raw&1)))++raw;
 d->sourceFumeRain41.push_back({rootX,shootY,raw,0,15});
}
void UpdateSourceFloatingRain41(Plant*p)
{
 const auto*data=GetNativePlantData(p);if(!data||data->kind!=1492||!FusionUsesSource41Plant(1492)||p->mDead||p->mNetGhost||p->mApp->NetIsClient()||p->mBoard->mPaused||p->mApp->mGameScene!=SCENE_PLAYING)return;
 NativePlant41Key key;if(!TryBindNativePlant41(p,key))return;auto*d=GetNativePlantData(p);
 // The source coroutine survives an ordinary attack/stun pause. Ownership is the real plant generation.
 for(size_t i=0;i<d->sourceFumeRain41.size();){
  auto&s=d->sourceFumeRain41[i];if(--s.wait){++i;continue;}const auto rain=s;const uint8_t wave=uint8_t(s.wave+1);
  if(wave==3)d->sourceFumeRain41.erase(d->sourceFumeRain41.begin()+i);else{s.wave=wave;s.wait=15;++i;}
  for(int n=0;n<4;++n){
   if(!(p=ResolveNativeAttributePlant41(key)))return;
   const float fraction=(std::clamp)(float(wave)*(.45f/3.f)*RandRangeFloat(1,3)*.5f,0.f,1.f);
   const float x=rain.startX+(.35f+6.5f*fraction)*float(kFusionBasePixelsX);
   const float right=float(key.board->GetCellCenterX(key.board->GetColumnCount()-1,p->mRow)+1.85*kFusionBasePixelsX);
   if(x>right)continue;
   const float land=key.board->StageHasRoof()?GetNativeFusionRoofRowY350(key.board,x,p->mRow)+50.f:float(key.board->GridToPixelY(0,p->mRow)+50);
   const float y=(std::min)(rain.cloudY-RandRangeFloat(-.08f,.08f)*float(GetNativeFusionPixelsY(key.board)),land-.9f*float(GetNativeFusionPixelsY(key.board)));
   (void)EmitNativeSourceFloatingSpore41(p,x,y,rain.damage);
  }
  if(!(p=ResolveNativeAttributePlant41(key)))return;d=GetNativePlantData(p);
 }
}
}
