/* ------------------------------------------------------------
name: "amp_glass"
Code generated with Faust 2.88.0 (https://faust.grame.fr)
Compilation options: -lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_glass -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0
------------------------------------------------------------ */

#ifndef  __DSP_Amp_glass_H__
#define  __DSP_Amp_glass_H__

#ifndef FAUSTFLOAT
#define FAUSTFLOAT float
#endif 

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <math.h>
#ifndef FAUST_INT_WRAP
#define FAUST_INT_WRAP
inline int faust_wrap_add(int a, int b) { return int((unsigned int)a + (unsigned int)b); }
inline int faust_wrap_sub(int a, int b) { return int((unsigned int)a - (unsigned int)b); }
inline int faust_wrap_mul(int a, int b) { return int((unsigned int)a * (unsigned int)b); }
#endif


#ifndef FAUSTCLASS 
#define FAUSTCLASS DSP_Amp_glass
#endif

#ifdef __APPLE__ 
#define exp10f __exp10f
#define exp10 __exp10
#endif

#if defined(_WIN32)
#define RESTRICT __restrict
#else
#define RESTRICT __restrict__
#endif

const static double fDSP_Amp_glassSIG0Wave0[2049] = {-3.05375,-3.05346,-3.05318,-3.05289,-3.05261,-3.05232,-3.05203,-3.05175,-3.05146,-3.05117,-3.05089,-3.0506,-3.05031,-3.05002,-3.04973,-3.04945,-3.04916,-3.04887,-3.04858,-3.04829,-3.048,-3.04771,-3.04742,-3.04712,-3.04683,-3.04654,-3.04625,-3.04596,-3.04566,-3.04537,-3.04508,-3.04478,-3.04449,-3.0442,-3.0439,-3.04361,-3.04331,-3.04302,-3.04272,-3.04242,-3.04213,-3.04183,-3.04154,-3.04124,-3.04094,-3.04064,-3.04034,-3.04005,-3.03975,-3.03945,-3.03915,-3.03885,-3.03855,-3.03825,-3.03795,-3.03765,-3.03735,-3.03705,-3.03674,-3.03644,-3.03614,-3.03584,-3.03553,-3.03523,-3.03493,-3.03462,-3.03432,-3.03401,-3.03371,-3.0334,-3.0331,-3.03279,-3.03249,-3.03218,-3.03187,-3.03157,-3.03126,-3.03095,-3.03064,-3.03033,-3.03003,-3.02972,-3.02941,-3.0291,-3.02879,-3.02848,-3.02817,-3.02785,-3.02754,-3.02723,-3.02692,-3.02661,-3.02629,-3.02598,-3.02567,-3.02535,-3.02504,-3.02473,-3.02441,-3.0241,-3.02378,-3.02346,-3.02315,-3.02283,-3.02252,-3.0222,-3.02188,-3.02156,-3.02124,-3.02093,-3.02061,-3.02029,-3.01997,-3.01965,-3.01933,-3.01901,-3.01869,-3.01837,-3.01804,-3.01772,-3.0174,-3.01708,-3.01675,-3.01643,-3.01611,-3.01578,-3.01546,-3.01513,-3.01481,-3.01448,-3.01416,-3.01383,-3.0135,-3.01318,-3.01285,-3.01252,-3.01219,-3.01186,-3.01154,-3.01121,-3.01088,-3.01055,-3.01022,-3.00989,-3.00955,-3.00922,-3.00889,-3.00856,-3.00823,-3.00789,-3.00756,-3.00723,-3.00689,-3.00656,-3.00622,-3.00589,-3.00555,-3.00522,-3.00488,-3.00454,-3.00421,-3.00387,-3.00353,-3.00319,-3.00285,-3.00251,-3.00218,-3.00184,-3.0015,-3.00115,-3.00081,-3.00047,-3.00013,-2.99979,-2.99945,-2.9991,-2.99876,-2.99842,-2.99807,-2.99773,-2.99738,-2.99704,-2.99669,-2.99634,-2.996,-2.99565,-2.9953,-2.99496,-2.99461,-2.99426,-2.99391,-2.99356,-2.99321,-2.99286,-2.99251,-2.99216,-2.99181,-2.99145,-2.9911,-2.99075,-2.9904,-2.99004,-2.98969,-2.98933,-2.98898,-2.98862,-2.98827,-2.98791,-2.98755,-2.9872,-2.98684,-2.98648,-2.98612,-2.98576,-2.98541,-2.98505,-2.98469,-2.98433,-2.98396,-2.9836,-2.98324,-2.98288,-2.98252,-2.98215,-2.98179,-2.98143,-2.98106,-2.9807,-2.98033,-2.97996,-2.9796,-2.97923,-2.97886,-2.9785,-2.97813,-2.97776,-2.97739,-2.97702,-2.97665,-2.97628,-2.97591,-2.97554,-2.97517,-2.97479,-2.97442,-2.97405,-2.97367,-2.9733,-2.97293,-2.97255,-2.97218,-2.9718,-2.97142,-2.97105,-2.97067,-2.97029,-2.96991,-2.96953,-2.96915,-2.96877,-2.96839,-2.96801,-2.96763,-2.96725,-2.96687,-2.96648,-2.9661,-2.96572,-2.96533,-2.96495,-2.96456,-2.96418,-2.96379,-2.9634,-2.96302,-2.96263,-2.96224,-2.96185,-2.96146,-2.96107,-2.96068,-2.96029,-2.9599,-2.95951,-2.95912,-2.95872,-2.95833,-2.95794,-2.95754,-2.95715,-2.95675,-2.95635,-2.95596,-2.95556,-2.95516,-2.95477,-2.95437,-2.95397,-2.95357,-2.95317,-2.95277,-2.95237,-2.95196,-2.95156,-2.95116,-2.95075,-2.95035,-2.94995,-2.94954,-2.94913,-2.94873,-2.94832,-2.94791,-2.94751,-2.9471,-2.94669,-2.94628,-2.94587,-2.94546,-2.94505,-2.94464,-2.94422,-2.94381,-2.9434,-2.94298,-2.94257,-2.94215,-2.94174,-2.94132,-2.9409,-2.94049,-2.94007,-2.93965,-2.93923,-2.93881,-2.93839,-2.93797,-2.93755,-2.93712,-2.9367,-2.93628,-2.93585,-2.93543,-2.935,-2.93458,-2.93415,-2.93372,-2.9333,-2.93287,-2.93244,-2.93201,-2.93158,-2.93115,-2.93072,-2.93028,-2.92985,-2.92942,-2.92899,-2.92855,-2.92812,-2.92768,-2.92724,-2.92681,-2.92637,-2.92593,-2.92549,-2.92505,-2.92461,-2.92417,-2.92373,-2.92329,-2.92284,-2.9224,-2.92196,-2.92151,-2.92107,-2.92062,-2.92017,-2.91972,-2.91928,-2.91883,-2.91838,-2.91793,-2.91748,-2.91703,-2.91657,-2.91612,-2.91567,-2.91521,-2.91476,-2.9143,-2.91385,-2.91339,-2.91293,-2.91247,-2.91201,-2.91155,-2.91109,-2.91063,-2.91017,-2.90971,-2.90924,-2.90878,-2.90831,-2.90785,-2.90738,-2.90692,-2.90645,-2.90598,-2.90551,-2.90504,-2.90457,-2.9041,-2.90363,-2.90315,-2.90268,-2.90221,-2.90173,-2.90125,-2.90078,-2.9003,-2.89982,-2.89934,-2.89886,-2.89838,-2.8979,-2.89742,-2.89694,-2.89645,-2.89597,-2.89549,-2.895,-2.89451,-2.89403,-2.89354,-2.89305,-2.89256,-2.89207,-2.89158,-2.89108,-2.89059,-2.8901,-2.8896,-2.88911,-2.88861,-2.88811,-2.88762,-2.88712,-2.88662,-2.88612,-2.88562,-2.88511,-2.88461,-2.88411,-2.8836,-2.8831,-2.88259,-2.88208,-2.88157,-2.88107,-2.88056,-2.88005,-2.87953,-2.87902,-2.87851,-2.87799,-2.87748,-2.87696,-2.87645,-2.87593,-2.87541,-2.87489,-2.87437,-2.87385,-2.87333,-2.8728,-2.87228,-2.87175,-2.87123,-2.8707,-2.87017,-2.86965,-2.86912,-2.86859,-2.86805,-2.86752,-2.86699,-2.86645,-2.86592,-2.86538,-2.86485,-2.86431,-2.86377,-2.86323,-2.86269,-2.86215,-2.8616,-2.86106,-2.86051,-2.85997,-2.85942,-2.85887,-2.85832,-2.85777,-2.85722,-2.85667,-2.85612,-2.85556,-2.85501,-2.85445,-2.8539,-2.85334,-2.85278,-2.85222,-2.85166,-2.8511,-2.85053,-2.84997,-2.8494,-2.84884,-2.84827,-2.8477,-2.84713,-2.84656,-2.84599,-2.84541,-2.84484,-2.84426,-2.84369,-2.84311,-2.84253,-2.84195,-2.84137,-2.84079,-2.84021,-2.83962,-2.83904,-2.83845,-2.83786,-2.83727,-2.83668,-2.83609,-2.8355,-2.83491,-2.83431,-2.83372,-2.83312,-2.83252,-2.83192,-2.83132,-2.83072,-2.83012,-2.82951,-2.82891,-2.8283,-2.82769,-2.82708,-2.82647,-2.82586,-2.82525,-2.82463,-2.82402,-2.8234,-2.82278,-2.82216,-2.82154,-2.82092,-2.8203,-2.81967,-2.81905,-2.81842,-2.81779,-2.81716,-2.81653,-2.8159,-2.81526,-2.81463,-2.81399,-2.81335,-2.81271,-2.81207,-2.81143,-2.81079,-2.81014,-2.80949,-2.80885,-2.8082,-2.80755,-2.8069,-2.80624,-2.80559,-2.80493,-2.80427,-2.80361,-2.80295,-2.80229,-2.80163,-2.80096,-2.80029,-2.79963,-2.79896,-2.79829,-2.79761,-2.79694,-2.79626,-2.79559,-2.79491,-2.79423,-2.79354,-2.79286,-2.79218,-2.79149,-2.7908,-2.79011,-2.78942,-2.78873,-2.78803,-2.78733,-2.78664,-2.78594,-2.78523,-2.78453,-2.78383,-2.78312,-2.78241,-2.7817,-2.78099,-2.78028,-2.77956,-2.77884,-2.77813,-2.7774,-2.77668,-2.77596,-2.77523,-2.77451,-2.77378,-2.77304,-2.77231,-2.77158,-2.77084,-2.7701,-2.76936,-2.76862,-2.76787,-2.76713,-2.76638,-2.76563,-2.76488,-2.76412,-2.76337,-2.76261,-2.76185,-2.76109,-2.76033,-2.75956,-2.75879,-2.75802,-2.75725,-2.75648,-2.7557,-2.75492,-2.75414,-2.75336,-2.75258,-2.75179,-2.751,-2.75021,-2.74942,-2.74862,-2.74782,-2.74703,-2.74622,-2.74542,-2.74461,-2.7438,-2.74299,-2.74218,-2.74137,-2.74055,-2.73973,-2.73891,-2.73808,-2.73725,-2.73642,-2.73559,-2.73476,-2.73392,-2.73308,-2.73224,-2.7314,-2.73055,-2.7297,-2.72885,-2.728,-2.72714,-2.72628,-2.72542,-2.72455,-2.72369,-2.72282,-2.72195,-2.72107,-2.72019,-2.71931,-2.71843,-2.71754,-2.71665,-2.71576,-2.71487,-2.71397,-2.71307,-2.71217,-2.71126,-2.71035,-2.70944,-2.70853,-2.70761,-2.70669,-2.70576,-2.70484,-2.70391,-2.70298,-2.70204,-2.7011,-2.70016,-2.69921,-2.69826,-2.69731,-2.69636,-2.6954,-2.69444,-2.69347,-2.6925,-2.69153,-2.69056,-2.68958,-2.6886,-2.68761,-2.68662,-2.68563,-2.68463,-2.68363,-2.68263,-2.68162,-2.68061,-2.6796,-2.67858,-2.67756,-2.67653,-2.6755,-2.67447,-2.67343,-2.67239,-2.67134,-2.67029,-2.66924,-2.66818,-2.66712,-2.66606,-2.66499,-2.66391,-2.66283,-2.66175,-2.66066,-2.65957,-2.65847,-2.65737,-2.65627,-2.65516,-2.65405,-2.65293,-2.6518,-2.65067,-2.64954,-2.6484,-2.64726,-2.64611,-2.64496,-2.6438,-2.64264,-2.64147,-2.6403,-2.63912,-2.63794,-2.63675,-2.63555,-2.63435,-2.63315,-2.63194,-2.63072,-2.6295,-2.62827,-2.62704,-2.6258,-2.62455,-2.6233,-2.62204,-2.62078,-2.61951,-2.61823,-2.61695,-2.61566,-2.61437,-2.61306,-2.61176,-2.61044,-2.60912,-2.60779,-2.60645,-2.60511,-2.60376,-2.6024,-2.60104,-2.59966,-2.59828,-2.59689,-2.5955,-2.5941,-2.59268,-2.59126,-2.58984,-2.5884,-2.58696,-2.5855,-2.58404,-2.58257,-2.58109,-2.5796,-2.57811,-2.5766,-2.57508,-2.57356,-2.57202,-2.57048,-2.56892,-2.56735,-2.56578,-2.56419,-2.56259,-2.56099,-2.55937,-2.55774,-2.5561,-2.55444,-2.55278,-2.5511,-2.54941,-2.54771,-2.546,-2.54427,-2.54253,-2.54077,-2.53901,-2.53722,-2.53543,-2.53362,-2.53179,-2.52995,-2.52809,-2.52622,-2.52434,-2.52243,-2.52051,-2.51857,-2.51662,-2.51464,-2.51265,-2.51065,-2.50862,-2.50656,-2.5045,-2.50241,-2.5003,-2.49816,-2.49601,-2.49383,-2.49163,-2.4894,-2.48715,-2.48488,-2.48257,-2.48024,-2.47789,-2.47551,-2.47309,-2.47064,-2.46816,-2.46566,-2.46311,-2.46052,-2.45791,-2.45526,-2.45256,-2.44983,-2.44706,-2.44424,-2.44137,-2.43845,-2.43549,-2.43248,-2.4294,-2.42627,-2.42309,-2.41983,-2.4165,-2.41311,-2.40966,-2.4061,-2.40246,-2.39874,-2.39494,-2.391,-2.38696,-2.38281,-2.37854,-2.37409,-2.36949,-2.36473,-2.35981,-2.3546,-2.34916,-2.34348,-2.33751,-2.33104,-2.32415,-2.31677,-2.30871,-2.29945,-2.2888,-2.27602,-2.25903,-2.23511,-2.21011,-2.18509,-2.16009,-2.13511,-2.11015,-2.0852,-2.06027,-2.03537,-2.01047,-1.9856,-1.96074,-1.93591,-1.91108,-1.88628,-1.8615,-1.83673,-1.81198,-1.78724,-1.76253,-1.73784,-1.71316,-1.68849,-1.66385,-1.63923,-1.61462,-1.59003,-1.56546,-1.5409,-1.51636,-1.49184,-1.46734,-1.44286,-1.41839,-1.39394,-1.36951,-1.3451,-1.3207,-1.29632,-1.27196,-1.24762,-1.22329,-1.19898,-1.17469,-1.15042,-1.12616,-1.10192,-1.0777,-1.05349,-1.02931,-1.00514,-0.98099,-0.95685,-0.93273,-0.90864,-0.88455,-0.86049,-0.83644,-0.81241,-0.7884,-0.7644,-0.74042,-0.71646,-0.69252,-0.66859,-0.64468,-0.62079,-0.59692,-0.57306,-0.54922,-0.5254,-0.50159,-0.4778,-0.45403,-0.43028,-0.40654,-0.38282,-0.35912,-0.33544,-0.31177,-0.28812,-0.26448,-0.24087,-0.21727,-0.19368,-0.17012,-0.14657,-0.12304,-0.09952,-0.07603,-0.05255,-0.02909,-0.00564,0.01779,0.0412,0.0646,0.08798,0.11133,0.13468,0.15801,0.18132,0.20461,0.22788,0.25115,0.27439,0.29761,0.32082,0.34401,0.36719,0.39035,0.41349,0.43661,0.45972,0.48281,0.50588,0.52894,0.55198,0.575,0.59801,0.621,0.64398,0.66693,0.68987,0.7128,0.7357,0.75859,0.78146,0.80432,0.82716,0.84998,0.87279,0.89558,0.91835,0.94111,0.96385,0.98657,1.00928,1.03196,1.05464,1.0773,1.09994,1.12256,1.14517,1.16776,1.19033,1.21289,1.23543,1.25795,1.28046,1.30295,1.32543,1.34789,1.37033,1.39275,1.41516,1.43755,1.45993,1.48229,1.50464,1.52696,1.54927,1.57156,1.59384,1.6161,1.63835,1.66058,1.68279,1.70495,1.72636,1.74689,1.76635,1.78466,1.80229,1.81929,1.83563,1.85129,1.86652,1.88133,1.89567,1.90957,1.92316,1.93644,1.94938,1.96199,1.97436,1.98651,1.99837,2.00999,2.02142,2.03267,2.04368,2.0545,2.06518,2.0757,2.08601,2.09619,2.10623,2.11614,2.12588,2.1355,2.14501,2.15441,2.16365,2.1728,2.18185,2.19079,2.19961,2.20835,2.217,2.22555,2.234,2.24237,2.25066,2.25887,2.26699,2.27503,2.28301,2.29091,2.29873,2.30649,2.31419,2.3218,2.32936,2.33685,2.34429,2.35166,2.35896,2.36622,2.37343,2.38056,2.38765,2.39469,2.40168,2.40861,2.41549,2.42232,2.42912,2.43585,2.44254,2.44919,2.4558,2.46236,2.46888,2.47536,2.48179,2.48818,2.49454,2.50086,2.50714,2.51337,2.51958,2.52575,2.53188,2.53797,2.54403,2.55006,2.55605,2.56201,2.56794,2.57383,2.57969,2.58552,2.59133,2.5971,2.60284,2.60855,2.61423,2.61989,2.62551,2.6311,2.63667,2.64222,2.64773,2.65322,2.65868,2.66413,2.66953,2.67492,2.68028,2.68562,2.69093,2.69622,2.70149,2.70673,2.71195,2.71715,2.72232,2.72747,2.7326,2.73771,2.7428,2.74786,2.75291,2.75793,2.76294,2.76792,2.77288,2.77782,2.78275,2.78765,2.79253,2.7974,2.80225,2.80708,2.81188,2.81668,2.82145,2.82621,2.83094,2.83566,2.84037,2.84505,2.84972,2.85437,2.85901,2.86362,2.86823,2.87281,2.87738,2.88193,2.88647,2.891,2.8955,2.89999,2.90447,2.90893,2.91338,2.91781,2.92222,2.92663,2.93101,2.93538,2.93974,2.94409,2.94842,2.95274,2.95704,2.96133,2.96561,2.96987,2.97412,2.97836,2.98258,2.98679,2.99098,2.99517,2.99934,3.0035,3.00765,3.01178,3.0159,3.02001,3.02411,3.0282,3.03227,3.03633,3.04038,3.04442,3.04845,3.05246,3.05647,3.06046,3.06444,3.06841,3.07237,3.07632,3.08026,3.08418,3.0881,3.09201,3.0959,3.09978,3.10366,3.10752,3.11137,3.11522,3.11905,3.12287,3.12668,3.13049,3.13428,3.13806,3.14183,3.1456,3.14935,3.15309,3.15683,3.16055,3.16427,3.16797,3.17167,3.17536,3.17904,3.18271,3.18637,3.19002,3.19366,3.19729,3.20092,3.20453,3.20814,3.21174,3.21533,3.21891,3.22248,3.22604,3.2296,3.23315,3.23669,3.24022,3.24374,3.24725,3.25076,3.25425,3.25775,3.26123,3.2647,3.26817,3.27162,3.27507,3.27852,3.28195,3.28538,3.2888,3.29221,3.29561,3.29901,3.3024,3.30578,3.30915,3.31252,3.31588,3.31923,3.32257,3.32591,3.32924,3.33257,3.33588,3.33919,3.34249,3.34579,3.34908,3.35236,3.35563,3.3589,3.36216,3.36541,3.36866,3.3719,3.37513,3.37836,3.38158,3.38479,3.388,3.3912,3.39439,3.39758,3.40076,3.40394,3.4071,3.41027,3.41342,3.41657,3.41971,3.42285,3.42598,3.42911,3.43222,3.43533,3.43844,3.44154,3.44463,3.44772,3.45081,3.45388,3.45695,3.46001,3.46307,3.46613,3.46917,3.47221,3.47525,3.47828,3.4813,3.48432,3.48733,3.49034,3.49334,3.49633,3.49932,3.50231,3.50528,3.50826,3.51123,3.51419,3.51714,3.5201,3.52304,3.52598,3.52892,3.53185,3.53477,3.53769,3.5406,3.54351,3.54642,3.54932,3.55221,3.5551,3.55798,3.56086,3.56373,3.5666,3.56946,3.57232,3.57517,3.57802,3.58086,3.5837,3.58653,3.58936,3.59218,3.595,3.59781,3.60062,3.60342,3.60622,3.60902,3.61181,3.61459,3.61737,3.62015,3.62292,3.62568,3.62844,3.6312,3.63395,3.6367,3.63944,3.64218,3.64491,3.64764,3.65036,3.65308,3.6558,3.65851,3.66121,3.66392,3.66661,3.66931,3.672,3.67468,3.67736,3.68003,3.68271,3.68537,3.68803,3.69069,3.69335,3.696,3.69864,3.70128,3.70392,3.70655,3.70918,3.71181,3.71443,3.71704,3.71965,3.72226,3.72487,3.72746,3.73006,3.73265,3.73524,3.73782,3.7404,3.74298,3.74555,3.74812,3.75068,3.75324,3.75579,3.75834,3.76089,3.76344,3.76598,3.76851,3.77104,3.77357,3.7761,3.77862,3.78113,3.78365,3.78615,3.78866,3.79116,3.79366,3.79615,3.79864,3.80113,3.80361,3.80609,3.80857,3.81104,3.8135,3.81597,3.81843,3.82089,3.82334,3.82579,3.82824,3.83068,3.83312,3.83555,3.83798,3.84041,3.84284,3.84526,3.84767,3.85009,3.8525,3.85491,3.85731,3.85971,3.86211,3.8645,3.86689,3.86928,3.87166,3.87404,3.87641,3.87879,3.88116,3.88352,3.88588,3.88824,3.8906,3.89295,3.8953,3.89765,3.89999,3.90233,3.90466,3.90699,3.90932,3.91165,3.91397,3.91629,3.91861,3.92092,3.92323,3.92554,3.92784,3.93014,3.93244,3.93473,3.93702,3.93931,3.94159,3.94388,3.94615,3.94843,3.9507,3.95297,3.95523,3.9575,3.95975,3.96201,3.96426,3.96651,3.96876,3.97101,3.97325,3.97548,3.97772,3.97995,3.98218,3.9844,3.98663,3.98885,3.99106,3.99328,3.99549,3.9977,3.9999,4.0021,4.0043,4.0065,4.00869,4.01088,4.01307,4.01525,4.01744,4.01961,4.02179,4.02396,4.02613,4.0283,4.03046,4.03263,4.03478,4.03694,4.03909,4.04124,4.04339,4.04553,4.04768,4.04981,4.05195,4.05408,4.05622,4.05834,4.06047,4.06259,4.06471,4.06683,4.06894,4.07105,4.07316,4.07527,4.07737,4.07947,4.08157,4.08366,4.08575,4.08784,4.08993,4.09201,4.0941,4.09618,4.09825,4.10032,4.1024,4.10446,4.10653,4.10859,4.11065,4.11271,4.11477,4.11682,4.11887,4.12092,4.12296,4.125,4.12704,4.12908,4.13112,4.13315,4.13518,4.1372,4.13923,4.14125,4.14327,4.14529,4.1473,4.14931,4.15132,4.15333,4.15533,4.15733,4.15933,4.16133,4.16332,4.16532,4.16731,4.16929,4.17128,4.17326,4.17524,4.17722,4.17919,4.18116,4.18313,4.1851,4.18706,4.18903,4.19099,4.19294,4.1949,4.19685,4.1988,4.20075,4.2027,4.20464,4.20658,4.20852,4.21046,4.21239,4.21432,4.21625,4.21818,4.2201,4.22203,4.22394,4.22586,4.22778,4.22969,4.2316,4.23351,4.23542,4.23732,4.23922,4.24112,4.24302,4.24491,4.2468,4.24869,4.25058,4.25247,4.25435,4.25623,4.25811,4.25999,4.26186,4.26373,4.2656,4.26747,4.26933,4.2712,4.27306,4.27492,4.27677,4.27863,4.28048,4.28233,4.28418,4.28602,4.28787,4.28971,4.29154,4.29338,4.29522,4.29705,4.29888,4.30071,4.30253,4.30436,4.30618,4.308,4.30981,4.31163,4.31344,4.31525,4.31706,4.31887,4.32067,4.32248,4.32428,4.32607,4.32787,4.32966,4.33146,4.33325,4.33503,4.33682,4.3386,4.34038,4.34216,4.34394,4.34571,4.34749,4.34926,4.35103,4.35279,4.35456,4.35632,4.35808,4.35984,4.3616,4.36335,4.36511,4.36686,4.36861,4.37035,4.3721,4.37384,4.37558,4.37732,4.37905,4.38079,4.38252,4.38425,4.38598,4.38771,4.38943,4.39115,4.39287,4.39459,4.39631,4.39802,4.39974,4.40145,4.40316,4.40486,4.40657,4.40827,4.40997,4.41167,4.41337,4.41506,4.41676,4.41845,4.42014,4.42182,4.42351,4.42519,4.42687,4.42855,4.43023,4.43191,4.43358,4.43525,4.43692,4.43859,4.44026,4.44192,4.44359,4.44525,4.4469,4.44856,4.45022,4.45187,4.45352,4.45517,4.45682,4.45846,4.46011,4.46175,4.46339,4.46503,4.46666,4.4683,4.46993,4.47156,4.47319,4.47482,4.47644,4.47807,4.47969,4.48131,4.48293,4.48454,4.48616,4.48777,4.48938,4.49099,4.4926,4.4942,4.4958,4.49741,4.49901,4.5006,4.5022,4.50379,4.50539,4.50698,4.50857,4.51015,4.51174,4.51332,4.51491,4.51649,4.51807,4.51964,4.52122,4.52279,4.52436,4.52593,4.5275,4.52906,4.53063,4.53219,4.53375,4.53531,4.53687,4.53842,4.53998,4.54153,4.54308,4.54463,4.54618,4.54772,4.54927,4.55081,4.55235,4.55389,4.55542,4.55696,4.55849,4.56002,4.56155,4.56308,4.56461,4.56613,4.56765,4.56918,4.57069,4.57221,4.57373,4.57524,4.57676,4.57827,4.57978,4.58128,4.58279,4.5843,4.5858,4.5873,4.5888,4.5903,4.59179,4.59329,4.59478,4.59627,4.59776,4.59925,4.60073,4.60222,4.6037,4.60518,4.60666,4.60814,4.60962,4.61109,4.61256,4.61404,4.61551,4.61697,4.61844,4.61991,4.62137,4.62283,4.62429,4.62575,4.62721,4.62866,4.63011,4.63157,4.63302,4.63447,4.63591,4.63736,4.6388,4.64024,4.64169,4.64312,4.64456,4.646,4.64743,4.64887,4.6503,4.65173,4.65315,4.65458,4.65601,4.65743,4.65885,4.66027,4.66169,4.66311,4.66452,4.66594,4.66735,4.66876,4.67017,4.67158,4.67298,4.67439,4.67579,4.67719,4.67859,4.67999,4.68138,4.68278,4.68417,4.68557,4.68696,4.68835,4.68973,4.69112,4.6925,4.69389,4.69527,4.69665,4.69803,4.6994,4.70078,4.70215,4.70352,4.70489,4.70626,4.70763,4.709,4.71036,4.71173,4.71309,4.71445,4.71581,4.71716,4.71852,4.71987,4.72123,4.72258,4.72393,4.72527,4.72662,4.72797,4.72931,4.73065,4.73199,4.73333,4.73467,4.73601,4.73734,4.73867,4.74001};
class DSP_Amp_glassSIG0 {
	
