#include "FusionExtendedZombie347Rules.h"
#include "FusionSourceGraph313.h"
#include "FusionSourceRoot313.h"
#include <cmath>
#include <limits>
namespace LawnFusion { const FusionSourceGraph313* FindFusionSourceGraph347(uint16_t); namespace {
struct Key {double t,x,inSlope,outSlope;};
struct Curve {const Key* keys;unsigned count;double scale,duration;bool loop;};
static const Key k202_1[]={{0.0,1.9616,0.0,0.0},{3.0,1.5680001,-1.1175871e-08,0.0}};
static const Key k202_2[]={{0.0,5.131,0.0,0.0},{0.35,5.0848,-0.23107746,-0.23107749},{0.65,4.9807997,-0.3419996,-0.34199956},{1.0166667,4.8568,3.7498587e-08,0.0},{1.3,4.9272,-1.02942316e-07,0.0},{1.6833333,4.8287997,-0.2923634,-0.29236338},{2.0333333,4.7128,-0.33726257,-0.33726266},{2.3166666,4.6152,-0.28676912,-0.2867691},{2.6833334,4.5264,4.0772832e-08,0.0},{2.8333333,4.5344,0.10666531,0.106665306},{2.9833333,4.5592,0.0064011076,0.0064010634},{3.3333333,4.56,4.191303e-10,0.0}};
static const Key k204_3[]={{0.0,6.73,0.0,-0.24000025},{2.0,6.2499995,-0.24000025,0.0}};
static const Key k210_1[]={{0.0,0.0,0.0,-6.0},{2.0,-12.0,-6.0,0.0}};
static const Key k218_3[]={{0.0,0.0,0.0,0.0},{2.5,0.0,0.0,0.0}};
static const Key k218_4[]={{0.0,0.0,0.0,-0.44210523},{3.1666667,-1.4,-0.44210508,0.0}};
static const Key k218_6[]={{0.0,0.0,0.0,-0.44210523},{3.1666667,-1.4,-0.44210508,0.0}};
static const Key k219_1[]={{0.0,0.0,0.0,-6.0},{2.0,-12.0,-6.0,0.0}};
static const Key k220_3[]={{0.0,6.73,0.0,-0.24000025},{2.0,6.2499995,-0.24000025,0.0}};
static const Key k221_1[]={{0.0,38.05,0.0,-2.0484},{4.1666665,29.515,-2.0483994,0.0}};
static const Key k221_2[]={{4.1666665,38.05,0.0,0.0}};
static const Key k221_3[]={{0.0,38.05,0.0,-0.8888004},{4.1666665,34.346664,-0.8888004,0.0}};
static const Key k224_2[]={{0.0,0.0,0.0,0.0},{0.75,0.0,-0.63800013,-0.638},{1.75,-1.276,-1.276,0.0}};
static const Key snow262_root1[]={{0.0,1.9616,0.0,0.0},{3.0,1.5680001,-1.1175871e-08,0.0}};
static const Key snow262_root5[]={{0.0,1.9616,0.0,0.0},{3.0,1.5680001,-1.1175871e-08,0.0}};
static const Key endo259_root2[]={{0.0,0.0,0.0,-0.703},{2.0,-1.406,-0.7029998,0.0}};
static const Key endo259_root4[]={{0.0,0.0,0.0,-0.244},{3.0,-0.732,-0.24400008,0.0}};
static const Key endo259_root5[]={{0.0,0.0,0.0,0.0},{1.0,5.36,-9.536743e-07,0.0}};
static const Key snow56_root1[]={{0.0,0.51,0.0,-std::numeric_limits<float>::infinity()},{0.33333334,0.51,0.0,0.0},{0.6666667,0.304,-0.38400024,-0.3839999},{1.0,0.24,3.671652e-08,-std::numeric_limits<float>::infinity()},{1.3333334,0.24,0.0,0.0},{1.6666666,-0.084,-0.9060003,-0.906},{2.0,-0.364,-1.3176614e-07,0.0}};
static const Key snow56_root3[]={{0.0,0.0,0.0,-std::numeric_limits<float>::infinity()},{0.33333334,0.0,0.0,0.0},{0.5,-5.18,-27.830002,-27.83},{0.6666667,-9.276667,1.3748588e-07,-std::numeric_limits<float>::infinity()},{0.8333333,-9.276667,0.0,0.0}};
static const Key snow57_root1[]={{0.0,0.51,0.0,-std::numeric_limits<float>::infinity()},{0.33333334,0.51,0.0,0.0},{0.6666667,0.304,-0.38400024,-0.3839999},{1.0,0.24,3.671652e-08,-std::numeric_limits<float>::infinity()},{1.3333334,0.24,0.0,0.0},{1.6666666,-0.084,-0.9060003,-0.906},{2.0,-0.364,-1.3176614e-07,0.0}};
static const Key snow57_root3[]={{0.0,0.0,0.0,-std::numeric_limits<float>::infinity()},{0.33333334,0.0,0.0,0.0},{0.5,-5.18,-27.830002,-27.83},{0.6666667,-9.276667,1.3748588e-07,-std::numeric_limits<float>::infinity()},{0.8333333,-9.276667,0.0,0.0}};
static const Key snow62_root2[]={{0.0,-8.149817,0.0,-7.0709143},{1.0,-15.220732,-7.0709124,0.0}};
static const Key snow83_root1[]={{0.3,0.0,0.0,0.0},{0.75,-1.034,2.1016099e-08,0.0}};
static const Key snow83_root2[]={{0.0,0.0,0.0,-2.0},{0.5,-1.0,-2.0,0.0}};
static const Key snow86_root1[]={{0.3,0.0,0.0,0.0},{0.75,-1.034,2.1016099e-08,0.0}};
static const Key snow86_root2[]={{0.0,0.0,0.0,-2.0},{0.5,-1.0,-2.0,0.0}};
static const Key jackson307_root2[]={{0.0,3.7106,0.0,0.0},{0.33333334,3.445,1.4247892e-07,-std::numeric_limits<float>::infinity()},{0.8333333,3.445,0.0,0.0},{1.1666666,3.068,2.3130579e-07,-std::numeric_limits<float>::infinity()},{1.3333334,3.068,0.0,0.0},{1.6666666,3.074,-4.0539367e-09,0.0},{2.0,2.808,2.528821e-07,-std::numeric_limits<float>::infinity()},{2.5,2.808,0.0,0.0},{2.8333333,2.432,2.9372958e-07,0.0}};
static const Key jackson307_root3[]={{0.0,3.7106,0.0,0.0},{3.3333333,3.7106,0.0,0.0}};
static const Key jackson307_root7[]={{0.0,4.1067133,0.0,0.0},{0.33333334,4.2,0.39323997,0.39323997},{0.5,4.3033333,0.38333344,0.38333324},{0.8333333,4.3916664,0.6700001,0.6700001},{1.0,4.6383333,-2.6305605e-07,0.0},{1.1666666,4.633333,-3.179929e-09,0.0},{1.3333334,4.6825,0.39749902,0.39749902},{1.5,4.765833,0.38249877,0.38249883},{1.6666666,4.8099995,0.5299988,0.5299987},{1.8333334,4.9624996,0.9000005,0.90000045},{2.0,5.1099997,8.185782e-08,0.0}};
static const Key jackson308_root2[]={{0.0,3.7106,0.0,0.0},{0.33333334,3.445,1.4247892e-07,-std::numeric_limits<float>::infinity()},{0.8333333,3.445,0.0,0.0},{1.1666666,3.068,2.3130579e-07,-std::numeric_limits<float>::infinity()},{1.3333334,3.068,0.0,0.0},{1.6666666,3.074,-4.0539367e-09,0.0},{2.0,2.808,2.528821e-07,-std::numeric_limits<float>::infinity()},{2.5,2.808,0.0,0.0},{2.8333333,2.432,2.9372958e-07,0.0}};
static const Key jackson308_root3[]={{0.0,3.7106,0.0,0.0},{3.3333333,3.7106,0.0,0.0}};
static const Key jackson308_root7[]={{0.0,4.1067133,0.0,0.0},{0.33333334,4.2,0.39323997,0.39323997},{0.5,4.3033333,0.38333344,0.38333324},{0.8333333,4.3916664,0.6700001,0.6700001},{1.0,4.6383333,-2.6305605e-07,0.0},{1.1666666,4.633333,-3.179929e-09,0.0},{1.3333334,4.6825,0.39749902,0.39749902},{1.5,4.765833,0.38249877,0.38249883},{1.6666666,4.8099995,0.5299988,0.5299987},{1.8333334,4.9624996,0.9000005,0.90000045},{2.0,5.1099997,8.185782e-08,0.0}};
static const Key jackson309_root2[]={{0.0,3.7106,0.0,0.0},{0.33333334,3.445,1.4247892e-07,-std::numeric_limits<float>::infinity()},{0.8333333,3.445,0.0,0.0},{1.1666666,3.068,2.3130579e-07,-std::numeric_limits<float>::infinity()},{1.3333334,3.068,0.0,0.0},{1.6666666,3.074,-4.0539367e-09,0.0},{2.0,2.808,2.528821e-07,-std::numeric_limits<float>::infinity()},{2.5,2.808,0.0,0.0},{2.8333333,2.432,2.9372958e-07,0.0}};
static const Key jackson309_root3[]={{0.0,3.7106,0.0,0.0},{3.3333333,3.7106,0.0,0.0}};
static const Key jackson309_root7[]={{0.0,4.1067133,0.0,0.0},{0.33333334,4.2,0.39323997,0.39323997},{0.5,4.3033333,0.38333344,0.38333324},{0.8333333,4.3916664,0.6700001,0.6700001},{1.0,4.6383333,-2.6305605e-07,0.0},{1.1666666,4.633333,-3.179929e-09,0.0},{1.3333334,4.6825,0.39749902,0.39749902},{1.5,4.765833,0.38249877,0.38249883},{1.6666666,4.8099995,0.5299988,0.5299987},{1.8333334,4.9624996,0.9000005,0.90000045},{2.0,5.1099997,8.185782e-08,0.0}};
static const Key digpick319_root1[]={{0.0,0.0,0.0,-0.34142858},{0.5833333,-0.19916666,-0.19071427,-0.19071425},{0.6666667,-0.20249999,-0.117500015,-0.11749998},{1.0,-0.26749998,-0.29374996,-0.29374996},{1.3333334,-0.3983333,-0.43125007,-0.43125007},{1.6666666,-0.555,-0.38375014,-0.38375002},{2.0,-0.65416664,-0.21624987,-0.21624997},{2.3333333,-0.69916666,-0.18812495,-0.18812495},{3.0,-0.8599999,-0.24124981,0.0}};
static const Key digpick319_root5[]={{0.0,0.0,0.0,-0.82379997},{1.3333334,-1.0984,-0.8237996,0.0}};
static const Key digpick320_root1[]={{0.0,0.0,0.0,-0.34142858},{0.5833333,-0.19916666,-0.19071427,-0.19071425},{0.6666667,-0.20249999,-0.117500015,-0.11749998},{1.0,-0.26749998,-0.29374996,-0.29374996},{1.3333334,-0.3983333,-0.43125007,-0.43125007},{1.6666666,-0.555,-0.38375014,-0.38375002},{2.0,-0.65416664,-0.21624987,-0.21624997},{2.3333333,-0.69916666,-0.18812495,-0.18812495},{3.0,-0.8599999,-0.24124981,0.0}};
static const Key digpick320_root5[]={{0.0,0.0,0.0,-0.82379997},{1.3333334,-1.0984,-0.8237996,0.0}};
static const Key jumpbox324_root1[]={{0.0,1.3935484,0.0,0.0},{0.9166667,0.23548387,-0.2024813,-0.20248128},{1.0833334,0.18064517,-0.62672824,-0.6267281},{1.2666667,-0.31612903,-2.7834108,-2.783411},{1.4333333,-0.7935484,-1.7294487,-1.7294487},{1.7833333,-1.2096775,4.3211617e-07,0.0}};
static const Key jumpbox325_root1[]={{0.0,1.3935484,0.0,0.0},{0.9166667,0.23548387,-0.2024813,-0.20248128},{1.0833334,0.18064517,-0.62672824,-0.6267281},{1.2666667,-0.31612903,-2.7834108,-2.783411},{1.4333333,-0.7935484,-1.7294487,-1.7294487},{1.7833333,-1.2096775,4.3211617e-07,0.0}};
static const Key jumpbox326_root1[]={{0.0,1.3935484,0.0,0.0},{0.9166667,0.23548387,-0.2024813,-0.20248128},{1.0833334,0.18064517,-0.62672824,-0.6267281},{1.2666667,-0.31612903,-2.7834108,-2.783411},{1.4333333,-0.7935484,-1.7294487,-1.7294487},{1.7833333,-1.2096775,4.3211617e-07,0.0}};
static const Key lostsnow95_root1[]={{0.0,-0.11333334,0.0,-3.1766665},{1.0,-3.2899997,-3.1766675,0.0}};
static const Key lostsnow95_root2[]={{0.0,-0.11333334,0.0,-std::numeric_limits<float>::infinity()},{0.56666666,-0.11333334,0.0,0.0},{1.4333333,-1.6533332,8.522545e-07,0.0}};
static const Key lostsnow96_root1[]={{0.0,0.0,0.0,0.59999996},{1.0,0.59999996,0.6000002,0.0}};
static const Key lostsnow96_root2[]={{0.0,0.0,0.0,-2.3999999},{1.0,-2.3999999,-2.4000008,0.0}};
static const Key waterbox239_root1[]={{0.0,1.3935484,0.0,-5.9096775},{1.0,-4.516129,-5.9096775,0.0}};
static const Key blackbox253_root1[]={{0.0,0.30499998,0.0,-std::numeric_limits<float>::infinity()},{0.083333336,0.30499998,0.0,0.0},{0.6666667,0.11666666,-8.1346165e-08,-std::numeric_limits<float>::infinity()},{0.75,0.11666666,0.0,0.0},{1.5,-0.0074999994,6.7055225e-08,0.0}};
static const Key hypick75_root1[]={{0.0,0.0,0.0,-0.34142858},{0.5833333,-0.19916666,-0.19071427,-0.19071425},{0.6666667,-0.20249999,-0.117500015,-0.11749998},{1.0,-0.26749998,-0.29374996,-0.29374996},{1.3333334,-0.3983333,-0.43125007,-0.43125007},{1.6666666,-0.555,-0.38375014,-0.38375002},{2.0,-0.65416664,-0.21624987,-0.21624997},{2.3333333,-0.69916666,-0.18812495,-0.18812495},{3.0,-0.8599999,-0.24124981,0.0}};
static const Key hypick75_root5[]={{0.0,0.0,0.0,-0.82379997},{1.3333334,-1.0984,-0.8237996,0.0}};
static const Key directsmall67_root2[]={{0.0,-8.149817,0.0,-7.0709143},{1.0,-15.220732,-7.0709124,0.0}};
static const Key directsmall68_root3[]={{0.0,0.0,0.0,0.0},{0.33333334,-3.4333332,1.8417835e-06,0.0}};
static const Key patroldolphin61_root3[]={{0.0,6.73,0.0,-0.24000025},{2.0,6.2499995,-0.24000025,0.0}};
static const Key patroldolphin134_root3[]={{0.0,6.73,0.0,-0.24000025},{2.0,6.2499995,-0.24000025,0.0}};
static const Key snowshield50_root3[]={{0.0,5.131,0.0,0.0},{0.35,5.0848,-0.23107746,-0.23107749},{0.65,4.9807997,-0.3419996,-0.34199956},{1.0166667,4.8568,3.7498587e-08,0.0},{1.3,4.9272,-1.02942316e-07,0.0},{1.6833333,4.8287997,-0.2923634,-0.29236338},{2.0333333,4.7128,-0.33726257,-0.33726266},{2.3166666,4.6152,-0.28676912,-0.2867691},{2.6833334,4.5264,4.0772832e-08,0.0},{2.8333333,4.5344,0.10666531,0.106665306},{2.9833333,4.5592,0.0064011076,0.0064010634},{3.3333333,4.56,4.191303e-10,0.0}};
static const Key snowshield50_root4[]={{0.0,5.131,0.0,0.0},{0.35,5.0848,-0.23107746,-0.23107749},{0.65,4.9807997,-0.3419996,-0.34199956},{1.0166667,4.8568,3.7498587e-08,0.0},{1.3,4.9272,-1.02942316e-07,0.0},{1.6833333,4.8287997,-0.2923634,-0.29236338},{2.0333333,4.7128,-0.33726257,-0.33726266},{2.3166666,4.6152,-0.28676912,-0.2867691},{2.6833334,4.5264,4.0772832e-08,0.0},{2.8333333,4.5344,0.10666531,0.106665306},{2.9833333,4.5592,0.0064011076,0.0064010634},{3.3333333,4.56,4.191303e-10,0.0}};
static const Key levitation245_root1[]={{0.0,0.074,0.0,-0.816},{1.0,-0.742,-0.816,0.0}};
static const Key levitation245_root2[]={{0.0,0.148,0.0,0.0},{1.0,-1.778,2.3841858e-07,0.0}};
static const Key levitation236_root1[]={{0.0,0.074,0.0,-0.816},{1.0,-0.742,-0.816,0.0}};
static const Key levitation236_root2[]={{0.0,0.148,0.0,0.0},{1.0,-1.778,2.3841858e-07,0.0}};
static const Key eternal330_root1[]={{0.0,3.988604,0.0,-1.4871169},{2.0,1.0143702,-1.4871174,0.0}};
static const Key eternal330_root2[]={{0.5833333,-13.399707,0.0,0.0},{1.0,-21.664946,-6.8254093e-07,0.0}};
static const Key eternal331_root1[]={{0.0,3.988604,0.0,-1.4871169},{2.0,1.0143702,-1.4871174,0.0}};
static const Key eternal331_root2[]={{0.5833333,-13.399707,0.0,0.0},{1.0,-21.664946,-6.8254093e-07,0.0}};
static const Key eternal332_root1[]={{0.0,3.988604,0.0,-1.4871169},{2.0,1.0143702,-1.4871174,0.0}};
static const Key eternal332_root4[]={{0.0,4.6585894,0.0,0.0},{0.8333333,4.6585894,0.0,0.0}};
static const Key eternal332_root5[]={{0.0,4.6585894,0.0,0.0},{0.5,4.6585894,0.0,0.0}};
static const Key bedrock132_root1[]={{0.0,2.386,0.0,-0.5539999},{0.5,2.109,-0.646,-0.646},{0.6666667,1.986,-0.7824377,-0.7824375},{1.2,1.545,-0.55968714,-0.55968714},{1.3333334,1.506,-0.36724988,-0.3672498},{1.8333334,1.285,-0.22100008,-0.22100008},{2.0,1.285,-0.37333336,-0.3733333},{2.75,0.725,-0.7466666,0.0}};
double Sample(const Curve& c,double t){const auto* k=c.keys;if(t<=k[0].t)return k[0].x;for(unsigned i=1;i<c.count;++i){const auto& a=k[i-1];const auto& b=k[i];if(t<=b.t){if(t==b.t)return b.x;if(!std::isfinite(a.outSlope)||!std::isfinite(b.inSlope))return a.x;const double d=b.t-a.t,u=(t-a.t)/d,u2=u*u,u3=u2*u;return (2*u3-3*u2+1)*a.x+(u3-2*u2+u)*d*a.outSlope+(-2*u3+3*u2)*b.x+(u3-u2)*d*b.inSlope;}}return k[c.count-1].x;}
bool CurveFor(uint16_t kind,uint8_t state,Curve& c){switch((unsigned(kind)<<8)|state){
case 33793:c={bedrock132_root1,8,1.2,2.75,true};return true;

case 84993:c={eternal332_root1,2,0.31941,2.0,true};return true;
case 84996:c={eternal332_root4,2,0.31941,0.8333333,false};return true;
case 84997:c={eternal332_root5,2,0.31941,0.5,true};return true;

case 84737:c={eternal331_root1,2,0.31941,2.0,true};return true;
case 84738:c={eternal331_root2,2,0.31941,1.1666666,false};return true;

case 84481:c={eternal330_root1,2,0.31941,2.0,true};return true;
case 84482:c={eternal330_root2,2,0.31941,1.1666666,false};return true;

case 60417:c={levitation236_root1,2,0.5,1.0,true};return true;
case 60418:c={levitation236_root2,2,0.5,1.0,false};return true;

case 62721:c={levitation245_root1,2,0.5,1.0,true};return true;
case 62722:c={levitation245_root2,2,0.5,1.0,false};return true;

case 12803:c={snowshield50_root3,12,1.25,3.3333333,true};return true;
case 12804:c={snowshield50_root4,12,1.25,3.3333333,true};return true;

case 15619:c={patroldolphin61_root3,2,1.2,2.0,true};return true;
case 34307:c={patroldolphin134_root3,2,1.2,2.0,true};return true;

case 17154:c={directsmall67_root2,2,0.29289,1.0,true};return true;
case 17411:c={directsmall68_root3,2,0.2,0.33333334,true};return true;

case 19201:c={hypick75_root1,9,1.25,3.0,true};return true;
case 19205:c={hypick75_root5,2,1.25,1.35,true};return true;

case 64769:c={blackbox253_root1,5,1.2,1.5,true};return true;

case 61185:c={waterbox239_root1,2,0.31,1.0,true};return true;

case 24321:c={lostsnow95_root1,2,0.4,1.0,true};return true;
case 24322:c={lostsnow95_root2,3,0.4,2.0,true};return true;
case 24577:c={lostsnow96_root1,2,0.4,1.0,true};return true;
case 24578:c={lostsnow96_root2,2,0.4,1.0,true};return true;

case 82945:c={jumpbox324_root1,6,0.31,2.0,true};return true;
case 83201:c={jumpbox325_root1,6,0.31,2.0,true};return true;
case 83457:c={jumpbox326_root1,6,0.31,2.0,true};return true;

case 81665:c={digpick319_root1,9,1.25,3.0,true};return true;
case 81669:c={digpick319_root5,2,1.25,1.35,true};return true;
case 81921:c={digpick320_root1,9,1.25,3.0,true};return true;
case 81925:c={digpick320_root5,2,1.25,1.35,true};return true;

case 78594:c={jackson307_root2,9,1.2,3.3333333,false};return true;
case 78595:c={jackson307_root3,2,1.2,3.3333333,false};return true;
case 78599:c={jackson307_root7,11,1.2,2.0,true};return true;
case 78850:c={jackson308_root2,9,1.2,3.3333333,false};return true;
case 78851:c={jackson308_root3,2,1.2,3.3333333,false};return true;
case 78855:c={jackson308_root7,11,1.2,2.0,true};return true;
case 79106:c={jackson309_root2,9,1.2,3.3333333,false};return true;
case 79107:c={jackson309_root3,2,1.2,3.3333333,false};return true;
case 79111:c={jackson309_root7,11,1.2,2.0,true};return true;

case 14337:c={snow56_root1,7,0.3,2.0,true};return true;
case 14339:c={snow56_root3,5,0.3,0.8333333,false};return true;
case 14593:c={snow57_root1,7,0.4,2.0,true};return true;
case 14595:c={snow57_root3,5,0.4,0.8333333,false};return true;
case 15874:c={snow62_root2,2,0.29289,1.0,true};return true;
case 21249:c={snow83_root1,2,0.65,1.25,true};return true;
case 21250:c={snow83_root2,2,0.65,0.5,true};return true;
case 22017:c={snow86_root1,2,0.8,1.25,true};return true;
case 22018:c={snow86_root2,2,0.8,0.5,true};return true;

case 66306:c={endo259_root2,2,.5,2.0,true};return true;
case 66308:c={endo259_root4,2,.5,3.0,true};return true;
case 66309:c={endo259_root5,2,.5,1.0,false};return true;

case 67073:c={snow262_root1,2,1.25,3.0,true};return true;
case 67077:c={snow262_root5,2,1.25,3.0,true};return true;

case 51713: c={k202_1,2,1.25,3.0,true};return true;
case 51714: c={k202_2,12,1.25,3.3333333,true};return true;
case 52227: c={k204_3,2,1.2,2.0,true};return true;
case 53761: c={k210_1,2,0.25,2.0,true};return true;
case 55811: c={k218_3,2,0.5,2.5,false};return true;
case 55812: c={k218_4,2,0.5,3.1666667,true};return true;
case 55814: c={k218_6,2,0.5,3.1666667,true};return true;
case 56065: c={k219_1,2,0.4,2.0,true};return true;
case 56323: c={k220_3,2,1.5,2.0,true};return true;
case 56577: c={k221_1,2,0.3,4.1666665,true};return true;
case 56578: c={k221_2,1,0.3,4.1666665,false};return true;
case 56579: c={k221_3,2,0.3,4.1666665,true};return true;
case 57346: c={k224_2,3,0.4,2.5166667,true};return true;
default:return false;}}
}
bool SourceRootDelta347(uint16_t kind,uint8_t state,FusionSourceGraph313Cursor a,FusionSourceGraph313Cursor b,double& out){if(kind==89||kind==90)return SourceRootDelta313(40,state,a,b,out);const auto* g=FindFusionSourceGraph347(kind);if(!g||state>=g->stateCount||!FusionSourceGraph313CursorValid(g->states[state],a)||!FusionSourceGraph313CursorValid(g->states[state],b)||b.loop<a.loop||(b.loop==a.loop&&b.seconds<a.seconds))return false;Curve c;if(!CurveFor(kind,state,c)){out=0;return true;}const double d=(double(b.loop-a.loop)*(Sample(c,c.duration)-Sample(c,0))+Sample(c,b.seconds)-Sample(c,a.seconds))*c.scale;if(!std::isfinite(d))return false;out=d;return true;}
}
