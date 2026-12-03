bool NativeVisuals::EnsureScaryPotGoldGrid220_41(std::string&error)
{
 if(!mImpl||!mImpl->app){error="Source ScaryPot_gold board visual cache unavailable";return false;}
 try{
  if(!mImpl->sourceScaryGold22041){const auto path=mImpl->root/"grid-source41-scarypot-gold"/"animation.json";const auto source=ReadPackage(path);
   if(source.at("sourcePrefab")!="Resources/griditem/scarypot/ScaryPot_gold.prefab"||source.at("nodes").size()!=16||source.at("sprites").size()!=6||!source.at("ignoredBindings").empty())throw std::runtime_error("Actual source ScaryPot_gold hierarchy differs");
   auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);mImpl->sourceScaryGold22041=std::move(model);
  }
  if(!mImpl->sourceScaryGoldHammer22041){const auto path=mImpl->root/"source41-scarypot-hammer"/"animation.json";const auto source=ReadPackage(path);
   if(source.at("sourcePrefab")!="Resources/_other/gamehammer/Hammer.prefab"||source.at("nodes").size()!=2||source.at("sprites").size()!=1||!source.at("ignoredBindings").empty()||!source.at("deferredComponents").empty())throw std::runtime_error("Actual source Hammer hierarchy differs");
   auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);if(model->GetStateDurationSeconds("hammer")!=.26666668f)throw std::runtime_error("Actual source Hammer clock differs");mImpl->sourceScaryGoldHammer22041=std::move(model);
  }error.clear();return true;
 }catch(const std::exception&ex){error=ex.what();return false;}
}
bool NativeVisuals::DrawScaryPotGoldGrid220_41(Sexy::Graphics*g,GridItem*item)const
{
 if(!g||!mImpl||!item||item->mDead||!SourceScaryPotGoldGrid220_41Valid(item->mFusionScaryGold22041)||!item->mFusionScaryGold22041.ready||!mImpl->sourceScaryGold22041||!mImpl->sourceScaryGoldHammer22041)return false;
 const auto*c=GetNativeContext(item->mBoard);if(!c)return false;const auto&s=item->mFusionScaryGold22041;
 FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(item->mBoard))};options.maskScope=(uint64_t(c->epoch)<<32)|item->mNetId;
 const float seconds=float(item->mGridItemCounter)*.01f;
 // Ordinary allScaryPotShow=false. Own source Sprite/TRS/active hierarchy is
 // retained; deferred198/199 are the prefab's pure cosmetic particle systems.
 mImpl->sourceScaryGold22041->DrawPose(g,item->mPosX,item->mPosY,1,"hide",seconds,nullptr,-1,1,&options);
 if(s.invokePending||s.hit)mImpl->sourceScaryGoldHammer22041->DrawPose(g,item->mPosX+.2f*kFusionBasePixelsX,item->mPosY-.3f*float(GetNativeFusionPixelsY(item->mBoard)),1,"hammer",.25f-s.remaining,nullptr,-1,1,&options);
 return true;
}
bool EnsureNativeSourceScaryPotGoldGrid220_41(Board*b,std::string*error)
{auto*c=GetNativeContext(b);std::string why;const bool ok=c&&c->visuals&&c->visuals->EnsureScaryPotGoldGrid220_41(why);if(error)*error=why;return ok;}
bool DrawNativeSourceScaryPotGoldGrid220_41(GridItem*item,Sexy::Graphics*g)
{const auto*c=item?GetNativeContext(item->mBoard):nullptr;return c&&c->visuals&&c->visuals->DrawScaryPotGoldGrid220_41(g,item);}
