// Private opt-in resource QA. Included inside NativeZombieVisual's anonymous
// namespace after ZombieModel. No actors, renderer world, events or clocks.
namespace PoseGolden377
{
uint32_t Bits(float v){return std::bit_cast<uint32_t>(v);}
template<size_t N> Json FloatBits(const std::array<float,N>& values)
{Json out=Json::array();for(float v:values)out.push_back(Bits(v));return out;}
Json Box(const FusionAnimationBoxCollider303& v)
{
    Json corners=Json::array();for(const auto& point:v.corners)corners.push_back(FloatBits(point));
    return {{"offset",FloatBits(v.localOffset)},{"size",FloatBits(v.localSize)},
        {"corners",corners},{"aabb",FloatBits(v.aabb)},{"enabled",v.enabled},
        {"trigger",v.trigger},{"nodeActive",v.nodeActive}};
}
FusionAnimationBoxCollider303 BoxSentinel()
{
    FusionAnimationBoxCollider303 v;v.localOffset={13.25f,17.5f};v.localSize={19.75f,23.25f};
    v.aabb={29.5f,31.25f,37.75f,41.5f};v.corners={{{43.25f,47.5f},{53.75f,59.25f},{61.5f,67.75f},{71.25f,73.5f}}};
    v.enabled=true;v.trigger=true;v.nodeActive=true;return v;
}
const std::array<float,6> nodeSentinel{79.25f,83.5f,89.75f,97.25f,101.5f,103.75f};

std::string Sha256(const std::string& bytes)
{
    HCRYPTPROV provider=0;HCRYPTHASH hash=0;std::array<BYTE,32> digest{};DWORD count=DWORD(digest.size());
    const bool okay=bytes.size()<DWORD(-1)&&CryptAcquireContextW(&provider,nullptr,nullptr,PROV_RSA_AES,CRYPT_VERIFYCONTEXT)&&
        CryptCreateHash(provider,CALG_SHA_256,0,0,&hash)&&
        CryptHashData(hash,reinterpret_cast<const BYTE*>(bytes.data()),DWORD(bytes.size()),0)&&
        CryptGetHashParam(hash,HP_HASHVAL,digest.data(),&count,0)&&count==digest.size();
    if(hash)CryptDestroyHash(hash);if(provider)CryptReleaseContext(provider,0);
    if(!okay)throw std::runtime_error("Pose377 package SHA256 failed");
    static constexpr char hex[]="0123456789abcdef";std::string out;
    for(BYTE byte:digest){out+=hex[byte>>4];out+=hex[byte&15];}return out;
}

Json Legacy(FusionAnimation& animation,const char* node,int64_t boxId,const char* state,
    float elapsed,float speed,const FusionAnimationDrawOptions& options)
{
    auto matrix=nodeSentinel;bool active=true;auto box=BoxSentinel();
    const bool nodeOkay=animation.TryGetNodeTransform(node,matrix,state,elapsed,nullptr,-1,speed,&options);
    const bool activityOkay=animation.TryGetNodeActivity(node,active,state,elapsed,nullptr,-1,speed,&options);
    const bool boxOkay=animation.TryGetBoxCollider303(boxId,box,state,elapsed,nullptr,-1,speed,&options);
    const bool unchanged= (nodeOkay||matrix==nodeSentinel)&&(activityOkay||active)&&
        (boxOkay||Box(box)==Box(BoxSentinel()));
    if(!unchanged)throw std::runtime_error("Pose377 legacy rejection mutated selected sentinel");
    return {{"nodeOkay",nodeOkay},{"activityOkay",activityOkay},{"boxOkay",boxOkay},
        {"matrix",FloatBits(matrix)},{"active",active},{"box",Box(box)},
        {"combinedOkay",nodeOkay&&activityOkay&&(!boxId||boxOkay)},
        {"legacyRejectionUnchanged",unchanged}};
}

// Dependent API detection lets the same QA hook compile BEFORE the proposal.
// Capture refuses a bundled implementation; check requires it. Check never
// calls wrappers which now delegate to the new core: its reference is on disk.
template<class Animation> constexpr bool Bundled()
{return requires{typename Animation::PoseQuery377;};}
template<class Animation> void Check(Animation& animation,const Json& expected,const char* node,
    int64_t boxId,const char* state,float elapsed,float speed,const FusionAnimationDrawOptions& options)
{
    if constexpr(Bundled<Animation>())
    {
        // A legacy model can have a valid node but no admitted collider. Check
        // its stored positive geometry independently of combined failure below.
        typename Animation::PoseQuery377 nodeQuery;nodeQuery.nodeTransform=nodeSentinel;
        nodeQuery.nodeActive=true;nodeQuery.collider=BoxSentinel();
        const bool nodeOkay=animation.TryGetPoseQuery377(node,0,nodeQuery,state,elapsed,nullptr,-1,speed,&options);
        if(nodeOkay!=expected.at("nodeOkay").get<bool>()||nodeOkay!=expected.at("activityOkay").get<bool>())
            throw std::runtime_error("Pose377 node-only success differs");
        if(nodeOkay)
        {
            if(FloatBits(nodeQuery.nodeTransform)!=expected.at("matrix")||nodeQuery.nodeActive!=expected.at("active").get<bool>())
                throw std::runtime_error("Pose377 node-only bits/flags differ");
        }
        else if(nodeQuery.nodeTransform!=nodeSentinel||!nodeQuery.nodeActive||Box(nodeQuery.collider)!=Box(BoxSentinel()))
            throw std::runtime_error("Pose377 node-only rejection mutated output");
        typename Animation::PoseQuery377 query;query.nodeTransform=nodeSentinel;
        query.nodeActive=true;query.collider=BoxSentinel();
        const bool okay=animation.TryGetPoseQuery377(node,boxId,query,state,elapsed,nullptr,-1,speed,&options);
        if(okay!=expected.at("combinedOkay").get<bool>())throw std::runtime_error("Pose377 bundle success differs");
        if(!okay)
        {
            if(query.nodeTransform!=nodeSentinel||!query.nodeActive||Box(query.collider)!=Box(BoxSentinel()))
                throw std::runtime_error("Pose377 bundle rejection mutated output");
            return;
        }
        if(FloatBits(query.nodeTransform)!=expected.at("matrix")||query.nodeActive!=expected.at("active").get<bool>()||
            (boxId&&Box(query.collider)!=expected.at("box")))throw std::runtime_error("Pose377 bundle bits/flags differ");
    }
    else throw std::runtime_error("Pose377 check requires bundled API; legacy implementation is still installed");
}

void Run(LawnApp* app,uint16_t kind,ZombieModel& model,const std::filesystem::path& path)
{
    const char* mode=std::getenv("PVZ_COOP_SMOKE_POSE377_MODE");if(!mode||!*mode)return;
    static std::set<uint16_t> complete;
    if(complete.contains(kind))return;
    switch(kind){case 0:case 2:case 5:case 15:case 28:case 33:case 45:case 43:case 26:break;default:return;}
    const bool capture=std::string(mode)=="capture",check=std::string(mode)=="check";
    if(!capture&&!check)throw std::runtime_error("Pose377 mode must be capture or check");
    if(capture&&Bundled<FusionAnimation>())throw std::runtime_error("Pose377 refuses capture after bundle; independent legacy build required");
    const char* directory=std::getenv("PVZ_COOP_SMOKE_POSE377_DIRECTORY");
    if(!directory||!*directory)throw std::runtime_error("Pose377 requires explicit golden directory");
    const std::filesystem::path root=std::filesystem::u8path(directory);
    if(!root.is_absolute())throw std::runtime_error("Pose377 golden directory must be absolute");
    const auto target=root/(app->NetIsClient()?"client":"host")/("kind-"+std::to_string(kind)+".json");
    if(capture&&std::filesystem::exists(target))throw std::runtime_error("Pose377 will not overwrite existing legacy golden");
    FusionAssetInputStream stream(path,std::ios::binary);if(!stream)throw std::runtime_error("Pose377 cannot read loaded package");
    const std::string bytes((std::istreambuf_iterator<char>(stream)),{});const auto package=Json::parse(bytes);
    std::map<std::string,int> pathCounts;
    for(const auto& node:package.at("nodes"))++pathCounts[node.at("path").get<std::string>()];
    std::vector<std::string> nodes{""};
    const auto add=[&](const std::string& node)
    {if(nodes.size()<4&&pathCounts[node]==1&&std::find(nodes.begin(),nodes.end(),node)==nodes.end())nodes.push_back(node);};
    for(const auto* name:{"Mask","BungeeCord"})add(name);
    add(model.conePath);add(model.dayArmorPath);for(const auto& name:model.headPaths)add(name);
    for(const auto& raw:package.at("nodes"))add(raw.at("path").get<std::string>());
    std::vector<std::string> states;
    for(const auto* state:{"idle","walk","walk1","attack","eat","losePaper","walk2","mine","landing","set","throw","die","death","crash","setzombie"})
        if(model.durations.contains(state)&&states.size()<8)states.push_back(state);
    if(states.empty())for(const auto& [state,duration]:model.durations){states.push_back(state);if(states.size()==8)break;}
    if(states.empty())throw std::runtime_error("Pose377 loaded model has no admitted states");
    const std::string probe=nodes.size()>1?nodes[1]:"";
    std::string spriteGuid;
    if(package.contains("sprites")&&!package.at("sprites").empty())spriteGuid=package.at("sprites").front().at("guid").get<std::string>();
    const std::string damageGuid=!model.damagedArm.empty()?model.damagedArm:model.damagedPaper[0];
    Json result={{"schema",1},{"kind",kind},{"package",PackageName(kind)},
        {"packageSha256",Sha256(bytes)},{"boxId",model.rootBox313},{"states",states},{"nodes",nodes},
        {"records",Json::object()},{"scope","actorless explicit imported-resource geometry; not native gameplay acceptance"}};
    Json golden;
    if(check)
    {
        std::ifstream input(target);if(!input)throw std::runtime_error("Pose377 legacy golden missing for admitted kind");input>>golden;
        for(const auto* key:{"schema","kind","package","packageSha256","boxId","states","nodes"})
            if(golden.at(key)!=result.at(key))throw std::runtime_error(std::string("Pose377 package/input identity differs: ")+key);
    }
    size_t samples=0;
    const auto sample=[&](const std::string& key,const std::string& state,float elapsed,float speed,
        const FusionAnimationDrawOptions& options,const std::string& node,int64_t boxId,const Json& variant)
    {
        const Json inputs={{"state",state},{"elapsedBits",Bits(elapsed)},{"speedBits",Bits(speed)},
            {"node",node},{"boxId",boxId},{"variant",variant}};
        try
        {
            if(capture)result["records"][key]={{"inputs",inputs},{"expected",Legacy(model.animation,node.c_str(),boxId,state.c_str(),elapsed,speed,options)}};
            else
            {
                const auto& record=golden.at("records").at(key);
                if(record.at("inputs")!=inputs)throw std::runtime_error("explicit inputs differ");
                Check(model.animation,record.at("expected"),node.c_str(),boxId,state.c_str(),elapsed,speed,options);
            }
        }
        catch(const std::exception& error){throw std::runtime_error("Pose377 kind="+std::to_string(kind)+" case="+key+": "+error.what());}
        ++samples;
    };
    for(const auto& state:states)for(float phase:{0.f,.375f,.875f})for(int variant=0;variant<11;++variant)
    {
        auto options=model.options;Json detail={{"id",variant},{"probe",probe}};
        if((variant==8&&spriteGuid.empty())||(variant==9&&damageGuid.empty()))continue;
        if(variant==1)options.rootFlipX=!options.rootFlipX;
        if(variant==2)options.nodeActivityOverrides.push_back({probe,false});
        if(variant==3)options.nodeActivityOverrides.push_back({probe,true});
        if(variant==4)options.nodeRotations.push_back({probe,.375f,false});
        if(variant==5)options.nodeLocalRotations.push_back({probe,{.182574185f,.36514837f,.547722556f,.730296743f}});
        if(variant==6)options.nodeWorldPositions.push_back({probe,.25f,.125f});
        if(variant==7&&states.size()>1)options.baseBlend=FusionAnimationDrawOptions::BaseBlend{states.back(),.125f,.375f};
        if(variant==8){options.spriteReplacements.push_back({probe,spriteGuid,1.25f,.75f,1.5f,true});detail["guid"]=spriteGuid;}
        if(variant==9){options.spriteReplacements.push_back({probe,damageGuid,1,1,1,true});detail["guid"]=damageGuid;}
        if(variant==10)options.nodeActivityOverrides.push_back({"",false});
        for(const auto& node:nodes)
            sample(state+"/"+std::to_string(Bits(phase))+"/"+std::to_string(variant)+"/"+node,
                state,phase*model.durations.at(state),1,options,node,model.rootBox313,detail);
    }
    auto options=model.options;const auto& state=states.front();
    for(const auto& [node,count]:pathCounts)if(count>1)
    {sample("invalid/ambiguous-node",state,0,1,options,node,model.rootBox313,"ambiguous-node");break;}
    sample("invalid/missing-node",state,0,1,options,"__POSE377_MISSING_NODE__",model.rootBox313,"missing-node");
    sample("invalid/box",state,0,1,options,"",(std::numeric_limits<int64_t>::max)(),"missing-box");
    sample("invalid/zero-speed",state,0,0,options,"",model.rootBox313,"zero-speed");
    sample("invalid/nan-time",state,std::numeric_limits<float>::quiet_NaN(),1,options,"",model.rootBox313,"nan-time");
    options.attackSpeed=0;
    sample("invalid/attack-speed",state,0,1,options,"",model.rootBox313,"invalid-attack-speed");
    if(check&&golden.at("records").size()!=samples)throw std::runtime_error("Pose377 golden record coverage differs");
    if(capture)
    {
        std::filesystem::create_directories(target.parent_path());std::ofstream output(target,std::ios::binary);
        output<<result.dump(2)<<'\n';output.close();if(!output)throw std::runtime_error("Pose377 golden write failed");
    }
    complete.insert(kind);
    LawnNet::NetTrace("POSE377_GEOMETRY mode=%s role=%s kind=%u cases=%zu status=Passed bundle=%d actors=0 HPWrites=0 clockWrites=0 reference=%s",
        mode,app->NetIsClient()?"client":"host",kind,samples,Bundled<FusionAnimation>(),target.string().c_str());
}
}
