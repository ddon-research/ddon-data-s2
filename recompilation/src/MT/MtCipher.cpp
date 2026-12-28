// Reconstructed from the game's DWARF debug information.
#include <new>
#include <string.h>
#include "MtCipher.h"
#include "MtAllocator.h"
#include "MtBigInt.h"
#include "MtMemory.h"
#include "MtRandom.h"

template <int _n>
u8 _gf(u8 x) {
    return _gf<_n & 1>(x) ^ _gf<_n & 2>(x) ^ _gf<(_n >> 1) & 6>(_gf<2>(x));
}

template <>
u8 _gf<0>(u8 x) {
    return 0;
}

template <>
u8 _gf<1>(u8 x) {
    return x;
}

template <>
u8 _gf<2>(u8 x) {
    return (x & 0x80) ? (x << 1) ^ 0x1b : x << 1;
}

typedef u8 (*_mc_func)(u8);

template <_mc_func (*_tbl)[4]>
void MixColumns(u8* p) {
    int i, j;
    u8 _out[4][4];
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            _out[i][j] = _tbl[i][0](p[j * 4 + 0])
                       ^ _tbl[i][1](p[j * 4 + 1])
                       ^ _tbl[i][2](p[j * 4 + 2])
                       ^ _tbl[i][3](p[j * 4 + 3]);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            p[i * 4 + j] = _out[j][i];
        }
    }
}
#ifndef DDON_STUB
#define DDON_STUB(name)
#endif

// Type aliases from DWARF
using _mc_func = u8(*)(u8);