  private:
	
	int fDSP_Amp_glassSIG0Wave0_idx;
	int fSampleRate;
	
  public:
	
	int getNumInputsDSP_Amp_glassSIG0() {
		return 0;
	}
	int getNumOutputsDSP_Amp_glassSIG0() {
		return 1;
	}
	
	void instanceInitDSP_Amp_glassSIG0(int sample_rate) {
		fSampleRate = sample_rate;
		fDSP_Amp_glassSIG0Wave0_idx = 0;
	}
	
	void fillDSP_Amp_glassSIG0(int count, double* table) {
		for (int i1 = 0; i1 < count; i1 = faust_wrap_add(i1, 1)) {
			table[i1] = fDSP_Amp_glassSIG0Wave0[fDSP_Amp_glassSIG0Wave0_idx];
			fDSP_Amp_glassSIG0Wave0_idx = (faust_wrap_add(1, fDSP_Amp_glassSIG0Wave0_idx)) % 2049;
		}
	}

};

static DSP_Amp_glassSIG0* newDSP_Amp_glassSIG0() { return (DSP_Amp_glassSIG0*)new DSP_Amp_glassSIG0(); }
static void deleteDSP_Amp_glassSIG0(DSP_Amp_glassSIG0* dsp) { delete dsp; }

static double DSP_Amp_glass_faustpower2_f(double value) {
	return value * value;
}
static double ftbl0DSP_Amp_glassSIG0[2049];
static double DSP_Amp_glass_faustpower3_f(double value) {
	return value * value * value;
}

