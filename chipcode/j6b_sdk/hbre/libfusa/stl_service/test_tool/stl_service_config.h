//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2022-2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#include "diag_lib_id.h"

#define STL_SERVICE_FILE    "/dev/stl_service"

char *module_name[ModuleId_Max + 1] = {
    "Invalid",           // moduleid = 0
    "AcoreDiag0",        // moduleid = 1
    "AcoreDiag1",        // moduleid = 2
    "McuDiag0",          // moduleid = 3
    "McuDiag1",          // moduleid = 4
    "AcoreTick0",        // moduleid = 5
    "AcoreTick1",        // moduleid = 6
    "McuTick0",          // moduleid = 7
    "McuTick1",          // moduleid = 8
    "McuTick2",          // moduleid = 9
    "MaskFault0",        // moduleid = 10
    "AcoreStartFail0",   // moduleid = 11
    "AcorePanic0",       // moduleid = 12
    "SwRsved0",          // moduleid = 13
    "SwRsved1",          // moduleid = 14
    "SwRsved2",          // moduleid = 15
    "Cim0",              // moduleid = 16
    "Cim1",              // moduleid = 17
    "Cim2",              // moduleid = 18
    "Cim3",              // moduleid = 19
    "Cim4",              // moduleid = 20
    "Cim5",              // moduleid = 21
    "Cmm0",              // moduleid = 22
    "Cmm1",              // moduleid = 23
    "Cmm2",              // moduleid = 24
    "Cmm3",              // moduleid = 25
    "Cmm4",              // moduleid = 26
    "Cmm5",              // moduleid = 27
    "Cmm6",              // moduleid = 28
    "Cmm7",              // moduleid = 29
    "Cmm8",              // moduleid = 30
    "Cmm9",              // moduleid = 31
    "Cmm10",             // moduleid = 32
    "Cmm11",             // moduleid = 33
    "Cmm12",             // moduleid = 34
    "Cmm13",             // moduleid = 35
    "Cmm14",             // moduleid = 36
    "Cmm15",             // moduleid = 37
    "Cmm16",             // moduleid = 38
    "Cmm17",             // moduleid = 39
    "Cmm18",             // moduleid = 40
    "Cmm19",             // moduleid = 41
    "Cmm20",             // moduleid = 42
    "Cmm21",             // moduleid = 43
    "Cmm22",             // moduleid = 44
    "Cmm23",             // moduleid = 45
    "Cmm24",             // moduleid = 46
    "Cmm25",             // moduleid = 47
    "Cmm26",             // moduleid = 48
    "Cmm27",             // moduleid = 49
    "Cmm28",             // moduleid = 50
    "Cmm29",             // moduleid = 51
    "Cmm30",             // moduleid = 52
    "Cmm31",             // moduleid = 53
    "Cmm32",             // moduleid = 54
    "Cmm33",             // moduleid = 55
    "Cmm34",             // moduleid = 56
    "Cmm35",             // moduleid = 57
    "Clock0",            // moduleid = 58
    "Clock1",            // moduleid = 59
    "Clock2",            // moduleid = 60
    "Clock3",            // moduleid = 61
    "Clock4",            // moduleid = 62
    "Clock5",            // moduleid = 63
    "Clock6",            // moduleid = 64
    "Clock7",            // moduleid = 65
    "Clock8",            // moduleid = 66
    "Clock9",            // moduleid = 67
    "Clock10",           // moduleid = 68
    "Clock11",           // moduleid = 69
    "Clock12",           // moduleid = 70
    "Clock13",           // moduleid = 71
    "Clock14",           // moduleid = 72
    "Clock15",           // moduleid = 73
    "Clock16",           // moduleid = 74
    "Clock17",           // moduleid = 75
    "Clock18",           // moduleid = 76
    "Clock19",           // moduleid = 77
    "Clock20",           // moduleid = 78
    "Clock21",           // moduleid = 79
    "Clock22",           // moduleid = 80
    "Clock23",           // moduleid = 81
    "Clock24",           // moduleid = 82
    "Clock25",           // moduleid = 83
    "Clock26",           // moduleid = 84
    "Clock27",           // moduleid = 85
    "Clock28",           // moduleid = 86
    "Clock29",           // moduleid = 87
    "Clock30",           // moduleid = 88
    "Clock31",           // moduleid = 89
    "Clock32",           // moduleid = 90
    "Clock33",           // moduleid = 91
    "Clock34",           // moduleid = 92
    "Clock35",           // moduleid = 93
    "Dpi2ipi0",          // moduleid = 94
    "Dpi2ipi1",          // moduleid = 95
    "Fchm0",             // moduleid = 96
    "Fchm1",             // moduleid = 97
    "Fchm2",             // moduleid = 98
    "Fchm3",             // moduleid = 99
    "Fchm4",             // moduleid = 100
    "Fchm5",             // moduleid = 101
    "Fchm6",             // moduleid = 102
    "Fchm7",             // moduleid = 103
    "Fchm8",             // moduleid = 104
    "Fchm9",             // moduleid = 105
    "Fchm10",            // moduleid = 106
    "Fchm11",            // moduleid = 107
    "Fchm12",            // moduleid = 108
    "Fchm13",            // moduleid = 109
    "Fchm14",            // moduleid = 110
    "Fchm15",            // moduleid = 111
    "Fchm16",            // moduleid = 112
    "Fchm17",            // moduleid = 113
    "Fchm18",            // moduleid = 114
    "Fchm19",            // moduleid = 115
    "Fchm20",            // moduleid = 116
    "Fchm21",            // moduleid = 117
    "Fchm22",            // moduleid = 118
    "Fchm23",            // moduleid = 119
    "Fchm24",            // moduleid = 120
    "Fchm25",            // moduleid = 121
    "Fchm26",            // moduleid = 122
    "Fchm27",            // moduleid = 123
    "Fchm28",            // moduleid = 124
    "Fchm29",            // moduleid = 125
    "Fchm30",            // moduleid = 126
    "Fchm31",            // moduleid = 127
    "Fchm32",            // moduleid = 128
    "Fchm33",            // moduleid = 129
    "Fchm34",            // moduleid = 130
    "Fchm35",            // moduleid = 131
    "Firewall0",         // moduleid = 132
    "Firewall1",         // moduleid = 133
    "Firewall2",         // moduleid = 134
    "Firewall3",         // moduleid = 135
    "Firewall4",         // moduleid = 136
    "Firewall5",         // moduleid = 137
    "Firewall6",         // moduleid = 138
    "Firewall7",         // moduleid = 139
    "Firewall8",         // moduleid = 140
    "Firewall9",         // moduleid = 141
    "Firewall10",        // moduleid = 142
    "Firewall11",        // moduleid = 143
    "Firewall12",        // moduleid = 144
    "Firewall13",        // moduleid = 145
    "Firewall14",        // moduleid = 146
    "Firewall15",        // moduleid = 147
    "Firewall16",        // moduleid = 148
    "Firewall17",        // moduleid = 149
    "Firewall18",        // moduleid = 150
    "Firewall19",        // moduleid = 151
    "Firewall20",        // moduleid = 152
    "Firewall21",        // moduleid = 153
    "Firewall22",        // moduleid = 154
    "Firewall23",        // moduleid = 155
    "Firewall24",        // moduleid = 156
    "Firewall25",        // moduleid = 157
    "Firewall26",        // moduleid = 158
    "Firewall27",        // moduleid = 159
    "Firewall28",        // moduleid = 160
    "Firewall29",        // moduleid = 161
    "Firewall30",        // moduleid = 162
    "Firewall31",        // moduleid = 163
    "Firewall32",        // moduleid = 164
    "Firewall33",        // moduleid = 165
    "Firewall34",        // moduleid = 166
    "Firewall35",        // moduleid = 167
    "Bdisolation0",      // moduleid = 168
    "Bdisolation1",      // moduleid = 169
    "Bdisolation2",      // moduleid = 170
    "Bdisolation3",      // moduleid = 171
    "Sram0",             // moduleid = 172
    "Sram1",             // moduleid = 173
    "Sram2",             // moduleid = 174
    "Sram3",             // moduleid = 175
    "Sram4",             // moduleid = 176
    "Sram5",             // moduleid = 177
    "Lpwm0",             // moduleid = 178
    "Lpwm1",             // moduleid = 179
    "Lpwm2",             // moduleid = 180
    "Lpwm3",             // moduleid = 181
    "Otfcrc0",           // moduleid = 182
    "Otfcrc1",           // moduleid = 183
    "Otfcrc2",           // moduleid = 184
    "Pmu0",              // moduleid = 185
    "Pmu1",              // moduleid = 186
    "Pmu2",              // moduleid = 187
    "Pmu3",              // moduleid = 188
    "Pmu4",              // moduleid = 189
    "Pmu5",              // moduleid = 190
    "Pmu6",              // moduleid = 191
    "Pmu7",              // moduleid = 192
    "Pmu8",              // moduleid = 193
    "Pmu9",              // moduleid = 194
    "Pmu10",             // moduleid = 195
    "Pmu11",             // moduleid = 196
    "Pmu12",             // moduleid = 197
    "Pmu13",             // moduleid = 198
    "Pmu14",             // moduleid = 199
    "Pmu15",             // moduleid = 200
    "Pmu16",             // moduleid = 201
    "Pmu17",             // moduleid = 202
    "Pmu18",             // moduleid = 203
    "Pmu19",             // moduleid = 204
    "Pmu20",             // moduleid = 205
    "Pmu21",             // moduleid = 206
    "Pmu22",             // moduleid = 207
    "Pmu23",             // moduleid = 208
    "Pmu24",             // moduleid = 209
    "Pmu25",             // moduleid = 210
    "Pmu26",             // moduleid = 211
    "Pmu27",             // moduleid = 212
    "Pmu28",             // moduleid = 213
    "Pmu29",             // moduleid = 214
    "Pmu30",             // moduleid = 215
    "Pmu31",             // moduleid = 216
    "Pmu32",             // moduleid = 217
    "Pmu33",             // moduleid = 218
    "Pmu34",             // moduleid = 219
    "Pmu35",             // moduleid = 220
    "Pwm0",              // moduleid = 221
    "Pwm1",              // moduleid = 222
    "Pwm2",              // moduleid = 223
    "Pyramid0",          // moduleid = 224
    "Pyramid1",          // moduleid = 225
    "Pyramid2",          // moduleid = 226
    "Pyramid3",          // moduleid = 227
    "Pyramid4",          // moduleid = 228
    "Pyramid5",          // moduleid = 229
    "Rst0",              // moduleid = 230
    "Rst1",              // moduleid = 231
    "Rst2",              // moduleid = 232
    "Rst3",              // moduleid = 233
    "Rst4",              // moduleid = 234
    "Rst5",              // moduleid = 235
    "Rst6",              // moduleid = 236
    "Rst7",              // moduleid = 237
    "Rst8",              // moduleid = 238
    "Rst9",              // moduleid = 239
    "Rst10",             // moduleid = 240
    "Rst11",             // moduleid = 241
    "Rst12",             // moduleid = 242
    "Rst13",             // moduleid = 243
    "Rst14",             // moduleid = 244
    "Rst15",             // moduleid = 245
    "Rst16",             // moduleid = 246
    "Rst17",             // moduleid = 247
    "Rst18",             // moduleid = 248
    "Rst19",             // moduleid = 249
    "Rst20",             // moduleid = 250
    "Rst21",             // moduleid = 251
    "Rst22",             // moduleid = 252
    "Rst23",             // moduleid = 253
    "Rst24",             // moduleid = 254
    "Rst25",             // moduleid = 255
    "Rst26",             // moduleid = 256
    "Rst27",             // moduleid = 257
    "Rst28",             // moduleid = 258
    "Rst29",             // moduleid = 259
    "Rst30",             // moduleid = 260
    "Rst31",             // moduleid = 261
    "Rst32",             // moduleid = 262
    "Rst33",             // moduleid = 263
    "Rst34",             // moduleid = 264
    "Rst35",             // moduleid = 265
    "Rtc0",              // moduleid = 266
    "Stcu0",             // moduleid = 267
    "Stcu1",             // moduleid = 268
    "Stcu2",             // moduleid = 269
    "Stcu3",             // moduleid = 270
    "Stcu4",             // moduleid = 271
    "Stcu5",             // moduleid = 272
    "Stcu6",             // moduleid = 273
    "Stcu7",             // moduleid = 274
    "Stcu8",             // moduleid = 275
    "Stcu9",             // moduleid = 276
    "Stcu10",            // moduleid = 277
    "Stcu11",            // moduleid = 278
    "Stcu12",            // moduleid = 279
    "Stcu13",            // moduleid = 280
    "Stcu14",            // moduleid = 281
    "Stcu15",            // moduleid = 282
    "Stcu16",            // moduleid = 283
    "Stcu17",            // moduleid = 284
    "Stcu18",            // moduleid = 285
    "Stcu19",            // moduleid = 286
    "Stcu20",            // moduleid = 287
    "Stcu21",            // moduleid = 288
    "Stcu22",            // moduleid = 289
    "Stcu23",            // moduleid = 290
    "Stcu24",            // moduleid = 291
    "Stcu25",            // moduleid = 292
    "Stcu26",            // moduleid = 293
    "Stcu27",            // moduleid = 294
    "Stcu28",            // moduleid = 295
    "Stcu29",            // moduleid = 296
    "Stcu30",            // moduleid = 297
    "Stcu31",            // moduleid = 298
    "Stcu32",            // moduleid = 299
    "Stcu33",            // moduleid = 300
    "Stcu34",            // moduleid = 301
    "Stcu35",            // moduleid = 302
    "Stitch0",           // moduleid = 303
    "Timer0",            // moduleid = 304
    "Timer1",            // moduleid = 305
    "Timer2",            // moduleid = 306
    "Timer3",            // moduleid = 307
    "Timer4",            // moduleid = 308
    "Timer5",            // moduleid = 309
    "Timer6",            // moduleid = 310
    "Timer7",            // moduleid = 311
    "Timer8",            // moduleid = 312
    "Timer9",            // moduleid = 313
    "Timer10",           // moduleid = 314
    "Timer11",           // moduleid = 315
    "Timer12",           // moduleid = 316
    "Timer13",           // moduleid = 317
    "Timer14",           // moduleid = 318
    "Timer15",           // moduleid = 319
    "Timer16",           // moduleid = 320
    "Timer17",           // moduleid = 321
    "Timer18",           // moduleid = 322
    "Timer19",           // moduleid = 323
    "Timer20",           // moduleid = 324
    "Timer21",           // moduleid = 325
    "Timer22",           // moduleid = 326
    "Timer23",           // moduleid = 327
    "Ynr0",              // moduleid = 328
    "Hwspinlock0",       // moduleid = 329
    "Hwspinlock1",       // moduleid = 330
    "Hwspinlock2",       // moduleid = 331
    "Hwspinlock3",       // moduleid = 332
    "Hwspinlock4",       // moduleid = 333
    "Hwspinlock5",       // moduleid = 334
    "Idu0",              // moduleid = 335
    "Idu1",              // moduleid = 336
    "Litemmu0",          // moduleid = 337
    "Pdma0",             // moduleid = 338
    "Pdma1",             // moduleid = 339
    "Subsysreg0",        // moduleid = 340
    "Subsysreg1",        // moduleid = 341
    "Subsysreg2",        // moduleid = 342
    "Subsysreg3",        // moduleid = 343
    "Subsysreg4",        // moduleid = 344
    "Subsysreg5",        // moduleid = 345
    "Subsysreg6",        // moduleid = 346
    "Subsysreg7",        // moduleid = 347
    "Subsysreg8",        // moduleid = 348
    "Subsysreg9",        // moduleid = 349
    "Subsysreg10",       // moduleid = 350
    "Subsysreg11",       // moduleid = 351
    "Subsysreg12",       // moduleid = 352
    "Subsysreg13",       // moduleid = 353
    "Subsysreg14",       // moduleid = 354
    "Subsysreg15",       // moduleid = 355
    "Subsysreg16",       // moduleid = 356
    "Subsysreg17",       // moduleid = 357
    "Subsysreg18",       // moduleid = 358
    "Subsysreg19",       // moduleid = 359
    "Subsysreg20",       // moduleid = 360
    "Subsysreg21",       // moduleid = 361
    "Subsysreg22",       // moduleid = 362
    "Subsysreg23",       // moduleid = 363
    "Subsysreg24",       // moduleid = 364
    "Subsysreg25",       // moduleid = 365
    "Subsysreg26",       // moduleid = 366
    "Subsysreg27",       // moduleid = 367
    "Subsysreg28",       // moduleid = 368
    "Subsysreg29",       // moduleid = 369
    "Subsysreg30",       // moduleid = 370
    "Subsysreg31",       // moduleid = 371
    "Subsysreg32",       // moduleid = 372
    "Subsysreg33",       // moduleid = 373
    "Subsysreg34",       // moduleid = 374
    "Subsysreg35",       // moduleid = 375
    "Bpu0",              // moduleid = 376
    "Bpu1",              // moduleid = 377
    "Bpu2",              // moduleid = 378
    "Dsuae0",            // moduleid = 379
    "Dsuae1",            // moduleid = 380
    "Dsuae2",            // moduleid = 381
    "Dsuae3",            // moduleid = 382
    "Swfault0",          // moduleid = 383
    "Swfault1",          // moduleid = 384
    "Swfault2",          // moduleid = 385
    "Swfault3",          // moduleid = 386
    "Swfault4",          // moduleid = 387
    "Swfault5",          // moduleid = 388
    "Swfault6",          // moduleid = 389
    "Swfault7",          // moduleid = 390
    "Swfault8",          // moduleid = 391
    "Swfault9",          // moduleid = 392
    "Swfault10",         // moduleid = 393
    "Swfault11",         // moduleid = 394
    "Swfault12",         // moduleid = 395
    "Swfault13",         // moduleid = 396
    "Swfault14",         // moduleid = 397
    "Swfault15",         // moduleid = 398
    "Swfault16",         // moduleid = 399
    "Swfault17",         // moduleid = 400
    "Swfault18",         // moduleid = 401
    "Swfault19",         // moduleid = 402
    "Swfault20",         // moduleid = 403
    "Swfault21",         // moduleid = 404
    "Swfault22",         // moduleid = 405
    "Swfault23",         // moduleid = 406
    "Swfault24",         // moduleid = 407
    "Swfault25",         // moduleid = 408
    "Swfault26",         // moduleid = 409
    "Swfault27",         // moduleid = 410
    "Swfault28",         // moduleid = 411
    "Swfault29",         // moduleid = 412
    "Swfault30",         // moduleid = 413
    "Swfault31",         // moduleid = 414
    "Swfault32",         // moduleid = 415
    "Swfault33",         // moduleid = 416
    "Swfault34",         // moduleid = 417
    "Swfault35",         // moduleid = 418
    "A78ae0",            // moduleid = 419
    "A78ae1",            // moduleid = 420
    "A78ae2",            // moduleid = 421
    "A78ae3",            // moduleid = 422
    "A78ae4",            // moduleid = 423
    "A78ae5",            // moduleid = 424
    "A78ae6",            // moduleid = 425
    "A78ae7",            // moduleid = 426
    "A78ae8",            // moduleid = 427
    "A78ae9",            // moduleid = 428
    "A78ae10",           // moduleid = 429
    "A78ae11",           // moduleid = 430
    "A78ae12",           // moduleid = 431
    "A78ae13",           // moduleid = 432
    "Adc0",              // moduleid = 433
    "Adc1",              // moduleid = 434
    "Canfd0",            // moduleid = 435
    "Canfd1",            // moduleid = 436
    "Cmn0",              // moduleid = 437
    "Ddr0",              // moduleid = 438
    "Ddr1",              // moduleid = 439
    "Ddr2",              // moduleid = 440
    "Ddr3",              // moduleid = 441
    "Ddr4",              // moduleid = 442
    "Ddr5",              // moduleid = 443
    "Mdma0",             // moduleid = 444
    "Mdma1",             // moduleid = 445
    "Mdma2",             // moduleid = 446
    "Mdma3",             // moduleid = 447
    "Mdma4",             // moduleid = 448
    "Mdma5",             // moduleid = 449
    "Mdma6",             // moduleid = 450
    "Mdma7",             // moduleid = 451
    "Gmac0",             // moduleid = 452
    "Gmac1",             // moduleid = 453
    "Gmac2",             // moduleid = 454
    "Gmac3",             // moduleid = 455
    "Xgmac0",            // moduleid = 456
    "Xgmac1",            // moduleid = 457
    "Xgmac2",            // moduleid = 458
    "Xgmac3",            // moduleid = 459
    "Xpcs0",             // moduleid = 460
    "Xpcs1",             // moduleid = 461
    "Xpcs2",             // moduleid = 462
    "Xpcs3",             // moduleid = 463
    "Xpcs4",             // moduleid = 464
    "Xpcs5",             // moduleid = 465
    "Xpcs6",             // moduleid = 466
    "Xpcs7",             // moduleid = 467
    "Gic0",              // moduleid = 468
    "Gic1",              // moduleid = 469
    "Gic2",              // moduleid = 470
    "Gpio0",             // moduleid = 471
    "Gpio1",             // moduleid = 472
    "Gpio2",             // moduleid = 473
    "Gpio3",             // moduleid = 474
    "Gpu0",              // moduleid = 475
    "I2c0",              // moduleid = 476
    "I2c1",              // moduleid = 477
    "I2c2",              // moduleid = 478
    "I2c3",              // moduleid = 479
    "I2c4",              // moduleid = 480
    "I2c5",              // moduleid = 481
    "I2c6",              // moduleid = 482
    "I2c7",              // moduleid = 483
    "I2c8",              // moduleid = 484
    "I2c9",              // moduleid = 485
    "I2c10",             // moduleid = 486
    "I2c11",             // moduleid = 487
    "I2c12",             // moduleid = 488
    "I2c13",             // moduleid = 489
    "I2c14",             // moduleid = 490
    "Mailbox0",          // moduleid = 491
    "Mailbox1",          // moduleid = 492
    "Mailbox2",          // moduleid = 493
    "Mailbox3",          // moduleid = 494
    "Mailbox4",          // moduleid = 495
    "Mailbox5",          // moduleid = 496
    "Mailbox6",          // moduleid = 497
    "Mailbox7",          // moduleid = 498
    "Mailbox8",          // moduleid = 499
    "Mailbox9",          // moduleid = 500
    "Isp0",              // moduleid = 501
    "Isp1",              // moduleid = 502
    "Mipidsi0",          // moduleid = 503
    "Mipidsi1",          // moduleid = 504
    "Mipirx0",           // moduleid = 505
    "Mipirx1",           // moduleid = 506
    "Mipirx2",           // moduleid = 507
    "Mipirx3",           // moduleid = 508
    "Mipirx4",           // moduleid = 509
    "Mipirx5",           // moduleid = 510
    "Mipitxcsi0",        // moduleid = 511
    "Mipitxcsi1",        // moduleid = 512
    "Noc0",              // moduleid = 513
    "Noc1",              // moduleid = 514
    "Noc2",              // moduleid = 515
    "Noc3",              // moduleid = 516
    "Noc4",              // moduleid = 517
    "Noc5",              // moduleid = 518
    "Noc6",              // moduleid = 519
    "Noc7",              // moduleid = 520
    "Noc8",              // moduleid = 521
    "Noc9",              // moduleid = 522
    "Noc10",             // moduleid = 523
    "Noc11",             // moduleid = 524
    "Noc12",             // moduleid = 525
    "Noc13",             // moduleid = 526
    "Noc14",             // moduleid = 527
    "Noc15",             // moduleid = 528
    "Noc16",             // moduleid = 529
    "Noc17",             // moduleid = 530
    "Noc18",             // moduleid = 531
    "Noc19",             // moduleid = 532
    "Noc20",             // moduleid = 533
    "Noc21",             // moduleid = 534
    "Noc22",             // moduleid = 535
    "Noc23",             // moduleid = 536
    "Noc24",             // moduleid = 537
    "Noc25",             // moduleid = 538
    "Noc26",             // moduleid = 539
    "Noc27",             // moduleid = 540
    "Noc28",             // moduleid = 541
    "Noc29",             // moduleid = 542
    "Noc30",             // moduleid = 543
    "Noc31",             // moduleid = 544
    "Noc32",             // moduleid = 545
    "Noc33",             // moduleid = 546
    "Noc34",             // moduleid = 547
    "Noc35",             // moduleid = 548
    "Pcie0",             // moduleid = 549
    "Pcie1",             // moduleid = 550
    "Pvt0",              // moduleid = 551
    "Pvt1",              // moduleid = 552
    "Pvt2",              // moduleid = 553
    "Pvt3",              // moduleid = 554
    "R52core0",          // moduleid = 555
    "R52core1",          // moduleid = 556
    "R52core2",          // moduleid = 557
    "R52core3",          // moduleid = 558
    "R52core4",          // moduleid = 559
    "Emmc0",             // moduleid = 560
    "Emmc1",             // moduleid = 561
    "Smmu0",             // moduleid = 562
    "Smmu1",             // moduleid = 563
    "Smmu2",             // moduleid = 564
    "Smmu3",             // moduleid = 565
    "Smmu4",             // moduleid = 566
    "Smmu5",             // moduleid = 567
    "Smmu6",             // moduleid = 568
    "Smmu7",             // moduleid = 569
    "Spi0",              // moduleid = 570
    "Spi1",              // moduleid = 571
    "Spi2",              // moduleid = 572
    "Spi3",              // moduleid = 573
    "Spi4",              // moduleid = 574
    "Spi5",              // moduleid = 575
    "Spi6",              // moduleid = 576
    "Spi7",              // moduleid = 577
    "Spi8",              // moduleid = 578
    "Spi9",              // moduleid = 579
    "Spi10",             // moduleid = 580
    "Spi11",             // moduleid = 581
    "Spi12",             // moduleid = 582
    "Spi13",             // moduleid = 583
    "Uart0",             // moduleid = 584
    "Uart1",             // moduleid = 585
    "Uart2",             // moduleid = 586
    "Uart3",             // moduleid = 587
    "Hsm0",              // moduleid = 588
    "Hsm1",              // moduleid = 589
    "Hsm2",              // moduleid = 590
    "Hsm3",              // moduleid = 591
    "Hsm4",              // moduleid = 592
    "Hsm5",              // moduleid = 593
    "Hsm6",              // moduleid = 594
    "Hsm7",              // moduleid = 595
    "Hsm8",              // moduleid = 596
    "Hsm9",              // moduleid = 597
    "Hsm10",             // moduleid = 598
    "Hsm11",             // moduleid = 599
    "Hsm12",             // moduleid = 600
    "Vdsp0",             // moduleid = 601
    "Vdsp1",             // moduleid = 602
    "Wwdt0",             // moduleid = 603
    "Wwdt1",             // moduleid = 604
    "Wwdt2",             // moduleid = 605
    "Wwdt3",             // moduleid = 606
    "Wwdt4",             // moduleid = 607
    "Wwdt5",             // moduleid = 608
    "Wwdt6",             // moduleid = 609
    "Wwdt7",             // moduleid = 610
    "Wwdt8",             // moduleid = 611
    "Wwdt9",             // moduleid = 612
    "Wwdt10",            // moduleid = 613
    "Wwdt11",            // moduleid = 614
    "Wwdt12",            // moduleid = 615
    "Wwdt13",            // moduleid = 616
    "Wwdt14",            // moduleid = 617
    "Wwdt15",            // moduleid = 618
    "Wwdt16",            // moduleid = 619
    "Wwdt17",            // moduleid = 620
    "Wwdt18",            // moduleid = 621
    "Wwdt19",            // moduleid = 622
    "Xspi0",             // moduleid = 623
    "Gdc0",              // moduleid = 624
    "Gdc1",              // moduleid = 625
    "Pmic0",             // moduleid = 626
    "IntRouter0",        // moduleid = 627
    "IntRouter1",        // moduleid = 628
    "IntRouter2",        // moduleid = 629
    "IntRouter3",        // moduleid = 630
    "IntRouter4",        // moduleid = 631
    "IntRouter5",        // moduleid = 632
    "IntRouter6",        // moduleid = 633
    "IntRouter7",        // moduleid = 634
    "IntRouter8",        // moduleid = 635
    "IntRouter9",        // moduleid = 636
    "IntRouter10",       // moduleid = 637
    "IntRouter11",       // moduleid = 638
    "IntRouter12",       // moduleid = 639
    "IntRouter13",       // moduleid = 640
    "IntRouter14",       // moduleid = 641
    "IntRouter15",       // moduleid = 642
    "IntRouter16",       // moduleid = 643
    "IntRouter17",       // moduleid = 644
    "IntRouter18",       // moduleid = 645
    "IntRouter19",       // moduleid = 646
    "IntRouter20",       // moduleid = 647
    "IntRouter21",       // moduleid = 648
    "IntRouter22",       // moduleid = 649
    "IntRouter23",       // moduleid = 650
    "IntRouter24",       // moduleid = 651
    "IntRouter25",       // moduleid = 652
    "IntRouter26",       // moduleid = 653
    "IntRouter27",       // moduleid = 654
    "IntRouter28",       // moduleid = 655
    "IntRouter29",       // moduleid = 656
    "IntRouter30",       // moduleid = 657
    "IntRouter31",       // moduleid = 658
    "IntRouter32",       // moduleid = 659
    "IntRouter33",       // moduleid = 660
    "IntRouter34",       // moduleid = 661
    "IntRouter35",       // moduleid = 662
    "Pinctrl0",          // moduleid = 663
    "Pinctrl1",          // moduleid = 664
    "Pinctrl2",          // moduleid = 665
    "Pinctrl3",          // moduleid = 666
    "Pinctrl4",          // moduleid = 667
    "Pinctrl5",          // moduleid = 668
    "Rtc1",              // moduleid = 669
    "Rtc2",              // moduleid = 670
    "Rtc3",              // moduleid = 671
    "Pinctrl6",          // moduleid = 672
    "Pinctrl7",          // moduleid = 673
    "Pinctrl8",          // moduleid = 674
    "Pinctrl9",          // moduleid = 675
    "Pinctrl10",         // moduleid = 676
    "Pinctrl11",         // moduleid = 677
    "Pinctrl12",         // moduleid = 678
    "Pinctrl13",         // moduleid = 679
    "Pinctrl14",         // moduleid = 680
    "Pinctrl15",         // moduleid = 681
    "Canfd2",            // moduleid = 682
    "Canfd3",            // moduleid = 683
    "Canfd4",            // moduleid = 684
    "Canfd5",            // moduleid = 685
    "Canfd6",            // moduleid = 686
    "Canfd7",            // moduleid = 687
    "Canfd8",            // moduleid = 688
    "Canfd9",            // moduleid = 689
    "Canfd10",           // moduleid = 690
    "Canfd11",           // moduleid = 691
    "Canfd12",           // moduleid = 692
    "Canfd13",           // moduleid = 693
    "Canfd14",           // moduleid = 694
    "Canfd15",           // moduleid = 695
    "Canfd16",           // moduleid = 696
    "Canfd17",           // moduleid = 697
    "Canfd18",           // moduleid = 698
    "Canfd19",           // moduleid = 699
    "Canfd20",           // moduleid = 700
    "Canfd21",           // moduleid = 701
    "Canfd22",           // moduleid = 702
    "Canfd23",           // moduleid = 703
    "Gpio4",             // moduleid = 704
    "Gpio5",             // moduleid = 705
    "Gpio6",             // moduleid = 706
    "Gpio7",             // moduleid = 707
    "Gpio8",             // moduleid = 708
    "Gpio9",             // moduleid = 709
    "Gpio10",            // moduleid = 710
    "Gpio11",            // moduleid = 711
    "Gpio12",            // moduleid = 712
    "Gpio13",            // moduleid = 713
    "Gpio14",            // moduleid = 714
    "Gpio15",            // moduleid = 715
    "Isp2",              // moduleid = 716
    "Isp3",              // moduleid = 717
    "Isp4",              // moduleid = 718
    "Isp5",              // moduleid = 719
    "Pmic1",             // moduleid = 720
    "Pmic2",             // moduleid = 721
    "Pmic3",             // moduleid = 722
    "Pmic4",             // moduleid = 723
    "Pmic5",             // moduleid = 724
    "Pmic6",             // moduleid = 725
    "Pmic7",             // moduleid = 726
    "Uart4",             // moduleid = 727
    "Uart5",             // moduleid = 728
    "Uart6",             // moduleid = 729
    "Uart7",             // moduleid = 730
    "Uart8",             // moduleid = 731
    "Uart9",             // moduleid = 732
    "Display0",          // moduleid = 733
    "Display1",          // moduleid = 734
    "Ynr1",              // moduleid = 735
    "Ynr2",              // moduleid = 736
    "Ynr3",              // moduleid = 737
    "L2dma0",            // moduleid = 738
    "Pvt4",              // moduleid = 739
    "Pvt5",              // moduleid = 740
    "Pvt6",              // moduleid = 741
    "Pvt7",              // moduleid = 742
    "Pvt8",              // moduleid = 743
    "Pvt9",              // moduleid = 744
    "Pvt10",             // moduleid = 745
    "Pvt11",             // moduleid = 746
    "Pvt12",             // moduleid = 747
    "Pvt13",             // moduleid = 748
    "Pvt14",             // moduleid = 749
    "Pvt15",             // moduleid = 750
    "Pvt16",             // moduleid = 751
    "Pvt17",             // moduleid = 752
    "Pvt18",             // moduleid = 753
    "Pvt19",             // moduleid = 754
    "A78ae14",           // moduleid = 755
    "A78ae15",           // moduleid = 756
    "A78ae16",           // moduleid = 757
    "A78ae17",           // moduleid = 758
    "A78ae18",           // moduleid = 759
    "A78ae19",           // moduleid = 760
    "Dsuae4",            // moduleid = 761
    "Dsuae5",            // moduleid = 762
    "Bpu3",              // moduleid = 763
    "Smmu8",             // moduleid = 764
    "Smmu9",             // moduleid = 765
    "Smmu10",            // moduleid = 766
    "Smmu11",            // moduleid = 767
    "Smmu12",            // moduleid = 768
    "Smmu13",            // moduleid = 769
    "Smmu14",            // moduleid = 770
    "Smmu15",            // moduleid = 771
    "Mailbox10",         // moduleid = 772
    "Mailbox11",         // moduleid = 773
    "Mailbox12",         // moduleid = 774
    "Mailbox13",         // moduleid = 775
    "Mailbox14",         // moduleid = 776
    "Mailbox15",         // moduleid = 777
    "Mailbox16",         // moduleid = 778
    "Mailbox17",         // moduleid = 779
    "Mailbox18",         // moduleid = 780
    "Mailbox19",         // moduleid = 781
    "Crc0",              // moduleid = 782
    "Crc1",              // moduleid = 783
    "Crc2",              // moduleid = 784
    "Ddr6",              // moduleid = 785
    "Ddr7",              // moduleid = 786
    "Ddr8",              // moduleid = 787
    "Ddr9",              // moduleid = 788
    "Ddr10",             // moduleid = 789
    "Ddr11",             // moduleid = 790
    "Ddr12",             // moduleid = 791
    "Ddr13",             // moduleid = 792
    "Ddr14",             // moduleid = 793
    "Ddr15",             // moduleid = 794
    "Clock36",           // moduleid = 795
    "Clock37",           // moduleid = 796
    "Clock38",           // moduleid = 797
    "Clock39",           // moduleid = 798
    "Clock40",           // moduleid = 799
    "Clock41",           // moduleid = 800
    "Clock42",           // moduleid = 801
    "Clock43",           // moduleid = 802
    "Clock44",           // moduleid = 803
    "Clock45",           // moduleid = 804
    "Clock46",           // moduleid = 805
    "Clock47",           // moduleid = 806
    "Clock48",           // moduleid = 807
    "Clock49",           // moduleid = 808
    "Clock50",           // moduleid = 809
    "Clock51",           // moduleid = 810
    "Clock52",           // moduleid = 811
    "Clock53",           // moduleid = 812
    "Clock54",           // moduleid = 813
    "Clock55",           // moduleid = 814
    "Clock56",           // moduleid = 815
    "Clock57",           // moduleid = 816
    "Clock58",           // moduleid = 817
    "Clock59",           // moduleid = 818
    "Clock60",           // moduleid = 819
    "Clock61",           // moduleid = 820
    "Clock62",           // moduleid = 821
    "Clock63",           // moduleid = 822
    "Clock64",           // moduleid = 823
    "Clock65",           // moduleid = 824
    "Clock66",           // moduleid = 825
    "Clock67",           // moduleid = 826
    "Clock68",           // moduleid = 827
    "Clock69",           // moduleid = 828
    "Clock70",           // moduleid = 829
    "Clock71",           // moduleid = 830
    "Subsysreg36",       // moduleid = 831
    "Subsysreg37",       // moduleid = 832
    "Subsysreg38",       // moduleid = 833
    "Subsysreg39",       // moduleid = 834
    "Subsysreg40",       // moduleid = 835
    "Subsysreg41",       // moduleid = 836
    "Subsysreg42",       // moduleid = 837
    "Subsysreg43",       // moduleid = 838
    "Subsysreg44",       // moduleid = 839
    "Subsysreg45",       // moduleid = 840
    "Subsysreg46",       // moduleid = 841
    "Subsysreg47",       // moduleid = 842
    "Subsysreg48",       // moduleid = 843
    "Subsysreg49",       // moduleid = 844
    "Subsysreg50",       // moduleid = 845
    "Subsysreg51",       // moduleid = 846
    "Subsysreg52",       // moduleid = 847
    "Subsysreg53",       // moduleid = 848
    "Subsysreg54",       // moduleid = 849
    "Subsysreg55",       // moduleid = 850
    "Subsysreg56",       // moduleid = 851
    "Subsysreg57",       // moduleid = 852
    "Subsysreg58",       // moduleid = 853
    "Subsysreg59",       // moduleid = 854
    "Subsysreg60",       // moduleid = 855
    "Subsysreg61",       // moduleid = 856
    "Subsysreg62",       // moduleid = 857
    "Subsysreg63",       // moduleid = 858
    "Subsysreg64",       // moduleid = 859
    "Subsysreg65",       // moduleid = 860
    "Subsysreg66",       // moduleid = 861
    "Subsysreg67",       // moduleid = 862
    "Subsysreg68",       // moduleid = 863
    "Subsysreg69",       // moduleid = 864
    "Subsysreg70",       // moduleid = 865
    "Subsysreg71",       // moduleid = 866
    "Cmm36",             // moduleid = 867
    "Cmm37",             // moduleid = 868
    "Cmm38",             // moduleid = 869
    "Cmm39",             // moduleid = 870
    "Cmm40",             // moduleid = 871
    "Cmm41",             // moduleid = 872
    "Cmm42",             // moduleid = 873
    "Cmm43",             // moduleid = 874
    "Cmm44",             // moduleid = 875
    "Cmm45",             // moduleid = 876
    "Cmm46",             // moduleid = 877
    "Cmm47",             // moduleid = 878
    "Cmm48",             // moduleid = 879
    "Cmm49",             // moduleid = 880
    "Cmm50",             // moduleid = 881
    "Cmm51",             // moduleid = 882
    "Cmm52",             // moduleid = 883
    "Cmm53",             // moduleid = 884
    "Cmm54",             // moduleid = 885
    "Cmm55",             // moduleid = 886
    "Cmm56",             // moduleid = 887
    "Cmm57",             // moduleid = 888
    "Cmm58",             // moduleid = 889
    "Cmm59",             // moduleid = 890
    "Cmm60",             // moduleid = 891
    "Cmm61",             // moduleid = 892
    "Cmm62",             // moduleid = 893
    "Cmm63",             // moduleid = 894
    "Cmm64",             // moduleid = 895
    "Cmm65",             // moduleid = 896
    "Cmm66",             // moduleid = 897
    "Cmm67",             // moduleid = 898
    "Cmm68",             // moduleid = 899
    "Cmm69",             // moduleid = 900
    "Cmm70",             // moduleid = 901
    "Cmm71",             // moduleid = 902
    "Uart10",            // moduleid = 903
    "Uart11",            // moduleid = 904
    "Uart12",            // moduleid = 905
    "Uart13",            // moduleid = 906
    "Uart14",            // moduleid = 907
    "Uart15",            // moduleid = 908
    "Pmic8",             // moduleid = 909
    "Pmic9",             // moduleid = 910
    "Pmic10",            // moduleid = 911
    "Pmic11",            // moduleid = 912
    "Pmic12",            // moduleid = 913
    "Pmic13",            // moduleid = 914
    "Pmic14",            // moduleid = 915
    "Pmic15",            // moduleid = 916
    "Litemmu1",          // moduleid = 917
    "Litemmu2",          // moduleid = 918
    "Litemmu3",          // moduleid = 919
    "Litemmu4",          // moduleid = 920
    "Litemmu5",          // moduleid = 921
    "Bdisolation4",      // moduleid = 922
    "Bdisolation5",      // moduleid = 923
    "Bdisolation6",      // moduleid = 924
    "Bdisolation7"       // moduleid = 925
};

