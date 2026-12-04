#include "FusionCatalog.h"
#include "FusionExtendedZombie347Rules.h"
#include <algorithm>
#include <cmath>
#include <limits>
namespace LawnFusion
{
namespace
{
constexpr FusionZombieProfile profiles[]={
 {339,90000,0,0,500,false,false,true},
 {53,720,0,0,50,false,false,true},
 {238,9000,0,0,500},
 {105,270,370,0,50},{110,270,720,0,50},{215,20000,1100,0,50},
 {73,1,0,0,50},{135,2200,0,0,50},{234,48000,0,0,500,false,false,true},{235,12000,0,0,50,false,false,true},{260,90000,0,0,500,false,false,true},{261,90000,0,0,500,false,false,true},
 {229,36000,0,0,500},{230,18000,18000,0,500},{231,90000,0,0,500},{228,64000,0,0,1000},{244,15000,0,0,1000},
 {226,6000,0,6000,500},{243,30000,0,30000,500},{246,3000,3000,0,500},{247,10000,0,0,50},{255,3000,0,0,500},
 {249,48000,0,0,300},
 {71,1350,0,0,50,false,true},{237,9000,0,0,500,false,true,true},
 {76,3000,0,0,1800,false,true},{233,16000,16000,0,3600},{240,18000,0,0,3600,false,true},{241,18000,18000,0,4800},
 {92,500,0,0,50},{93,500,0,500,50},{94,500,0,0,400},{99,500,0,0,50},
 {70,1800,0,1400,50},{251,3000,0,6000,200},{252,4500,0,9000,200},
 {69,720,0,0,50},{232,15000,0,0,500},
 {250,3000,6000,0,50,true},
 {52,270,0,200,50},
 {54,10000,0,0,0},
 {132,160000,0,0,50},
 {332,12000,0,0,1000},
 {331,6000,0,0,500},
 {330,3000,0,0,250},
 {236,3000,0,0,300,true,false,true},
 {245,4500,0,0,1000,true,false,true},
 {50,720,0,2200,50},
 {61,720,1400,0,50},{134,3000,12000,0,100},
 {67,300,0,0,50,false,false,true},
 {68,500,0,0,50},
 {75,1500,0,0,50,true,false,false},
 {89,1350,0,0,100,true,false,true},{90,2700,0,0,200,true,false,true},
 {253,720,4400,0,50},
 {239,6000,0,0,50,true,false,true},
 {95,1350,0,0,100,true,false,true},{96,1350,0,0,50,true,false,true},
 {319,6000,6000,0,50},{320,12000,12000,0,50},
 {307,3000,0,0,50},{308,6000,0,0,50},{309,12000,0,0,50},
 {56,1350,0,0,500,true,false,true},{57,3000,0,0,500,true,false,true},{62,300,0,0,50,true,false,true},{83,1350,0,0,100,true,false,true},{86,1440,0,0,500,true,false,true},
 {259,48000,0,0,100,true,false,true},
 {202,720,7500,0,50},{262,3000,6000,0,200},{204,3000,12000,0,100},
 {205,3000,0,0,50,true,false,true},{206,500,0,0,50,true,false,true},
 {210,1350,0,0,50,true,false,true},{218,8000,24000,0,50},
 {219,12000,0,0,50,true,false,true},{220,8000,24000,0,200},
 {221,12000,0,0,50,true,false,true},{224,32000,0,0,50,true,false,true}};
}
const FusionZombieProfile* FindFusionExtendedZombie347Profile(uint16_t k)
{if(FusionRandomZombie360Kind(k)&&!FusionUsesSource41Zombie(k))return nullptr;for(const auto& p:profiles)if(p.kind==k)return &p;return nullptr;}
bool FusionExtendedZombie347Kind(uint16_t k){return FindFusionExtendedZombie347Profile(k)!=nullptr;}
std::span<const uint16_t> FusionExtended347Dependencies(uint16_t k)
{static constexpr uint16_t a[]={206},b[]={202},c[]={204},d[]={205},e[]={30,209},j[]={217},hp[]={104,114,102,118,109},chicken[]={37};if(k==231){static constexpr uint16_t boss[]={0,2,4,9,15,10,30,34,109,61,66,35,21,230,232};return boss;}if(k==229){static constexpr uint16_t horse[]={230};return horse;}if(k==255){static constexpr uint16_t train[]={225};return train;}if(k==71){static constexpr uint16_t imp[]={37};return imp;}if(k==241){static constexpr uint16_t armed[]={233};return armed;}if(k==70){static constexpr uint16_t horse[]={69,225};return horse;}if(k==251){static constexpr uint16_t black[]={303};return black;}if(k==252){static constexpr uint16_t captain[]={251,225};return captain;}if(k==52){static constexpr uint16_t portal[]={0,2,4,8};return portal;}if(k==68)return chicken;if(k==75)return hp;if(FusionJacksonA41Kind(k))return j;switch(k){case 205:return a;case 218:return b;case 220:return c;case 221:return d;case 224:return e;default:return {};}}
bool TryGetFusionExtended347Family(uint16_t k,FusionExtended347Family& result)
{
 if(FusionRandomZombie360Kind(k)&&!FusionUsesSource41Zombie(k))return false;
 FusionExtended347Family v;
 switch(k){case 238:v=FusionExtended347Family::SnowRider238_41;break;case 339:v=FusionExtended347Family::Storm339_41;break;case 53:v=FusionExtended347Family::Levitation53_41;break;case 105:case 110:case 215:v=FusionExtended347Family::Random3_41;break;case 73:case 135:case 234:case 235:case 260:case 261:v=FusionExtended347Family::Remaining6_41;break;case 228:case 244:case 229:case 230:case 231:v=FusionExtended347Family::Horse;break;case 226:case 243:case 246:case 247:case 255:v=FusionExtended347Family::Fleet5_41;break;case 249:v=FusionExtended347Family::Dolphin24941;break;case 71:case 237:v=FusionExtended347Family::BoatSub41;break;case 76:case 233:case 240:case 241:v=FusionExtended347Family::Garg41;break;case 92:case 93:case 94:case 99:v=FusionExtended347Family::LostMachine;break;case 70:case 251:case 252:case 69:case 232:v=FusionExtended347Family::Horse;break;case 250:v=FusionExtended347Family::PortalBalloon;break;case 52:v=FusionExtended347Family::PortalDoor;break;case 54:v=FusionExtended347Family::TrainingDummy;break;case 132:v=FusionExtended347Family::BedRockSnow;break;case 332:case 331:case 330:v=FusionExtended347Family::Eternal;break;case 236:case 245:v=FusionExtended347Family::Levitation;break;case 50:v=FusionExtended347Family::SnowShield;break;case 61:case 134:v=FusionExtended347Family::PatrolDolphin;break;case 67:case 68:v=FusionExtended347Family::DirectBody;break;case 75:v=FusionExtended347Family::HypnoPickaxe;break;case 89:case 90:v=FusionExtended347Family::LoonNut;break;case 253:v=FusionExtended347Family::BlackJackbox;break;case 239:v=FusionExtended347Family::WaterJackbox;break;case 95:case 96:v=FusionExtended347Family::LostSnow;break;case 319:case 320:v=FusionExtended347Family::PickaxeUnderground;break;case 307:case 308:case 309:v=FusionExtended347Family::JacksonA;break;case 56:case 57:case 62:case 83:case 86:v=FusionExtended347Family::SnowBroad;break;case 259:v=FusionExtended347Family::Endoflame;break;case 262:case 202:case 204:case 218:case 220:v=FusionExtended347Family::Football;break;
 case 205:case 206:v=FusionExtended347Family::Airship;break;case 210:case 219:v=FusionExtended347Family::Machine;break;
 case 221:v=FusionExtended347Family::Spider;break;case 224:v=FusionExtended347Family::Jackbox;break;default:return false;}
 result=v;return true;
}
bool FusionExtended347OwnBody(uint16_t k){return k==238||k==339||k==53||k==135||k==260||k==261||k==228||k==244||k==229||k==231|| k==226||k==243||k==255|| FusionBoatSub41Kind(k)|| FusionSourceGargFamily41Kind(k)|| k==70||k==251||k==252|| FusionLevitationActive41Kind(k)||FusionDirectBodySmall41Kind(k)||FusionLoonNut41Kind(k)||k==239||FusionLostSnow41Kind(k)||FusionSnowBroad41Kind(k)||k==259||k==205||k==206||k==210||k==219||k==221||k==224;}
bool FusionExtended347BaseLimbs(uint16_t k){return (FusionRandomZombie360Kind(k)&&FusionUsesSource41Zombie(k))||k==73||k==234||k==235||k==230|| k==246||k==247|| k==249|| FusionLostMachine41Kind(k)|| k==69||k==232||k==52||k==132||FusionEternal41Kind(k)||k==75||k==253||FusionPickaxeUnderground41Kind(k)||FusionJacksonA41Kind(k)||FusionFootballDrown41Kind(k)||k==204||k==218||k==220;}
bool FusionExtended347ViewValid(uint16_t k,const FusionExtendedZombie313View& v)
{
 if(!FusionExtendedZombie347Kind(k)||v.bodyStage>2||v.firstArmorStage>2||v.weapon||v.machineType||(k==75?(v.uniqueType!=0&&v.uniqueType!=3):v.uniqueType!=0)||
   v.carriedImpRemoved||v.ballRemoved||(v.fallen&&k!=250)||(!v.visible&&k!=57&&k!=235)||
   (k==235?(!std::isfinite(v.impVerticalSpeed)||std::abs(v.impVerticalSpeed)>4096||!std::isfinite(v.impMaximumVx)||(v.impMaximumVx!= -3&&v.impMaximumVx!= -2)):(v.adjustingImp||v.impVerticalSpeed!=1||v.impMaximumVx!= -3))||
   !std::isfinite(v.uniqueSpeed)||(k==53?(v.uniqueSpeed< -1||v.uniqueSpeed>2):(v.uniqueSpeed<=0||v.uniqueSpeed>4096))||
   !std::isfinite(v.attributeCountdown)||v.attributeCountdown<0||v.attributeCountdown>1000000||
   !std::isfinite(v.throwTime)||v.throwTime< -1||v.throwTime>18||(k!=132&&k!=241&&(v.attackDamage<0||v.attackDamage>1000000)))return false;
 if(v.sourceStatus!=0&&v.sourceStatus!=1&&!(k==235&&(v.sourceStatus==16||v.sourceStatus==17))&&!(FusionUsesSource41Zombie(k)&&v.sourceStatus==2)&&!(k==244&&v.sourceStatus>=45&&v.sourceStatus<=48)&&!(k==231&&v.sourceStatus>=38&&v.sourceStatus<=42)&&!(k==229&&(v.sourceStatus==36||v.sourceStatus==37))&&!(k==230&&v.sourceStatus==43)&&!((k==226||k==243)&&(v.sourceStatus==27||v.sourceStatus==28||v.sourceStatus==29))&&!(FusionSourceGargFamily41Kind(k)&&v.sourceStatus==15)&&!((k==238||k==260||k==251||k==249)&&v.sourceStatus==43)&&!(k==69&&v.sourceStatus==35)&&!(k==250&&v.sourceStatus==10)&&!(k==332&&v.sourceStatus==33)&&!(FusionLevitationActive41Kind(k)&&v.sourceStatus==10)&&!(k==50&&v.sourceStatus==26)&&!(k==75&&(v.sourceStatus==12||v.sourceStatus==13))&&!(k==253&&v.sourceStatus==11)&&!(k==95&&v.sourceStatus==43)&&!(FusionPickaxeUnderground41Kind(k)&&(v.sourceStatus==12||v.sourceStatus==13))&&!(FusionJacksonA41Kind(k)&&v.sourceStatus==32)&&!(k==57&&v.sourceStatus==31)&&!(FusionPenguinBroad41Kind(k)&&v.sourceStatus==43)&&!(k==259&&v.sourceStatus==43)&&!(FusionFootballDrown41Kind(k)&&v.sourceStatus==30)&&((k==53||k==205||k==206)?v.sourceStatus!=10:k==221?v.sourceStatus!=10&&v.sourceStatus!=25:true))return false;
 if(FusionDirectBodySmall41Kind(k)&&v.bodyStage)return false;
 if(k!=205&&k!=206&&k!=218&&v.bombPresent)return false;
 if((k==332||k==331||k==236)?v.throwTime!=0:k==50?v.throwTime!=0:(!FusionFootballDrown41Kind(k)&&k!=218&&(v.throwTime||v.isThrow)))return false;
 if(k!=261&&k!=260&&k!=228&&k!=244&&k!=231&&k!=229&&k!=230&&k!=226&&k!=243&&k!=255&&k!=249&&k!=240&&k!=99&&k!=70&&k!=251&&k!=252&&k!=52&&k!=132&&k!=332&&k!=331&&!FusionLevitationActive41Kind(k)&&k!=75&&!FusionLoonNut41Kind(k)&&k!=253&&!FusionPickaxeUnderground41Kind(k)&&!FusionJacksonA41Kind(k)&&k!=259&&k!=218&&k!=219&&k!=220&&k!=221&&k!=224&&v.attributeCountdown)return false;
 if(k!=249&&k!=241&&k!=94&&k!=132&&k!=220&&v.attackDamage)return false;
 if(k==220&&v.attackDamage<200)return false;
 if(k==249&&v.uniqueSpeed!=1&&v.uniqueSpeed!=2)return false;
 if(k!=53&&k!=255&&k!=249&&!FusionLoonNut41Kind(k)&&k!=210&&k!=219&&v.uniqueSpeed!=1)return false;
 if(k!=230&&k!=246&&k!=233&&k!=241&&!FusionLostMachine41Kind(k)&&k!=250&&!FusionPatrolDolphin41Kind(k)&&k!=253&&!FusionPickaxeUnderground41Kind(k)&&!FusionFootballDrown41Kind(k)&&k!=204&&k!=218&&k!=220&&v.firstArmorStage)return false;
 return !FusionExtended347OwnBody(k)||!v.beforeDying;
}
bool TryPlanFusionExtended347Effect(uint16_t k,int status,FusionExtendedEffect313 effect,float seconds,FusionExtendedEffectAction313& out,float& value)
{
 if(!FusionExtendedZombie347Kind(k)||status<0||!std::isfinite(seconds)||uint8_t(effect)>uint8_t(FusionExtendedEffect313::MindControl))return false;
 auto action=FusionExtendedEffectAction313::Normal;
 if(k==339&&(effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::Freeze||effect==FusionExtendedEffect313::Garlic||effect==FusionExtendedEffect313::Knockback||effect==FusionExtendedEffect313::MindControl))action=FusionExtendedEffectAction313::Suppress;
 if(k==53&&effect==FusionExtendedEffect313::Butter)action=FusionExtendedEffectAction313::Suppress;
 if((k==234||k==235||k==260||k==261)&&(effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::MindControl))action=FusionExtendedEffectAction313::Suppress;
 if((k==235||k==260||k==261)&&effect==FusionExtendedEffect313::Knockback)action=FusionExtendedEffectAction313::Suppress;
 if((k==238||k==260||k==261||k==235&&status==16)&&effect==FusionExtendedEffect313::Freeze)action=FusionExtendedEffectAction313::Suppress;
 if((k==229||k==230||k==231)&&(effect==FusionExtendedEffect313::Freeze||effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::MindControl||effect==FusionExtendedEffect313::Knockback))action=FusionExtendedEffectAction313::Suppress;
 if(k==231&&effect==FusionExtendedEffect313::Garlic)action=FusionExtendedEffectAction313::Suppress;
 if(k==250&&effect==FusionExtendedEffect313::Freeze&&status==10){action=FusionExtendedEffectAction313::ColdInstead;seconds+=10.f;}
 if(k==249&&(effect==FusionExtendedEffect313::Freeze||effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::MindControl))action=FusionExtendedEffectAction313::Suppress;
 if(k==132&&(effect==FusionExtendedEffect313::Cold||effect==FusionExtendedEffect313::Freeze||effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::Knockback))action=FusionExtendedEffectAction313::Suppress;
 if(k==134&&(effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::Knockback))action=FusionExtendedEffectAction313::Suppress;
 if(k==259&&(effect==FusionExtendedEffect313::Cold||effect==FusionExtendedEffect313::Freeze||effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::Knockback||effect==FusionExtendedEffect313::MindControl))action=FusionExtendedEffectAction313::Suppress;
 if((k==218||k==219||k==220||k==221||k==224)&&effect==FusionExtendedEffect313::MindControl)action=FusionExtendedEffectAction313::Suppress;
 if((k==220||k==221)&&effect==FusionExtendedEffect313::Knockback)action=FusionExtendedEffectAction313::Suppress;
 if((FusionLoonNut41Kind(k)||k==210||k==219)&&(effect==FusionExtendedEffect313::Butter||effect==FusionExtendedEffect313::Poison||effect==FusionExtendedEffect313::Garlic))action=FusionExtendedEffectAction313::Suppress;
 if((k==221||k==224)&&effect==FusionExtendedEffect313::Butter)action=FusionExtendedEffectAction313::Suppress;
 if(k==224&&effect==FusionExtendedEffect313::Freeze)action=FusionExtendedEffectAction313::Suppress;
 if(k==221&&effect==FusionExtendedEffect313::Freeze&&status!=0)action=FusionExtendedEffectAction313::Suppress;
 if((k==205||k==206)&&effect==FusionExtendedEffect313::Freeze){action=FusionExtendedEffectAction313::ColdInstead;seconds+=10;}
 out=action;value=seconds;return true;
}
bool TryPlanFusionExtended347Damage(uint16_t k,int status,bool controlled,int raw,float countdown,FusionExtended347DamagePlan& out)
{
 if(!FusionExtendedZombie347Kind(k)||raw<0||!std::isfinite(countdown)||countdown<0)return false;
 FusionExtended347DamagePlan p;p.raw=raw;p.attributeCountdown=countdown;
 if(k==253&&status==11)p.ignored=true;
 if((k==206&&controlled)||(k==221&&status==25))p.ignored=true;
 if(k==220||k==224)p.raw=(std::min)(raw,5000);
 if(k==218||k==219||k==221)p.maximumResolved=5000;
 if(k==219){if(countdown>0)p.ignored=true;else p.attributeCountdown=.2f;}
 out=p;return true;
}
bool TryPlanFusionExtended347Body(uint16_t k,float hp,int maximum,int damage,uint8_t previous,int status,FusionExtendedBody313Plan& out)
{
 if(FusionLevitationActive41Kind(k)){
  if(!std::isfinite(hp)||maximum<=0||hp>maximum||damage<0||previous>2)return false;
  FusionExtendedBody313Plan p;p.health=hp-float(damage);p.sourceStatus=status;
  const float full=float(maximum),third=full/3.f,upper=(full+full)/3.f;
  p.bodyStage=p.health>upper?0:p.health>third?1:2;out=p;return std::isfinite(p.health);
 }
 if(k==205)return TryPlanFusionExtendedBody313(26,hp,maximum,damage,previous,0,status,false,0,out);
 if(k==210||k==219)return TryPlanFusionExtendedBody313(40,hp,maximum,damage,previous,0,status,false,0,out);
 if(!FusionExtended347OwnBody(k)||!std::isfinite(hp)||maximum<=0||hp>maximum||damage<0||previous>2)return false;
 FusionExtendedBody313Plan p;p.health=hp-float(damage);p.bodyStage=previous;p.sourceStatus=status;
 if(!std::isfinite(p.health))return false;
 if(k==221&&status==0&&p.health<float((maximum*2)/3)){p.health=float((maximum*2)/3);p.sourceStatus=25;p.triggerThrow=true;}
 if(!FusionDirectBodySmall41Kind(k)&&k!=206&&k!=259)
 {
  const bool floating=k==205;const float third=floating?float(maximum)/3:float(maximum/3);
  const float upper=floating?float(maximum*2)/3:float((maximum*2)/3);
  if(p.health<third)p.bodyStage=2;
  else if(p.health<=upper)p.bodyStage=1;
  else if(k==224||FusionLoonNut41Kind(k))p.bodyStage=0;
 }
 if(k==224)p.bodyStage=(p.health>float(maximum/3)&&p.health<=float((maximum*2)/3))?1:p.health<float(maximum)/3.f?2:0;
 out=p;return true;
}
uint8_t FusionExtended347ArmorStage(uint16_t k,int hp,int maximum,uint8_t previous)
{
 if((!FusionFootballDrown41Kind(k)&&k!=204&&k!=218&&k!=220)||hp<=0||maximum<=0||previous>2)return previous;
 if(k==220)return hp<maximum/3?2:hp>maximum/3&&hp<=(maximum*2)/3?1:0;
 const float third=FusionFootballDrown41Kind(k)?float(maximum)/3:float(maximum/3),upper=FusionFootballDrown41Kind(k)?float(maximum*2)/3:float((maximum*2)/3);
 if(float(hp)<third)return 2;
 if(float(hp)<upper&&(k==218||k==220||previous<1))return 1;
 return previous;
}
bool PlanFusionExtended347Births(uint16_t k,int status,int level,int rows,int columns,bool controlled,float axisX,std::vector<FusionExtended347Birth>& out)
{
 if(!FusionExtendedZombie347Kind(k)||(rows!=5&&rows!=6)||columns!=10||!std::isfinite(axisX))return false;
 std::vector<FusionExtended347Birth> births;
 if(k==218&&!controlled)for(int row=0;row<rows;++row)births.push_back({202,row,-1,9.9f,false,false});
 else if(k==221&&status==10)for(int row=0;row<rows;++row)births.push_back({205,row,-1,9.9f,false,false});
 else if(k==224&&(level==0||level==1))for(int col=4;col<columns;++col)for(int row=0;row<rows;++row)births.push_back({uint16_t(level==0?30:209),row,col,0,false,level==0});
 out.swap(births);return true;
}
bool TryPlanFusionExtended347Attribute(uint16_t k,int status,float speed,int attack,int hp,int maximum,FusionExtended347AttributePlan& out)
{
 if(!FusionExtendedZombie347Kind(k)||!std::isfinite(speed)||speed<=0||attack<0||hp<0||maximum<hp)return false;
 FusionExtended347AttributePlan p;p.originSpeed=speed;p.attackDamage=attack;p.firstArmorHealth=hp;
 if(k==220){p.seconds=3;p.attackDamage=int((std::min)(int64_t(1000000),int64_t(attack)*2));p.originSpeed=speed<3?speed+.3f:3;if(hp>0)p.firstArmorHealth=int((std::min)(int64_t(maximum),int64_t(hp)+6000));}
 else if(k==221){p.seconds=3;p.shoot=status==10;}
 else if(k==224){p.seconds=8;p.pop=true;}
 else if(k!=218&&k!=219)return false;
 out=p;return true;
}
bool TryNormalizeFusionExtended347Death(uint16_t k,int reason,int& out)
{
 if(k==261){if(reason<0)return false;out=reason==1?1:2;return true;}if(k==247){if(reason<0)return false;out=0;return true;}if(k==255){if(reason<0)return false;out=reason==1?1:2;return true;}if(FusionBoatSub41Kind(k)){if(reason<0)return false;out=reason==1?1:2;return true;}if(!FusionExtendedZombie347Kind(k)||reason<0)return false;out=(k==68||k==239||FusionLostSnow41Kind(k))?(reason==1?1:2):k==259?(reason==2?0:reason):(FusionLoonNut41Kind(k)||k==210||k==219||k==221||k==224)?(reason==1?1:2):(k==205||k==206)&&reason==0?2:reason;return true;}
bool FusionSpider347HitsGround(float y,float land){return std::isfinite(y)&&std::isfinite(land)&&y<=land;}
}