static u32 bf_S[4][256] = {
    {3509652390, 2564797868, 805139163, 3491422135, 3101798381, 1780907670, 3128725573, 4046225305, 614570311, 3012652279, 134345442, 2240740374, 1667834072, 1901547113, 2757295779, 4103290238, 227898511, 1921955416, 1904987480, 2182433518, 2069144605, 3260701109, 2620446009, 720527379, 3318853667, 677414384, 3393288472, 3101374703, 2390351024, 1614419982, 1822297739, 2954791486, 3608508353, 3174124327, 2024746970, 1432378464, 3864339955, 2857741204, 1464375394, 1676153920, 1439316330, 715854006, 3033291828, 289532110, 2706671279, 2087905683, 3018724369, 1668267050, 732546397, 1947742710, 3462151702, 2609353502, 2950085171, 1814351708, 2050118529, 680887927, 999245976, 1800124847, 3300911131, 1713906067, 1641548236, 4213287313, 1216130144, 1575780402, 4018429277, 3917837745, 3693486850, 3949271944, 596196993, 3549867205, 258830323, 2213823033, 772490370, 2760122372, 1774776394, 2652871518, 566650946, 4142492826, 1728879713, 2882767088, 1783734482, 3629395816, 2517608232, 2874225571, 1861159788, 326777828, 3124490320, 2130389656, 2716951837, 967770486, 1724537150, 2185432712, 2364442137, 1164943284, 2105845187, 998989502, 3765401048, 2244026483, 1075463327, 1455516326, 1322494562, 910128902, 469688178, 1117454909, 936433444, 3490320968, 3675253459, 1240580251, 122909385, 2157517691, 634681816, 4142456567, 3825094682, 3061402683, 2540495037, 79693498, 3249098678, 1084186820, 1583128258, 426386531, 1761308591, 1047286709, 322548459, 995290223, 1845252383, 2603652396, 3431023940, 2942221577, 3202600964, 3727903485, 1712269319, 422464435, 3234572375, 1170764815, 3523960633, 3117677531, 1434042557, 442511882, 3600875718, 1076654713, 1738483198, 4213154764, 2393238008, 3677496056, 1014306527, 4251020053, 793779912, 2902807211, 842905082, 4246964064, 1395751752, 1040244610, 2656851899, 3396308128, 445077038, 3742853595, 3577915638, 679411651, 2892444358, 2354009459, 1767581616, 3150600392, 3791627101, 3102740896, 284835224, 4246832056, 1258075500, 768725851, 2589189241, 3069724005, 3532540348, 1274779536, 3789419226, 2764799539, 1660621633, 3471099624, 4011903706, 913787905, 3497959166, 737222580, 2514213453, 2928710040, 3937242737, 1804850592, 3499020752, 2949064160, 2386320175, 2390070455, 2415321851, 4061277028, 2290661394, 2416832540, 1336762016, 1754252060, 3520065937, 3014181293, 791618072, 3188594551, 3933548030, 2332172193, 3852520463, 3043980520, 413987798, 3465142937, 3030929376, 4245938359, 2093235073, 3534596313, 375366246, 2157278981, 2479649556, 555357303, 3870105701, 2008414854, 3344188149, 4221384143, 3956125452, 2067696032, 3594591187, 2921233993, 2428461, 544322398, 577241275, 1471733935, 610547355, 4027169054, 1432588573, 1507829418, 2025931657, 3646575487, 545086370, 48609733, 2200306550, 1653985193, 298326376, 1316178497, 3007786442, 2064951626, 458293330, 2589141269, 3591329599, 3164325604, 727753846, 2179363840, 146436021, 1461446943, 4069977195, 705550613, 3059967265, 3887724982, 4281599278, 3313849956, 1404054877, 2845806497, 146425753, 1854211946},
    {1266315497, 3048417604, 3681880366, 3289982499, 2909710000, 1235738493, 2632868024, 2414719590, 3970600049, 1771706367, 1449415276, 3266420449, 422970021, 1963543593, 2690192192, 3826793022, 1062508698, 1531092325, 1804592342, 2583117782, 2714934279, 4024971509, 1294809318, 4028980673, 1289560198, 2221992742, 1669523910, 35572830, 157838143, 1052438473, 1016535060, 1802137761, 1753167236, 1386275462, 3080475397, 2857371447, 1040679964, 2145300060, 2390574316, 1461121720, 2956646967, 4031777805, 4028374788, 33600511, 2920084762, 1018524850, 629373528, 3691585981, 3515945977, 2091462646, 2486323059, 586499841, 988145025, 935516892, 3367335476, 2599673255, 2839830854, 265290510, 3972581182, 2759138881, 3795373465, 1005194799, 847297441, 406762289, 1314163512, 1332590856, 1866599683, 4127851711, 750260880, 613907577, 1450815602, 3165620655, 3734664991, 3650291728, 3012275730, 3704569646, 1427272223, 778793252, 1343938022, 2676280711, 2052605720, 1946737175, 3164576444, 3914038668, 3967478842, 3682934266, 1661551462, 3294938066, 4011595847, 840292616, 3712170807, 616741398, 312560963, 711312465, 1351876610, 322626781, 1910503582, 271666773, 2175563734, 1594956187, 70604529, 3617834859, 1007753275, 1495573769, 4069517037, 2549218298, 2663038764, 504708206, 2263041392, 3941167025, 2249088522, 1514023603, 1998579484, 1312622330, 694541497, 2582060303, 2151582166, 1382467621, 776784248, 2618340202, 3323268794, 2497899128, 2784771155, 503983604, 4076293799, 907881277, 423175695, 432175456, 1378068232, 4145222326, 3954048622, 3938656102, 3820766613, 2793130115, 2977904593, 26017576, 3274890735, 3194772133, 1700274565, 1756076034, 4006520079, 3677328699, 720338349, 1533947780, 354530856, 688349552, 3973924725, 1637815568, 332179504, 3949051286, 53804574, 2852348879, 3044236432, 1282449977, 3583942155, 3416972820, 4006381244, 1617046695, 2628476075, 3002303598, 1686838959, 431878346, 2686675385, 1700445008, 1080580658, 1009431731, 832498133, 3223435511, 2605976345, 2271191193, 2516031870, 1648197032, 4164389018, 2548247927, 300782431, 375919233, 238389289, 3353747414, 2531188641, 2019080857, 1475708069, 455242339, 2609103871, 448939670, 3451063019, 1395535956, 2413381860, 1841049896, 1491858159, 885456874, 4264095073, 4001119347, 1565136089, 3898914787, 1108368660, 540939232, 1173283510, 2745871338, 3681308437, 4207628240, 3343053890, 4016749493, 1699691293, 1103962373, 3625875870, 2256883143, 3830138730, 1031889488, 3479347698, 1535977030, 4236805024, 3251091107, 2132092099, 1774941330, 1199868427, 1452454533, 157007616, 2904115357, 342012276, 595725824, 1480756522, 206960106, 497939518, 591360097, 863170706, 2375253569, 3596610801, 1814182875, 2094937945, 3421402208, 1082520231, 3463918190, 2785509508, 435703966, 3908032597, 1641649973, 2842273706, 3305899714, 1510255612, 2148256476, 2655287854, 3276092548, 4258621189, 236887753, 3681803219, 274041037, 1734335097, 3815195456, 3317970021, 1899903192, 1026095262, 4050517792, 356393447, 2410691914, 3873677099, 3682840055},
    {3913112168, 2491498743, 4132185628, 2489919796, 1091903735, 1979897079, 3170134830, 3567386728, 3557303409, 857797738, 1136121015, 1342202287, 507115054, 2535736646, 337727348, 3213592640, 1301675037, 2528481711, 1895095763, 1721773893, 3216771564, 62756741, 2142006736, 835421444, 2531993523, 1442658625, 3659876326, 2882144922, 676362277, 1392781812, 170690266, 3921047035, 1759253602, 3611846912, 1745797284, 664899054, 1329594018, 3901205900, 3045908486, 2062866102, 2865634940, 3543621612, 3464012697, 1080764994, 553557557, 3656615353, 3996768171, 991055499, 499776247, 1265440854, 648242737, 3940784050, 980351604, 3713745714, 1749149687, 3396870395, 4211799374, 3640570775, 1161844396, 3125318951, 1431517754, 545492359, 4268468663, 3499529547, 1437099964, 2702547544, 3433638243, 2581715763, 2787789398, 1060185593, 1593081372, 2418618748, 4260947970, 69676912, 2159744348, 86519011, 2512459080, 3838209314, 1220612927, 3339683548, 133810670, 1090789135, 1078426020, 1569222167, 845107691, 3583754449, 4072456591, 1091646820, 628848692, 1613405280, 3757631651, 526609435, 236106946, 48312990, 2942717905, 3402727701, 1797494240, 859738849, 992217954, 4005476642, 2243076622, 3870952857, 3732016268, 765654824, 3490871365, 2511836413, 1685915746, 3888969200, 1414112111, 2273134842, 3281911079, 4080962846, 172450625, 2569994100, 980381355, 4109958455, 2819808352, 2716589560, 2568741196, 3681446669, 3329971472, 1835478071, 660984891, 3704678404, 4045999559, 3422617507, 3040415634, 1762651403, 1719377915, 3470491036, 2693910283, 3642056355, 3138596744, 1364962596, 2073328063, 1983633131, 926494387, 3423689081, 2150032023, 4096667949, 1749200295, 3328846651, 309677260, 2016342300, 1779581495, 3079819751, 111262694, 1274766160, 443224088, 298511866, 1025883608, 3806446537, 1145181785, 168956806, 3641502830, 3584813610, 1689216846, 3666258015, 3200248200, 1692713982, 2646376535, 4042768518, 1618508792, 1610833997, 3523052358, 4130873264, 2001055236, 3610705100, 2202168115, 4028541809, 2961195399, 1006657119, 2006996926, 3186142756, 1430667929, 3210227297, 1314452623, 4074634658, 4101304120, 2273951170, 1399257539, 3367210612, 3027628629, 1190975929, 2062231137, 2333990788, 2221543033, 2438960610, 1181637006, 548689776, 2362791313, 3372408396, 3104550113, 3145860560, 296247880, 1970579870, 3078560182, 3769228297, 1714227617, 3291629107, 3898220290, 166772364, 1251581989, 493813264, 448347421, 195405023, 2709975567, 677966185, 3703036547, 1463355134, 2715995803, 1338867538, 1343315457, 2802222074, 2684532164, 233230375, 2599980071, 2000651841, 3277868038, 1638401717, 4028070440, 3237316320, 6314154, 819756386, 300326615, 590932579, 1405279636, 3267499572, 3150704214, 2428286686, 3959192993, 3461946742, 1862657033, 1266418056, 963775037, 2089974820, 2263052895, 1917689273, 448879540, 3550394620, 3981727096, 150775221, 3627908307, 1303187396, 508620638, 2975983352, 2726630617, 1817252668, 1876281319, 1457606340, 908771278, 3720792119, 3617206836, 2455994898, 1729034894, 1080033504},
    {976866871, 3556439503, 2881648439, 1522871579, 1555064734, 1336096578, 3548522304, 2579274686, 3574697629, 3205460757, 3593280638, 3338716283, 3079412587, 564236357, 2993598910, 1781952180, 1464380207, 3163844217, 3332601554, 1699332808, 1393555694, 1183702653, 3581086237, 1288719814, 691649499, 2847557200, 2895455976, 3193889540, 2717570544, 1781354906, 1676643554, 2592534050, 3230253752, 1126444790, 2770207658, 2633158820, 2210423226, 2615765581, 2414155088, 3127139286, 673620729, 2805611233, 1269405062, 4015350505, 3341807571, 4149409754, 1057255273, 2012875353, 2162469141, 2276492801, 2601117357, 993977747, 3918593370, 2654263191, 753973209, 36408145, 2530585658, 25011837, 3520020182, 2088578344, 530523599, 2918365339, 1524020338, 1518925132, 3760827505, 3759777254, 1202760957, 3985898139, 3906192525, 674977740, 4174734889, 2031300136, 2019492241, 3983892565, 4153806404, 3822280332, 352677332, 2297720250, 60907813, 90501309, 3286998549, 1016092578, 2535922412, 2839152426, 457141659, 509813237, 4120667899, 652014361, 1966332200, 2975202805, 55981186, 2327461051, 676427537, 3255491064, 2882294119, 3433927263, 1307055953, 942726286, 933058658, 2468411793, 3933900994, 4215176142, 1361170020, 2001714738, 2830558078, 3274259782, 1222529897, 1679025792, 2729314320, 3714953764, 1770335741, 151462246, 3013232138, 1682292957, 1483529935, 471910574, 1539241949, 458788160, 3436315007, 1807016891, 3718408830, 978976581, 1043663428, 3165965781, 1927990952, 4200891579, 2372276910, 3208408903, 3533431907, 1412390302, 2931980059, 4132332400, 1947078029, 3881505623, 4168226417, 2941484381, 1077988104, 1320477388, 886195818, 18198404, 3786409000, 2509781533, 112762804, 3463356488, 1866414978, 891333506, 18488651, 661792760, 1628790961, 3885187036, 3141171499, 876946877, 2693282273, 1372485963, 791857591, 2686433993, 3759982718, 3167212022, 3472953795, 2716379847, 445679433, 3561995674, 3504004811, 3574258232, 54117162, 3331405415, 2381918588, 3769707343, 4154350007, 1140177722, 4074052095, 668550556, 3214352940, 367459370, 261225585, 2610173221, 4209349473, 3468074219, 3265815641, 314222801, 3066103646, 3808782860, 282218597, 3406013506, 3773591054, 379116347, 1285071038, 846784868, 2669647154, 3771962079, 3550491691, 2305946142, 453669953, 1268987020, 3317592352, 3279303384, 3744833421, 2610507566, 3859509063, 266596637, 3847019092, 517658769, 3462560207, 3443424879, 370717030, 4247526661, 2224018117, 4143653529, 4112773975, 2788324899, 2477274417, 1456262402, 2901442914, 1517677493, 1846949527, 2295493580, 3734397586, 2176403920, 1280348187, 1908823572, 3871786941, 846861322, 1172426758, 3287448474, 3383383037, 1655181056, 3139813346, 901632758, 1897031941, 2986607138, 3066810236, 3447102507, 1393639104, 373351379, 950779232, 625454576, 3124240540, 4148612726, 2007998917, 544563296, 2244738638, 2330496472, 2058025392, 1291430526, 424198748, 50039436, 29584100, 3605783033, 2429876329, 2791104160, 1057563949, 3255363231, 3075367218, 3463963227, 1469046755, 985887462},
};