class DSP_Amp_glass : public dsp {
	
 private:
	
	int fSampleRate;
	double fConst0;
	double fConst1;
	double fConst2;
	double fConst3;
	double fConst4;
	double fConst5;
	double fConst6;
	double fConst7;
	double fConst8;
	double fConst9;
	double fConst10;
	double fConst11;
	double fConst12;
	double fConst13;
	double fConst14;
	double fConst15;
	double fConst16;
	double fConst17;
	double fConst18;
	double fConst19;
	double fConst20;
	double fConst21;
	double fConst22;
	double fConst23;
	double fConst24;
	double fConst25;
	double fConst26;
	double fConst27;
	double fConst28;
	double fConst29;
	double fConst30;
	double fConst31;
	FAUSTFLOAT fHslider0;
	double fConst32;
	double fConst33;
	double fRec10[2];
	double fConst34;
	double fConst35;
	double fConst36;
	double fConst37;
	double fConst38;
	double fConst39;
	double fConst40;
	double fConst41;
	double fConst42;
	double fVec0[2];
	double fRec15[2];
	double fRec14[2];
	double fConst43;
	double fConst44;
	double fRec13[3];
	double fRec17[2];
	double fRec16[3];
	double fVec1[2];
	double fRec12[2];
	double fConst45;
	double fConst46;
	double fConst47;
	double fConst48;
	double fRec11[3];
	double fConst49;
	double fConst50;
	double fRec19[2];
	double fRec18[3];
	double fVec2[2];
	double fConst51;
	double fRec9[2];
	double fVec3[2];
	double fRec8[2];
	double fRec7[2];
	double fVec4[2];
	double fRec6[2];
	double fConst52;
	double fConst53;
	double fRec5[3];
	double fVec5[2];
	double fRec4[2];
	double fConst54;
	double fConst55;
	double fConst56;
	double fRec3[3];
	FAUSTFLOAT fVslider0;
	double fRec20[2];
	double fConst57;
	double fRec22[2];
	double fRec21[3];
	double fConst58;
	FAUSTFLOAT fVslider1;
	double fRec23[2];
	double fConst59;
	double fRec2[3];
	double fVec6[2];
	double fRec1[2];
	double fConst60;
	double fConst61;
	double fConst62;
	double fConst63;
	double fRec0[3];
	double fRec25[2];
	double fRec24[3];
	FAUSTFLOAT fVslider2;
	double fRec26[2];
	