char *event_name[EventId_Max + 1] = {
    "Invalid",
    "Parity Error",
    "Lockstep Error",
    "ReadBack Error",
    "Ecc1Bit Error",
    "Ecc2Bit Error",
    "IntMisinfo Error",
    "IntLatent Error",
    "SetInfo Error",
    "GetInfo Error",
    "Timeout Error",
    "Check(e.g.,status/data) Error",
    "Start Error",
    "Stop Error",
    "Calc Error",
    "Fetch Resource Error",
    "Open or Create Error",
    "Close or Destroy Error",
    "Hardware Status Error",
    "Data Error",
    "Bus Hang Error",
    "Authority(e.g.,firewall) Error",
    "Out Of Range Error",
    "Send Error",
    "Recv Error",
    "Inject Error Fail",
    "Resource Error",
    "Sequence Error",
    "Irq Error",
    "Lost Heart Error",
    "Voltage Error",
    "Temprature Error",
    "Ack Error",
    "Protocol Error",
    "Dma Error",
    "Fifo Error",
    "IP Status Mismatch Error",
    "Noc Error",
    "Top Error",
    "Wachdog Rst Error",
    "Double Type Error",
    "Vdsp0 Software Error",
    "Vdsp1 Software Error",
    "RASDP Error",
    "Link State Error",
    "RS Error",
    "Reg Acess Error",
    "Aer Correct Error",
    "Aer UnCorrect Error",
    "Dual Check Error",
    "Unregister Handler Error",
    "Selfcheck Fail",
    "R52P Error",
    "A78Ae Error",
    "Clear Error",
    "Bpu Error",
    "Period Check Fail",
#ifdef __linux__
#else
    "Irq Mismatch",
    "Irq Lantency",
    "Irq High Frequency",
    "Mask Reg Error"
#endif
};