u8 sbox[256] = {
    99,
    124,
    119,
    123,
    242,
    107,
    111,
    197,
    48,
    1,
    103,
    43,
    254,
    215,
    171,
    118,
    202,
    130,
    201,
    125,
    250,
    89,
    71,
    240,
    173,
    212,
    162,
    175,
    156,
    164,
    114,
    192,
    183,
    253,
    147,
    38,
    54,
    63,
    247,
    204,
    52,
    165,
    229,
    241,
    113,
    216,
    49,
    21,
    4,
    199,
    35,
    195,
    24,
    150,
    5,
    154,
    7,
    18,
    128,
    226,
    235,
    39,
    178,
    117,
    9,
    131,
    44,
    26,
    27,
    110,
    90,
    160,
    82,
    59,
    214,
    179,
    41,
    227,
    47,
    132,
    83,
    209,
    0,
    237,
    32,
    252,
    177,
    91,
    106,
    203,
    190,
    57,
    74,
    76,
    88,
    207,
    208,
    239,
    170,
    251,
    67,
    77,
    51,
    133,
    69,
    249,
    2,
    127,
    80,
    60,
    159,
    168,
    81,
    163,
    64,
    143,
    146,
    157,
    56,
    245,
    188,
    182,
    218,
    33,
    16,
    255,
    243,
    210,
    205,
    12,
    19,
    236,
    95,
    151,
    68,
    23,
    196,
    167,
    126,
    61,
    100,
    93,
    25,
    115,
    96,
    129,
    79,
    220,
    34,
    42,
    144,
    136,
    70,
    238,
    184,
    20,
    222,
    94,
    11,
    219,
    224,
    50,
    58,
    10,
    73,
    6,
    36,
    92,
    194,
    211,
    172,
    98,
    145,
    149,
    228,
    121,
    231,
    200,
    55,
    109,
    141,
    213,
    78,
    169,
    108,
    86,
    244,
    234,
    101,
    122,
    174,
    8,
    186,
    120,
    37,
    46,
    28,
    166,
    180,
    198,
    232,
    221,
    116,
    31,
    75,
    189,
    139,
    138,
    112,
    62,
    181,
    102,
    72,
    3,
    246,
    14,
    97,
    53,
    87,
    185,
    134,
    193,
    29,
    158,
    225,
    248,
    152,
    17,
    105,
    217,
    142,
    148,
    155,
    30,
    135,
    233,
    206,
    85,
    40,
    223,
    140,
    161,
    137,
    13,
    191,
    230,
    66,
    104,
    65,
    153,
    45,
    15,
    176,
    84,
    187,
    22,
};

