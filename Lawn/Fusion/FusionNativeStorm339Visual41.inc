// Source339.BindArmPose/AlignArmPose: exact shoulder/elbow/wrist/grip anchors.
// Every query shares the body's real graph sample and fade; no new pose clock.
static bool StormArmPose33941(const ZombieModel&m,FusionAnimationDrawOptions&o,const char*state,float seconds)
{
 using P=SourceStormPoint33941;using M=std::array<float,6>;
 const auto point=[](const M&m,P p){return P{m[0]*p.x+m[2]*p.y+m[4],m[1]*p.x+m[3]*p.y+m[5]};};
 const auto inverse=[](const M&m,P p,P&out){const double det=double(m[0])*m[3]-double(m[1])*m[2];if(std::abs(det)<1e-12)return false;
  const double x=p.x-m[4],y=p.y-m[5];out={float((m[3]*x-m[2]*y)/det),float((-m[1]*x+m[0]*y)/det)};return true;};
 const auto matrix=[&](const char*path,M&out,bool rest=false){auto options=o;options.restPoseOnly=rest;if(rest){options.nodeWorldPositions.clear();options.baseBlend.reset();}
  return m.animation.TryGetNodeTransform(path,out,rest?nullptr:state,rest?0:seconds,nullptr,-1,1,&options);};
 struct Binding {const char*root,*lower,*hand;P pivot,elbow,lowerElbow,wrist,handWrist;};
 static constexpr Binding binds[]={
  {"Zombie_polevaulter_body/Zombie_polevaulter_outerarm_upper","Zombie_polevaulter_body/Zombie_polevaulter_outerarm_lower","Zombie_polevaulter_body/Zombie_outerarm_hand",{.04f,.32f},{.04f,-.34f},{.205f,.4f},{-.14f,-.3f},{0,.355f}},
  {"Zombie_polevaulter_body/Zombie_polevaulter_innerarm_upper","Zombie_polevaulter_body/Zombie_polevaulter_innerarm_lower","Zombie_polevaulter_body/Zombie_polevaulter_innerhand",{.27f,.035f},{-.27f,-.055f},{.13f,-.46f},{.065f,.48f},{.065f,-.285f}}
 };
 for(const auto&b:binds){M initial,parentInitial,parent,current;P anchor;
  if(!matrix(b.root,initial,true)||!matrix("Zombie_polevaulter_body",parentInitial,true)||!inverse(parentInitial,point(initial,b.pivot),anchor)||!matrix("Zombie_polevaulter_body",parent)||!matrix(b.root,current))return false;
  const P desired=point(parent,anchor);o.nodeWorldPositions.push_back({b.root,desired.x-current[0]*b.pivot.x-current[2]*b.pivot.y,desired.y-current[1]*b.pivot.x-current[3]*b.pivot.y});
  M upper,lower,hand;if(!matrix(b.root,upper)||!matrix(b.lower,lower))return false;
  const auto a=point(upper,b.elbow),c=point(lower,b.lowerElbow);o.nodeWorldPositions.push_back({b.lower,lower[4]+a.x-c.x,lower[5]+a.y-c.y});
  if(!matrix(b.lower,lower)||!matrix(b.hand,hand))return false;const auto d=point(lower,b.wrist),e=point(hand,b.handWrist);
  o.nodeWorldPositions.push_back({b.hand,hand[4]+d.x-e.x,hand[5]+d.y-e.y});
 }
 M first,second,weapon,grip;if(!matrix(binds[0].hand,first)||!matrix(binds[1].hand,second)||!matrix("Weapon",weapon)||!matrix("Weapon/Grip",grip))return false;
 P gripLocal;if(!inverse(weapon,{grip[4],grip[5]},gripLocal))return false;
 const auto a=point(first,{-.035f,-.07f}),b=point(second,{0,.03f});const float t=Storm339Clamp01((2.85f-gripLocal.x)/2.85f);const auto target=Storm339Lerp(a,b,t);
 o.nodeWorldPositions.push_back({"Weapon",target.x-(grip[4]-weapon[4]),target.y-(grip[5]-weapon[5])});return true;
}
static void PrepareStormBall33941(LawnApp*app,ZombieModel&m)
{
 // Exact source ShowBallLightning Texture2D96^2: white RGB, alpha
 // Pow(Clamp01(1-distance((x,y),(47.5,47.5))/47.5),1.5). No asset alias.
 m.stormBall33941=std::make_unique<Sexy::MemoryImage>(app);m.stormBall33941->Create(96,96);auto*bits=m.stormBall33941->GetBits();if(!bits)throw std::runtime_error("Source339 procedural ball texture allocation failed");
 for(int y=0;y<96;++y)for(int x=0;x<96;++x){const float px=(x-47.5f)/47.5f,py=(y-47.5f)/47.5f;
  const float a=std::pow(Storm339Clamp01(1.f-std::sqrt(px*px+py*py)),1.5f);bits[y*96+x]=(uint32_t(std::lround(a*255))<<24)|0xffffffU;}
 m.stormBall33941->BitsChanged();m.stormBall33941->SetImageMode(true,true);
}
static bool DrawStorm33941(Sexy::Graphics*graphics,Zombie*z,const ZombieModel&m,const Pose316&pose)
{
 const auto*d=GetNativeSourceZombieData(z);if(!d||!m.stormBall33941)return false;const auto&s=d->sourceStorm33941;
 if(pose.visible&&(!s.ready||s.skill!=10))m.animation.DrawPose(graphics,pose.rootX-z->mX,pose.rootY-z->mY,pose.pixels/100,pose.state,pose.seconds,nullptr,-1,1,&pose.options);
 if(s.thrownPresent){
  float gx=0,gy=0,x=0,y=0;if(!NativeSourceGroundAnchor313(z,gx,gy)||!NativeSourcePointToBoard313(z->mBoard,z->mRow,gy,s.weapon.x,s.weapon.y,x,y))return false;
  auto copy=m.options;copy.rootFlipX=false;copy.rootScaleMultiplier=2;copy.spritePathPrefix="Weapon";
  copy.nodeLocalRotations.push_back({"Weapon",{s.weaponRotation.x,s.weaponRotation.y,s.weaponRotation.z,s.weaponRotation.w}});copy.nodeWorldPositions.push_back({"Weapon",0,0});
  // Instantiate copies the real Weapon subtree at its throw marker. It has no
  // child Animator; never let the parent's later raise/pickup clip animate it.
  m.animation.DrawPose(graphics,x-z->mX,y-z->mY,kPixelsPerSourceUnit/100,"throw",.8683333f,nullptr,-1,1,&copy);
 }
 if(!s.dead&&(s.skill==10||(s.ballFadeTime>=0&&s.ballFadeTime<.16f))){
  float x=0,y=0;if(!GetNativeSourceZombie269NodePoint(z,"Shadow",x,y))return false;
  const float fade=s.ballFadeTime<0?1:Storm339Clamp01(1-s.ballFadeTime/.16f),scale=(.55f+.45f*Storm339Clamp01(s.ballAge/.12f))*(1+.065f*std::sin(s.ballAge*27));
  Sexy::Graphics g(*graphics);g.SetColorizeImages(true);
  for(int n=0;n<2;++n){const float size=(n?.85f:2.3f)*scale*kPixelsPerSourceUnit;const int side=(std::max)(1,int(std::lround(size)));
   g.SetColor(n?Sexy::Color(224,247,255,int(fade*255)):Sexy::Color(51,166,255,int(fade*.85f*255)));
   g.DrawImage(m.stormBall33941.get(),int(std::lround(x-z->mX-size*.5f)),int(std::lround(y-z->mY-.75f*kPixelsPerSourceUnit-size*.5f)),side,side);}
 }
 return true;
}