 public:
	DSP_Amp_glass() {
	}
	
	DSP_Amp_glass(const DSP_Amp_glass&) = default;
	
	virtual ~DSP_Amp_glass() = default;
	
	DSP_Amp_glass& operator=(const DSP_Amp_glass&) = default;
	
	void metadata(Meta* m) { 
		m->declare("analyzers.lib/name", "Faust Analyzer Library");
		m->declare("analyzers.lib/version", "1.4.0");
		m->declare("basics.lib/name", "Faust Basic Element Library");
		m->declare("basics.lib/version", "1.23.0");
		m->declare("compile_options", "-lang cpp -fpga-mem-th 4 -ct 0 -cn DSP_Amp_glass -es 1 -mcd 16 -mdd 1024 -mdy 33 -double -ftz 0");
		m->declare("filename", "amp_glass.dsp");
		m->declare("filters.lib/filterbank:author", "Julius O. Smith III");
		m->declare("filters.lib/filterbank:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/filterbank:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/fir:author", "Julius O. Smith III");
		m->declare("filters.lib/fir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/fir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highpass:author", "Julius O. Smith III");
		m->declare("filters.lib/highpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/highshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/highshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/highshelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/iir:author", "Julius O. Smith III");
		m->declare("filters.lib/iir:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/iir:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/low_shelf:author", "Julius O. Smith III");
		m->declare("filters.lib/low_shelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/low_shelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass0_highpass1:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass0_highpass1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass0_highpass1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowpass:author", "Julius O. Smith III");
		m->declare("filters.lib/lowpass:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowpass:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/lowshelf:author", "Julius O. Smith III");
		m->declare("filters.lib/lowshelf:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/lowshelf:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/name", "Faust Filters Library");
		m->declare("filters.lib/peak_eq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/peak_eq_cq:author", "Julius O. Smith III");
		m->declare("filters.lib/peak_eq_cq:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/peak_eq_cq:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf1s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf1s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf1s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/tf2s:author", "Julius O. Smith III");
		m->declare("filters.lib/tf2s:copyright", "Copyright (C) 2003-2019 by Julius O. Smith III <jos@ccrma.stanford.edu>");
		m->declare("filters.lib/tf2s:license", "LicenseRef-STK-4.3");
		m->declare("filters.lib/version", "1.9.0");
		m->declare("interpolators.lib/interpolate_linear:author", "Stéphane Letz");
		m->declare("interpolators.lib/interpolate_linear:licence", "MIT");
		m->declare("interpolators.lib/name", "Faust Interpolator Library");
		m->declare("interpolators.lib/version", "1.6.0");
		m->declare("maths.lib/author", "GRAME");
		m->declare("maths.lib/copyright", "GRAME");
		m->declare("maths.lib/license", "LicenseRef-LGPL-2.1-or-later-with-Faust-exception");
		m->declare("maths.lib/name", "Faust Math Library");
		m->declare("maths.lib/version", "2.9.0");
		m->declare("name", "amp_glass");
		m->declare("platform.lib/name", "Generic Platform Library");
		m->declare("platform.lib/version", "1.3.0");
		m->declare("signals.lib/name", "Faust Routing Library");
		m->declare("signals.lib/version", "1.7.0");
	}