u8 isbox[256] = {
    82,
    9,
    106,
    213,
    48,
    54,
    165,
    56,
    191,
    64,
    163,
    158,
    129,
    243,
    215,
    251,
    124,
    227,
    57,
    130,
    155,
    47,
    255,
    135,
    52,
    142,
    67,
    68,
    196,
    222,
    233,
    203,
    84,
    123,
    148,
    50,
    166,
    194,
    35,
    61,
    238,
    76,
    149,
    11,
    66,
    250,
    195,
    78,
    8,
    46,
    161,
    102,
    40,
    217,
    36,
    178,
    118,
    91,
    162,
    73,
    109,
    139,
    209,
    37,
    114,
    248,
    246,
    100,
    134,
    104,
    152,
    22,
    212,
    164,
    92,
    204,
    93,
    101,
    182,
    146,
    108,
    112,
    72,
    80,
    253,
    237,
    185,
    218,
    94,
    21,
    70,
    87,
    167,
    141,
    157,
    132,
    144,
    216,
    171,
    0,
    140,
    188,
    211,
    10,
    247,
    228,
    88,
    5,
    184,
    179,
    69,
    6,
    208,
    44,
    30,
    143,
    202,
    63,
    15,
    2,
    193,
    175,
    189,
    3,
    1,
    19,
    138,
    107,
    58,
    145,
    17,
    65,
    79,
    103,
    220,
    234,
    151,
    242,
    207,
    206,
    240,
    180,
    230,
    115,
    150,
    172,
    116,
    34,
    231,
    173,
    53,
    133,
    226,
    249,
    55,
    232,
    28,
    117,
    223,
    110,
    71,
    241,
    26,
    113,
    29,
    41,
    197,
    137,
    111,
    183,
    98,
    14,
    170,
    24,
    190,
    27,
    252,
    86,
    62,
    75,
    198,
    210,
    121,
    32,
    154,
    219,
    192,
    254,
    120,
    205,
    90,
    244,
    31,
    221,
    168,
    51,
    136,
    7,
    199,
    49,
    177,
    18,
    16,
    89,
    39,
    128,
    236,
    95,
    96,
    81,
    127,
    169,
    25,
    181,
    74,
    13,
    45,
    229,
    122,
    159,
    147,
    201,
    156,
    239,
    160,
    224,
    59,
    77,
    174,
    42,
    245,
    176,
    200,
    235,
    187,
    60,
    131,
    83,
    153,
    97,
    23,
    43,
    4,
    126,
    186,
    119,
    214,
    38,
    225,
    105,
    20,
    99,
    85,
    33,
    12,
    125,
};

