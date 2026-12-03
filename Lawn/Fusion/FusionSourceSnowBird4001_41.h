#pragma once
class Plant;class Zombie;
namespace LawnFusion {
struct NativePlant41Key;
bool SourceSnowBird4001Owned41(const Plant*);
bool SourceSnowBird4001Initialize41(Plant*);
bool SourceSnowBird4001OnUpdate41(Plant*);
bool SourceSnowBird4001Physics41(Plant*);
bool SourceSnowBird4001Attack41(Plant*,Zombie*);
bool SourceSnowBird4001SearchEnabled41(const Plant*);
bool SourceSnowBird4001Crashed41(Plant*);
void SourceSnowBird4001AfterDamage41(const NativePlant41Key&);
void SourceSnowBird4001Removing41(Plant*,int reason);
}
