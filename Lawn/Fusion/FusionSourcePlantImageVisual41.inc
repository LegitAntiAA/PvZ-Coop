// Image-only Source prefab cloning: no Plant, projectile, collider or gameplay factory.
bool NativeVisuals::EnsureSourcePlantImage41(uint16_t kind,std::string&error){
 if(!mImpl||!FusionFindPlant(kind)){error="source image kind unavailable";return false;}if(mImpl->sourcePlantImages41.contains(kind)){error.clear();return true;}
 try{auto next=std::make_unique<Impl::SourcePlantImage41>();const auto path=mImpl->root/("plant-source41-"+std::to_string(kind))/"animation.json";const auto source=ReadPackage(path);std::vector<int64_t>particles;
  for(const auto&c:source.at("nonRenderingComponents"))if(c.at("typeId")==198||c.at("typeId")==199)particles.push_back(c.at("fileId").get<int64_t>());
  // 4516B0 calls DestoryParticle; image-only mode never binds their scripts.
  // For animated Almanac images these PS remain a cosmetic presentation tail.
  LoadAnimation(next->animation,mImpl->app,path,particles,&source);next->state=next->animation.GetDefaultStateName();
  const auto&shadow=source.at("anchors").at("shadow");next->axisPath=shadow.value("path",std::string("Shadow"));next->shadowX=shadow.at("x").get<float>();next->shadowY=shadow.at("y").get<float>();
  for(const auto&sprite:source.at("sprites"))next->spritePaths.push_back(source.at("nodes").at(sprite.at("node").get<int>()).at("path").get<std::string>());
  const auto&controller=source.at("controller");const auto&layers=controller.at("layers");for(size_t layer=1;layer<layers.size();++layer){const auto&l=layers[layer];const float weight=l.value("defaultWeight",1.f);if(weight<=0)continue;const auto id=l.at("defaultState");for(const auto&s:controller.at("states"))if(s.at("id")==id){FusionAnimationDrawOptions::ExtraState x{s.at("name").get<std::string>(),0,int(layer)};x.weight=weight;next->layers.push_back(std::move(x));break;}}
  if(kind==3){const std::set<int64_t>expected={198336590748365959LL,199256069497284392LL,198313026266067498LL,199621510681728303LL};if(std::set<int64_t>(particles.begin(),particles.end())!=expected)throw std::runtime_error("source Wallnut image PS identities differ");next->previewHidden={"Wallnut_cracked1/NutDust","Wallnut_cracked2/NutDust"};}
  mImpl->sourcePlantImages41.emplace(kind,std::move(next));error.clear();return true;
 }catch(const std::exception&e){error=e.what();return false;}
}
bool NativeVisuals::DrawSourcePlantImage41(Sexy::Graphics*g,uint16_t kind,float x,float y,float scale,float alpha,float seconds,bool preview)const{
 if(!mImpl||!g||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(scale)||scale<0||!std::isfinite(alpha)||alpha<0||alpha>1||!std::isfinite(seconds)||seconds<0)return false;
 const auto it=mImpl->sourcePlantImages41.find(kind);if(it==mImpl->sourcePlantImages41.end())return false;const auto&v=*it->second;FusionAnimationDrawOptions options;
 options.useBoardBasis=true;options.boardBasis={float(kFusionBasePixelsX),0,0,-float(mImpl->app->mBoard?GetNativeFusionPixelsY(mImpl->app->mBoard):kFusionBasePixelsY)};
 if(preview){options.hiddenNodePaths=v.previewHidden;options.hiddenNodePaths.push_back(v.axisPath);for(const auto&path:v.spritePaths)options.spriteColorOverrides.push_back({path,{1,1,1,alpha}});options.sortingGroupOverrides.push_back({"",0,30000});seconds=0;}
 else options.spriteAlphaOverride41=alpha;
 options.extraStates=v.layers;for(auto&layer:options.extraStates)layer.elapsedSeconds=seconds;
 // Source preview outer container scales around its aligned axis; prefab rootScale stays authored once.
 v.animation.DrawPose(g,x-v.shadowX*float(kFusionBasePixelsX)*scale,y+v.shadowY*float(mImpl->app->mBoard?GetNativeFusionPixelsY(mImpl->app->mBoard):kFusionBasePixelsY)*scale,scale,v.state.empty()?nullptr:v.state.c_str(),seconds,nullptr,-1,1,&options);return true;
}
void NativeVisuals::PrepareSourcePlantImages41(Board*b){if(!mImpl||!b||b->mApp!=mImpl->app)return;const auto*c=GetNativeContext(b);if(!c)return;std::set<uint16_t>needed;std::set<uint32_t>owners;const uint64_t now=GetTickCount64(),lifetime=GetNativeContextLifetimeSerial41(b);
 for(const auto&[uid,d]:c->plants){const auto*p=b->mPlants.DataArrayTryToGet(uid);if(!p||p->mDead||!FusionUsesSource41Plant(d.kind)||!SourceVisualPlantPair41Kind(d.kind))continue;const auto&s=d.sourceVisualPlantPair41;
  if(d.kind==217){owners.insert(uid);auto&clock=mImpl->sourceHoloImageClock41[uid];if(clock.token!=d.instanceToken||clock.epoch!=c->epoch||clock.lifetime!=lifetime){clock={};clock.token=d.instanceToken;clock.epoch=c->epoch;clock.lifetime=lifetime;}clock.startMs.resize(s.holographicImages.size(),now);needed.insert(s.holographicImages.begin(),s.holographicImages.end());}
  else for(const auto&m:s.materials)needed.insert(m.kind);
 }
 std::erase_if(mImpl->sourceHoloImageClock41,[&](const auto&p){return !owners.contains(p.first);});for(auto kind:needed){std::string error;if(!EnsureSourcePlantImage41(kind,error)){if(mImpl->sourceImageErrors41.insert(kind).second)LawnNet::NetTrace("Source runtime-image kind=%u unavailable: %s",kind,error.c_str());}else mImpl->sourceImageErrors41.erase(kind);}
 std::erase_if(mImpl->sourcePlantImages41,[&](const auto&p){return !needed.contains(p.first);});
}
void NativeVisuals::DrawSourceVisualPlantPairImages41(Sexy::Graphics*g,Plant*p)const{if(!mImpl||!g||!p||p->mDead)return;const auto*d=GetNativePlantData(p);if(!d||!FusionUsesSource41Plant(d->kind)||!SourceVisualPlantPair41Kind(d->kind))return;const auto&s=d->sourceVisualPlantPair41;const float px=float(kFusionBasePixelsX),py=float(GetNativeFusionPixelsY(p->mBoard));
 if(d->kind==217){float x=0,y=0;if(!GetNativeSourcePlantNodePoint(p,"Shadow",x,y))return;const auto clock=mImpl->sourceHoloImageClock41.find(p->mBoard->mPlants.DataArrayGetID(p));const uint64_t now=GetTickCount64();
  for(size_t i=0;i<s.holographicImages.size();++i){float seconds=0;if(clock!=mImpl->sourceHoloImageClock41.end()&&clock->second.token==d->instanceToken&&i<clock->second.startMs.size())seconds=float(now-clock->second.startMs[i])*.001f;(void)DrawSourcePlantImage41(g,s.holographicImages[i],x-p->mX,y-p->mY,1,.6f,seconds,false);}return;
 }
 if(!s.started||s.mixedElapsed<0)return;const float t=(std::clamp)(s.mixedElapsed,0.f,1.f),smooth=t*t*(3-2*t),scale=1-.5f*smooth;constexpr float rad=.01745329238474369f;
 for(const auto&m:s.materials){const float radius=m.radius+(0-m.radius)*smooth,a=m.angle+120.f*s.mixedElapsed*rad;const float x=s.centerX+std::cos(a)*radius*px,y=s.centerY-std::sin(a)*radius*py;
  // Returned CreatePlantPreview outer container has SortingGroup but no SpriteRenderer: its coroutine's TryGetComponent root-alpha branch does not run. Children retain white/.5.
  (void)DrawSourcePlantImage41(g,m.kind,x-p->mX,y-p->mY,scale,.5f,0,true);}
}