_mc_func _mc_tbl[4][4] = {
    {&_gf<2>, &_gf<3>, &_gf<1>, &_gf<1>},
    {&_gf<1>, &_gf<2>, &_gf<3>, &_gf<1>},
    {&_gf<1>, &_gf<1>, &_gf<2>, &_gf<3>},
    {&_gf<3>, &_gf<1>, &_gf<1>, &_gf<2>},
};

_mc_func _imc_tbl[4][4] = {
    {&_gf<14>, &_gf<11>, &_gf<13>, &_gf<9>},
    {&_gf<9>, &_gf<14>, &_gf<11>, &_gf<13>},
    {&_gf<13>, &_gf<9>, &_gf<14>, &_gf<11>},
    {&_gf<11>, &_gf<13>, &_gf<9>, &_gf<14>},
};

MtCipher::MtCipher() {
    mTransKey_Guard[8] = 32;
    mTransKey_Guard[9] = 99;
    mTransKey_Guard[10] = 97;
    mTransKey_Guard[11] = 112;
    mTransKey_Guard[12] = 99;
    mTransKey_Guard[13] = 111;
    mTransKey_Guard[14] = 109;
    mTransKey_Guard[15] = 40;
    mTransKey_Guard[0] = 109;
    mTransKey_Guard[1] = 111;
    mTransKey_Guard[2] = 102;
    mTransKey_Guard[3] = 117;
    mTransKey_Guard[4] = 109;
    mTransKey_Guard[5] = 111;
    mTransKey_Guard[6] = 102;
    mTransKey_Guard[7] = 117;
    mTransKey_Guard[48] = 0;
    mTransKey_Guard[49] = 0;
    mTransKey_Guard[50] = 0;
    mTransKey_Guard[51] = 0;
    mTransKey_Guard[52] = 0;
    mTransKey_Guard[53] = 0;
    mTransKey_Guard[54] = 0;
    mTransKey_Guard[55] = 0;
    mTransKey_Guard[40] = 0;
    mTransKey_Guard[41] = 0;
    mTransKey_Guard[42] = 0;
    mTransKey_Guard[43] = 0;
    mTransKey_Guard[44] = 0;
    mTransKey_Guard[45] = 0;
    mTransKey_Guard[46] = 0;
    mTransKey_Guard[47] = 0;
    mTransKey_Guard[32] = 0;
    mTransKey_Guard[33] = 0;
    mTransKey_Guard[34] = 0;
    mTransKey_Guard[35] = 0;
    mTransKey_Guard[36] = 0;
    mTransKey_Guard[37] = 0;
    mTransKey_Guard[38] = 0;
    mTransKey_Guard[39] = 0;
    mTransKey_Guard[24] = 0;
    mTransKey_Guard[25] = 0;
    mTransKey_Guard[26] = 0;
    mTransKey_Guard[27] = 0;
    mTransKey_Guard[28] = 0;
    mTransKey_Guard[29] = 0;
    mTransKey_Guard[30] = 0;
    mTransKey_Guard[31] = 0;
    mTransKey_Guard[16] = 94;
    mTransKey_Guard[17] = 45;
    mTransKey_Guard[18] = 94;
    mTransKey_Guard[19] = 41;
    mTransKey_Guard[20] = 0;
    mTransKey_Guard[21] = 0;
    mTransKey_Guard[22] = 0;
    mTransKey_Guard[23] = 0;
    mKeyLength_Guard = 20;
    mBlockSize_Guard = 0;
    desKey2 = 0;
    desKey1 = 0;
    desKey = 0;
    mpSBox = nullptr;
    mpPArray = nullptr;
}

