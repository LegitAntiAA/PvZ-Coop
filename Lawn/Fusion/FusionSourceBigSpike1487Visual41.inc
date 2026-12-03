// Pure visual child instances: no MonoBehaviour, collider or independent update.
bool NativeVisuals::EnsureBigSpike1487(std::string&error){
 if(!mImpl){error="missing native visual cache";return false;}if(mImpl->bigSpike1487){error.clear();return true;}
 try{
  const auto path=mImpl->root/"aux-source41-big-spike1487"/"animation.json";const auto source=ReadPackage(path);
  if(source.at("sourcePrefab")!="Resources/plants/caltrop/spikerock/bigspikerock/BigSpike.prefab"||!source.at("ignoredBindings").empty()||!source.at("deferredComponents").empty()||!source.at("nonRenderingComponents").empty())throw std::runtime_error("source BigSpike hierarchy differs");
  auto model=std::make_unique<FusionAnimation>();LoadAnimation(*model,mImpl->app,path,{},&source);
  if(model->GetStateLayer("shoot")!=0||model->GetStateSpeed("shoot",0)!=1||std::abs(model->GetStateDurationSeconds("shoot",1)-.4f)>1e-6f||!model->GetEvents("shoot").empty())throw std::runtime_error("source BigSpike shoot sample differs");
  mImpl->bigSpike1487=std::move(model);error.clear();return true;
 }catch(const std::exception&ex){error=ex.what();return false;}
}
bool NativeVisuals::DrawBigSpikes1487(Sexy::Graphics*g,Plant*p,int row)const{
 if(!mImpl||!mImpl->bigSpike1487||!g||!IsNativeSourceBigSpike1487_41(p)||p->mDead||mImpl->Held(p))return false;
 const auto*d=GetNativePlantData(p);float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"",x,y))return false;
 FusionAnimationDrawOptions options;options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(GetNativeFusionPixelsY(p->mBoard))};
 for(const auto&s:d->sourceBigSpikes1487_41)if(s.created&&s.attacking&&s.row==row)
  mImpl->bigSpike1487->DrawPose(g,x+s.localX-p->mX,y+s.localY-p->mY,1,"shoot",std::clamp(s.elapsed/.4f,0.f,1.f)*.4f,nullptr,-1,1,&options);
 return true;
}
bool EnsureNativeSourceBigSpike1487Visual41(Board*b){
 auto*c=GetNativeContext(b);std::string error;const bool ready=c&&c->visuals&&c->visuals->EnsureBigSpike1487(error);
 if(!ready)LawnNet::NetTrace("Fusion source BigSpike1487 resource unavailable: %s",error.c_str());return ready;
}
bool DrawNativeSourceBigSpike1487Visual41(Sexy::Graphics*g,Plant*p,int row){const auto*c=GetNativeContext(p?p->mBoard:nullptr);return c&&c->visuals&&c->visuals->DrawBigSpikes1487(g,p,row);}