	virtual int getNumInputs() {
		return 1;
	}
	virtual int getNumOutputs() {
		return 1;
	}
	
	static void classInit(int sample_rate) {
		DSP_Amp_glassSIG0* sig0 = newDSP_Amp_glassSIG0();
		sig0->instanceInitDSP_Amp_glassSIG0(sample_rate);
		sig0->fillDSP_Amp_glassSIG0(2049, ftbl0DSP_Amp_glassSIG0);
		deleteDSP_Amp_glassSIG0(sig0);
	}
	
	virtual void instanceConstants(int sample_rate) {
		fSampleRate = sample_rate;
		fConst0 = std::min<double>(1.92e+05, std::max<double>(1.0, static_cast<double>(fSampleRate)));
		fConst1 = std::tan(9424.77796076938 / fConst0);
		fConst2 = 1.0 / fConst1;
		fConst3 = (fConst2 + 1.0000000000000004) / fConst1 + 1.0;
		fConst4 = 0.21097001905059273 / fConst3;
		fConst5 = 1.0 / (fConst2 + 1.0);
		fConst6 = 1.0 - fConst2;
		fConst7 = std::tan(2356.194490192345 / fConst0);
		fConst8 = 2.0 * (1.0 - 1.0 / DSP_Amp_glass_faustpower2_f(fConst7));
		fConst9 = std::tan(314.1592653589793 / fConst0);
		fConst10 = 1.0 / fConst9;
		fConst11 = 1.0 / ((fConst10 + 1.0000000000000004) / fConst9 + 1.0);
		fConst12 = 1.0 / (fConst10 + 1.0);
		fConst13 = 1.0 - fConst10;
		fConst14 = std::tan(17278.75959474386 / fConst0);
		fConst15 = 1.0 / fConst14;
		fConst16 = (fConst15 + 1.414213562373095) / fConst14 + 1.0;
		fConst17 = 1.0 / fConst16;
		fConst18 = 1.0 / std::tan(31.41592653589793 / fConst0);
		fConst19 = 1.0 / (fConst18 + 1.0);
		fConst20 = 1.0 - fConst18;
		fConst21 = 1.0 / std::tan(78.53981633974483 / fConst0);
		fConst22 = 1.0 / (fConst21 + 1.0);
		fConst23 = 1.0 - fConst21;
		fConst24 = 1.0 / std::tan(62.83185307179586 / fConst0);
		fConst25 = 1.0 / (fConst24 + 1.0);
		fConst26 = 1.0 - fConst24;
		fConst27 = std::tan(7853.981633974483 / fConst0);
		fConst28 = 1.0 / fConst27;
		fConst29 = (fConst28 + 1.0000000000000004) / fConst27 + 1.0;
		fConst30 = 1e-05 / fConst29;
		fConst31 = 0.441 / fConst0;
		fConst32 = 44.1 / fConst0;
		fConst33 = 1.0 - fConst32;
		fConst34 = 1.0 / (fConst28 + 1.0);
		fConst35 = 1.0 - fConst28;
		fConst36 = std::tan(408.4070449666731 / fConst0);
		fConst37 = 1.0 / fConst36;
		fConst38 = (fConst37 + 1.0000000000000004) / fConst36 + 1.0;
		fConst39 = 1.0 / fConst38;
		fConst40 = 1.0 / DSP_Amp_glass_faustpower2_f(fConst36);
		fConst41 = 1.0 / (fConst37 + 1.0);
		fConst42 = 1.0 - fConst37;
		fConst43 = (fConst37 + -1.0000000000000004) / fConst36 + 1.0;
		fConst44 = 2.0 * (1.0 - fConst40);
		fConst45 = 1.0 / fConst29;
		fConst46 = (fConst28 + -1.0000000000000004) / fConst27 + 1.0;
		fConst47 = DSP_Amp_glass_faustpower2_f(fConst27);
		fConst48 = 2.0 * (1.0 - 1.0 / fConst47);
		fConst49 = 1.2589254117941673 / fConst47;
		fConst50 = 1.0 / (fConst27 * fConst38);
		fConst51 = 9803921568.62745 / fConst0;
		fConst52 = (fConst15 + -1.414213562373095) / fConst14 + 1.0;
		fConst53 = 2.0 * (1.0 - 1.0 / DSP_Amp_glass_faustpower2_f(fConst14));
		fConst54 = (fConst10 + -1.0000000000000004) / fConst9 + 1.0;
		fConst55 = 1.0 / DSP_Amp_glass_faustpower2_f(fConst9);
		fConst56 = 2.0 * (1.0 - fConst55);
		fConst57 = 1.0 / (fConst9 * fConst16);
		fConst58 = 1.0 / fConst7;
		fConst59 = 2617.993877991494 / (fConst0 * std::sin(4712.38898038469 / fConst0));
		fConst60 = 1.0 / fConst3;
		fConst61 = (fConst2 + -1.0000000000000004) / fConst1 + 1.0;
		fConst62 = 1.0 / DSP_Amp_glass_faustpower2_f(fConst1);
		fConst63 = 2.0 * (1.0 - fConst62);
	}
	