void MtCipher::setKeyString(MT_CTSTR key_str) {
    setTransKey_Private(key_str);
    setKeyLength_Private(static_cast<u32>(__builtin_strlen(key_str)));
}

MtCipher::~MtCipher() {
    if (mpPArray != nullptr) {
        MtMemory::mpAllocatorType[1]->memFree(static_cast<void*>(mpPArray));
        mpPArray = nullptr;
    }
    if (mpSBox == nullptr) {
        return;
    }
    MtMemory::mpAllocatorType[1]->memFree(static_cast<void*>(mpSBox));
    mpSBox = nullptr;
}

void MtCipher::getSHA1(u8* in, size_t size, u32* hash_out) const {
    u32 message_init_tbl[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    u8 block_message[64];
    u32 message_digest[5];
    message_digest[0] = message_init_tbl[0];
    message_digest[1] = message_init_tbl[1];
    message_digest[2] = message_init_tbl[2];
    message_digest[3] = message_init_tbl[3];
    message_digest[4] = message_init_tbl[4];
    u64 bit_len = size * 8;
    u32 odd_len = size & 63;
    u8* pstring = in;
    for (s32 i = static_cast<s32>(size); i >= 64; i -= 64) {
        calcBlock(pstring, message_digest);
        pstring += 64;
    }
    memset(block_message, 0, sizeof(block_message));
    memcpy(block_message, pstring, odd_len);
    block_message[odd_len] |= 0x80;
    if (odd_len >= 56) {
        calcBlock(block_message, message_digest);
        memset(block_message, 0, 56);
    }
    u32 bit_len_hi = static_cast<u32>(bit_len >> 32);
    u32 bit_len_lo = static_cast<u32>(bit_len);
    *reinterpret_cast<u32*>(&block_message[56]) = __builtin_bswap32(bit_len_hi);
    *reinterpret_cast<u32*>(&block_message[60]) = __builtin_bswap32(bit_len_lo);
    calcBlock(block_message, message_digest);
    hash_out[0] = message_digest[0];
    hash_out[1] = message_digest[1];
    hash_out[2] = message_digest[2];
    hash_out[3] = message_digest[3];
    hash_out[4] = message_digest[4];
}

void MtCipher::calcBlock(u8* block, u32* hash) const {
    u32 work[80];
    u32* block_ptr = reinterpret_cast<u32*>(block);
    for (s32 i = 0; i < 16; i++) {
        work[i] = __builtin_bswap32(block_ptr[i]);
    }
    for (s32 i = 16; i < 80; i++) {
        u32 word = work[i - 3] ^ work[i - 8] ^ work[i - 14] ^ work[i - 16];
        work[i] = (word << 1) | (word >> 31);
    }
    u32 a = hash[0];
    u32 b = hash[1];
    u32 c = hash[2];
    u32 d = hash[3];
    u32 e = hash[4];
    u32 tmp;
    for (s32 i = 0; i < 80; i++) {
        tmp = ((a << 5) | (a >> 27)) + getf(i, b, c, d) + e + work[i] + getK(i);
        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
        a = tmp;
    }
    hash[0] += a;
    hash[1] += b;
    hash[2] += c;
    hash[3] += d;
    hash[4] += e;
}

__attribute__((weak)) MtBigInt MtCipher::getPoweredModEx(const MtBigInt& code, const MtBigInt& expo, const MtBigInt& modulo) const {
    DDON_STUB("MtCipher::getPoweredModEx")
    __builtin_unreachable();
}

void MtCipher::setKeys(const MtBigInt& modulo, const MtBigInt& expo) {
    setModuloP_Private(0);
    setModuloQ_Private(0);
    setOpenExpo_Private(MtBigInt(expo));
    setPrivExpo_Private(0);
    setModulo_Private(modulo);
    setBlockSize_Private(modulo.getUsedByteSize());
    setModuloPQ_1_Private(0);
    setModuloQP_1_Private(0);
}

__attribute__((weak)) void MtCipher::mont_init(const MtBigInt& modulo, MtBigInt& n, MtBigInt& r2) const {
    DDON_STUB("MtCipher::mont_init")
    /* stub */
}

MtBigInt MtCipher::mont_rdct(const MtBigInt& modulo, const MtBigInt& n, const MtBigInt& am) const {
    // workaround
    const auto subNum = [](MtBigInt& self, s64 num) { self.subBigInt(MtBigInt(num)); };
    const auto subAssign = [](MtBigInt& self, const MtBigInt& num) { self.subBigInt(MtBigInt(num)); };
    const auto mulAssign = [](MtBigInt& self, const MtBigInt& num) { self.mulBigInt(MtBigInt(num)); };
    const auto addAssign = [](MtBigInt& self, const MtBigInt& num) { self.addBigInt(MtBigInt(num)); };
    MtBigInt mask(1);
    u32 size = modulo.getUsedBitSize();
    mask <<= size;
    subNum(mask, 1);
    MtBigInt t = am & mask;
    mulAssign(t, n);
    t &= mask;
    mulAssign(t, modulo);
    addAssign(t, am);
    t >>= size;
    if (modulo <= t) {
        subAssign(t, modulo);
    }
    return t;
}

MtBigInt MtCipher::getGcdEx(const MtBigInt& a, const MtBigInt& b) const {
    // workaround
    const auto subAssign = [](MtBigInt& self, const MtBigInt& num) { self.subBigInt(MtBigInt(num)); };
    const auto div = [](const MtBigInt& self, MtBigInt num) -> MtBigInt { MtBigInt ret(self); ret.divBigInt(MtBigInt(num)); return ret; };
    const auto mul = [](const MtBigInt& self, MtBigInt num) -> MtBigInt { MtBigInt ret(self); ret.mulBigInt(MtBigInt(num)); return ret; };
    const auto add = [](const MtBigInt& self, MtBigInt num) -> MtBigInt { MtBigInt ret(self); ret.addBigInt(MtBigInt(num)); return ret; };
    MtBigInt x1, y1, z1;
    MtBigInt x2, y2, z2;
    MtBigInt q, t;
    x1 = MtBigInt(1);
    y1 = MtBigInt(static_cast<s64>(0));
    z1 = a;
    x2 = MtBigInt(static_cast<s64>(0));
    y2 = MtBigInt(1);
    z2 = b;
    while (!z2.isZero()) {
        q = div(z1, z2);
        subAssign(x1, mul(q, x2));
        subAssign(y1, mul(q, y2));
        subAssign(z1, mul(q, z2));
        t = x1;
        x1 = x2;
        x2 = t;
        t = y1;
        y1 = y2;
        y2 = t;
        t = z1;
        z1 = z2;
        z2 = t;
    }
    if (y1.isMinus()) {
        y1 = add(a, y1);
    }
    return y1;
}

u32 MtCipher::getPlainBufferSizePKCS1v15() const {
    return (mBlockSize_Guard <= 11u) ? 0u : (mBlockSize_Guard - 11u);
}

__attribute__((weak)) u32 MtCipher::encryptRSA_PKCS1v15(const u8* in, u8* out, u32 size) const {
    DDON_STUB("MtCipher::encryptRSA_PKCS1v15")
    return {};
}

void MtCipher::initializeBF() {
    if (mpPArray != nullptr) {
        MtMemory::getAllocator(1u)->memFree(static_cast<void*>(mpPArray));
        mpPArray = nullptr;
    }
    if (mpSBox != nullptr) {
        MtMemory::getAllocator(1u)->memFree(static_cast<void*>(mpSBox));
        mpSBox = nullptr;
    }
    u8 key[56];
    getTransKey_Private(reinterpret_cast<MT_CHAR*>(key));
    u32 key_size = getKeyLength_Private();
    mpPArray = static_cast<u32*>(MtMemory::getAllocator(1u)->memAlloc(72u, 16u));
    mpSBox = static_cast<u32*>(MtMemory::getAllocator(1u)->memAlloc(4096u, 16u));
    mpPArray[0] = 0x243f6a88u;
    mpPArray[1] = 0x85a308d3u;
    mpPArray[2] = 0x13198a2eu;
    mpPArray[3] = 0x03707344u;
    mpPArray[4] = 0xa4093822u;
    mpPArray[5] = 0x299f31d0u;
    mpPArray[6] = 0x082efa98u;
    mpPArray[7] = 0xec4e6c89u;
    mpPArray[8] = 0x452821e6u;
    mpPArray[9] = 0x38d01377u;
    mpPArray[10] = 0xbe5466cfu;
    mpPArray[11] = 0x34e90c6cu;
    mpPArray[12] = 0xc0ac29b7u;
    mpPArray[13] = 0xc97c50ddu;
    mpPArray[14] = 0x3f84d5b5u;
    mpPArray[15] = 0xb5470917u;
    mpPArray[16] = 0x9216d5d9u;
    mpPArray[17] = 0x8979fb1bu;
    for (s32 i = 0; i < 4; ++i) {
        for (s32 j = 0; j < 256; ++j) {
            mpSBox[i * 256 + j] = bf_S[i][j];
        }
    }
    s32 j = 0;
    for (s32 i = 0; i < 18; ++i) {
        MtCipher::half_block temp;
        temp.w.byte0 = key[j];
        temp.w.byte1 = key[(j + 1) % key_size];
        temp.w.byte2 = key[(j + 2) % key_size];
        temp.w.byte3 = key[(j + 3) % key_size];
        u32 data = temp.word;
        mpPArray[i] ^= data;
        j = (j + 4) % key_size;
    }
    u32 datal = 0;
    u32 datar = 0;
    for (s32 i = 0; i < 18; i += 2) {
        encodeBF_ForInitialize(&datal, &datar);
        mpPArray[i] = datal;
        mpPArray[i + 1] = datar;
    }
    for (s32 i = 0; i < 4; ++i) {
        for (s32 j = 0; j < 256; j += 2) {
            encodeBF_ForInitialize(&datal, &datar);
            mpSBox[i * 256 + j] = datal;
            mpSBox[i * 256 + j + 1] = datar;
        }
    }
}

void MtCipher::encodeBF_ForInitialize(u32* lx, u32* rx) const {
    MtCipher::half_block Xl;
    MtCipher::half_block Xr;
    Xl.word = *lx;
    Xr.word = *rx;
    Xl.word ^= mpPArray[0];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[1];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[2];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[3];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[4];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[5];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[6];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[7];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[8];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[9];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[10];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[11];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[12];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[13];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[14];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[15];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[16];
    Xr.word ^= mpPArray[17];
    *rx = Xl.word;
    *lx = Xr.word;
}

void MtCipher::encodeBF(u32* lx, u32* rx) const {
    MtCipher::half_block Xl;
    MtCipher::half_block Xr;
    Xl.word = *lx;
    Xr.word = *rx;
    Xl.word ^= mpPArray[0];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[1];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[2];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[3];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[4];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[5];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[6];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[7];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[8];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[9];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[10];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[11];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[12];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[13];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[14];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[15];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[16];
    Xr.word ^= mpPArray[17];
    *rx = Xl.word;
    *lx = Xr.word;
}

void MtCipher::decodeBF(u32* lx, u32* rx) const {
    MtCipher::half_block Xl;
    MtCipher::half_block Xr;
    Xl.word = *lx;
    Xr.word = *rx;
    Xl.word ^= mpPArray[17];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[16];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[15];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[14];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[13];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[12];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[11];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[10];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[9];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[8];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[7];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[6];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[5];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[4];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[3];
    Xr.word ^= (((mpSBox[Xl.w.byte0] + mpSBox[256 + Xl.w.byte1]) ^ mpSBox[512 + Xl.w.byte2]) + mpSBox[768 + Xl.w.byte3]) ^ mpPArray[2];
    Xl.word ^= (((mpSBox[Xr.w.byte0] + mpSBox[256 + Xr.w.byte1]) ^ mpSBox[512 + Xr.w.byte2]) + mpSBox[768 + Xr.w.byte3]) ^ mpPArray[1];
    Xr.word ^= mpPArray[0];
    *rx = Xl.word;
    *lx = Xr.word;
}

u32 MtCipher::encryptBF(u8* in, u8* out, u32 size) const {
    u32 remain_size = size;
    while (remain_size != 0) {
        u32 encode_size;
        if (remain_size >= 8u) {
            *reinterpret_cast<u64*>(out) = *reinterpret_cast<u64*>(in);
            encodeBF(reinterpret_cast<u32*>(out), reinterpret_cast<u32*>(out + 4));
            in += 8;
            out += 8;
            encode_size = 8u;
        } else {
            encode_size = remain_size;
            __builtin_memcpy(out, in, encode_size);
            __builtin_memset(out + encode_size, 0, 8u - encode_size);
            encodeBF(reinterpret_cast<u32*>(out), reinterpret_cast<u32*>(out + 4));
            in += encode_size;
            out += encode_size;
        }
        remain_size -= encode_size;
    }
    u32 out_size = (size + 7u) & ~7u;
    return out_size;
}

void MtCipher::decryptBF(u8* in, u8* out, u32 size) const {
    u32 remain_size = size;
    while (remain_size != 0) {
        u32 decode_size;
        if (remain_size >= 8u) {
            *reinterpret_cast<u64*>(out) = *reinterpret_cast<u64*>(in);
            decodeBF(reinterpret_cast<u32*>(out), reinterpret_cast<u32*>(out + 4));
            in += 8;
            out += 8;
            decode_size = 8u;
        } else {
            u32 x[2];
            x[0] = reinterpret_cast<u32*>(in)[0];
            x[1] = reinterpret_cast<u32*>(in)[1];
            decodeBF(&x[0], &x[1]);
            u8* bptr = reinterpret_cast<u8*>(x);
            decode_size = remain_size;
            for (u32 i = 0; i < decode_size; ++i) {
                *out++ = *bptr++;
            }
        }
        remain_size -= decode_size;
    }
}

void MtCipher::setAESKEY(const u8* key) {
    memcpy(aeskey_Guard, key, 16);
}

__attribute__((weak)) void MtCipher::encryptAES(const u8* in, u8* out) const {
    DDON_STUB("MtCipher::encryptAES")
    /* stub */
}

__attribute__((weak)) void MtCipher::decryptAES(const u8* in, u8* out) const {
    DDON_STUB("MtCipher::decryptAES")
    /* stub */
}

template u8 _gf<3>(u8 x);

template u8 _gf<14>(u8 x);

template u8 _gf<11>(u8 x);

template u8 _gf<13>(u8 x);

template u8 _gf<9>(u8 x);

template void MixColumns<_mc_tbl>(u8* p);

template void MixColumns<_imc_tbl>(u8* p);
