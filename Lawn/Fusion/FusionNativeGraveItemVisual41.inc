bool NativeVisuals::EnsureGraveItem41(std::string&error)
{
 if(!mImpl||!mImpl->app){error="Source Grave board-owned visual cache unavailable";return false;}
 try{for(unsigned i=0;i<10;++i){if(mImpl->sourceGraves41[i])continue;
  const auto path=mImpl->root/("grid-grave-source41-"+std::to_string(i))/"animation.json";const auto source=ReadPackage(path);
  if(source.at("sourcePrefab")!="Resources/griditem/grave/Graves_"+std::to_string(i)+".prefab"||
     source.at("nodes").size()!=4||source.at("sprites").size()!=2||!source.at("ignoredBindings").empty()||!source.at("deferredComponents").empty()||!source.at("colliders").empty())throw std::runtime_error("Actual normal source Grave hierarchy differs");
  auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);
  if(model->GetStateDurationSeconds("raise")!=.6666667f)throw std::runtime_error("Source Grave raise clip differs");
  mImpl->sourceGraves41[i]=std::move(model);
 }error.clear();return true;}catch(const std::exception&ex){error=ex.what();return false;}
}
bool NativeVisuals::DrawGraveItem41(Sexy::Graphics*g,GridItem*item)const
{
 if(!g||!mImpl||!item||item->mDead||!item->mFusionGraveItem41.ready||!NativeSourceGraveItem41Valid(item->mFusionGraveItem41))return false;
 const auto&state=item->mFusionGraveItem41;const auto&model=mImpl->sourceGraves41[state.variant];if(!model)return false;
 const auto*c=GetNativeContext(item->mBoard);if(!c)return false;
 FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(item->mBoard))};
 options.maskScope=(uint64_t(c->epoch)<<32)|item->mNetId;
 const float seconds=float(item->mGridItemCounter)*.01f;if(seconds<.25f)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{"idle",0,seconds/.25f};
 std::vector<FusionAnimationMask> masks;if(!model->CollectMasks(g,item->mPosX,item->mPosY,1,"raise",seconds,nullptr,-1,1,&options,masks))return false;
 std::vector<FusionMask269View> views;for(const auto&mask:masks)views.push_back(mask.View());
 model->DrawPose(g,item->mPosX,item->mPosY,1,"raise",seconds,nullptr,-1,1,&options);
 for(const auto&rise:state.rises){if(!c->zombieVisuals||!c->zombieVisuals->DrawGravePreview41(g,rise.kind,item->mPosX,item->mPosY-rise.offsetY*GetNativeFusionPixelsY(item->mBoard),float(kFusionBasePixelsX),float(GetNativeFusionPixelsY(item->mBoard)),views,options.maskScope))return false;}
 return true;
}
bool EnsureNativeSourceGraveItemVisuals41(Board*b,std::string*error)
{auto*c=GetNativeContext(b);std::string why;const bool ok=c&&c->visuals&&c->visuals->EnsureGraveItem41(why);if(error)*error=why;return ok;}
bool DrawNativeSourceGraveItem41(GridItem*item,Sexy::Graphics*g)
{const auto*c=item?GetNativeContext(item->mBoard):nullptr;return c&&c->visuals&&c->visuals->DrawGraveItem41(g,item);}
