
//===------------------------------------------------------------*- C++ -*-===//
//
// Automatically generated file for High-level Synthesis (HLS).
//
//===----------------------------------------------------------------------===//
#include <algorithm>
#include <ap_axi_sdata.h>
#include <ap_fixed.h>
#include <ap_int.h>
#include <hls_math.h>
#include <hls_stream.h>
#include <hls_vector.h>
#include <math.h>
#include <stdint.h>
using namespace std;
/// This is top function.
void kernel(
  float v0[1024],
  float v1[1024],
  float v2[1024],
  float v3[1024]
) {	// L2
#pragma pocc-region-start {
  float buf_real[1024];	// L3
  float buf_imag[1024];	// L4
  float TWO_PI;	// L7
  TWO_PI = 6.283185;	// L8
  l_S_i_0_i: for (int i = 0; i < 1024; i++) {	// L9
    int v8 = i;	// L10
    int num;	// L11
    num = v8;	// L12
    int rev;	// L15
    rev = 0;	// L16
    l_S_b_0_b: for (int b = 0; b < 10; b++) {	// L17
      int v12 = num;	// L18
      int v13 = v12 / 2;	// L21
      int half_num;	// L22
      half_num = v13;	// L23
      int v15 = num;	// L24
      int v16 = half_num;	// L25
      int v17 = v16;	// L26
      int v18 = v17  << 1;	// L30
      int v19 = v15;	// L31
      int v20 = v18;	// L32
      int v21 = v19 - v20;	// L33
      int v22 = v21;	// L34
      int bit;	// L35
      bit = v22;	// L36
      int v24 = rev;	// L37
      int v25 = v24;	// L38
      int v26 = v25  << 1;	// L42
      int v27 = bit;	// L43
      int v28 = v26;	// L44
      int v29 = v27;	// L45
      int v30 = v28 + v29;	// L46
      int v31 = v30;	// L47
      rev = v31;	// L48
      int v32 = half_num;	// L49
      num = v32;	// L50
    }
    float v33 = v0[i];	// L52
    int v34 = rev;	// L53
    int v35 = v34;	// L54
    buf_real[v35] = v33;	// L55
    float v36 = v1[i];	// L56
    int v37 = rev;	// L57
    int v38 = v37;	// L58
    buf_imag[v38] = v36;	// L59
  }
  l_S_g1_2_g1: for (int g1 = 0; g1 < 512; g1++) {	// L61
    int v40 = g1;	// L62
    int v41 = v40  << 1;	// L66
    int v42 = v41;	// L67
    int base1;	// L68
    base1 = v42;	// L69
    int v44 = base1;	// L70
    int idx0_1;	// L71
    idx0_1 = v44;	// L72
    int v46 = base1;	// L73
    int v47 = v46;	// L74
    int v48 = v47 + 1;	// L78
    int v49 = v48;	// L79
    int idx1_1;	// L80
    idx1_1 = v49;	// L81
    int v51 = idx0_1;	// L82
    int v52 = v51;	// L83
    float v53 = buf_real[v52];	// L84
    float ar1;	// L85
    ar1 = v53;	// L86
    int v55 = idx0_1;	// L87
    int v56 = v55;	// L88
    float v57 = buf_imag[v56];	// L89
    float ai1;	// L90
    ai1 = v57;	// L91
    int v59 = idx1_1;	// L92
    int v60 = v59;	// L93
    float v61 = buf_real[v60];	// L94
    float br1;	// L95
    br1 = v61;	// L96
    int v63 = idx1_1;	// L97
    int v64 = v63;	// L98
    float v65 = buf_imag[v64];	// L99
    float bi1;	// L100
    bi1 = v65;	// L101
    float v67 = ar1;	// L102
    float v68 = br1;	// L103
    float v69 = v67 + v68;	// L104
    int v70 = idx0_1;	// L105
    int v71 = v70;	// L106
    buf_real[v71] = v69;	// L107
    float v72 = ai1;	// L108
    float v73 = bi1;	// L109
    float v74 = v72 + v73;	// L110
    int v75 = idx0_1;	// L111
    int v76 = v75;	// L112
    buf_imag[v76] = v74;	// L113
    float v77 = ar1;	// L114
    float v78 = br1;	// L115
    float v79 = v77 - v78;	// L116
    int v80 = idx1_1;	// L117
    int v81 = v80;	// L118
    buf_real[v81] = v79;	// L119
    float v82 = ai1;	// L120
    float v83 = bi1;	// L121
    float v84 = v82 - v83;	// L122
    int v85 = idx1_1;	// L123
    int v86 = v85;	// L124
    buf_imag[v86] = v84;	// L125
  }
  float tw2_real[2];	// L127
  float tw2_imag[2];	// L128
  l_S_twj2_3_twj2: for (int twj2 = 0; twj2 < 2; twj2++) {	// L129
    int v90 = twj2;	// L130
    float v91 = v90;	// L131
    float jf2;	// L132
    jf2 = v91;	// L133
    float v93 = TWO_PI;	// L134
    float v94 = -(v93);	// L135
    float v95 = jf2;	// L136
    float v96 = v94 * v95;	// L137
    float v97 = v96 / 4.000000;	// L140
    float angle2;	// L141
    angle2 = v97;	// L142
    float v99 = angle2;	// L143
    float v100 = v99 * v99;	// L145
    float x2_2;	// L146
    x2_2 = v100;	// L147
    float v102 = x2_2;	// L148
    float v103 = angle2;	// L149
    float v104 = v102 * v103;	// L150
    float x3_2;	// L151
    x3_2 = v104;	// L152
    float v106 = x2_2;	// L153
    float v107 = v106 * v106;	// L155
    float x4_2;	// L156
    x4_2 = v107;	// L157
    float v109 = x4_2;	// L158
    float v110 = angle2;	// L159
    float v111 = v109 * v110;	// L160
    float x5_2;	// L161
    x5_2 = v111;	// L162
    float v113 = x4_2;	// L163
    float v114 = x2_2;	// L164
    float v115 = v113 * v114;	// L165
    float x6_2;	// L166
    x6_2 = v115;	// L167
    float v117 = x6_2;	// L168
    float v118 = angle2;	// L169
    float v119 = v117 * v118;	// L170
    float x7_2;	// L171
    x7_2 = v119;	// L172
    float v121 = x4_2;	// L173
    float v122 = v121 * v121;	// L175
    float x8_2;	// L176
    x8_2 = v122;	// L177
    float v124 = x8_2;	// L178
    float v125 = angle2;	// L179
    float v126 = v124 * v125;	// L180
    float x9_2;	// L181
    x9_2 = v126;	// L182
    float v128 = x8_2;	// L183
    float v129 = x2_2;	// L184
    float v130 = v128 * v129;	// L185
    float x10_2;	// L186
    x10_2 = v130;	// L187
    float v132 = x10_2;	// L188
    float v133 = angle2;	// L189
    float v134 = v132 * v133;	// L190
    float x11_2;	// L191
    x11_2 = v134;	// L192
    float v136 = x8_2;	// L193
    float v137 = x4_2;	// L194
    float v138 = v136 * v137;	// L195
    float x12_2;	// L196
    x12_2 = v138;	// L197
    float v140 = x12_2;	// L198
    float v141 = angle2;	// L199
    float v142 = v140 * v141;	// L200
    float x13_2;	// L201
    x13_2 = v142;	// L202
    float v144 = x12_2;	// L203
    float v145 = x2_2;	// L204
    float v146 = v144 * v145;	// L205
    float x14_2;	// L206
    x14_2 = v146;	// L207
    float v148 = x14_2;	// L208
    float v149 = angle2;	// L209
    float v150 = v148 * v149;	// L210
    float x15_2;	// L211
    x15_2 = v150;	// L212
    float v152 = x8_2;	// L213
    float v153 = v152 * v152;	// L215
    float x16_2;	// L216
    x16_2 = v153;	// L217
    float v155 = x2_2;	// L218
    float v156 = v155 / 2.000000;	// L221
    float v157 = 1.000000 - v156;	// L224
    float v158 = x4_2;	// L225
    float v159 = v158 / 24.000000;	// L228
    float v160 = v157 + v159;	// L229
    float v161 = x6_2;	// L230
    float v162 = v161 / 720.000000;	// L233
    float v163 = v160 - v162;	// L234
    float v164 = x8_2;	// L235
    float v165 = v164 / 40320.000000;	// L238
    float v166 = v163 + v165;	// L239
    float v167 = x10_2;	// L240
    float v168 = v167 / 3628800.000000;	// L243
    float v169 = v166 - v168;	// L244
    float v170 = x12_2;	// L245
    float v171 = v170 / 479001600.000000;	// L248
    float v172 = v169 + v171;	// L249
    float v173 = x14_2;	// L250
    float v174 = v173 / 87178289152.000000;	// L253
    float v175 = v172 - v174;	// L254
    float v176 = x16_2;	// L255
    float v177 = v176 / 20922790576128.000000;	// L258
    float v178 = v175 + v177;	// L259
    float cos2;	// L260
    cos2 = v178;	// L261
    float v180 = angle2;	// L262
    float v181 = x3_2;	// L263
    float v182 = v181 / 6.000000;	// L266
    float v183 = v180 - v182;	// L267
    float v184 = x5_2;	// L268
    float v185 = v184 / 120.000000;	// L271
    float v186 = v183 + v185;	// L272
    float v187 = x7_2;	// L273
    float v188 = v187 / 5040.000000;	// L276
    float v189 = v186 - v188;	// L277
    float v190 = x9_2;	// L278
    float v191 = v190 / 362880.000000;	// L281
    float v192 = v189 + v191;	// L282
    float v193 = x11_2;	// L283
    float v194 = v193 / 39916800.000000;	// L286
    float v195 = v192 - v194;	// L287
    float v196 = x13_2;	// L288
    float v197 = v196 / 6227020800.000000;	// L291
    float v198 = v195 + v197;	// L292
    float v199 = x15_2;	// L293
    float v200 = v199 / 1307674411008.000000;	// L296
    float v201 = v198 - v200;	// L297
    float sin2;	// L298
    sin2 = v201;	// L299
    float v203 = cos2;	// L300
    tw2_real[twj2] = v203;	// L301
    float v204 = sin2;	// L302
    tw2_imag[twj2] = v204;	// L303
  }
  l_S_g2_4_g2: for (int g2 = 0; g2 < 256; g2++) {	// L305
    int v206 = g2;	// L306
    int v207 = v206 * 4;	// L310
    int v208 = v207;	// L311
    int base2;	// L312
    base2 = v208;	// L313
    l_S_j2_4_j2: for (int j2 = 0; j2 < 2; j2++) {	// L314
      int v211 = base2;	// L315
      int v212 = v211;	// L316
      int v213 = j2;	// L317
      int v214 = v212 + v213;	// L318
      int v215 = v214;	// L319
      int idx0_2;	// L320
      idx0_2 = v215;	// L321
      int v217 = idx0_2;	// L322
      int v218 = v217;	// L323
      int v219 = v218 + 2;	// L327
      int v220 = v219;	// L328
      int idx1_2;	// L329
      idx1_2 = v220;	// L330
      int v222 = idx0_2;	// L331
      int v223 = v222;	// L332
      float v224 = buf_real[v223];	// L333
      float ar2;	// L334
      ar2 = v224;	// L335
      int v226 = idx0_2;	// L336
      int v227 = v226;	// L337
      float v228 = buf_imag[v227];	// L338
      float ai2;	// L339
      ai2 = v228;	// L340
      int v230 = idx1_2;	// L341
      int v231 = v230;	// L342
      float v232 = buf_real[v231];	// L343
      float br2;	// L344
      br2 = v232;	// L345
      int v234 = idx1_2;	// L346
      int v235 = v234;	// L347
      float v236 = buf_imag[v235];	// L348
      float bi2;	// L349
      bi2 = v236;	// L350
      float v238 = tw2_real[j2];	// L351
      float twr2;	// L352
      twr2 = v238;	// L353
      float v240 = tw2_imag[j2];	// L354
      float twi2;	// L355
      twi2 = v240;	// L356
      float v242 = br2;	// L357
      float v243 = twr2;	// L358
      float v244 = v242 * v243;	// L359
      float v245 = bi2;	// L360
      float v246 = twi2;	// L361
      float v247 = v245 * v246;	// L362
      float v248 = v244 - v247;	// L363
      float tr2;	// L364
      tr2 = v248;	// L365
      float v250 = br2;	// L366
      float v251 = twi2;	// L367
      float v252 = v250 * v251;	// L368
      float v253 = bi2;	// L369
      float v254 = twr2;	// L370
      float v255 = v253 * v254;	// L371
      float v256 = v252 + v255;	// L372
      float ti2;	// L373
      ti2 = v256;	// L374
      float v258 = ar2;	// L375
      float v259 = tr2;	// L376
      float v260 = v258 + v259;	// L377
      int v261 = idx0_2;	// L378
      int v262 = v261;	// L379
      buf_real[v262] = v260;	// L380
      float v263 = ai2;	// L381
      float v264 = ti2;	// L382
      float v265 = v263 + v264;	// L383
      int v266 = idx0_2;	// L384
      int v267 = v266;	// L385
      buf_imag[v267] = v265;	// L386
      float v268 = ar2;	// L387
      float v269 = tr2;	// L388
      float v270 = v268 - v269;	// L389
      int v271 = idx1_2;	// L390
      int v272 = v271;	// L391
      buf_real[v272] = v270;	// L392
      float v273 = ai2;	// L393
      float v274 = ti2;	// L394
      float v275 = v273 - v274;	// L395
      int v276 = idx1_2;	// L396
      int v277 = v276;	// L397
      buf_imag[v277] = v275;	// L398
    }
  }
  float tw3_real[4];	// L401
  float tw3_imag[4];	// L402
  l_S_twj3_6_twj3: for (int twj3 = 0; twj3 < 4; twj3++) {	// L403
    int v281 = twj3;	// L404
    float v282 = v281;	// L405
    float jf3;	// L406
    jf3 = v282;	// L407
    float v284 = TWO_PI;	// L408
    float v285 = -(v284);	// L409
    float v286 = jf3;	// L410
    float v287 = v285 * v286;	// L411
    float v288 = v287 / 8.000000;	// L414
    float angle3;	// L415
    angle3 = v288;	// L416
    float v290 = angle3;	// L417
    float v291 = v290 * v290;	// L419
    float x2_3;	// L420
    x2_3 = v291;	// L421
    float v293 = x2_3;	// L422
    float v294 = angle3;	// L423
    float v295 = v293 * v294;	// L424
    float x3_3;	// L425
    x3_3 = v295;	// L426
    float v297 = x2_3;	// L427
    float v298 = v297 * v297;	// L429
    float x4_3;	// L430
    x4_3 = v298;	// L431
    float v300 = x4_3;	// L432
    float v301 = angle3;	// L433
    float v302 = v300 * v301;	// L434
    float x5_3;	// L435
    x5_3 = v302;	// L436
    float v304 = x4_3;	// L437
    float v305 = x2_3;	// L438
    float v306 = v304 * v305;	// L439
    float x6_3;	// L440
    x6_3 = v306;	// L441
    float v308 = x6_3;	// L442
    float v309 = angle3;	// L443
    float v310 = v308 * v309;	// L444
    float x7_3;	// L445
    x7_3 = v310;	// L446
    float v312 = x4_3;	// L447
    float v313 = v312 * v312;	// L449
    float x8_3;	// L450
    x8_3 = v313;	// L451
    float v315 = x8_3;	// L452
    float v316 = angle3;	// L453
    float v317 = v315 * v316;	// L454
    float x9_3;	// L455
    x9_3 = v317;	// L456
    float v319 = x8_3;	// L457
    float v320 = x2_3;	// L458
    float v321 = v319 * v320;	// L459
    float x10_3;	// L460
    x10_3 = v321;	// L461
    float v323 = x10_3;	// L462
    float v324 = angle3;	// L463
    float v325 = v323 * v324;	// L464
    float x11_3;	// L465
    x11_3 = v325;	// L466
    float v327 = x8_3;	// L467
    float v328 = x4_3;	// L468
    float v329 = v327 * v328;	// L469
    float x12_3;	// L470
    x12_3 = v329;	// L471
    float v331 = x12_3;	// L472
    float v332 = angle3;	// L473
    float v333 = v331 * v332;	// L474
    float x13_3;	// L475
    x13_3 = v333;	// L476
    float v335 = x12_3;	// L477
    float v336 = x2_3;	// L478
    float v337 = v335 * v336;	// L479
    float x14_3;	// L480
    x14_3 = v337;	// L481
    float v339 = x14_3;	// L482
    float v340 = angle3;	// L483
    float v341 = v339 * v340;	// L484
    float x15_3;	// L485
    x15_3 = v341;	// L486
    float v343 = x8_3;	// L487
    float v344 = v343 * v343;	// L489
    float x16_3;	// L490
    x16_3 = v344;	// L491
    float v346 = x2_3;	// L492
    float v347 = v346 / 2.000000;	// L495
    float v348 = 1.000000 - v347;	// L498
    float v349 = x4_3;	// L499
    float v350 = v349 / 24.000000;	// L502
    float v351 = v348 + v350;	// L503
    float v352 = x6_3;	// L504
    float v353 = v352 / 720.000000;	// L507
    float v354 = v351 - v353;	// L508
    float v355 = x8_3;	// L509
    float v356 = v355 / 40320.000000;	// L512
    float v357 = v354 + v356;	// L513
    float v358 = x10_3;	// L514
    float v359 = v358 / 3628800.000000;	// L517
    float v360 = v357 - v359;	// L518
    float v361 = x12_3;	// L519
    float v362 = v361 / 479001600.000000;	// L522
    float v363 = v360 + v362;	// L523
    float v364 = x14_3;	// L524
    float v365 = v364 / 87178289152.000000;	// L527
    float v366 = v363 - v365;	// L528
    float v367 = x16_3;	// L529
    float v368 = v367 / 20922790576128.000000;	// L532
    float v369 = v366 + v368;	// L533
    float cos3;	// L534
    cos3 = v369;	// L535
    float v371 = angle3;	// L536
    float v372 = x3_3;	// L537
    float v373 = v372 / 6.000000;	// L540
    float v374 = v371 - v373;	// L541
    float v375 = x5_3;	// L542
    float v376 = v375 / 120.000000;	// L545
    float v377 = v374 + v376;	// L546
    float v378 = x7_3;	// L547
    float v379 = v378 / 5040.000000;	// L550
    float v380 = v377 - v379;	// L551
    float v381 = x9_3;	// L552
    float v382 = v381 / 362880.000000;	// L555
    float v383 = v380 + v382;	// L556
    float v384 = x11_3;	// L557
    float v385 = v384 / 39916800.000000;	// L560
    float v386 = v383 - v385;	// L561
    float v387 = x13_3;	// L562
    float v388 = v387 / 6227020800.000000;	// L565
    float v389 = v386 + v388;	// L566
    float v390 = x15_3;	// L567
    float v391 = v390 / 1307674411008.000000;	// L570
    float v392 = v389 - v391;	// L571
    float sin3;	// L572
    sin3 = v392;	// L573
    float v394 = cos3;	// L574
    tw3_real[twj3] = v394;	// L575
    float v395 = sin3;	// L576
    tw3_imag[twj3] = v395;	// L577
  }
  l_S_g3_7_g3: for (int g3 = 0; g3 < 128; g3++) {	// L579
    int v397 = g3;	// L580
    int v398 = v397 * 8;	// L584
    int v399 = v398;	// L585
    int base3;	// L586
    base3 = v399;	// L587
    l_S_j3_7_j3: for (int j3 = 0; j3 < 4; j3++) {	// L588
      int v402 = base3;	// L589
      int v403 = v402;	// L590
      int v404 = j3;	// L591
      int v405 = v403 + v404;	// L592
      int v406 = v405;	// L593
      int idx0_3;	// L594
      idx0_3 = v406;	// L595
      int v408 = idx0_3;	// L596
      int v409 = v408;	// L597
      int v410 = v409 + 4;	// L601
      int v411 = v410;	// L602
      int idx1_3;	// L603
      idx1_3 = v411;	// L604
      int v413 = idx0_3;	// L605
      int v414 = v413;	// L606
      float v415 = buf_real[v414];	// L607
      float ar3;	// L608
      ar3 = v415;	// L609
      int v417 = idx0_3;	// L610
      int v418 = v417;	// L611
      float v419 = buf_imag[v418];	// L612
      float ai3;	// L613
      ai3 = v419;	// L614
      int v421 = idx1_3;	// L615
      int v422 = v421;	// L616
      float v423 = buf_real[v422];	// L617
      float br3;	// L618
      br3 = v423;	// L619
      int v425 = idx1_3;	// L620
      int v426 = v425;	// L621
      float v427 = buf_imag[v426];	// L622
      float bi3;	// L623
      bi3 = v427;	// L624
      float v429 = tw3_real[j3];	// L625
      float twr3;	// L626
      twr3 = v429;	// L627
      float v431 = tw3_imag[j3];	// L628
      float twi3;	// L629
      twi3 = v431;	// L630
      float v433 = br3;	// L631
      float v434 = twr3;	// L632
      float v435 = v433 * v434;	// L633
      float v436 = bi3;	// L634
      float v437 = twi3;	// L635
      float v438 = v436 * v437;	// L636
      float v439 = v435 - v438;	// L637
      float tr3;	// L638
      tr3 = v439;	// L639
      float v441 = br3;	// L640
      float v442 = twi3;	// L641
      float v443 = v441 * v442;	// L642
      float v444 = bi3;	// L643
      float v445 = twr3;	// L644
      float v446 = v444 * v445;	// L645
      float v447 = v443 + v446;	// L646
      float ti3;	// L647
      ti3 = v447;	// L648
      float v449 = ar3;	// L649
      float v450 = tr3;	// L650
      float v451 = v449 + v450;	// L651
      int v452 = idx0_3;	// L652
      int v453 = v452;	// L653
      buf_real[v453] = v451;	// L654
      float v454 = ai3;	// L655
      float v455 = ti3;	// L656
      float v456 = v454 + v455;	// L657
      int v457 = idx0_3;	// L658
      int v458 = v457;	// L659
      buf_imag[v458] = v456;	// L660
      float v459 = ar3;	// L661
      float v460 = tr3;	// L662
      float v461 = v459 - v460;	// L663
      int v462 = idx1_3;	// L664
      int v463 = v462;	// L665
      buf_real[v463] = v461;	// L666
      float v464 = ai3;	// L667
      float v465 = ti3;	// L668
      float v466 = v464 - v465;	// L669
      int v467 = idx1_3;	// L670
      int v468 = v467;	// L671
      buf_imag[v468] = v466;	// L672
    }
  }
  float tw4_real[8];	// L675
  float tw4_imag[8];	// L676
  l_S_twj4_9_twj4: for (int twj4 = 0; twj4 < 8; twj4++) {	// L677
    int v472 = twj4;	// L678
    float v473 = v472;	// L679
    float jf4;	// L680
    jf4 = v473;	// L681
    float v475 = TWO_PI;	// L682
    float v476 = -(v475);	// L683
    float v477 = jf4;	// L684
    float v478 = v476 * v477;	// L685
    float v479 = v478 / 16.000000;	// L688
    float angle4;	// L689
    angle4 = v479;	// L690
    float v481 = angle4;	// L691
    float v482 = v481 * v481;	// L693
    float x2_4;	// L694
    x2_4 = v482;	// L695
    float v484 = x2_4;	// L696
    float v485 = angle4;	// L697
    float v486 = v484 * v485;	// L698
    float x3_4;	// L699
    x3_4 = v486;	// L700
    float v488 = x2_4;	// L701
    float v489 = v488 * v488;	// L703
    float x4_4;	// L704
    x4_4 = v489;	// L705
    float v491 = x4_4;	// L706
    float v492 = angle4;	// L707
    float v493 = v491 * v492;	// L708
    float x5_4;	// L709
    x5_4 = v493;	// L710
    float v495 = x4_4;	// L711
    float v496 = x2_4;	// L712
    float v497 = v495 * v496;	// L713
    float x6_4;	// L714
    x6_4 = v497;	// L715
    float v499 = x6_4;	// L716
    float v500 = angle4;	// L717
    float v501 = v499 * v500;	// L718
    float x7_4;	// L719
    x7_4 = v501;	// L720
    float v503 = x4_4;	// L721
    float v504 = v503 * v503;	// L723
    float x8_4;	// L724
    x8_4 = v504;	// L725
    float v506 = x8_4;	// L726
    float v507 = angle4;	// L727
    float v508 = v506 * v507;	// L728
    float x9_4;	// L729
    x9_4 = v508;	// L730
    float v510 = x8_4;	// L731
    float v511 = x2_4;	// L732
    float v512 = v510 * v511;	// L733
    float x10_4;	// L734
    x10_4 = v512;	// L735
    float v514 = x10_4;	// L736
    float v515 = angle4;	// L737
    float v516 = v514 * v515;	// L738
    float x11_4;	// L739
    x11_4 = v516;	// L740
    float v518 = x8_4;	// L741
    float v519 = x4_4;	// L742
    float v520 = v518 * v519;	// L743
    float x12_4;	// L744
    x12_4 = v520;	// L745
    float v522 = x12_4;	// L746
    float v523 = angle4;	// L747
    float v524 = v522 * v523;	// L748
    float x13_4;	// L749
    x13_4 = v524;	// L750
    float v526 = x12_4;	// L751
    float v527 = x2_4;	// L752
    float v528 = v526 * v527;	// L753
    float x14_4;	// L754
    x14_4 = v528;	// L755
    float v530 = x14_4;	// L756
    float v531 = angle4;	// L757
    float v532 = v530 * v531;	// L758
    float x15_4;	// L759
    x15_4 = v532;	// L760
    float v534 = x8_4;	// L761
    float v535 = v534 * v534;	// L763
    float x16_4;	// L764
    x16_4 = v535;	// L765
    float v537 = x2_4;	// L766
    float v538 = v537 / 2.000000;	// L769
    float v539 = 1.000000 - v538;	// L772
    float v540 = x4_4;	// L773
    float v541 = v540 / 24.000000;	// L776
    float v542 = v539 + v541;	// L777
    float v543 = x6_4;	// L778
    float v544 = v543 / 720.000000;	// L781
    float v545 = v542 - v544;	// L782
    float v546 = x8_4;	// L783
    float v547 = v546 / 40320.000000;	// L786
    float v548 = v545 + v547;	// L787
    float v549 = x10_4;	// L788
    float v550 = v549 / 3628800.000000;	// L791
    float v551 = v548 - v550;	// L792
    float v552 = x12_4;	// L793
    float v553 = v552 / 479001600.000000;	// L796
    float v554 = v551 + v553;	// L797
    float v555 = x14_4;	// L798
    float v556 = v555 / 87178289152.000000;	// L801
    float v557 = v554 - v556;	// L802
    float v558 = x16_4;	// L803
    float v559 = v558 / 20922790576128.000000;	// L806
    float v560 = v557 + v559;	// L807
    float cos4;	// L808
    cos4 = v560;	// L809
    float v562 = angle4;	// L810
    float v563 = x3_4;	// L811
    float v564 = v563 / 6.000000;	// L814
    float v565 = v562 - v564;	// L815
    float v566 = x5_4;	// L816
    float v567 = v566 / 120.000000;	// L819
    float v568 = v565 + v567;	// L820
    float v569 = x7_4;	// L821
    float v570 = v569 / 5040.000000;	// L824
    float v571 = v568 - v570;	// L825
    float v572 = x9_4;	// L826
    float v573 = v572 / 362880.000000;	// L829
    float v574 = v571 + v573;	// L830
    float v575 = x11_4;	// L831
    float v576 = v575 / 39916800.000000;	// L834
    float v577 = v574 - v576;	// L835
    float v578 = x13_4;	// L836
    float v579 = v578 / 6227020800.000000;	// L839
    float v580 = v577 + v579;	// L840
    float v581 = x15_4;	// L841
    float v582 = v581 / 1307674411008.000000;	// L844
    float v583 = v580 - v582;	// L845
    float sin4;	// L846
    sin4 = v583;	// L847
    float v585 = cos4;	// L848
    tw4_real[twj4] = v585;	// L849
    float v586 = sin4;	// L850
    tw4_imag[twj4] = v586;	// L851
  }
  l_S_g4_10_g4: for (int g4 = 0; g4 < 64; g4++) {	// L853
    int v588 = g4;	// L854
    int v589 = v588 * 16;	// L858
    int v590 = v589;	// L859
    int base4;	// L860
    base4 = v590;	// L861
    l_S_j4_10_j4: for (int j4 = 0; j4 < 8; j4++) {	// L862
      int v593 = base4;	// L863
      int v594 = v593;	// L864
      int v595 = j4;	// L865
      int v596 = v594 + v595;	// L866
      int v597 = v596;	// L867
      int idx0_4;	// L868
      idx0_4 = v597;	// L869
      int v599 = idx0_4;	// L870
      int v600 = v599;	// L871
      int v601 = v600 + 8;	// L875
      int v602 = v601;	// L876
      int idx1_4;	// L877
      idx1_4 = v602;	// L878
      int v604 = idx0_4;	// L879
      int v605 = v604;	// L880
      float v606 = buf_real[v605];	// L881
      float ar4;	// L882
      ar4 = v606;	// L883
      int v608 = idx0_4;	// L884
      int v609 = v608;	// L885
      float v610 = buf_imag[v609];	// L886
      float ai4;	// L887
      ai4 = v610;	// L888
      int v612 = idx1_4;	// L889
      int v613 = v612;	// L890
      float v614 = buf_real[v613];	// L891
      float br4;	// L892
      br4 = v614;	// L893
      int v616 = idx1_4;	// L894
      int v617 = v616;	// L895
      float v618 = buf_imag[v617];	// L896
      float bi4;	// L897
      bi4 = v618;	// L898
      float v620 = tw4_real[j4];	// L899
      float twr4;	// L900
      twr4 = v620;	// L901
      float v622 = tw4_imag[j4];	// L902
      float twi4;	// L903
      twi4 = v622;	// L904
      float v624 = br4;	// L905
      float v625 = twr4;	// L906
      float v626 = v624 * v625;	// L907
      float v627 = bi4;	// L908
      float v628 = twi4;	// L909
      float v629 = v627 * v628;	// L910
      float v630 = v626 - v629;	// L911
      float tr4;	// L912
      tr4 = v630;	// L913
      float v632 = br4;	// L914
      float v633 = twi4;	// L915
      float v634 = v632 * v633;	// L916
      float v635 = bi4;	// L917
      float v636 = twr4;	// L918
      float v637 = v635 * v636;	// L919
      float v638 = v634 + v637;	// L920
      float ti4;	// L921
      ti4 = v638;	// L922
      float v640 = ar4;	// L923
      float v641 = tr4;	// L924
      float v642 = v640 + v641;	// L925
      int v643 = idx0_4;	// L926
      int v644 = v643;	// L927
      buf_real[v644] = v642;	// L928
      float v645 = ai4;	// L929
      float v646 = ti4;	// L930
      float v647 = v645 + v646;	// L931
      int v648 = idx0_4;	// L932
      int v649 = v648;	// L933
      buf_imag[v649] = v647;	// L934
      float v650 = ar4;	// L935
      float v651 = tr4;	// L936
      float v652 = v650 - v651;	// L937
      int v653 = idx1_4;	// L938
      int v654 = v653;	// L939
      buf_real[v654] = v652;	// L940
      float v655 = ai4;	// L941
      float v656 = ti4;	// L942
      float v657 = v655 - v656;	// L943
      int v658 = idx1_4;	// L944
      int v659 = v658;	// L945
      buf_imag[v659] = v657;	// L946
    }
  }
  float tw5_real[16];	// L949
  float tw5_imag[16];	// L950
  l_S_twj5_12_twj5: for (int twj5 = 0; twj5 < 16; twj5++) {	// L951
    int v663 = twj5;	// L952
    float v664 = v663;	// L953
    float jf5;	// L954
    jf5 = v664;	// L955
    float v666 = TWO_PI;	// L956
    float v667 = -(v666);	// L957
    float v668 = jf5;	// L958
    float v669 = v667 * v668;	// L959
    float v670 = v669 / 32.000000;	// L962
    float angle5;	// L963
    angle5 = v670;	// L964
    float v672 = angle5;	// L965
    float v673 = v672 * v672;	// L967
    float x2_5;	// L968
    x2_5 = v673;	// L969
    float v675 = x2_5;	// L970
    float v676 = angle5;	// L971
    float v677 = v675 * v676;	// L972
    float x3_5;	// L973
    x3_5 = v677;	// L974
    float v679 = x2_5;	// L975
    float v680 = v679 * v679;	// L977
    float x4_5;	// L978
    x4_5 = v680;	// L979
    float v682 = x4_5;	// L980
    float v683 = angle5;	// L981
    float v684 = v682 * v683;	// L982
    float x5_5;	// L983
    x5_5 = v684;	// L984
    float v686 = x4_5;	// L985
    float v687 = x2_5;	// L986
    float v688 = v686 * v687;	// L987
    float x6_5;	// L988
    x6_5 = v688;	// L989
    float v690 = x6_5;	// L990
    float v691 = angle5;	// L991
    float v692 = v690 * v691;	// L992
    float x7_5;	// L993
    x7_5 = v692;	// L994
    float v694 = x4_5;	// L995
    float v695 = v694 * v694;	// L997
    float x8_5;	// L998
    x8_5 = v695;	// L999
    float v697 = x8_5;	// L1000
    float v698 = angle5;	// L1001
    float v699 = v697 * v698;	// L1002
    float x9_5;	// L1003
    x9_5 = v699;	// L1004
    float v701 = x8_5;	// L1005
    float v702 = x2_5;	// L1006
    float v703 = v701 * v702;	// L1007
    float x10_5;	// L1008
    x10_5 = v703;	// L1009
    float v705 = x10_5;	// L1010
    float v706 = angle5;	// L1011
    float v707 = v705 * v706;	// L1012
    float x11_5;	// L1013
    x11_5 = v707;	// L1014
    float v709 = x8_5;	// L1015
    float v710 = x4_5;	// L1016
    float v711 = v709 * v710;	// L1017
    float x12_5;	// L1018
    x12_5 = v711;	// L1019
    float v713 = x12_5;	// L1020
    float v714 = angle5;	// L1021
    float v715 = v713 * v714;	// L1022
    float x13_5;	// L1023
    x13_5 = v715;	// L1024
    float v717 = x12_5;	// L1025
    float v718 = x2_5;	// L1026
    float v719 = v717 * v718;	// L1027
    float x14_5;	// L1028
    x14_5 = v719;	// L1029
    float v721 = x14_5;	// L1030
    float v722 = angle5;	// L1031
    float v723 = v721 * v722;	// L1032
    float x15_5;	// L1033
    x15_5 = v723;	// L1034
    float v725 = x8_5;	// L1035
    float v726 = v725 * v725;	// L1037
    float x16_5;	// L1038
    x16_5 = v726;	// L1039
    float v728 = x2_5;	// L1040
    float v729 = v728 / 2.000000;	// L1043
    float v730 = 1.000000 - v729;	// L1046
    float v731 = x4_5;	// L1047
    float v732 = v731 / 24.000000;	// L1050
    float v733 = v730 + v732;	// L1051
    float v734 = x6_5;	// L1052
    float v735 = v734 / 720.000000;	// L1055
    float v736 = v733 - v735;	// L1056
    float v737 = x8_5;	// L1057
    float v738 = v737 / 40320.000000;	// L1060
    float v739 = v736 + v738;	// L1061
    float v740 = x10_5;	// L1062
    float v741 = v740 / 3628800.000000;	// L1065
    float v742 = v739 - v741;	// L1066
    float v743 = x12_5;	// L1067
    float v744 = v743 / 479001600.000000;	// L1070
    float v745 = v742 + v744;	// L1071
    float v746 = x14_5;	// L1072
    float v747 = v746 / 87178289152.000000;	// L1075
    float v748 = v745 - v747;	// L1076
    float v749 = x16_5;	// L1077
    float v750 = v749 / 20922790576128.000000;	// L1080
    float v751 = v748 + v750;	// L1081
    float cos5;	// L1082
    cos5 = v751;	// L1083
    float v753 = angle5;	// L1084
    float v754 = x3_5;	// L1085
    float v755 = v754 / 6.000000;	// L1088
    float v756 = v753 - v755;	// L1089
    float v757 = x5_5;	// L1090
    float v758 = v757 / 120.000000;	// L1093
    float v759 = v756 + v758;	// L1094
    float v760 = x7_5;	// L1095
    float v761 = v760 / 5040.000000;	// L1098
    float v762 = v759 - v761;	// L1099
    float v763 = x9_5;	// L1100
    float v764 = v763 / 362880.000000;	// L1103
    float v765 = v762 + v764;	// L1104
    float v766 = x11_5;	// L1105
    float v767 = v766 / 39916800.000000;	// L1108
    float v768 = v765 - v767;	// L1109
    float v769 = x13_5;	// L1110
    float v770 = v769 / 6227020800.000000;	// L1113
    float v771 = v768 + v770;	// L1114
    float v772 = x15_5;	// L1115
    float v773 = v772 / 1307674411008.000000;	// L1118
    float v774 = v771 - v773;	// L1119
    float sin5;	// L1120
    sin5 = v774;	// L1121
    float v776 = cos5;	// L1122
    tw5_real[twj5] = v776;	// L1123
    float v777 = sin5;	// L1124
    tw5_imag[twj5] = v777;	// L1125
  }
  l_S_g5_13_g5: for (int g5 = 0; g5 < 32; g5++) {	// L1127
    int v779 = g5;	// L1128
    int v780 = v779 * 32;	// L1132
    int v781 = v780;	// L1133
    int base5;	// L1134
    base5 = v781;	// L1135
    l_S_j5_13_j5: for (int j5 = 0; j5 < 16; j5++) {	// L1136
      int v784 = base5;	// L1137
      int v785 = v784;	// L1138
      int v786 = j5;	// L1139
      int v787 = v785 + v786;	// L1140
      int v788 = v787;	// L1141
      int idx0_5;	// L1142
      idx0_5 = v788;	// L1143
      int v790 = idx0_5;	// L1144
      int v791 = v790;	// L1145
      int v792 = v791 + 16;	// L1149
      int v793 = v792;	// L1150
      int idx1_5;	// L1151
      idx1_5 = v793;	// L1152
      int v795 = idx0_5;	// L1153
      int v796 = v795;	// L1154
      float v797 = buf_real[v796];	// L1155
      float ar5;	// L1156
      ar5 = v797;	// L1157
      int v799 = idx0_5;	// L1158
      int v800 = v799;	// L1159
      float v801 = buf_imag[v800];	// L1160
      float ai5;	// L1161
      ai5 = v801;	// L1162
      int v803 = idx1_5;	// L1163
      int v804 = v803;	// L1164
      float v805 = buf_real[v804];	// L1165
      float br5;	// L1166
      br5 = v805;	// L1167
      int v807 = idx1_5;	// L1168
      int v808 = v807;	// L1169
      float v809 = buf_imag[v808];	// L1170
      float bi5;	// L1171
      bi5 = v809;	// L1172
      float v811 = tw5_real[j5];	// L1173
      float twr5;	// L1174
      twr5 = v811;	// L1175
      float v813 = tw5_imag[j5];	// L1176
      float twi5;	// L1177
      twi5 = v813;	// L1178
      float v815 = br5;	// L1179
      float v816 = twr5;	// L1180
      float v817 = v815 * v816;	// L1181
      float v818 = bi5;	// L1182
      float v819 = twi5;	// L1183
      float v820 = v818 * v819;	// L1184
      float v821 = v817 - v820;	// L1185
      float tr5;	// L1186
      tr5 = v821;	// L1187
      float v823 = br5;	// L1188
      float v824 = twi5;	// L1189
      float v825 = v823 * v824;	// L1190
      float v826 = bi5;	// L1191
      float v827 = twr5;	// L1192
      float v828 = v826 * v827;	// L1193
      float v829 = v825 + v828;	// L1194
      float ti5;	// L1195
      ti5 = v829;	// L1196
      float v831 = ar5;	// L1197
      float v832 = tr5;	// L1198
      float v833 = v831 + v832;	// L1199
      int v834 = idx0_5;	// L1200
      int v835 = v834;	// L1201
      buf_real[v835] = v833;	// L1202
      float v836 = ai5;	// L1203
      float v837 = ti5;	// L1204
      float v838 = v836 + v837;	// L1205
      int v839 = idx0_5;	// L1206
      int v840 = v839;	// L1207
      buf_imag[v840] = v838;	// L1208
      float v841 = ar5;	// L1209
      float v842 = tr5;	// L1210
      float v843 = v841 - v842;	// L1211
      int v844 = idx1_5;	// L1212
      int v845 = v844;	// L1213
      buf_real[v845] = v843;	// L1214
      float v846 = ai5;	// L1215
      float v847 = ti5;	// L1216
      float v848 = v846 - v847;	// L1217
      int v849 = idx1_5;	// L1218
      int v850 = v849;	// L1219
      buf_imag[v850] = v848;	// L1220
    }
  }
  float tw6_real[32];	// L1223
  float tw6_imag[32];	// L1224
  l_S_twj6_15_twj6: for (int twj6 = 0; twj6 < 32; twj6++) {	// L1225
    int v854 = twj6;	// L1226
    float v855 = v854;	// L1227
    float jf6;	// L1228
    jf6 = v855;	// L1229
    float v857 = TWO_PI;	// L1230
    float v858 = -(v857);	// L1231
    float v859 = jf6;	// L1232
    float v860 = v858 * v859;	// L1233
    float v861 = v860 / 64.000000;	// L1236
    float angle6;	// L1237
    angle6 = v861;	// L1238
    float v863 = angle6;	// L1239
    float v864 = v863 * v863;	// L1241
    float x2_6;	// L1242
    x2_6 = v864;	// L1243
    float v866 = x2_6;	// L1244
    float v867 = angle6;	// L1245
    float v868 = v866 * v867;	// L1246
    float x3_6;	// L1247
    x3_6 = v868;	// L1248
    float v870 = x2_6;	// L1249
    float v871 = v870 * v870;	// L1251
    float x4_6;	// L1252
    x4_6 = v871;	// L1253
    float v873 = x4_6;	// L1254
    float v874 = angle6;	// L1255
    float v875 = v873 * v874;	// L1256
    float x5_6;	// L1257
    x5_6 = v875;	// L1258
    float v877 = x4_6;	// L1259
    float v878 = x2_6;	// L1260
    float v879 = v877 * v878;	// L1261
    float x6_6;	// L1262
    x6_6 = v879;	// L1263
    float v881 = x6_6;	// L1264
    float v882 = angle6;	// L1265
    float v883 = v881 * v882;	// L1266
    float x7_6;	// L1267
    x7_6 = v883;	// L1268
    float v885 = x4_6;	// L1269
    float v886 = v885 * v885;	// L1271
    float x8_6;	// L1272
    x8_6 = v886;	// L1273
    float v888 = x8_6;	// L1274
    float v889 = angle6;	// L1275
    float v890 = v888 * v889;	// L1276
    float x9_6;	// L1277
    x9_6 = v890;	// L1278
    float v892 = x8_6;	// L1279
    float v893 = x2_6;	// L1280
    float v894 = v892 * v893;	// L1281
    float x10_6;	// L1282
    x10_6 = v894;	// L1283
    float v896 = x10_6;	// L1284
    float v897 = angle6;	// L1285
    float v898 = v896 * v897;	// L1286
    float x11_6;	// L1287
    x11_6 = v898;	// L1288
    float v900 = x8_6;	// L1289
    float v901 = x4_6;	// L1290
    float v902 = v900 * v901;	// L1291
    float x12_6;	// L1292
    x12_6 = v902;	// L1293
    float v904 = x12_6;	// L1294
    float v905 = angle6;	// L1295
    float v906 = v904 * v905;	// L1296
    float x13_6;	// L1297
    x13_6 = v906;	// L1298
    float v908 = x12_6;	// L1299
    float v909 = x2_6;	// L1300
    float v910 = v908 * v909;	// L1301
    float x14_6;	// L1302
    x14_6 = v910;	// L1303
    float v912 = x14_6;	// L1304
    float v913 = angle6;	// L1305
    float v914 = v912 * v913;	// L1306
    float x15_6;	// L1307
    x15_6 = v914;	// L1308
    float v916 = x8_6;	// L1309
    float v917 = v916 * v916;	// L1311
    float x16_6;	// L1312
    x16_6 = v917;	// L1313
    float v919 = x2_6;	// L1314
    float v920 = v919 / 2.000000;	// L1317
    float v921 = 1.000000 - v920;	// L1320
    float v922 = x4_6;	// L1321
    float v923 = v922 / 24.000000;	// L1324
    float v924 = v921 + v923;	// L1325
    float v925 = x6_6;	// L1326
    float v926 = v925 / 720.000000;	// L1329
    float v927 = v924 - v926;	// L1330
    float v928 = x8_6;	// L1331
    float v929 = v928 / 40320.000000;	// L1334
    float v930 = v927 + v929;	// L1335
    float v931 = x10_6;	// L1336
    float v932 = v931 / 3628800.000000;	// L1339
    float v933 = v930 - v932;	// L1340
    float v934 = x12_6;	// L1341
    float v935 = v934 / 479001600.000000;	// L1344
    float v936 = v933 + v935;	// L1345
    float v937 = x14_6;	// L1346
    float v938 = v937 / 87178289152.000000;	// L1349
    float v939 = v936 - v938;	// L1350
    float v940 = x16_6;	// L1351
    float v941 = v940 / 20922790576128.000000;	// L1354
    float v942 = v939 + v941;	// L1355
    float cos6;	// L1356
    cos6 = v942;	// L1357
    float v944 = angle6;	// L1358
    float v945 = x3_6;	// L1359
    float v946 = v945 / 6.000000;	// L1362
    float v947 = v944 - v946;	// L1363
    float v948 = x5_6;	// L1364
    float v949 = v948 / 120.000000;	// L1367
    float v950 = v947 + v949;	// L1368
    float v951 = x7_6;	// L1369
    float v952 = v951 / 5040.000000;	// L1372
    float v953 = v950 - v952;	// L1373
    float v954 = x9_6;	// L1374
    float v955 = v954 / 362880.000000;	// L1377
    float v956 = v953 + v955;	// L1378
    float v957 = x11_6;	// L1379
    float v958 = v957 / 39916800.000000;	// L1382
    float v959 = v956 - v958;	// L1383
    float v960 = x13_6;	// L1384
    float v961 = v960 / 6227020800.000000;	// L1387
    float v962 = v959 + v961;	// L1388
    float v963 = x15_6;	// L1389
    float v964 = v963 / 1307674411008.000000;	// L1392
    float v965 = v962 - v964;	// L1393
    float sin6;	// L1394
    sin6 = v965;	// L1395
    float v967 = cos6;	// L1396
    tw6_real[twj6] = v967;	// L1397
    float v968 = sin6;	// L1398
    tw6_imag[twj6] = v968;	// L1399
  }
  l_S_g6_16_g6: for (int g6 = 0; g6 < 16; g6++) {	// L1401
    int v970 = g6;	// L1402
    int v971 = v970 * 64;	// L1406
    int v972 = v971;	// L1407
    int base6;	// L1408
    base6 = v972;	// L1409
    l_S_j6_16_j6: for (int j6 = 0; j6 < 32; j6++) {	// L1410
      int v975 = base6;	// L1411
      int v976 = v975;	// L1412
      int v977 = j6;	// L1413
      int v978 = v976 + v977;	// L1414
      int v979 = v978;	// L1415
      int idx0_6;	// L1416
      idx0_6 = v979;	// L1417
      int v981 = idx0_6;	// L1418
      int v982 = v981;	// L1419
      int v983 = v982 + 32;	// L1423
      int v984 = v983;	// L1424
      int idx1_6;	// L1425
      idx1_6 = v984;	// L1426
      int v986 = idx0_6;	// L1427
      int v987 = v986;	// L1428
      float v988 = buf_real[v987];	// L1429
      float ar6;	// L1430
      ar6 = v988;	// L1431
      int v990 = idx0_6;	// L1432
      int v991 = v990;	// L1433
      float v992 = buf_imag[v991];	// L1434
      float ai6;	// L1435
      ai6 = v992;	// L1436
      int v994 = idx1_6;	// L1437
      int v995 = v994;	// L1438
      float v996 = buf_real[v995];	// L1439
      float br6;	// L1440
      br6 = v996;	// L1441
      int v998 = idx1_6;	// L1442
      int v999 = v998;	// L1443
      float v1000 = buf_imag[v999];	// L1444
      float bi6;	// L1445
      bi6 = v1000;	// L1446
      float v1002 = tw6_real[j6];	// L1447
      float twr6;	// L1448
      twr6 = v1002;	// L1449
      float v1004 = tw6_imag[j6];	// L1450
      float twi6;	// L1451
      twi6 = v1004;	// L1452
      float v1006 = br6;	// L1453
      float v1007 = twr6;	// L1454
      float v1008 = v1006 * v1007;	// L1455
      float v1009 = bi6;	// L1456
      float v1010 = twi6;	// L1457
      float v1011 = v1009 * v1010;	// L1458
      float v1012 = v1008 - v1011;	// L1459
      float tr6;	// L1460
      tr6 = v1012;	// L1461
      float v1014 = br6;	// L1462
      float v1015 = twi6;	// L1463
      float v1016 = v1014 * v1015;	// L1464
      float v1017 = bi6;	// L1465
      float v1018 = twr6;	// L1466
      float v1019 = v1017 * v1018;	// L1467
      float v1020 = v1016 + v1019;	// L1468
      float ti6;	// L1469
      ti6 = v1020;	// L1470
      float v1022 = ar6;	// L1471
      float v1023 = tr6;	// L1472
      float v1024 = v1022 + v1023;	// L1473
      int v1025 = idx0_6;	// L1474
      int v1026 = v1025;	// L1475
      buf_real[v1026] = v1024;	// L1476
      float v1027 = ai6;	// L1477
      float v1028 = ti6;	// L1478
      float v1029 = v1027 + v1028;	// L1479
      int v1030 = idx0_6;	// L1480
      int v1031 = v1030;	// L1481
      buf_imag[v1031] = v1029;	// L1482
      float v1032 = ar6;	// L1483
      float v1033 = tr6;	// L1484
      float v1034 = v1032 - v1033;	// L1485
      int v1035 = idx1_6;	// L1486
      int v1036 = v1035;	// L1487
      buf_real[v1036] = v1034;	// L1488
      float v1037 = ai6;	// L1489
      float v1038 = ti6;	// L1490
      float v1039 = v1037 - v1038;	// L1491
      int v1040 = idx1_6;	// L1492
      int v1041 = v1040;	// L1493
      buf_imag[v1041] = v1039;	// L1494
    }
  }
  float tw7_real[64];	// L1497
  float tw7_imag[64];	// L1498
  l_S_twj7_18_twj7: for (int twj7 = 0; twj7 < 64; twj7++) {	// L1499
    int v1045 = twj7;	// L1500
    float v1046 = v1045;	// L1501
    float jf7;	// L1502
    jf7 = v1046;	// L1503
    float v1048 = TWO_PI;	// L1504
    float v1049 = -(v1048);	// L1505
    float v1050 = jf7;	// L1506
    float v1051 = v1049 * v1050;	// L1507
    float v1052 = v1051 / 128.000000;	// L1510
    float angle7;	// L1511
    angle7 = v1052;	// L1512
    float v1054 = angle7;	// L1513
    float v1055 = v1054 * v1054;	// L1515
    float x2_7;	// L1516
    x2_7 = v1055;	// L1517
    float v1057 = x2_7;	// L1518
    float v1058 = angle7;	// L1519
    float v1059 = v1057 * v1058;	// L1520
    float x3_7;	// L1521
    x3_7 = v1059;	// L1522
    float v1061 = x2_7;	// L1523
    float v1062 = v1061 * v1061;	// L1525
    float x4_7;	// L1526
    x4_7 = v1062;	// L1527
    float v1064 = x4_7;	// L1528
    float v1065 = angle7;	// L1529
    float v1066 = v1064 * v1065;	// L1530
    float x5_7;	// L1531
    x5_7 = v1066;	// L1532
    float v1068 = x4_7;	// L1533
    float v1069 = x2_7;	// L1534
    float v1070 = v1068 * v1069;	// L1535
    float x6_7;	// L1536
    x6_7 = v1070;	// L1537
    float v1072 = x6_7;	// L1538
    float v1073 = angle7;	// L1539
    float v1074 = v1072 * v1073;	// L1540
    float x7_7;	// L1541
    x7_7 = v1074;	// L1542
    float v1076 = x4_7;	// L1543
    float v1077 = v1076 * v1076;	// L1545
    float x8_7;	// L1546
    x8_7 = v1077;	// L1547
    float v1079 = x8_7;	// L1548
    float v1080 = angle7;	// L1549
    float v1081 = v1079 * v1080;	// L1550
    float x9_7;	// L1551
    x9_7 = v1081;	// L1552
    float v1083 = x8_7;	// L1553
    float v1084 = x2_7;	// L1554
    float v1085 = v1083 * v1084;	// L1555
    float x10_7;	// L1556
    x10_7 = v1085;	// L1557
    float v1087 = x10_7;	// L1558
    float v1088 = angle7;	// L1559
    float v1089 = v1087 * v1088;	// L1560
    float x11_7;	// L1561
    x11_7 = v1089;	// L1562
    float v1091 = x8_7;	// L1563
    float v1092 = x4_7;	// L1564
    float v1093 = v1091 * v1092;	// L1565
    float x12_7;	// L1566
    x12_7 = v1093;	// L1567
    float v1095 = x12_7;	// L1568
    float v1096 = angle7;	// L1569
    float v1097 = v1095 * v1096;	// L1570
    float x13_7;	// L1571
    x13_7 = v1097;	// L1572
    float v1099 = x12_7;	// L1573
    float v1100 = x2_7;	// L1574
    float v1101 = v1099 * v1100;	// L1575
    float x14_7;	// L1576
    x14_7 = v1101;	// L1577
    float v1103 = x14_7;	// L1578
    float v1104 = angle7;	// L1579
    float v1105 = v1103 * v1104;	// L1580
    float x15_7;	// L1581
    x15_7 = v1105;	// L1582
    float v1107 = x8_7;	// L1583
    float v1108 = v1107 * v1107;	// L1585
    float x16_7;	// L1586
    x16_7 = v1108;	// L1587
    float v1110 = x2_7;	// L1588
    float v1111 = v1110 / 2.000000;	// L1591
    float v1112 = 1.000000 - v1111;	// L1594
    float v1113 = x4_7;	// L1595
    float v1114 = v1113 / 24.000000;	// L1598
    float v1115 = v1112 + v1114;	// L1599
    float v1116 = x6_7;	// L1600
    float v1117 = v1116 / 720.000000;	// L1603
    float v1118 = v1115 - v1117;	// L1604
    float v1119 = x8_7;	// L1605
    float v1120 = v1119 / 40320.000000;	// L1608
    float v1121 = v1118 + v1120;	// L1609
    float v1122 = x10_7;	// L1610
    float v1123 = v1122 / 3628800.000000;	// L1613
    float v1124 = v1121 - v1123;	// L1614
    float v1125 = x12_7;	// L1615
    float v1126 = v1125 / 479001600.000000;	// L1618
    float v1127 = v1124 + v1126;	// L1619
    float v1128 = x14_7;	// L1620
    float v1129 = v1128 / 87178289152.000000;	// L1623
    float v1130 = v1127 - v1129;	// L1624
    float v1131 = x16_7;	// L1625
    float v1132 = v1131 / 20922790576128.000000;	// L1628
    float v1133 = v1130 + v1132;	// L1629
    float cos7;	// L1630
    cos7 = v1133;	// L1631
    float v1135 = angle7;	// L1632
    float v1136 = x3_7;	// L1633
    float v1137 = v1136 / 6.000000;	// L1636
    float v1138 = v1135 - v1137;	// L1637
    float v1139 = x5_7;	// L1638
    float v1140 = v1139 / 120.000000;	// L1641
    float v1141 = v1138 + v1140;	// L1642
    float v1142 = x7_7;	// L1643
    float v1143 = v1142 / 5040.000000;	// L1646
    float v1144 = v1141 - v1143;	// L1647
    float v1145 = x9_7;	// L1648
    float v1146 = v1145 / 362880.000000;	// L1651
    float v1147 = v1144 + v1146;	// L1652
    float v1148 = x11_7;	// L1653
    float v1149 = v1148 / 39916800.000000;	// L1656
    float v1150 = v1147 - v1149;	// L1657
    float v1151 = x13_7;	// L1658
    float v1152 = v1151 / 6227020800.000000;	// L1661
    float v1153 = v1150 + v1152;	// L1662
    float v1154 = x15_7;	// L1663
    float v1155 = v1154 / 1307674411008.000000;	// L1666
    float v1156 = v1153 - v1155;	// L1667
    float sin7;	// L1668
    sin7 = v1156;	// L1669
    float v1158 = cos7;	// L1670
    tw7_real[twj7] = v1158;	// L1671
    float v1159 = sin7;	// L1672
    tw7_imag[twj7] = v1159;	// L1673
  }
  l_S_g7_19_g7: for (int g7 = 0; g7 < 8; g7++) {	// L1675
    int v1161 = g7;	// L1676
    int v1162 = v1161 * 128;	// L1680
    int v1163 = v1162;	// L1681
    int base7;	// L1682
    base7 = v1163;	// L1683
    l_S_j7_19_j7: for (int j7 = 0; j7 < 64; j7++) {	// L1684
      int v1166 = base7;	// L1685
      int v1167 = v1166;	// L1686
      int v1168 = j7;	// L1687
      int v1169 = v1167 + v1168;	// L1688
      int v1170 = v1169;	// L1689
      int idx0_7;	// L1690
      idx0_7 = v1170;	// L1691
      int v1172 = idx0_7;	// L1692
      int v1173 = v1172;	// L1693
      int v1174 = v1173 + 64;	// L1697
      int v1175 = v1174;	// L1698
      int idx1_7;	// L1699
      idx1_7 = v1175;	// L1700
      int v1177 = idx0_7;	// L1701
      int v1178 = v1177;	// L1702
      float v1179 = buf_real[v1178];	// L1703
      float ar7;	// L1704
      ar7 = v1179;	// L1705
      int v1181 = idx0_7;	// L1706
      int v1182 = v1181;	// L1707
      float v1183 = buf_imag[v1182];	// L1708
      float ai7;	// L1709
      ai7 = v1183;	// L1710
      int v1185 = idx1_7;	// L1711
      int v1186 = v1185;	// L1712
      float v1187 = buf_real[v1186];	// L1713
      float br7;	// L1714
      br7 = v1187;	// L1715
      int v1189 = idx1_7;	// L1716
      int v1190 = v1189;	// L1717
      float v1191 = buf_imag[v1190];	// L1718
      float bi7;	// L1719
      bi7 = v1191;	// L1720
      float v1193 = tw7_real[j7];	// L1721
      float twr7;	// L1722
      twr7 = v1193;	// L1723
      float v1195 = tw7_imag[j7];	// L1724
      float twi7;	// L1725
      twi7 = v1195;	// L1726
      float v1197 = br7;	// L1727
      float v1198 = twr7;	// L1728
      float v1199 = v1197 * v1198;	// L1729
      float v1200 = bi7;	// L1730
      float v1201 = twi7;	// L1731
      float v1202 = v1200 * v1201;	// L1732
      float v1203 = v1199 - v1202;	// L1733
      float tr7;	// L1734
      tr7 = v1203;	// L1735
      float v1205 = br7;	// L1736
      float v1206 = twi7;	// L1737
      float v1207 = v1205 * v1206;	// L1738
      float v1208 = bi7;	// L1739
      float v1209 = twr7;	// L1740
      float v1210 = v1208 * v1209;	// L1741
      float v1211 = v1207 + v1210;	// L1742
      float ti7;	// L1743
      ti7 = v1211;	// L1744
      float v1213 = ar7;	// L1745
      float v1214 = tr7;	// L1746
      float v1215 = v1213 + v1214;	// L1747
      int v1216 = idx0_7;	// L1748
      int v1217 = v1216;	// L1749
      buf_real[v1217] = v1215;	// L1750
      float v1218 = ai7;	// L1751
      float v1219 = ti7;	// L1752
      float v1220 = v1218 + v1219;	// L1753
      int v1221 = idx0_7;	// L1754
      int v1222 = v1221;	// L1755
      buf_imag[v1222] = v1220;	// L1756
      float v1223 = ar7;	// L1757
      float v1224 = tr7;	// L1758
      float v1225 = v1223 - v1224;	// L1759
      int v1226 = idx1_7;	// L1760
      int v1227 = v1226;	// L1761
      buf_real[v1227] = v1225;	// L1762
      float v1228 = ai7;	// L1763
      float v1229 = ti7;	// L1764
      float v1230 = v1228 - v1229;	// L1765
      int v1231 = idx1_7;	// L1766
      int v1232 = v1231;	// L1767
      buf_imag[v1232] = v1230;	// L1768
    }
  }
  float tw8_real[128];	// L1771
  float tw8_imag[128];	// L1772
  l_S_twj8_21_twj8: for (int twj8 = 0; twj8 < 128; twj8++) {	// L1773
    int v1236 = twj8;	// L1774
    float v1237 = v1236;	// L1775
    float jf8;	// L1776
    jf8 = v1237;	// L1777
    float v1239 = TWO_PI;	// L1778
    float v1240 = -(v1239);	// L1779
    float v1241 = jf8;	// L1780
    float v1242 = v1240 * v1241;	// L1781
    float v1243 = v1242 / 256.000000;	// L1784
    float angle8;	// L1785
    angle8 = v1243;	// L1786
    float v1245 = angle8;	// L1787
    float v1246 = v1245 * v1245;	// L1789
    float x2_8;	// L1790
    x2_8 = v1246;	// L1791
    float v1248 = x2_8;	// L1792
    float v1249 = angle8;	// L1793
    float v1250 = v1248 * v1249;	// L1794
    float x3_8;	// L1795
    x3_8 = v1250;	// L1796
    float v1252 = x2_8;	// L1797
    float v1253 = v1252 * v1252;	// L1799
    float x4_8;	// L1800
    x4_8 = v1253;	// L1801
    float v1255 = x4_8;	// L1802
    float v1256 = angle8;	// L1803
    float v1257 = v1255 * v1256;	// L1804
    float x5_8;	// L1805
    x5_8 = v1257;	// L1806
    float v1259 = x4_8;	// L1807
    float v1260 = x2_8;	// L1808
    float v1261 = v1259 * v1260;	// L1809
    float x6_8;	// L1810
    x6_8 = v1261;	// L1811
    float v1263 = x6_8;	// L1812
    float v1264 = angle8;	// L1813
    float v1265 = v1263 * v1264;	// L1814
    float x7_8;	// L1815
    x7_8 = v1265;	// L1816
    float v1267 = x4_8;	// L1817
    float v1268 = v1267 * v1267;	// L1819
    float x8_8;	// L1820
    x8_8 = v1268;	// L1821
    float v1270 = x8_8;	// L1822
    float v1271 = angle8;	// L1823
    float v1272 = v1270 * v1271;	// L1824
    float x9_8;	// L1825
    x9_8 = v1272;	// L1826
    float v1274 = x8_8;	// L1827
    float v1275 = x2_8;	// L1828
    float v1276 = v1274 * v1275;	// L1829
    float x10_8;	// L1830
    x10_8 = v1276;	// L1831
    float v1278 = x10_8;	// L1832
    float v1279 = angle8;	// L1833
    float v1280 = v1278 * v1279;	// L1834
    float x11_8;	// L1835
    x11_8 = v1280;	// L1836
    float v1282 = x8_8;	// L1837
    float v1283 = x4_8;	// L1838
    float v1284 = v1282 * v1283;	// L1839
    float x12_8;	// L1840
    x12_8 = v1284;	// L1841
    float v1286 = x12_8;	// L1842
    float v1287 = angle8;	// L1843
    float v1288 = v1286 * v1287;	// L1844
    float x13_8;	// L1845
    x13_8 = v1288;	// L1846
    float v1290 = x12_8;	// L1847
    float v1291 = x2_8;	// L1848
    float v1292 = v1290 * v1291;	// L1849
    float x14_8;	// L1850
    x14_8 = v1292;	// L1851
    float v1294 = x14_8;	// L1852
    float v1295 = angle8;	// L1853
    float v1296 = v1294 * v1295;	// L1854
    float x15_8;	// L1855
    x15_8 = v1296;	// L1856
    float v1298 = x8_8;	// L1857
    float v1299 = v1298 * v1298;	// L1859
    float x16_8;	// L1860
    x16_8 = v1299;	// L1861
    float v1301 = x2_8;	// L1862
    float v1302 = v1301 / 2.000000;	// L1865
    float v1303 = 1.000000 - v1302;	// L1868
    float v1304 = x4_8;	// L1869
    float v1305 = v1304 / 24.000000;	// L1872
    float v1306 = v1303 + v1305;	// L1873
    float v1307 = x6_8;	// L1874
    float v1308 = v1307 / 720.000000;	// L1877
    float v1309 = v1306 - v1308;	// L1878
    float v1310 = x8_8;	// L1879
    float v1311 = v1310 / 40320.000000;	// L1882
    float v1312 = v1309 + v1311;	// L1883
    float v1313 = x10_8;	// L1884
    float v1314 = v1313 / 3628800.000000;	// L1887
    float v1315 = v1312 - v1314;	// L1888
    float v1316 = x12_8;	// L1889
    float v1317 = v1316 / 479001600.000000;	// L1892
    float v1318 = v1315 + v1317;	// L1893
    float v1319 = x14_8;	// L1894
    float v1320 = v1319 / 87178289152.000000;	// L1897
    float v1321 = v1318 - v1320;	// L1898
    float v1322 = x16_8;	// L1899
    float v1323 = v1322 / 20922790576128.000000;	// L1902
    float v1324 = v1321 + v1323;	// L1903
    float cos8;	// L1904
    cos8 = v1324;	// L1905
    float v1326 = angle8;	// L1906
    float v1327 = x3_8;	// L1907
    float v1328 = v1327 / 6.000000;	// L1910
    float v1329 = v1326 - v1328;	// L1911
    float v1330 = x5_8;	// L1912
    float v1331 = v1330 / 120.000000;	// L1915
    float v1332 = v1329 + v1331;	// L1916
    float v1333 = x7_8;	// L1917
    float v1334 = v1333 / 5040.000000;	// L1920
    float v1335 = v1332 - v1334;	// L1921
    float v1336 = x9_8;	// L1922
    float v1337 = v1336 / 362880.000000;	// L1925
    float v1338 = v1335 + v1337;	// L1926
    float v1339 = x11_8;	// L1927
    float v1340 = v1339 / 39916800.000000;	// L1930
    float v1341 = v1338 - v1340;	// L1931
    float v1342 = x13_8;	// L1932
    float v1343 = v1342 / 6227020800.000000;	// L1935
    float v1344 = v1341 + v1343;	// L1936
    float v1345 = x15_8;	// L1937
    float v1346 = v1345 / 1307674411008.000000;	// L1940
    float v1347 = v1344 - v1346;	// L1941
    float sin8;	// L1942
    sin8 = v1347;	// L1943
    float v1349 = cos8;	// L1944
    tw8_real[twj8] = v1349;	// L1945
    float v1350 = sin8;	// L1946
    tw8_imag[twj8] = v1350;	// L1947
  }
  l_S_g8_22_g8: for (int g8 = 0; g8 < 4; g8++) {	// L1949
    int v1352 = g8;	// L1950
    int v1353 = v1352 * 256;	// L1954
    int v1354 = v1353;	// L1955
    int base8;	// L1956
    base8 = v1354;	// L1957
    l_S_j8_22_j8: for (int j8 = 0; j8 < 128; j8++) {	// L1958
      int v1357 = base8;	// L1959
      int v1358 = v1357;	// L1960
      int v1359 = j8;	// L1961
      int v1360 = v1358 + v1359;	// L1962
      int v1361 = v1360;	// L1963
      int idx0_8;	// L1964
      idx0_8 = v1361;	// L1965
      int v1363 = idx0_8;	// L1966
      int v1364 = v1363;	// L1967
      int v1365 = v1364 + 128;	// L1971
      int v1366 = v1365;	// L1972
      int idx1_8;	// L1973
      idx1_8 = v1366;	// L1974
      int v1368 = idx0_8;	// L1975
      int v1369 = v1368;	// L1976
      float v1370 = buf_real[v1369];	// L1977
      float ar8;	// L1978
      ar8 = v1370;	// L1979
      int v1372 = idx0_8;	// L1980
      int v1373 = v1372;	// L1981
      float v1374 = buf_imag[v1373];	// L1982
      float ai8;	// L1983
      ai8 = v1374;	// L1984
      int v1376 = idx1_8;	// L1985
      int v1377 = v1376;	// L1986
      float v1378 = buf_real[v1377];	// L1987
      float br8;	// L1988
      br8 = v1378;	// L1989
      int v1380 = idx1_8;	// L1990
      int v1381 = v1380;	// L1991
      float v1382 = buf_imag[v1381];	// L1992
      float bi8;	// L1993
      bi8 = v1382;	// L1994
      float v1384 = tw8_real[j8];	// L1995
      float twr8;	// L1996
      twr8 = v1384;	// L1997
      float v1386 = tw8_imag[j8];	// L1998
      float twi8;	// L1999
      twi8 = v1386;	// L2000
      float v1388 = br8;	// L2001
      float v1389 = twr8;	// L2002
      float v1390 = v1388 * v1389;	// L2003
      float v1391 = bi8;	// L2004
      float v1392 = twi8;	// L2005
      float v1393 = v1391 * v1392;	// L2006
      float v1394 = v1390 - v1393;	// L2007
      float tr8;	// L2008
      tr8 = v1394;	// L2009
      float v1396 = br8;	// L2010
      float v1397 = twi8;	// L2011
      float v1398 = v1396 * v1397;	// L2012
      float v1399 = bi8;	// L2013
      float v1400 = twr8;	// L2014
      float v1401 = v1399 * v1400;	// L2015
      float v1402 = v1398 + v1401;	// L2016
      float ti8;	// L2017
      ti8 = v1402;	// L2018
      float v1404 = ar8;	// L2019
      float v1405 = tr8;	// L2020
      float v1406 = v1404 + v1405;	// L2021
      int v1407 = idx0_8;	// L2022
      int v1408 = v1407;	// L2023
      buf_real[v1408] = v1406;	// L2024
      float v1409 = ai8;	// L2025
      float v1410 = ti8;	// L2026
      float v1411 = v1409 + v1410;	// L2027
      int v1412 = idx0_8;	// L2028
      int v1413 = v1412;	// L2029
      buf_imag[v1413] = v1411;	// L2030
      float v1414 = ar8;	// L2031
      float v1415 = tr8;	// L2032
      float v1416 = v1414 - v1415;	// L2033
      int v1417 = idx1_8;	// L2034
      int v1418 = v1417;	// L2035
      buf_real[v1418] = v1416;	// L2036
      float v1419 = ai8;	// L2037
      float v1420 = ti8;	// L2038
      float v1421 = v1419 - v1420;	// L2039
      int v1422 = idx1_8;	// L2040
      int v1423 = v1422;	// L2041
      buf_imag[v1423] = v1421;	// L2042
    }
  }
  float tw9_real[256];	// L2045
  float tw9_imag[256];	// L2046
  l_S_twj9_24_twj9: for (int twj9 = 0; twj9 < 256; twj9++) {	// L2047
    int v1427 = twj9;	// L2048
    float v1428 = v1427;	// L2049
    float jf9;	// L2050
    jf9 = v1428;	// L2051
    float v1430 = TWO_PI;	// L2052
    float v1431 = -(v1430);	// L2053
    float v1432 = jf9;	// L2054
    float v1433 = v1431 * v1432;	// L2055
    float v1434 = v1433 / 512.000000;	// L2058
    float angle9;	// L2059
    angle9 = v1434;	// L2060
    float v1436 = angle9;	// L2061
    float v1437 = v1436 * v1436;	// L2063
    float x2_9;	// L2064
    x2_9 = v1437;	// L2065
    float v1439 = x2_9;	// L2066
    float v1440 = angle9;	// L2067
    float v1441 = v1439 * v1440;	// L2068
    float x3_9;	// L2069
    x3_9 = v1441;	// L2070
    float v1443 = x2_9;	// L2071
    float v1444 = v1443 * v1443;	// L2073
    float x4_9;	// L2074
    x4_9 = v1444;	// L2075
    float v1446 = x4_9;	// L2076
    float v1447 = angle9;	// L2077
    float v1448 = v1446 * v1447;	// L2078
    float x5_9;	// L2079
    x5_9 = v1448;	// L2080
    float v1450 = x4_9;	// L2081
    float v1451 = x2_9;	// L2082
    float v1452 = v1450 * v1451;	// L2083
    float x6_9;	// L2084
    x6_9 = v1452;	// L2085
    float v1454 = x6_9;	// L2086
    float v1455 = angle9;	// L2087
    float v1456 = v1454 * v1455;	// L2088
    float x7_9;	// L2089
    x7_9 = v1456;	// L2090
    float v1458 = x4_9;	// L2091
    float v1459 = v1458 * v1458;	// L2093
    float x8_9;	// L2094
    x8_9 = v1459;	// L2095
    float v1461 = x8_9;	// L2096
    float v1462 = angle9;	// L2097
    float v1463 = v1461 * v1462;	// L2098
    float x9_9;	// L2099
    x9_9 = v1463;	// L2100
    float v1465 = x8_9;	// L2101
    float v1466 = x2_9;	// L2102
    float v1467 = v1465 * v1466;	// L2103
    float x10_9;	// L2104
    x10_9 = v1467;	// L2105
    float v1469 = x10_9;	// L2106
    float v1470 = angle9;	// L2107
    float v1471 = v1469 * v1470;	// L2108
    float x11_9;	// L2109
    x11_9 = v1471;	// L2110
    float v1473 = x8_9;	// L2111
    float v1474 = x4_9;	// L2112
    float v1475 = v1473 * v1474;	// L2113
    float x12_9;	// L2114
    x12_9 = v1475;	// L2115
    float v1477 = x12_9;	// L2116
    float v1478 = angle9;	// L2117
    float v1479 = v1477 * v1478;	// L2118
    float x13_9;	// L2119
    x13_9 = v1479;	// L2120
    float v1481 = x12_9;	// L2121
    float v1482 = x2_9;	// L2122
    float v1483 = v1481 * v1482;	// L2123
    float x14_9;	// L2124
    x14_9 = v1483;	// L2125
    float v1485 = x14_9;	// L2126
    float v1486 = angle9;	// L2127
    float v1487 = v1485 * v1486;	// L2128
    float x15_9;	// L2129
    x15_9 = v1487;	// L2130
    float v1489 = x8_9;	// L2131
    float v1490 = v1489 * v1489;	// L2133
    float x16_9;	// L2134
    x16_9 = v1490;	// L2135
    float v1492 = x2_9;	// L2136
    float v1493 = v1492 / 2.000000;	// L2139
    float v1494 = 1.000000 - v1493;	// L2142
    float v1495 = x4_9;	// L2143
    float v1496 = v1495 / 24.000000;	// L2146
    float v1497 = v1494 + v1496;	// L2147
    float v1498 = x6_9;	// L2148
    float v1499 = v1498 / 720.000000;	// L2151
    float v1500 = v1497 - v1499;	// L2152
    float v1501 = x8_9;	// L2153
    float v1502 = v1501 / 40320.000000;	// L2156
    float v1503 = v1500 + v1502;	// L2157
    float v1504 = x10_9;	// L2158
    float v1505 = v1504 / 3628800.000000;	// L2161
    float v1506 = v1503 - v1505;	// L2162
    float v1507 = x12_9;	// L2163
    float v1508 = v1507 / 479001600.000000;	// L2166
    float v1509 = v1506 + v1508;	// L2167
    float v1510 = x14_9;	// L2168
    float v1511 = v1510 / 87178289152.000000;	// L2171
    float v1512 = v1509 - v1511;	// L2172
    float v1513 = x16_9;	// L2173
    float v1514 = v1513 / 20922790576128.000000;	// L2176
    float v1515 = v1512 + v1514;	// L2177
    float cos9;	// L2178
    cos9 = v1515;	// L2179
    float v1517 = angle9;	// L2180
    float v1518 = x3_9;	// L2181
    float v1519 = v1518 / 6.000000;	// L2184
    float v1520 = v1517 - v1519;	// L2185
    float v1521 = x5_9;	// L2186
    float v1522 = v1521 / 120.000000;	// L2189
    float v1523 = v1520 + v1522;	// L2190
    float v1524 = x7_9;	// L2191
    float v1525 = v1524 / 5040.000000;	// L2194
    float v1526 = v1523 - v1525;	// L2195
    float v1527 = x9_9;	// L2196
    float v1528 = v1527 / 362880.000000;	// L2199
    float v1529 = v1526 + v1528;	// L2200
    float v1530 = x11_9;	// L2201
    float v1531 = v1530 / 39916800.000000;	// L2204
    float v1532 = v1529 - v1531;	// L2205
    float v1533 = x13_9;	// L2206
    float v1534 = v1533 / 6227020800.000000;	// L2209
    float v1535 = v1532 + v1534;	// L2210
    float v1536 = x15_9;	// L2211
    float v1537 = v1536 / 1307674411008.000000;	// L2214
    float v1538 = v1535 - v1537;	// L2215
    float sin9;	// L2216
    sin9 = v1538;	// L2217
    float v1540 = cos9;	// L2218
    tw9_real[twj9] = v1540;	// L2219
    float v1541 = sin9;	// L2220
    tw9_imag[twj9] = v1541;	// L2221
  }
  l_S_g9_25_g9: for (int g9 = 0; g9 < 2; g9++) {	// L2223
    int v1543 = g9;	// L2224
    int v1544 = v1543 * 512;	// L2228
    int v1545 = v1544;	// L2229
    int base9;	// L2230
    base9 = v1545;	// L2231
    l_S_j9_25_j9: for (int j9 = 0; j9 < 256; j9++) {	// L2232
      int v1548 = base9;	// L2233
      int v1549 = v1548;	// L2234
      int v1550 = j9;	// L2235
      int v1551 = v1549 + v1550;	// L2236
      int v1552 = v1551;	// L2237
      int idx0_9;	// L2238
      idx0_9 = v1552;	// L2239
      int v1554 = idx0_9;	// L2240
      int v1555 = v1554;	// L2241
      int v1556 = v1555 + 256;	// L2245
      int v1557 = v1556;	// L2246
      int idx1_9;	// L2247
      idx1_9 = v1557;	// L2248
      int v1559 = idx0_9;	// L2249
      int v1560 = v1559;	// L2250
      float v1561 = buf_real[v1560];	// L2251
      float ar9;	// L2252
      ar9 = v1561;	// L2253
      int v1563 = idx0_9;	// L2254
      int v1564 = v1563;	// L2255
      float v1565 = buf_imag[v1564];	// L2256
      float ai9;	// L2257
      ai9 = v1565;	// L2258
      int v1567 = idx1_9;	// L2259
      int v1568 = v1567;	// L2260
      float v1569 = buf_real[v1568];	// L2261
      float br9;	// L2262
      br9 = v1569;	// L2263
      int v1571 = idx1_9;	// L2264
      int v1572 = v1571;	// L2265
      float v1573 = buf_imag[v1572];	// L2266
      float bi9;	// L2267
      bi9 = v1573;	// L2268
      float v1575 = tw9_real[j9];	// L2269
      float twr9;	// L2270
      twr9 = v1575;	// L2271
      float v1577 = tw9_imag[j9];	// L2272
      float twi9;	// L2273
      twi9 = v1577;	// L2274
      float v1579 = br9;	// L2275
      float v1580 = twr9;	// L2276
      float v1581 = v1579 * v1580;	// L2277
      float v1582 = bi9;	// L2278
      float v1583 = twi9;	// L2279
      float v1584 = v1582 * v1583;	// L2280
      float v1585 = v1581 - v1584;	// L2281
      float tr9;	// L2282
      tr9 = v1585;	// L2283
      float v1587 = br9;	// L2284
      float v1588 = twi9;	// L2285
      float v1589 = v1587 * v1588;	// L2286
      float v1590 = bi9;	// L2287
      float v1591 = twr9;	// L2288
      float v1592 = v1590 * v1591;	// L2289
      float v1593 = v1589 + v1592;	// L2290
      float ti9;	// L2291
      ti9 = v1593;	// L2292
      float v1595 = ar9;	// L2293
      float v1596 = tr9;	// L2294
      float v1597 = v1595 + v1596;	// L2295
      int v1598 = idx0_9;	// L2296
      int v1599 = v1598;	// L2297
      buf_real[v1599] = v1597;	// L2298
      float v1600 = ai9;	// L2299
      float v1601 = ti9;	// L2300
      float v1602 = v1600 + v1601;	// L2301
      int v1603 = idx0_9;	// L2302
      int v1604 = v1603;	// L2303
      buf_imag[v1604] = v1602;	// L2304
      float v1605 = ar9;	// L2305
      float v1606 = tr9;	// L2306
      float v1607 = v1605 - v1606;	// L2307
      int v1608 = idx1_9;	// L2308
      int v1609 = v1608;	// L2309
      buf_real[v1609] = v1607;	// L2310
      float v1610 = ai9;	// L2311
      float v1611 = ti9;	// L2312
      float v1612 = v1610 - v1611;	// L2313
      int v1613 = idx1_9;	// L2314
      int v1614 = v1613;	// L2315
      buf_imag[v1614] = v1612;	// L2316
    }
  }
  float tw10_real[512];	// L2319
  float tw10_imag[512];	// L2320
  l_S_twj10_27_twj10: for (int twj10 = 0; twj10 < 512; twj10++) {	// L2321
    int v1618 = twj10;	// L2322
    float v1619 = v1618;	// L2323
    float jf10;	// L2324
    jf10 = v1619;	// L2325
    float v1621 = TWO_PI;	// L2326
    float v1622 = -(v1621);	// L2327
    float v1623 = jf10;	// L2328
    float v1624 = v1622 * v1623;	// L2329
    float v1625 = v1624 / 1024.000000;	// L2332
    float angle10;	// L2333
    angle10 = v1625;	// L2334
    float v1627 = angle10;	// L2335
    float v1628 = v1627 * v1627;	// L2337
    float x2_10;	// L2338
    x2_10 = v1628;	// L2339
    float v1630 = x2_10;	// L2340
    float v1631 = angle10;	// L2341
    float v1632 = v1630 * v1631;	// L2342
    float x3_10;	// L2343
    x3_10 = v1632;	// L2344
    float v1634 = x2_10;	// L2345
    float v1635 = v1634 * v1634;	// L2347
    float x4_10;	// L2348
    x4_10 = v1635;	// L2349
    float v1637 = x4_10;	// L2350
    float v1638 = angle10;	// L2351
    float v1639 = v1637 * v1638;	// L2352
    float x5_10;	// L2353
    x5_10 = v1639;	// L2354
    float v1641 = x4_10;	// L2355
    float v1642 = x2_10;	// L2356
    float v1643 = v1641 * v1642;	// L2357
    float x6_10;	// L2358
    x6_10 = v1643;	// L2359
    float v1645 = x6_10;	// L2360
    float v1646 = angle10;	// L2361
    float v1647 = v1645 * v1646;	// L2362
    float x7_10;	// L2363
    x7_10 = v1647;	// L2364
    float v1649 = x4_10;	// L2365
    float v1650 = v1649 * v1649;	// L2367
    float x8_10;	// L2368
    x8_10 = v1650;	// L2369
    float v1652 = x8_10;	// L2370
    float v1653 = angle10;	// L2371
    float v1654 = v1652 * v1653;	// L2372
    float x9_10;	// L2373
    x9_10 = v1654;	// L2374
    float v1656 = x8_10;	// L2375
    float v1657 = x2_10;	// L2376
    float v1658 = v1656 * v1657;	// L2377
    float x10_10;	// L2378
    x10_10 = v1658;	// L2379
    float v1660 = x10_10;	// L2380
    float v1661 = angle10;	// L2381
    float v1662 = v1660 * v1661;	// L2382
    float x11_10;	// L2383
    x11_10 = v1662;	// L2384
    float v1664 = x8_10;	// L2385
    float v1665 = x4_10;	// L2386
    float v1666 = v1664 * v1665;	// L2387
    float x12_10;	// L2388
    x12_10 = v1666;	// L2389
    float v1668 = x12_10;	// L2390
    float v1669 = angle10;	// L2391
    float v1670 = v1668 * v1669;	// L2392
    float x13_10;	// L2393
    x13_10 = v1670;	// L2394
    float v1672 = x12_10;	// L2395
    float v1673 = x2_10;	// L2396
    float v1674 = v1672 * v1673;	// L2397
    float x14_10;	// L2398
    x14_10 = v1674;	// L2399
    float v1676 = x14_10;	// L2400
    float v1677 = angle10;	// L2401
    float v1678 = v1676 * v1677;	// L2402
    float x15_10;	// L2403
    x15_10 = v1678;	// L2404
    float v1680 = x8_10;	// L2405
    float v1681 = v1680 * v1680;	// L2407
    float x16_10;	// L2408
    x16_10 = v1681;	// L2409
    float v1683 = x2_10;	// L2410
    float v1684 = v1683 / 2.000000;	// L2413
    float v1685 = 1.000000 - v1684;	// L2416
    float v1686 = x4_10;	// L2417
    float v1687 = v1686 / 24.000000;	// L2420
    float v1688 = v1685 + v1687;	// L2421
    float v1689 = x6_10;	// L2422
    float v1690 = v1689 / 720.000000;	// L2425
    float v1691 = v1688 - v1690;	// L2426
    float v1692 = x8_10;	// L2427
    float v1693 = v1692 / 40320.000000;	// L2430
    float v1694 = v1691 + v1693;	// L2431
    float v1695 = x10_10;	// L2432
    float v1696 = v1695 / 3628800.000000;	// L2435
    float v1697 = v1694 - v1696;	// L2436
    float v1698 = x12_10;	// L2437
    float v1699 = v1698 / 479001600.000000;	// L2440
    float v1700 = v1697 + v1699;	// L2441
    float v1701 = x14_10;	// L2442
    float v1702 = v1701 / 87178289152.000000;	// L2445
    float v1703 = v1700 - v1702;	// L2446
    float v1704 = x16_10;	// L2447
    float v1705 = v1704 / 20922790576128.000000;	// L2450
    float v1706 = v1703 + v1705;	// L2451
    float cos10;	// L2452
    cos10 = v1706;	// L2453
    float v1708 = angle10;	// L2454
    float v1709 = x3_10;	// L2455
    float v1710 = v1709 / 6.000000;	// L2458
    float v1711 = v1708 - v1710;	// L2459
    float v1712 = x5_10;	// L2460
    float v1713 = v1712 / 120.000000;	// L2463
    float v1714 = v1711 + v1713;	// L2464
    float v1715 = x7_10;	// L2465
    float v1716 = v1715 / 5040.000000;	// L2468
    float v1717 = v1714 - v1716;	// L2469
    float v1718 = x9_10;	// L2470
    float v1719 = v1718 / 362880.000000;	// L2473
    float v1720 = v1717 + v1719;	// L2474
    float v1721 = x11_10;	// L2475
    float v1722 = v1721 / 39916800.000000;	// L2478
    float v1723 = v1720 - v1722;	// L2479
    float v1724 = x13_10;	// L2480
    float v1725 = v1724 / 6227020800.000000;	// L2483
    float v1726 = v1723 + v1725;	// L2484
    float v1727 = x15_10;	// L2485
    float v1728 = v1727 / 1307674411008.000000;	// L2488
    float v1729 = v1726 - v1728;	// L2489
    float sin10;	// L2490
    sin10 = v1729;	// L2491
    float v1731 = cos10;	// L2492
    tw10_real[twj10] = v1731;	// L2493
    float v1732 = sin10;	// L2494
    tw10_imag[twj10] = v1732;	// L2495
  }
  l_S_g10_28_g10: for (int g10 = 0; g10 < 1; g10++) {	// L2497
    int v1734 = g10;	// L2498
    int v1735 = v1734 * 1024;	// L2502
    int v1736 = v1735;	// L2503
    int base10;	// L2504
    base10 = v1736;	// L2505
    l_S_j10_28_j10: for (int j10 = 0; j10 < 512; j10++) {	// L2506
      int v1739 = base10;	// L2507
      int v1740 = v1739;	// L2508
      int v1741 = j10;	// L2509
      int v1742 = v1740 + v1741;	// L2510
      int v1743 = v1742;	// L2511
      int idx0_10;	// L2512
      idx0_10 = v1743;	// L2513
      int v1745 = idx0_10;	// L2514
      int v1746 = v1745;	// L2515
      int v1747 = v1746 + 512;	// L2519
      int v1748 = v1747;	// L2520
      int idx1_10;	// L2521
      idx1_10 = v1748;	// L2522
      int v1750 = idx0_10;	// L2523
      int v1751 = v1750;	// L2524
      float v1752 = buf_real[v1751];	// L2525
      float ar10;	// L2526
      ar10 = v1752;	// L2527
      int v1754 = idx0_10;	// L2528
      int v1755 = v1754;	// L2529
      float v1756 = buf_imag[v1755];	// L2530
      float ai10;	// L2531
      ai10 = v1756;	// L2532
      int v1758 = idx1_10;	// L2533
      int v1759 = v1758;	// L2534
      float v1760 = buf_real[v1759];	// L2535
      float br10;	// L2536
      br10 = v1760;	// L2537
      int v1762 = idx1_10;	// L2538
      int v1763 = v1762;	// L2539
      float v1764 = buf_imag[v1763];	// L2540
      float bi10;	// L2541
      bi10 = v1764;	// L2542
      float v1766 = tw10_real[j10];	// L2543
      float twr10;	// L2544
      twr10 = v1766;	// L2545
      float v1768 = tw10_imag[j10];	// L2546
      float twi10;	// L2547
      twi10 = v1768;	// L2548
      float v1770 = br10;	// L2549
      float v1771 = twr10;	// L2550
      float v1772 = v1770 * v1771;	// L2551
      float v1773 = bi10;	// L2552
      float v1774 = twi10;	// L2553
      float v1775 = v1773 * v1774;	// L2554
      float v1776 = v1772 - v1775;	// L2555
      float tr10;	// L2556
      tr10 = v1776;	// L2557
      float v1778 = br10;	// L2558
      float v1779 = twi10;	// L2559
      float v1780 = v1778 * v1779;	// L2560
      float v1781 = bi10;	// L2561
      float v1782 = twr10;	// L2562
      float v1783 = v1781 * v1782;	// L2563
      float v1784 = v1780 + v1783;	// L2564
      float ti10;	// L2565
      ti10 = v1784;	// L2566
      float v1786 = ar10;	// L2567
      float v1787 = tr10;	// L2568
      float v1788 = v1786 + v1787;	// L2569
      int v1789 = idx0_10;	// L2570
      int v1790 = v1789;	// L2571
      buf_real[v1790] = v1788;	// L2572
      float v1791 = ai10;	// L2573
      float v1792 = ti10;	// L2574
      float v1793 = v1791 + v1792;	// L2575
      int v1794 = idx0_10;	// L2576
      int v1795 = v1794;	// L2577
      buf_imag[v1795] = v1793;	// L2578
      float v1796 = ar10;	// L2579
      float v1797 = tr10;	// L2580
      float v1798 = v1796 - v1797;	// L2581
      int v1799 = idx1_10;	// L2582
      int v1800 = v1799;	// L2583
      buf_real[v1800] = v1798;	// L2584
      float v1801 = ai10;	// L2585
      float v1802 = ti10;	// L2586
      float v1803 = v1801 - v1802;	// L2587
      int v1804 = idx1_10;	// L2588
      int v1805 = v1804;	// L2589
      buf_imag[v1805] = v1803;	// L2590
    }
  }
  l_S_i2_30_i2: for (int i2 = 0; i2 < 1024; i2++) {	// L2593
    float v1807 = buf_real[i2];	// L2594
    v2[i2] = v1807;	// L2595
    float v1808 = buf_imag[i2];	// L2596
    v3[i2] = v1808;	// L2597
  }
}
#pragma pocc-region-end
}

