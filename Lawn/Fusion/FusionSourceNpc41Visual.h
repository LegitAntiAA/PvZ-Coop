#pragma once
#include <cstdint>
namespace LawnFusion {
struct NativeNpc41Model {uint16_t kind;const char* package;const char* prefab;const char* modelSha;unsigned unbound;};
inline constexpr NativeNpc41Model kNativeNpc41Models[]={
    {0,"zombie-source41-0","Resources/zombies/_prefab/NormalZombie.prefab","c0f9af807e8748b758f2d07e2119ff48892d695455d2f0424a296d14989cf4d7",1},
    {1,"zombie-source41-1","Resources/zombies/_prefab/FlagZombie.prefab","14d876f40dd0ca7f22c9edb1fbc02eb27b01fee1e5d9bf90863465664bda6898",0},
    {2,"zombie-source41-2","Resources/zombies/_prefab/ConeZombie.prefab","3e2ddf7d54232c0d828255d6d2fd5640712b46bbe983f646d1c97a7a05078c16",1},
    {4,"zombie-source41-4","Resources/zombies/_prefab/BucketZombie.prefab","c069ad4c9a90008220a955ada4bfd0b81a95455c224ef3a1e7c6ac477a4afa07",1},
    {9,"zombie-source41-9","Resources/zombies/_prefab/FootballZombie.prefab","b5434c895647ba1d9f4f595a07898fa5f9292ffd8866a3a47045af1e80204329",0},
    {38,"zombie-source41-38","Resources/zombies/_prefab/IronGargantuar.prefab","965cfbc518bbba6700d5c8b9fdde8bfc6d8cbfee111a7ffbd5cde9415efd3148",0},
    {39,"zombie-source41-39","Resources/zombies/_prefab/IronRedGargantuar.prefab","d6f41f0df2b3a74ebf18008c2abf2eedf5ba10bbe213f4d1c02edc160755c5d3",0},
    {41,"zombie-source41-41","Resources/zombies/_prefab/SilverZombie.prefab","8ec40eaf95a6d38bdfc1f5ecf3ff6954de6ea05041fe176a4c77e8677fbfb6ae",0},
    {42,"zombie-source41-42","Resources/zombies/_prefab/GoldZombie.prefab","a6dcee7bab03beb312c7d43473a7ee48d62bf8739be2fc1003a478450ac21148",0},
    {21,"zombie-source41-21","Resources/zombies/_prefab/DollDiamond.prefab","7b049c0509dc3cb87437d86e233d7da1b9344d57d8d3aee91c43628e188bf22c",353},
    {22,"zombie-source41-22","Resources/zombies/_prefab/DollGold.prefab","55710549ab928b007c09e8c0eceb5a25c62a0c87e6fe9df1edef432a62712d35",353},
    {23,"zombie-source41-23","Resources/zombies/_prefab/DollSilver.prefab","3d25a6dbe5d8ea9efcc2e2adf79443a0d7077e2dbb8842cf4020d6c1773ac10e",353},
    {48,"zombie-source41-48","Resources/zombies/_prefab/NewYearZombie.prefab","78129d337c71bf6194a08a2b8b4ef807eb81062f0d98dcfaec152f9186eb9e87",0},
    {103,"zombie-source41-103","Resources/zombies/_prefab/WallNutZombie.prefab","e642bb4ec8d34948182c31edd267329254e2bc518cddd181820b53f9f8353156",9},
    {106,"zombie-source41-106","Resources/zombies/_prefab/BucketNutZombie.prefab","08e5d5b85c18fefbe390063bdca0daf06639e0f706b583627e6d0a768e4f36d7",9},
    {107,"zombie-source41-107","Resources/zombies/_prefab/CherryNutZombie.prefab","fc12b1bd9f8ca3b456da6bdd387a85c3462825e6a7eb59de835bc7a68ca72bd9",5},
};
inline const NativeNpc41Model* FindNativeNpc41Model(uint16_t kind)
{for(const auto& model:kNativeNpc41Models)if(model.kind==kind)return &model;return nullptr;}
struct NativeNpc41Particle {uint16_t resource,kind;int64_t component,renderer;const char* node;const char* effectSha;};
inline constexpr NativeNpc41Particle kNativeNpc41Particles[]={
    {8100,0,198477046003934300,199045458335737618,"LoseHead","600b504caf655204c3d20683f000700d255aefacc2444a6e7b413df131cf4a99"},
    {8101,0,198924050743934937,199215879266689626,"LoseArm","970ed78d56c569452f11dd9bc6558c74911aef312d67681696ce45b6be334f17"},
    {8102,1,198009931292380359,199393105877652414,"LoseHead","82061522aa9b5591339a49581b9f087485fee3479f272cb51fde3a622dc297e8"},
    {8103,1,198829625606037309,199574190619683098,"LoseHead/LoseFlag","5a08f53fc7214f98eb5025d1466ee3afe8d97c3ae74413c04da647a0791de9fe"},
    {8104,1,198571878917323452,199534704304255049,"LoseArm","710ebd54b0c31657a64c6334185ed874d81994ad7131360a85993ddf19984af2"},
    {8105,2,198215879266689626,199689364072382846,"LoseHead","5d663594c569b79eb89de540441a137bcd83a4a27574d8380f7d1d181cf3a9ff"},
    {8106,2,198743393880019028,199094320201520353,"LoseArm","38ca6752b7a690468292f3e9261e0b5870479660ef4146697b1d1620e2428675"},
    {8107,2,198572839542275309,199279359913592680,"LoseCone","a40281a72b7481f8e6202dc920edec852e331de301d034b00c8356777fc2fd18"},
    {8108,4,198215879266689626,199689364072382846,"LoseHead","10aa0967c5d7e9692e1b01e27359230e6e73d6e8f4f8b0791be754a470285ef1"},
    {8109,4,198743393880019028,199094320201520353,"LoseArm","98037b8badca62a48ba6023f811f44b8d92898b059cbbaf50f5cc38b109cc0b2"},
    {8110,4,198572839542275309,199279359913592680,"LoseBucket","e8cd5be9ac7efddb09a39f76fce5a41251bdf56db97cf32a54854539467a709a"},
    {8111,9,198572839542275309,199279359913592680,"LoseHead","68f66039d212c719777bd30983c9ad41420566b8a75c079f9416f2244cbfd6ef"},
    {8112,9,198149520701623706,199292246286975720,"LoseArm","58b3179bcfb2b768bde1e1eea7e4a945e557dd9c5c726b36251fb598ace7122d"},
    {8113,9,198630643969539439,199370222726513266,"LoseCone","3559a5d5fa4c362fb9f400d54ded1fb23e09473eaf10d36460fb8ef245c2d6c5"},
    {8120,38,198533803739292891,199601984538237284,"LoseHead","1b5bdc5a652ecfc29585460f821d2c9904c68570bfc04e057765797b8f4df2e2"},
    {8121,39,198533803739292891,199601984538237284,"LoseHead","ef4cb65555fd628a3fef55e46b2950b3d54126573a21d6a5ab3a1230607caaf3"},
    {8114,21,198571718729274231,199581786255902400,"LoseArm","cd5c2fb46e1a4b1f9f29a06ca72b855fa4c4b38a0f05f79c2b99e35196f9a2ac"},
    {8116,22,198571718729274231,199581786255902400,"LoseArm","0c8c0a51f0de49608cc0756bffa0559c79e4f900b8fb79bc1c3266a082aed824"},
    {8118,23,198571718729274231,199581786255902400,"LoseArm","cee7d06d4d6dd39d543f50b95b73295d042ac78f674486a87c83805447cd2ea4"},
    {8122,48,198215879266689626,199689364072382846,"LoseHead","1ea455a2381bb6e755567696cb37f253c22f30f86c2d8ce25ad6b2a0aa4c7401"},
    {8123,48,198743393880019028,199094320201520353,"LoseArm","780bc507d4a83230017c7820ec5cb80fb2ea2cc3f733b0fb0dfbb8fee1209a1c"},
    {8124,48,198572839542275309,199279359913592680,"LoseCone","5cef54f449b56c4b3c0e1be5a1bd1afe35ec669a6e4d4a8bee0f4064276ec3a8"},
    {8147,103,198000955326284023,199397768327470545,"LoseArm","9c6ee597ef51342f869e497f211ea98f10f66977b8aa62167d8d4932290ed11e"},
    {8148,106,198632746491512912,199719342369648492,"LoseArm","429d24c66dc4fb637cf285871a647485482ecb93abd3da93b6ca85c409734054"},
    {8149,107,198689364072382846,199043919389829319,"LoseArm","373ac3df7ad0ba6c84e49f7d379f55a073313dc3e9e03435555fdda4264707ce"},
};
inline const NativeNpc41Particle* FindNativeNpc41Particle(uint16_t resource)
{for(const auto& particle:kNativeNpc41Particles)if(particle.resource==resource)return &particle;return nullptr;}
}