	virtual void instanceResetUserInterface() {
		fHslider0 = static_cast<FAUSTFLOAT>(5e+01);
		fVslider0 = static_cast<FAUSTFLOAT>(0.5);
		fVslider1 = static_cast<FAUSTFLOAT>(0.5);
		fVslider2 = static_cast<FAUSTFLOAT>(0.5);
	}
	
	virtual void instanceClear() {
		for (int l0 = 0; l0 < 2; l0 = faust_wrap_add(l0, 1)) {
			fRec10[l0] = 0.0;
		}
		for (int l1 = 0; l1 < 2; l1 = faust_wrap_add(l1, 1)) {
			fVec0[l1] = 0.0;
		}
		for (int l2 = 0; l2 < 2; l2 = faust_wrap_add(l2, 1)) {
			fRec15[l2] = 0.0;
		}
		for (int l3 = 0; l3 < 2; l3 = faust_wrap_add(l3, 1)) {
			fRec14[l3] = 0.0;
		}
		for (int l4 = 0; l4 < 3; l4 = faust_wrap_add(l4, 1)) {
			fRec13[l4] = 0.0;
		}
		for (int l5 = 0; l5 < 2; l5 = faust_wrap_add(l5, 1)) {
			fRec17[l5] = 0.0;
		}
		for (int l6 = 0; l6 < 3; l6 = faust_wrap_add(l6, 1)) {
			fRec16[l6] = 0.0;
		}
		for (int l7 = 0; l7 < 2; l7 = faust_wrap_add(l7, 1)) {
			fVec1[l7] = 0.0;
		}
		for (int l8 = 0; l8 < 2; l8 = faust_wrap_add(l8, 1)) {
			fRec12[l8] = 0.0;
		}
		for (int l9 = 0; l9 < 3; l9 = faust_wrap_add(l9, 1)) {
			fRec11[l9] = 0.0;
		}
		for (int l10 = 0; l10 < 2; l10 = faust_wrap_add(l10, 1)) {
			fRec19[l10] = 0.0;
		}
		for (int l11 = 0; l11 < 3; l11 = faust_wrap_add(l11, 1)) {
			fRec18[l11] = 0.0;
		}
		for (int l12 = 0; l12 < 2; l12 = faust_wrap_add(l12, 1)) {
			fVec2[l12] = 0.0;
		}
		for (int l13 = 0; l13 < 2; l13 = faust_wrap_add(l13, 1)) {
			fRec9[l13] = 0.0;
		}
		for (int l14 = 0; l14 < 2; l14 = faust_wrap_add(l14, 1)) {
			fVec3[l14] = 0.0;
		}
		for (int l15 = 0; l15 < 2; l15 = faust_wrap_add(l15, 1)) {
			fRec8[l15] = 0.0;
		}
		for (int l16 = 0; l16 < 2; l16 = faust_wrap_add(l16, 1)) {
			fRec7[l16] = 0.0;
		}
		for (int l17 = 0; l17 < 2; l17 = faust_wrap_add(l17, 1)) {
			fVec4[l17] = 0.0;
		}
		for (int l18 = 0; l18 < 2; l18 = faust_wrap_add(l18, 1)) {
			fRec6[l18] = 0.0;
		}
		for (int l19 = 0; l19 < 3; l19 = faust_wrap_add(l19, 1)) {
			fRec5[l19] = 0.0;
		}
		for (int l20 = 0; l20 < 2; l20 = faust_wrap_add(l20, 1)) {
			fVec5[l20] = 0.0;
		}
		for (int l21 = 0; l21 < 2; l21 = faust_wrap_add(l21, 1)) {
			fRec4[l21] = 0.0;
		}
		for (int l22 = 0; l22 < 3; l22 = faust_wrap_add(l22, 1)) {
			fRec3[l22] = 0.0;
		}
		for (int l23 = 0; l23 < 2; l23 = faust_wrap_add(l23, 1)) {
			fRec20[l23] = 0.0;
		}
		for (int l24 = 0; l24 < 2; l24 = faust_wrap_add(l24, 1)) {
			fRec22[l24] = 0.0;
		}
		for (int l25 = 0; l25 < 3; l25 = faust_wrap_add(l25, 1)) {
			fRec21[l25] = 0.0;
		}
		for (int l26 = 0; l26 < 2; l26 = faust_wrap_add(l26, 1)) {
			fRec23[l26] = 0.0;
		}
		for (int l27 = 0; l27 < 3; l27 = faust_wrap_add(l27, 1)) {
			fRec2[l27] = 0.0;
		}
		for (int l28 = 0; l28 < 2; l28 = faust_wrap_add(l28, 1)) {
			fVec6[l28] = 0.0;
		}
		for (int l29 = 0; l29 < 2; l29 = faust_wrap_add(l29, 1)) {
			fRec1[l29] = 0.0;
		}
		for (int l30 = 0; l30 < 3; l30 = faust_wrap_add(l30, 1)) {
			fRec0[l30] = 0.0;
		}
		for (int l31 = 0; l31 < 2; l31 = faust_wrap_add(l31, 1)) {
			fRec25[l31] = 0.0;
		}
		for (int l32 = 0; l32 < 3; l32 = faust_wrap_add(l32, 1)) {
			fRec24[l32] = 0.0;
		}
		for (int l33 = 0; l33 < 2; l33 = faust_wrap_add(l33, 1)) {
			fRec26[l33] = 0.0;
		}
	}
	