char * event_level_name[3] = {
    "Wrong_LEVEL",
    "Non-Critical Fault",
    "Critical Fault"
};

char * event_status_name[3] = {
    "Wrong_status",
    "Event Occure",
    "Event Fixed"
};

#if defined(CONFIG_ARCH_HOBOT_SOC_SIGIE)
char * fchmid_name[FchmId_Mcu + 1] = {
    "Invalid sys",
    "Cmn sys",
    "Video sys",
    "Vdsp sys",
    "Media_Bottom sys",
    "Media_Top sys",
    "Peri sys",
    "Hsi sys",
    "Gpu sys",
    "Ddr2 sys",
    "Ddr1 sys",
    "Ddr0 sys",
    "Cpe0 sys",
    "Cpe1 sys",
    "Cpe_Lite sys",
    "Cam sys",
    "Bpu sys",
    "Bpu_Hpy sys",
    "Bpu_Vm1 sys",
    "Bpu_Vm0 sys",
    "Bpu_Pwr sys",
    "Cpu_Mp4 sys",
    "Cpu_Mp2 sys",
};
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIP)
char * fchmid_name[FchmId_Mcu + 1] = {
    "Invalid sys",
    "Gicd sys",
    "L2sram3 sys",
    "L2sram3_Pwr sys",
    "L2sram2 sys",
    "L2sram2_Pwr sys",
    "L2sram1 sys",
    "L2sram1_Pwr sys",
    "L2sram0 sys",
    "L2sram0_Pwr sys",
    "Cmn sys",
    "Video sys",
    "Vdsp1 sys",
    "Vdsp1_Pwr sys",
    "Vdsp0 sys",
    "Vdsp0_Pwr sys",
    "Media_Bot sys",
    "Media_Top sys",
    "Peri sys",
    "Hsi sys",
    "Gpu sys",
    "Ddr3_Pwr sys",
    "Ddr3_Main sys",
    "Ddr3_Top0 sys",
    "Ddr3_Top1 sys",
    "Ddr2_Pwr sys",
    "Ddr2_Main sys",
    "Ddr2_Top0 sys",
    "Ddr2_Top1 sys",
    "Ddr1_Pwr sys",
    "Ddr1_Main sys",
    "Ddr1_Top0 sys",
    "Ddr1_Top1 sys",
    "Ddr0_Pwr sys",
    "Ddr0_Main sys",
    "Ddr0_Top0 sys",
    "Ddr0_Top1 sys",
    "Cpe0 sys",
    "Cpe1 sys",
    "Cpe2 sys",
    "Cpe3 sys",
    "Cpe_Lite sys",
    "Cam sys",
    "Bpu3 sys",
    "Bpu3_Hpy sys",
    "Bpu3_Vm1 sys",
    "Bpu3_Vm0 sys",
    "Bpu3_Pwr sys",
    "Bpu2 sys",
    "Bpu2_Hpy sys",
    "Bpu2_Vm1 sys",
    "Bpu2_Vm0 sys",
    "Bpu2_Pwr sys",
    "Bpu1 sys",
    "Bpu1_Hpy sys",
    "Bpu1_Vm1 sys",
    "Bpu1_Vm0 sys",
    "Bpu1_Pwr sys",
    "Bpu0 sys",
    "Bpu0_Hpy sys",
    "Bpu0_Vm1 sys",
    "Bpu0_Vm0 sys",
    "Bpu0_Pwr sys",
    "Mp4_Sys3 sys",
    "Mp4_Sys3_Pwr sys",
    "Mp4_Sys2 sys",
    "Mp4_Sys2_Pwr sys",
    "Mp4_Sys1 sys",
    "Mp4_Sys1_Pwr sys",
    "Mp4_Sys0 sys",
    "Mp4_Sys0_Pwr sys",
    "Mp2_Sys sys",
    "Mp2_Sys_Pwr sys",
    "Mcu sys",
};
#elif defined(CONFIG_ARCH_HOBOT_SOC_SIGIB)
char * fchmid_name[FchmId_Mcu + 1] = {
    "Invalid sys",
    "Noc sys",
    "Rsved2 sys",
    "Rsved3 sys",
    "Bpu_Sys sys",
    "Bpu_Top sys",
    "Cpe sys",
    "Cam sys",
    "Rsved4 sys",
    "Peri sys",
    "Vdsp sys",
    "Mcu sys",
    "Cpu_Mp4 sys",
};
#endif