	virtual void init(int sample_rate) {
		classInit(sample_rate);
		instanceInit(sample_rate);
	}
	
	virtual void instanceInit(int sample_rate) {
		instanceConstants(sample_rate);
		instanceResetUserInterface();
		instanceClear();
	}
	
	virtual DSP_Amp_glass* clone() {
		return new DSP_Amp_glass(*this);
	}
	
	virtual int getSampleRate() {
		return fSampleRate;
	}
	
	virtual void buildUserInterface(UI* ui_interface) {
		ui_interface->openVerticalBox("amp_glass");
		ui_interface->addVerticalSlider(".amp.tonestack.Bass", &fVslider0, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addVerticalSlider(".amp.tonestack.Middle", &fVslider1, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addVerticalSlider(".amp.tonestack.Treble", &fVslider2, FAUSTFLOAT(0.5), FAUSTFLOAT(0.0), FAUSTFLOAT(1.0), FAUSTFLOAT(0.01));
		ui_interface->addHorizontalSlider("Gain", &fHslider0, FAUSTFLOAT(5e+01), FAUSTFLOAT(0.0), FAUSTFLOAT(1e+02), FAUSTFLOAT(0.1));
		ui_interface->closeBox();
	}
	
	virtual void compute(int count, FAUSTFLOAT** RESTRICT inputs, FAUSTFLOAT** RESTRICT outputs) {
		FAUSTFLOAT* input0 = inputs[0];
		FAUSTFLOAT* output0 = outputs[0];
		double fSlow0 = fConst31 * static_cast<double>(fHslider0);
		double fSlow1 = fConst32 * static_cast<double>(fVslider0);
		double fSlow2 = fConst32 * static_cast<double>(fVslider1);
		double fSlow3 = fConst32 * static_cast<double>(fVslider2);
		for (int i0 = 0; i0 < count; i0 = faust_wrap_add(i0, 1)) {
			fRec10[0] = fSlow0 + fConst33 * fRec10[1];
			double fTemp0 = 1e+05 + 1e+06 * DSP_Amp_glass_faustpower2_f(fRec10[0]);
			double fTemp1 = static_cast<double>(input0[i0]);
			fVec0[0] = fTemp1;
			fRec15[0] = -(fConst25 * (fConst26 * fRec15[1] - fConst24 * (fTemp1 - fVec0[1])));
			fRec14[0] = -(fConst41 * (fConst42 * fRec14[1] - fConst37 * (fRec15[0] - fRec15[1])));
			fRec13[0] = fRec14[0] - fConst39 * (fConst43 * fRec13[2] + fConst44 * fRec13[1]);
			fRec17[0] = -(fConst41 * (fConst42 * fRec17[1] - (fRec15[1] + fRec15[0])));
			fRec16[0] = fRec17[0] - fConst39 * (fConst43 * fRec16[2] + fConst44 * fRec16[1]);
			double fTemp2 = fConst40 * (fRec13[2] + (fRec13[0] - 2.0 * fRec13[1])) + 1.7782794100389228 * (fRec16[2] + fRec16[0] + 2.0 * fRec16[1]);
			fVec1[0] = fTemp2;
			fRec12[0] = -(fConst34 * (fConst35 * fRec12[1] - fConst39 * (fTemp2 + fVec1[1])));
			fRec11[0] = fRec12[0] - fConst45 * (fConst46 * fRec11[2] + fConst48 * fRec11[1]);
			fRec19[0] = -(fConst34 * (fConst35 * fRec19[1] - fConst50 * (fTemp2 - fVec1[1])));
			fRec18[0] = fRec19[0] - fConst45 * (fConst46 * fRec18[2] + fConst48 * fRec18[1]);
			double fTemp3 = fTemp0 * (fRec11[2] + fRec11[0] + 2.0 * fRec11[1] + fConst49 * (fRec18[2] + (fRec18[0] - 2.0 * fRec18[1])));
			fVec2[0] = fTemp3;
			double fTemp4 = 1.0 / std::tan(fConst51 / fTemp0);
			fRec9[0] = (fConst30 * (fTemp3 + fVec2[1]) - fRec9[1] * (1.0 - fTemp4)) / (1.0 + fTemp4);
			double fTemp5 = 42.666666666666664 * (24.0 + std::max<double>(-24.0, std::min<double>(23.999999, fRec9[0])));
			int iTemp6 = static_cast<int>(fTemp5);
			double fTemp7 = ftbl0DSP_Amp_glassSIG0[iTemp6];
			double fTemp8 = fTemp7 + (fTemp5 - static_cast<double>(iTemp6)) * (ftbl0DSP_Amp_glassSIG0[faust_wrap_add(1, iTemp6)] - fTemp7);
			fVec3[0] = fTemp8;
			fRec8[0] = -(fConst25 * (fConst26 * fRec8[1] - fConst24 * (fTemp8 - fVec3[1])));
			fRec7[0] = -(fConst22 * (fConst23 * fRec7[1] - fConst21 * (fRec8[0] - fRec8[1])));
			double fTemp9 = 42.666666666666664 * (24.0 + std::max<double>(-24.0, std::min<double>(23.999999, fRec7[0] * (1.5 + 9.0 * fRec10[0]))));
			int iTemp10 = static_cast<int>(fTemp9);
			double fTemp11 = ftbl0DSP_Amp_glassSIG0[iTemp10];
			double fTemp12 = fTemp11 + (fTemp9 - static_cast<double>(iTemp10)) * (ftbl0DSP_Amp_glassSIG0[faust_wrap_add(1, iTemp10)] - fTemp11);
			fVec4[0] = fTemp12;
			fRec6[0] = -(fConst19 * (fConst20 * fRec6[1] - fConst18 * (fTemp12 - fVec4[1])));
			fRec5[0] = fRec6[0] - fConst17 * (fConst52 * fRec5[2] + fConst53 * fRec5[1]);
			double fTemp13 = fRec5[2] + fRec5[0] + 2.0 * fRec5[1];
			fVec5[0] = fTemp13;
			fRec4[0] = -(fConst12 * (fConst13 * fRec4[1] - fConst17 * (fTemp13 + fVec5[1])));
			fRec3[0] = fRec4[0] - fConst11 * (fConst54 * fRec3[2] + fConst56 * fRec3[1]);
			fRec20[0] = fSlow1 + fConst33 * fRec20[1];
			fRec22[0] = -(fConst12 * (fConst13 * fRec22[1] - fConst57 * (fTemp13 - fVec5[1])));
			fRec21[0] = fRec22[0] - fConst11 * (fConst54 * fRec21[2] + fConst56 * fRec21[1]);
			fRec23[0] = fSlow2 + fConst33 * fRec23[1];
			double fTemp14 = 24.0 * (-0.5 + fRec23[0]);
			int iTemp15 = fTemp14 > 0.0;
			double fTemp16 = fConst59 * std::pow(1e+01, 0.05 * std::fabs(fTemp14));
			double fTemp17 = ((iTemp15) ? fConst59 : fTemp16);
			double fTemp18 = fConst8 * fRec2[1];
			double fTemp19 = 1.0 + fConst58 * (fConst58 + fTemp17);
			fRec2[0] = fConst11 * ((fRec3[2] + fRec3[0] + 2.0 * fRec3[1]) * std::pow(1e+01, 1.2 * (-0.5 + fRec20[0])) + fConst55 * (fRec21[2] + (fRec21[0] - 2.0 * fRec21[1]))) - (fRec2[2] * (1.0 + fConst58 * (fConst58 - fTemp17)) + fTemp18) / fTemp19;
			double fTemp20 = ((iTemp15) ? fTemp16 : fConst59);
			double fTemp21 = (fTemp18 + fRec2[0] * (1.0 + fConst58 * (fConst58 + fTemp20)) + fRec2[2] * (1.0 + fConst58 * (fConst58 - fTemp20))) / fTemp19;
			fVec6[0] = fTemp21;
			fRec1[0] = -(fConst5 * (fConst6 * fRec1[1] - (fTemp21 + fVec6[1])));
			fRec0[0] = fRec1[0] - fConst60 * (fConst61 * fRec0[2] + fConst63 * fRec0[1]);
			fRec25[0] = -(fConst5 * (fConst6 * fRec25[1] - fConst2 * (fTemp21 - fVec6[1])));
			fRec24[0] = fRec25[0] - fConst60 * (fConst61 * fRec24[2] + fConst63 * fRec24[1]);
			fRec26[0] = fSlow3 + fConst33 * fRec26[1];
			output0[i0] = static_cast<FAUSTFLOAT>(fConst4 * (fRec0[2] + fRec0[0] + 2.0 * fRec0[1] + fConst62 * (fRec24[2] + (fRec24[0] - 2.0 * fRec24[1])) * std::pow(1e+01, 1.2 * (-0.5 + fRec26[0]))) * std::pow(1e+01, -(0.025 * (-10.4 + 20.8 * fRec10[0]))) * std::pow(1e+01, 0.05 * (-1.2 + 15.0 * DSP_Amp_glass_faustpower3_f(1.0 - fRec10[0]))));
			fRec10[1] = fRec10[0];
			fVec0[1] = fVec0[0];
			fRec15[1] = fRec15[0];
			fRec14[1] = fRec14[0];
			fRec13[2] = fRec13[1];
			fRec13[1] = fRec13[0];
			fRec17[1] = fRec17[0];
			fRec16[2] = fRec16[1];
			fRec16[1] = fRec16[0];
			fVec1[1] = fVec1[0];
			fRec12[1] = fRec12[0];
			fRec11[2] = fRec11[1];
			fRec11[1] = fRec11[0];
			fRec19[1] = fRec19[0];
			fRec18[2] = fRec18[1];
			fRec18[1] = fRec18[0];
			fVec2[1] = fVec2[0];
			fRec9[1] = fRec9[0];
			fVec3[1] = fVec3[0];
			fRec8[1] = fRec8[0];
			fRec7[1] = fRec7[0];
			fVec4[1] = fVec4[0];
			fRec6[1] = fRec6[0];
			fRec5[2] = fRec5[1];
			fRec5[1] = fRec5[0];
			fVec5[1] = fVec5[0];
			fRec4[1] = fRec4[0];
			fRec3[2] = fRec3[1];
			fRec3[1] = fRec3[0];
			fRec20[1] = fRec20[0];
			fRec22[1] = fRec22[0];
			fRec21[2] = fRec21[1];
			fRec21[1] = fRec21[0];
			fRec23[1] = fRec23[0];
			fRec2[2] = fRec2[1];
			fRec2[1] = fRec2[0];
			fVec6[1] = fVec6[0];
			fRec1[1] = fRec1[0];
			fRec0[2] = fRec0[1];
			fRec0[1] = fRec0[0];
			fRec25[1] = fRec25[0];
			fRec24[2] = fRec24[1];
			fRec24[1] = fRec24[0];
			fRec26[1] = fRec26[0];
		}
	}

};

#endif
