/**
 * @file        snps_ddrctl_reg.h
 * @brief       Register bit field and macro define header file
 * @details     Corresponding to DesignWare lpddr5/4/4x memory controller 1.20a-lca00 spec register
 * @author      yuewen@horizon.ai
 * @date        2024-05-16
 * @version     v1.0.0
 * @copyright   Copyright (C) 2024 Horizon Robotics Inc.
 * @NO{S03E04C02}
 * @ASIL{D}
 */
#ifndef SNPS_DDRCTL_REG_H_
#define SNPS_DDRCTL_REG_H_
/*********************************************************************
 ******************************* Headers  ****************************
 *********************************************************************/
#include <stdint.h>

/*********************************************************************
 ******************* Macro Enumeration Definition  *******************
 *********************************************************************/
// DDRCTL Full Register
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG0_OFFSET              0x0
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG1_OFFSET              0x4
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG2_OFFSET              0x8
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG3_OFFSET              0xc
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG4_OFFSET              0x10
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG5_OFFSET              0x14
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG6_OFFSET              0x18
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG7_OFFSET              0x1c
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG9_OFFSET              0x24
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG12_OFFSET             0x30
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG13_OFFSET             0x34
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG14_OFFSET             0x38
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG17_OFFSET             0x44
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG23_OFFSET             0x5c
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG24_OFFSET             0x60
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG25_OFFSET             0x64
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG30_OFFSET             0x78
#define DDRCTL_FREQ0_CH0_DRAMSET1TMG32_OFFSET             0x80
#define DDRCTL_FREQ0_CH0_INITMR0_OFFSET                   0x500
#define DDRCTL_FREQ0_CH0_INITMR1_OFFSET                   0x504
#define DDRCTL_FREQ0_CH0_INITMR2_OFFSET                   0x508
#define DDRCTL_FREQ0_CH0_INITMR3_OFFSET                   0x50c
#define DDRCTL_FREQ0_CH0_DFITMG0_OFFSET                   0x580
#define DDRCTL_FREQ0_CH0_DFITMG1_OFFSET                   0x584
#define DDRCTL_FREQ0_CH0_DFITMG2_OFFSET                   0x588
#define DDRCTL_FREQ0_CH0_DFITMG4_OFFSET                   0x590
#define DDRCTL_FREQ0_CH0_DFITMG5_OFFSET                   0x594
#define DDRCTL_FREQ0_CH0_DFILPTMG0_OFFSET                 0x5a0
#define DDRCTL_FREQ0_CH0_DFILPTMG1_OFFSET                 0x5a4
#define DDRCTL_FREQ0_CH0_DFIUPDTMG0_OFFSET                0x5a8
#define DDRCTL_FREQ0_CH0_DFIUPDTMG1_OFFSET                0x5ac
#define DDRCTL_FREQ0_CH0_DFIMSGTMG0_OFFSET                0x5b0
#define DDRCTL_FREQ0_CH0_DFIUPDTMG2_OFFSET                0x5b4
#define DDRCTL_FREQ0_CH0_RFSHSET1TMG0_OFFSET              0x600
#define DDRCTL_FREQ0_CH0_RFSHSET1TMG1_OFFSET              0x604
#define DDRCTL_FREQ0_CH0_RFSHSET1TMG2_OFFSET              0x608
#define DDRCTL_FREQ0_CH0_RFSHSET1TMG3_OFFSET              0x60c
#define DDRCTL_FREQ0_CH0_RFSHSET1TMG4_OFFSET              0x610
#define DDRCTL_FREQ0_CH0_RFSHSET1TMG5_OFFSET              0x614
#define DDRCTL_FREQ0_CH0_RFMSET1TMG0_OFFSET               0x650
#define DDRCTL_FREQ0_CH0_ZQSET1TMG0_OFFSET                0x800
#define DDRCTL_FREQ0_CH0_ZQSET1TMG1_OFFSET                0x804
#define DDRCTL_FREQ0_CH0_ZQSET1TMG2_OFFSET                0x808
#define DDRCTL_FREQ0_CH0_DQSOSCCTL0_OFFSET                0xa80
#define DDRCTL_FREQ0_CH0_DERATEINT_OFFSET                 0xb00
#define DDRCTL_FREQ0_CH0_DERATEVAL0_OFFSET                0xb04
#define DDRCTL_FREQ0_CH0_DERATEVAL1_OFFSET                0xb08
#define DDRCTL_FREQ0_CH0_HWLPTMG0_OFFSET                  0xb80
#define DDRCTL_FREQ0_CH0_SCHEDTMG0_OFFSET                 0xc00
#define DDRCTL_FREQ0_CH0_PERFHPR1_OFFSET                  0xc80
#define DDRCTL_FREQ0_CH0_PERFLPR1_OFFSET                  0xc84
#define DDRCTL_FREQ0_CH0_PERFWR1_OFFSET                   0xc88
#define DDRCTL_FREQ0_CH0_TMGCFG_OFFSET                    0xd00
#define DDRCTL_FREQ0_CH0_RANKTMG0_OFFSET                  0xd04
#define DDRCTL_FREQ0_CH0_RANKTMG1_OFFSET                  0xd08
#define DDRCTL_FREQ0_CH0_PWRTMG_OFFSET                    0xd0c
#define DDRCTL_FREQ0_CH0_LNKECCCTL0_OFFSET                0xd80
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG0_OFFSET              0x1000
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG1_OFFSET              0x1004
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG2_OFFSET              0x1008
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG3_OFFSET              0x100c
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG4_OFFSET              0x1010
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG5_OFFSET              0x1014
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG6_OFFSET              0x1018
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG7_OFFSET              0x101c
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG9_OFFSET              0x1024
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG12_OFFSET             0x1030
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG13_OFFSET             0x1034
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG14_OFFSET             0x1038
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG17_OFFSET             0x1044
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG23_OFFSET             0x105c
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG24_OFFSET             0x1060
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG25_OFFSET             0x1064
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG30_OFFSET             0x1078
#define DDRCTL_FREQ0_CH1_DRAMSET1TMG32_OFFSET             0x1080
#define DDRCTL_FREQ0_CH1_INITMR0_OFFSET                   0x1500
#define DDRCTL_FREQ0_CH1_INITMR1_OFFSET                   0x1504
#define DDRCTL_FREQ0_CH1_INITMR2_OFFSET                   0x1508
#define DDRCTL_FREQ0_CH1_INITMR3_OFFSET                   0x150c
#define DDRCTL_FREQ0_CH1_DFITMG0_OFFSET                   0x1580
#define DDRCTL_FREQ0_CH1_DFITMG1_OFFSET                   0x1584
#define DDRCTL_FREQ0_CH1_DFITMG2_OFFSET                   0x1588
#define DDRCTL_FREQ0_CH1_DFITMG4_OFFSET                   0x1590
#define DDRCTL_FREQ0_CH1_DFITMG5_OFFSET                   0x1594
#define DDRCTL_FREQ0_CH1_DFILPTMG0_OFFSET                 0x15a0
#define DDRCTL_FREQ0_CH1_DFILPTMG1_OFFSET                 0x15a4
#define DDRCTL_FREQ0_CH1_DFIUPDTMG0_OFFSET                0x15a8
#define DDRCTL_FREQ0_CH1_DFIUPDTMG1_OFFSET                0x15ac
#define DDRCTL_FREQ0_CH1_DFIMSGTMG0_OFFSET                0x15b0
#define DDRCTL_FREQ0_CH1_DFIUPDTMG2_OFFSET                0x15b4
#define DDRCTL_FREQ0_CH1_RFSHSET1TMG0_OFFSET              0x1600
#define DDRCTL_FREQ0_CH1_RFSHSET1TMG1_OFFSET              0x1604
#define DDRCTL_FREQ0_CH1_RFSHSET1TMG2_OFFSET              0x1608
#define DDRCTL_FREQ0_CH1_RFSHSET1TMG3_OFFSET              0x160c
#define DDRCTL_FREQ0_CH1_RFSHSET1TMG4_OFFSET              0x1610
#define DDRCTL_FREQ0_CH1_RFSHSET1TMG5_OFFSET              0x1614
#define DDRCTL_FREQ0_CH1_RFMSET1TMG0_OFFSET               0x1650
#define DDRCTL_FREQ0_CH1_ZQSET1TMG0_OFFSET                0x1800
#define DDRCTL_FREQ0_CH1_ZQSET1TMG1_OFFSET                0x1804
#define DDRCTL_FREQ0_CH1_ZQSET1TMG2_OFFSET                0x1808
#define DDRCTL_FREQ0_CH1_DQSOSCCTL0_OFFSET                0x1a80
#define DDRCTL_FREQ0_CH1_DERATEINT_OFFSET                 0x1b00
#define DDRCTL_FREQ0_CH1_DERATEVAL0_OFFSET                0x1b04
#define DDRCTL_FREQ0_CH1_DERATEVAL1_OFFSET                0x1b08
#define DDRCTL_FREQ0_CH1_HWLPTMG0_OFFSET                  0x1b80
#define DDRCTL_FREQ0_CH1_SCHEDTMG0_OFFSET                 0x1c00
#define DDRCTL_FREQ0_CH1_PERFHPR1_OFFSET                  0x1c80
#define DDRCTL_FREQ0_CH1_PERFLPR1_OFFSET                  0x1c84
#define DDRCTL_FREQ0_CH1_PERFWR1_OFFSET                   0x1c88
#define DDRCTL_FREQ0_CH1_TMGCFG_OFFSET                    0x1d00
#define DDRCTL_FREQ0_CH1_RANKTMG0_OFFSET                  0x1d04
#define DDRCTL_FREQ0_CH1_RANKTMG1_OFFSET                  0x1d08
#define DDRCTL_FREQ0_CH1_PWRTMG_OFFSET                    0x1d0c
#define DDRCTL_FREQ0_CH1_LNKECCCTL0_OFFSET                0x1d80
#define DDRCTL_CH0_MSTR0_OFFSET                           0x10000
#define DDRCTL_CH0_MSTR2_OFFSET                           0x10008
#define DDRCTL_CH0_MSTR4_OFFSET                           0x10010
#define DDRCTL_CH0_STAT_OFFSET                            0x10014
#define DDRCTL_CH0_MRCTRL0_OFFSET                         0x10080
#define DDRCTL_CH0_MRCTRL1_OFFSET                         0x10084
#define DDRCTL_CH0_MRSTAT_OFFSET                          0x10090
#define DDRCTL_CH0_MRRDATA0_OFFSET                        0x10094
#define DDRCTL_CH0_MRRDATA1_OFFSET                        0x10098
#define DDRCTL_CH0_DERATECTL0_OFFSET                      0x10100
#define DDRCTL_CH0_DERATECTL1_OFFSET                      0x10104
#define DDRCTL_CH0_DERATECTL2_OFFSET                      0x10108
#define DDRCTL_CH0_DERATECTL5_OFFSET                      0x10114
#define DDRCTL_CH0_DERATECTL6_OFFSET                      0x10118
#define DDRCTL_CH0_DERATESTAT0_OFFSET                     0x1011c
#define DDRCTL_CH0_DERATEDBGCTL_OFFSET                    0x10124
#define DDRCTL_CH0_DERATEDBGSTAT_OFFSET                   0x10128
#define DDRCTL_CH0_PWRCTL_OFFSET                          0x10180
#define DDRCTL_CH0_HWLPCTL_OFFSET                         0x10184
#define DDRCTL_CH0_CLKGATECTL_OFFSET                      0x1018c
#define DDRCTL_CH0_RFSHMOD0_OFFSET                        0x10200
#define DDRCTL_CH0_RFSHCTL0_OFFSET                        0x10208
#define DDRCTL_CH0_RFMMOD0_OFFSET                         0x10220
#define DDRCTL_CH0_RFMCTL_OFFSET                          0x10228
#define DDRCTL_CH0_RFMSTAT_OFFSET                         0x1022c
#define DDRCTL_CH0_ZQCTL0_OFFSET                          0x10280
#define DDRCTL_CH0_ZQCTL1_OFFSET                          0x10284
#define DDRCTL_CH0_ZQCTL2_OFFSET                          0x10288
#define DDRCTL_CH0_ZQSTAT_OFFSET                          0x1028c
#define DDRCTL_CH0_DQSOSCRUNTIME_OFFSET                   0x10300
#define DDRCTL_CH0_DQSOSCSTAT0_OFFSET                     0x10304
#define DDRCTL_CH0_DQSOSCCFG0_OFFSET                      0x10308
#define DDRCTL_CH0_SCHED0_OFFSET                          0x10380
#define DDRCTL_CH0_SCHED1_OFFSET                          0x10384
#define DDRCTL_CH0_SCHED3_OFFSET                          0x1038c
#define DDRCTL_CH0_SCHED4_OFFSET                          0x10390
#define DDRCTL_CH0_SCHED5_OFFSET                          0x10394
#define DDRCTL_CH0_HWFFCCTL_OFFSET                        0x10400
#define DDRCTL_CH0_HWFFCSTAT_OFFSET                       0x10404
#define DDRCTL_CH0_DFILPCFG0_OFFSET                       0x10500
#define DDRCTL_CH0_DFIUPD0_OFFSET                         0x10508
#define DDRCTL_CH0_DFIMISC_OFFSET                         0x10510
#define DDRCTL_CH0_DFISTAT_OFFSET                         0x10514
#define DDRCTL_CH0_DFIPHYMSTR_OFFSET                      0x10518
#define DDRCTL_CH0_DFI0MSGCTL0_OFFSET                     0x10520
#define DDRCTL_CH0_DFI0MSGSTAT0_OFFSET                    0x10524
#define DDRCTL_CH0_POISONCFG_OFFSET                       0x10580
#define DDRCTL_CH0_POISONSTAT_OFFSET                      0x10584
#define DDRCTL_CH0_ECCCFG0_OFFSET                         0x10600
#define DDRCTL_CH0_ECCCFG1_OFFSET                         0x10604
#define DDRCTL_CH0_ECCSTAT_OFFSET                         0x10608
#define DDRCTL_CH0_ECCCTL_OFFSET                          0x1060c
#define DDRCTL_CH0_ECCERRCNT_OFFSET                       0x10610
#define DDRCTL_CH0_ECCCADDR0_OFFSET                       0x10614
#define DDRCTL_CH0_ECCCADDR1_OFFSET                       0x10618
#define DDRCTL_CH0_ECCCSYN0_OFFSET                        0x1061c
#define DDRCTL_CH0_ECCCSYN1_OFFSET                        0x10620
#define DDRCTL_CH0_ECCCSYN2_OFFSET                        0x10624
#define DDRCTL_CH0_ECCBITMASK0_OFFSET                     0x10628
#define DDRCTL_CH0_ECCBITMASK1_OFFSET                     0x1062c
#define DDRCTL_CH0_ECCBITMASK2_OFFSET                     0x10630
#define DDRCTL_CH0_ECCUADDR0_OFFSET                       0x10634
#define DDRCTL_CH0_ECCUADDR1_OFFSET                       0x10638
#define DDRCTL_CH0_ECCUSYN0_OFFSET                        0x1063c
#define DDRCTL_CH0_ECCUSYN1_OFFSET                        0x10640
#define DDRCTL_CH0_ECCUSYN2_OFFSET                        0x10644
#define DDRCTL_CH0_ECCPOISONADDR0_OFFSET                  0x10648
#define DDRCTL_CH0_ECCPOISONADDR1_OFFSET                  0x1064c
#define DDRCTL_CH0_ECCAPSTAT_OFFSET                       0x10664
#define DDRCTL_CH0_OCPARCFG0_OFFSET                       0x10680
#define DDRCTL_CH0_OCPARCFG1_OFFSET                       0x10684
#define DDRCTL_CH0_OCPARSTAT0_OFFSET                      0x10688
#define DDRCTL_CH0_OCPARSTAT1_OFFSET                      0x1068c
#define DDRCTL_CH0_OCPARSTAT2_OFFSET                      0x10690
#define DDRCTL_CH0_OCPARSTAT3_OFFSET                      0x10694
#define DDRCTL_CH0_OCPARSTAT4_OFFSET                      0x10698
#define DDRCTL_CH0_OCPARSTAT5_OFFSET                      0x1069c
#define DDRCTL_CH0_OCPARSTAT6_OFFSET                      0x106a0
#define DDRCTL_CH0_OCPARSTAT7_OFFSET                      0x106a4
#define DDRCTL_CH0_OCPARSTAT8_OFFSET                      0x106a8
#define DDRCTL_CH0_OCSAPCFG0_OFFSET                       0x106b0
#define DDRCTL_CH0_OCECCCFG0_OFFSET                       0x10700
#define DDRCTL_CH0_OCECCCFG1_OFFSET                       0x10704
#define DDRCTL_CH0_OCECCSTAT0_OFFSET                      0x10708
#define DDRCTL_CH0_OCECCSTAT1_OFFSET                      0x1070c
#define DDRCTL_CH0_OCECCSTAT2_OFFSET                      0x10710
#define DDRCTL_CH0_OCCAPCFG_OFFSET                        0x10780
#define DDRCTL_CH0_OCCAPSTAT_OFFSET                       0x10784
#define DDRCTL_CH0_OCCAPCFG1_OFFSET                       0x10788
#define DDRCTL_CH0_OCCAPSTAT1_OFFSET                      0x1078c
#define DDRCTL_CH0_OCCAPCFG2_OFFSET                       0x10790
#define DDRCTL_CH0_OCCAPSTAT2_OFFSET                      0x10794
#define DDRCTL_CH0_REGPARCFG_OFFSET                       0x10880
#define DDRCTL_CH0_REGPARSTAT_OFFSET                      0x10884
#define DDRCTL_CH0_LNKECCCTL1_OFFSET                      0x10984
#define DDRCTL_CH0_LNKECCPOISONCTL0_OFFSET                0x10988
#define DDRCTL_CH0_LNKECCPOISONSTAT_OFFSET                0x1098c
#define DDRCTL_CH0_LNKECCINDEX_OFFSET                     0x10990
#define DDRCTL_CH0_LNKECCERRCNT0_OFFSET                   0x10994
#define DDRCTL_CH0_LNKECCERRSTAT_OFFSET                   0x10998
#define DDRCTL_CH0_OPCTRL0_OFFSET                         0x10b80
#define DDRCTL_CH0_OPCTRL1_OFFSET                         0x10b84
#define DDRCTL_CH0_OPCTRLCAM_OFFSET                       0x10b88
#define DDRCTL_CH0_OPCTRLCMD_OFFSET                       0x10b8c
#define DDRCTL_CH0_OPCTRLSTAT_OFFSET                      0x10b90
#define DDRCTL_CH0_OPCTRLCAM1_OFFSET                      0x10b94
#define DDRCTL_CH0_OPREFCTRL0_OFFSET                      0x10b98
#define DDRCTL_CH0_OPREFCTRL1_OFFSET                      0x10b9c
#define DDRCTL_CH0_OPREFSTAT0_OFFSET                      0x10ba0
#define DDRCTL_CH0_OPREFSTAT1_OFFSET                      0x10ba4
#define DDRCTL_CH0_SWCTL_OFFSET                           0x10c80
#define DDRCTL_CH0_SWSTAT_OFFSET                          0x10c84
#define DDRCTL_CH0_RANKCTL_OFFSET                         0x10c90
#define DDRCTL_CH0_DBICTL_OFFSET                          0x10c94
#define DDRCTL_CH0_ODTMAP_OFFSET                          0x10c9c
#define DDRCTL_CH0_DATACTL0_OFFSET                        0x10ca0
#define DDRCTL_CH0_SWCTLSTATIC_OFFSET                     0x10ca4
#define DDRCTL_CH0_INITTMG0_OFFSET                        0x10d00
#define DDRCTL_CH0_PPT2CTRL0_OFFSET                       0x10f00
#define DDRCTL_CH0_PPT2STAT0_OFFSET                       0x10f10
#define DDRCTL_CH0_DDRCTL_CH0TL_VER_NUMBER_OFFSET         0x10ff8
#define DDRCTL_CH0_DDRCTL_CH0TL_VER_TYPE_OFFSET           0x10ffc
#define DDRCTL_CH1_MSTR4_OFFSET                           0x11010
#define DDRCTL_CH1_STAT_OFFSET                            0x11014
#define DDRCTL_CH1_MRCTRL0_OFFSET                         0x11080
#define DDRCTL_CH1_MRCTRL1_OFFSET                         0x11084
#define DDRCTL_CH1_MRSTAT_OFFSET                          0x11090
#define DDRCTL_CH1_MRRDATA0_OFFSET                        0x11094
#define DDRCTL_CH1_MRRDATA1_OFFSET                        0x11098
#define DDRCTL_CH1_DERATECTL5_OFFSET                      0x11114
#define DDRCTL_CH1_DERATESTAT0_OFFSET                     0x1111c
#define DDRCTL_CH1_DERATEDBGCTL_OFFSET                    0x11124
#define DDRCTL_CH1_DERATEDBGSTAT_OFFSET                   0x11128
#define DDRCTL_CH1_PWRCTL_OFFSET                          0x11180
#define DDRCTL_CH1_HWLPCTL_OFFSET                         0x11184
#define DDRCTL_CH1_ZQCTL1_OFFSET                          0x11284
#define DDRCTL_CH1_ZQSTAT_OFFSET                          0x1128c
#define DDRCTL_CH1_DQSOSCSTAT0_OFFSET                     0x11304
#define DDRCTL_CH1_HWFFCSTAT_OFFSET                       0x11404
#define DDRCTL_CH1_DFISTAT_OFFSET                         0x11514
#define DDRCTL_CH1_DFI0MSGCTL0_OFFSET                     0x11520
#define DDRCTL_CH1_DFI0MSGSTAT0_OFFSET                    0x11524
#define DDRCTL_CH1_ECCSTAT_OFFSET                         0x11608
#define DDRCTL_CH1_ECCCTL_OFFSET                          0x1160c
#define DDRCTL_CH1_ECCERRCNT_OFFSET                       0x11610
#define DDRCTL_CH1_ECCCADDR0_OFFSET                       0x11614
#define DDRCTL_CH1_ECCCADDR1_OFFSET                       0x11618
#define DDRCTL_CH1_ECCCSYN0_OFFSET                        0x1161c
#define DDRCTL_CH1_ECCCSYN1_OFFSET                        0x11620
#define DDRCTL_CH1_ECCCSYN2_OFFSET                        0x11624
#define DDRCTL_CH1_ECCBITMASK0_OFFSET                     0x11628
#define DDRCTL_CH1_ECCBITMASK1_OFFSET                     0x1162c
#define DDRCTL_CH1_ECCBITMASK2_OFFSET                     0x11630
#define DDRCTL_CH1_ECCUADDR0_OFFSET                       0x11634
#define DDRCTL_CH1_ECCUADDR1_OFFSET                       0x11638
#define DDRCTL_CH1_ECCUSYN0_OFFSET                        0x1163c
#define DDRCTL_CH1_ECCUSYN1_OFFSET                        0x11640
#define DDRCTL_CH1_ECCUSYN2_OFFSET                        0x11644
#define DDRCTL_CH1_ECCAPSTAT_OFFSET                       0x11664
#define DDRCTL_CH1_OCPARCFG0_OFFSET                       0x11680
#define DDRCTL_CH1_OCPARSTAT2_OFFSET                      0x11690
#define DDRCTL_CH1_OCCAPCFG1_OFFSET                       0x11788
#define DDRCTL_CH1_OCCAPSTAT1_OFFSET                      0x1178c
#define DDRCTL_CH1_OCCAPCFG2_OFFSET                       0x11790
#define DDRCTL_CH1_OCCAPSTAT2_OFFSET                      0x11794
#define DDRCTL_CH1_LNKECCCTL1_OFFSET                      0x11984
#define DDRCTL_CH1_LNKECCPOISONCTL0_OFFSET                0x11988
#define DDRCTL_CH1_LNKECCPOISONSTAT_OFFSET                0x1198c
#define DDRCTL_CH1_LNKECCINDEX_OFFSET                     0x11990
#define DDRCTL_CH1_LNKECCERRCNT0_OFFSET                   0x11994
#define DDRCTL_CH1_LNKECCERRSTAT_OFFSET                   0x11998
#define DDRCTL_CH1_OPCTRL1_OFFSET                         0x11b84
#define DDRCTL_CH1_OPCTRLCAM_OFFSET                       0x11b88
#define DDRCTL_CH1_OPCTRLCMD_OFFSET                       0x11b8c
#define DDRCTL_CH1_OPCTRLSTAT_OFFSET                      0x11b90
#define DDRCTL_CH1_OPCTRLCAM1_OFFSET                      0x11b94
#define DDRCTL_CH1_OPREFCTRL0_OFFSET                      0x11b98
#define DDRCTL_CH1_OPREFCTRL1_OFFSET                      0x11b9c
#define DDRCTL_CH1_OPREFSTAT0_OFFSET                      0x11ba0
#define DDRCTL_CH1_OPREFSTAT1_OFFSET                      0x11ba4
#define DDRCTL_CH1_DBICTL_OFFSET                          0x11c94
#define DDRCTL_CH1_ODTMAP_OFFSET                          0x11c9c
#define DDRCTL_CH1_INITTMG0_OFFSET                        0x11d00
#define DDRCTL_PORT0_PCCFG_OFFSET                         0x20000
#define DDRCTL_PORT0_PCFGR_OFFSET                         0x20004
#define DDRCTL_PORT0_PCFGW_OFFSET                         0x20008
#define DDRCTL_PORT0_PCFGIDMASKCH0_OFFSET                 0x20010
#define DDRCTL_PORT0_PCFGIDVALUECH0_OFFSET                0x20014
#define DDRCTL_PORT0_PCFGIDMASKCH1_OFFSET                 0x20018
#define DDRCTL_PORT0_PCFGIDVALUECH1_OFFSET                0x2001c
#define DDRCTL_PORT0_PCFGIDMASKCH2_OFFSET                 0x20020
#define DDRCTL_PORT0_PCFGIDVALUECH2_OFFSET                0x20024
#define DDRCTL_PORT0_PCFGIDMASKCH3_OFFSET                 0x20028
#define DDRCTL_PORT0_PCFGIDVALUECH3_OFFSET                0x2002c
#define DDRCTL_PORT0_PCFGIDMASKCH4_OFFSET                 0x20030
#define DDRCTL_PORT0_PCFGIDVALUECH4_OFFSET                0x20034
#define DDRCTL_PORT0_PCFGIDMASKCH5_OFFSET                 0x20038
#define DDRCTL_PORT0_PCFGIDVALUECH5_OFFSET                0x2003c
#define DDRCTL_PORT0_PCFGIDMASKCH6_OFFSET                 0x20040
#define DDRCTL_PORT0_PCFGIDVALUECH6_OFFSET                0x20044
#define DDRCTL_PORT0_PCFGIDMASKCH7_OFFSET                 0x20048
#define DDRCTL_PORT0_PCFGIDVALUECH7_OFFSET                0x2004c
#define DDRCTL_PORT0_PCFGIDMASKCH8_OFFSET                 0x20050
#define DDRCTL_PORT0_PCFGIDVALUECH8_OFFSET                0x20054
#define DDRCTL_PORT0_PCFGIDMASKCH9_OFFSET                 0x20058
#define DDRCTL_PORT0_PCFGIDVALUECH9_OFFSET                0x2005c
#define DDRCTL_PORT0_PCFGIDMASKCH10_OFFSET                0x20060
#define DDRCTL_PORT0_PCFGIDVALUECH10_OFFSET               0x20064
#define DDRCTL_PORT0_PCFGIDMASKCH11_OFFSET                0x20068
#define DDRCTL_PORT0_PCFGIDVALUECH11_OFFSET               0x2006c
#define DDRCTL_PORT0_PCFGIDMASKCH12_OFFSET                0x20070
#define DDRCTL_PORT0_PCFGIDVALUECH12_OFFSET               0x20074
#define DDRCTL_PORT0_PCFGIDMASKCH13_OFFSET                0x20078
#define DDRCTL_PORT0_PCFGIDVALUECH13_OFFSET               0x2007c
#define DDRCTL_PORT0_PCFGIDMASKCH14_OFFSET                0x20080
#define DDRCTL_PORT0_PCFGIDVALUECH14_OFFSET               0x20084
#define DDRCTL_PORT0_PCFGIDMASKCH15_OFFSET                0x20088
#define DDRCTL_PORT0_PCFGIDVALUECH15_OFFSET               0x2008c
#define DDRCTL_PORT0_PCTRL_OFFSET                         0x20090
#define DDRCTL_PORT0_PCFGQOS0_OFFSET                      0x20094
#define DDRCTL_PORT0_PCFGQOS1_OFFSET                      0x20098
#define DDRCTL_PORT0_PCFGWQOS0_OFFSET                     0x2009c
#define DDRCTL_PORT0_PCFGWQOS1_OFFSET                     0x200a0
#define DDRCTL_PORT0_SARBASE0_OFFSET                      0x200c0
#define DDRCTL_PORT0_SARSIZE0_OFFSET                      0x200c4
#define DDRCTL_PORT0_SARBASE1_OFFSET                      0x200c8
#define DDRCTL_PORT0_SARSIZE1_OFFSET                      0x200cc
#define DDRCTL_PORT0_SARBASE2_OFFSET                      0x200d0
#define DDRCTL_PORT0_SARSIZE2_OFFSET                      0x200d4
#define DDRCTL_PORT0_SARBASE3_OFFSET                      0x200d8
#define DDRCTL_PORT0_SARSIZE3_OFFSET                      0x200dc
#define DDRCTL_PORT0_SBRCTL_OFFSET                        0x200e0
#define DDRCTL_PORT0_SBRSTAT_OFFSET                       0x200e4
#define DDRCTL_PORT0_SBRWDATA0_OFFSET                     0x200e8
#define DDRCTL_PORT0_SBRWDATA1_OFFSET                     0x200ec
#define DDRCTL_PORT0_SBRSTART0_OFFSET                     0x200f0
#define DDRCTL_PORT0_SBRSTART1_OFFSET                     0x200f4
#define DDRCTL_PORT0_SBRRANGE0_OFFSET                     0x200f8
#define DDRCTL_PORT0_SBRRANGE1_OFFSET                     0x200fc
#define DDRCTL_PORT0_SBRSTART0DCH1_OFFSET                 0x20100
#define DDRCTL_PORT0_SBRSTART1DCH1_OFFSET                 0x20104
#define DDRCTL_PORT0_SBRRANGE0DCH1_OFFSET                 0x20108
#define DDRCTL_PORT0_SBRRANGE1DCH1_OFFSET                 0x2010c
#define DDRCTL_PORT0_PDCH_OFFSET                          0x20110
#define DDRCTL_PORT0_PSTAT_OFFSET                         0x20114
#define DDRCTL_PORT1_PCCFG_OFFSET                         0x21000
#define DDRCTL_PORT1_PCFGR_OFFSET                         0x21004
#define DDRCTL_PORT1_PCFGW_OFFSET                         0x21008
#define DDRCTL_PORT1_PCFGIDMASKCH0_OFFSET                 0x21010
#define DDRCTL_PORT1_PCFGIDVALUECH0_OFFSET                0x21014
#define DDRCTL_PORT1_PCFGIDMASKCH1_OFFSET                 0x21018
#define DDRCTL_PORT1_PCFGIDVALUECH1_OFFSET                0x2101c
#define DDRCTL_PORT1_PCFGIDMASKCH2_OFFSET                 0x21020
#define DDRCTL_PORT1_PCFGIDVALUECH2_OFFSET                0x21024
#define DDRCTL_PORT1_PCFGIDMASKCH3_OFFSET                 0x21028
#define DDRCTL_PORT1_PCFGIDVALUECH3_OFFSET                0x2102c
#define DDRCTL_PORT1_PCFGIDMASKCH4_OFFSET                 0x21030
#define DDRCTL_PORT1_PCFGIDVALUECH4_OFFSET                0x21034
#define DDRCTL_PORT1_PCFGIDMASKCH5_OFFSET                 0x21038
#define DDRCTL_PORT1_PCFGIDVALUECH5_OFFSET                0x2103c
#define DDRCTL_PORT1_PCFGIDMASKCH6_OFFSET                 0x21040
#define DDRCTL_PORT1_PCFGIDVALUECH6_OFFSET                0x21044
#define DDRCTL_PORT1_PCFGIDMASKCH7_OFFSET                 0x21048
#define DDRCTL_PORT1_PCFGIDVALUECH7_OFFSET                0x2104c
#define DDRCTL_PORT1_PCFGIDMASKCH8_OFFSET                 0x21050
#define DDRCTL_PORT1_PCFGIDVALUECH8_OFFSET                0x21054
#define DDRCTL_PORT1_PCFGIDMASKCH9_OFFSET                 0x21058
#define DDRCTL_PORT1_PCFGIDVALUECH9_OFFSET                0x2105c
#define DDRCTL_PORT1_PCFGIDMASKCH10_OFFSET                0x21060
#define DDRCTL_PORT1_PCFGIDVALUECH10_OFFSET               0x21064
#define DDRCTL_PORT1_PCFGIDMASKCH11_OFFSET                0x21068
#define DDRCTL_PORT1_PCFGIDVALUECH11_OFFSET               0x2106c
#define DDRCTL_PORT1_PCFGIDMASKCH12_OFFSET                0x21070
#define DDRCTL_PORT1_PCFGIDVALUECH12_OFFSET               0x21074
#define DDRCTL_PORT1_PCFGIDMASKCH13_OFFSET                0x21078
#define DDRCTL_PORT1_PCFGIDVALUECH13_OFFSET               0x2107c
#define DDRCTL_PORT1_PCFGIDMASKCH14_OFFSET                0x21080
#define DDRCTL_PORT1_PCFGIDVALUECH14_OFFSET               0x21084
#define DDRCTL_PORT1_PCFGIDMASKCH15_OFFSET                0x21088
#define DDRCTL_PORT1_PCFGIDVALUECH15_OFFSET               0x2108c
#define DDRCTL_PORT1_PCTRL_OFFSET                         0x21090
#define DDRCTL_PORT1_PCFGQOS0_OFFSET                      0x21094
#define DDRCTL_PORT1_PCFGQOS1_OFFSET                      0x21098
#define DDRCTL_PORT1_PCFGWQOS0_OFFSET                     0x2109c
#define DDRCTL_PORT1_PCFGWQOS1_OFFSET                     0x210a0
#define DDRCTL_PORT1_SARBASE0_OFFSET                      0x210c0
#define DDRCTL_PORT1_SARSIZE0_OFFSET                      0x210c4
#define DDRCTL_PORT1_SARBASE1_OFFSET                      0x210c8
#define DDRCTL_PORT1_SARSIZE1_OFFSET                      0x210cc
#define DDRCTL_PORT1_SARBASE2_OFFSET                      0x210d0
#define DDRCTL_PORT1_SARSIZE2_OFFSET                      0x210d4
#define DDRCTL_PORT1_SARBASE3_OFFSET                      0x210d8
#define DDRCTL_PORT1_SARSIZE3_OFFSET                      0x210dc
#define DDRCTL_PORT1_SBRCTL_OFFSET                        0x210e0
#define DDRCTL_PORT1_SBRSTAT_OFFSET                       0x210e4
#define DDRCTL_PORT1_SBRWDATA0_OFFSET                     0x210e8
#define DDRCTL_PORT1_SBRWDATA1_OFFSET                     0x210ec
#define DDRCTL_PORT1_SBRSTART0_OFFSET                     0x210f0
#define DDRCTL_PORT1_SBRSTART1_OFFSET                     0x210f4
#define DDRCTL_PORT1_SBRRANGE0_OFFSET                     0x210f8
#define DDRCTL_PORT1_SBRRANGE1_OFFSET                     0x210fc
#define DDRCTL_PORT1_SBRSTART0DCH1_OFFSET                 0x21100
#define DDRCTL_PORT1_SBRSTART1DCH1_OFFSET                 0x21104
#define DDRCTL_PORT1_SBRRANGE0DCH1_OFFSET                 0x21108
#define DDRCTL_PORT1_SBRRANGE1DCH1_OFFSET                 0x2110c
#define DDRCTL_PORT1_PDCH_OFFSET                          0x21110
#define DDRCTL_PORT1_PSTAT_OFFSET                         0x21114
#define DDRCTL_PORT2_PCCFG_OFFSET                         0x22000
#define DDRCTL_PORT2_PCFGR_OFFSET                         0x22004
#define DDRCTL_PORT2_PCFGW_OFFSET                         0x22008
#define DDRCTL_PORT2_PCFGIDMASKCH0_OFFSET                 0x22010
#define DDRCTL_PORT2_PCFGIDVALUECH0_OFFSET                0x22014
#define DDRCTL_PORT2_PCFGIDMASKCH1_OFFSET                 0x22018
#define DDRCTL_PORT2_PCFGIDVALUECH1_OFFSET                0x2201c
#define DDRCTL_PORT2_PCFGIDMASKCH2_OFFSET                 0x22020
#define DDRCTL_PORT2_PCFGIDVALUECH2_OFFSET                0x22024
#define DDRCTL_PORT2_PCFGIDMASKCH3_OFFSET                 0x22028
#define DDRCTL_PORT2_PCFGIDVALUECH3_OFFSET                0x2202c
#define DDRCTL_PORT2_PCFGIDMASKCH4_OFFSET                 0x22030
#define DDRCTL_PORT2_PCFGIDVALUECH4_OFFSET                0x22034
#define DDRCTL_PORT2_PCFGIDMASKCH5_OFFSET                 0x22038
#define DDRCTL_PORT2_PCFGIDVALUECH5_OFFSET                0x2203c
#define DDRCTL_PORT2_PCFGIDMASKCH6_OFFSET                 0x22040
#define DDRCTL_PORT2_PCFGIDVALUECH6_OFFSET                0x22044
#define DDRCTL_PORT2_PCFGIDMASKCH7_OFFSET                 0x22048
#define DDRCTL_PORT2_PCFGIDVALUECH7_OFFSET                0x2204c
#define DDRCTL_PORT2_PCFGIDMASKCH8_OFFSET                 0x22050
#define DDRCTL_PORT2_PCFGIDVALUECH8_OFFSET                0x22054
#define DDRCTL_PORT2_PCFGIDMASKCH9_OFFSET                 0x22058
#define DDRCTL_PORT2_PCFGIDVALUECH9_OFFSET                0x2205c
#define DDRCTL_PORT2_PCFGIDMASKCH10_OFFSET                0x22060
#define DDRCTL_PORT2_PCFGIDVALUECH10_OFFSET               0x22064
#define DDRCTL_PORT2_PCFGIDMASKCH11_OFFSET                0x22068
#define DDRCTL_PORT2_PCFGIDVALUECH11_OFFSET               0x2206c
#define DDRCTL_PORT2_PCFGIDMASKCH12_OFFSET                0x22070
#define DDRCTL_PORT2_PCFGIDVALUECH12_OFFSET               0x22074
#define DDRCTL_PORT2_PCFGIDMASKCH13_OFFSET                0x22078
#define DDRCTL_PORT2_PCFGIDVALUECH13_OFFSET               0x2207c
#define DDRCTL_PORT2_PCFGIDMASKCH14_OFFSET                0x22080
#define DDRCTL_PORT2_PCFGIDVALUECH14_OFFSET               0x22084
#define DDRCTL_PORT2_PCFGIDMASKCH15_OFFSET                0x22088
#define DDRCTL_PORT2_PCFGIDVALUECH15_OFFSET               0x2208c
#define DDRCTL_PORT2_PCTRL_OFFSET                         0x22090
#define DDRCTL_PORT2_PCFGQOS0_OFFSET                      0x22094
#define DDRCTL_PORT2_PCFGQOS1_OFFSET                      0x22098
#define DDRCTL_PORT2_PCFGWQOS0_OFFSET                     0x2209c
#define DDRCTL_PORT2_PCFGWQOS1_OFFSET                     0x220a0
#define DDRCTL_PORT2_SARBASE0_OFFSET                      0x220c0
#define DDRCTL_PORT2_SARSIZE0_OFFSET                      0x220c4
#define DDRCTL_PORT2_SARBASE1_OFFSET                      0x220c8
#define DDRCTL_PORT2_SARSIZE1_OFFSET                      0x220cc
#define DDRCTL_PORT2_SARBASE2_OFFSET                      0x220d0
#define DDRCTL_PORT2_SARSIZE2_OFFSET                      0x220d4
#define DDRCTL_PORT2_SARBASE3_OFFSET                      0x220d8
#define DDRCTL_PORT2_SARSIZE3_OFFSET                      0x220dc
#define DDRCTL_PORT2_SBRCTL_OFFSET                        0x220e0
#define DDRCTL_PORT2_SBRSTAT_OFFSET                       0x220e4
#define DDRCTL_PORT2_SBRWDATA0_OFFSET                     0x220e8
#define DDRCTL_PORT2_SBRWDATA1_OFFSET                     0x220ec
#define DDRCTL_PORT2_SBRSTART0_OFFSET                     0x220f0
#define DDRCTL_PORT2_SBRSTART1_OFFSET                     0x220f4
#define DDRCTL_PORT2_SBRRANGE0_OFFSET                     0x220f8
#define DDRCTL_PORT2_SBRRANGE1_OFFSET                     0x220fc
#define DDRCTL_PORT2_SBRSTART0DCH1_OFFSET                 0x22100
#define DDRCTL_PORT2_SBRSTART1DCH1_OFFSET                 0x22104
#define DDRCTL_PORT2_SBRRANGE0DCH1_OFFSET                 0x22108
#define DDRCTL_PORT2_SBRRANGE1DCH1_OFFSET                 0x2210c
#define DDRCTL_PORT2_PDCH_OFFSET                          0x22110
#define DDRCTL_PORT2_PSTAT_OFFSET                         0x22114
#define DDRCTL_PORT3_PCCFG_OFFSET                         0x23000
#define DDRCTL_PORT3_PCFGR_OFFSET                         0x23004
#define DDRCTL_PORT3_PCFGW_OFFSET                         0x23008
#define DDRCTL_PORT3_PCFGIDMASKCH0_OFFSET                 0x23010
#define DDRCTL_PORT3_PCFGIDVALUECH0_OFFSET                0x23014
#define DDRCTL_PORT3_PCFGIDMASKCH1_OFFSET                 0x23018
#define DDRCTL_PORT3_PCFGIDVALUECH1_OFFSET                0x2301c
#define DDRCTL_PORT3_PCFGIDMASKCH2_OFFSET                 0x23020
#define DDRCTL_PORT3_PCFGIDVALUECH2_OFFSET                0x23024
#define DDRCTL_PORT3_PCFGIDMASKCH3_OFFSET                 0x23028
#define DDRCTL_PORT3_PCFGIDVALUECH3_OFFSET                0x2302c
#define DDRCTL_PORT3_PCFGIDMASKCH4_OFFSET                 0x23030
#define DDRCTL_PORT3_PCFGIDVALUECH4_OFFSET                0x23034
#define DDRCTL_PORT3_PCFGIDMASKCH5_OFFSET                 0x23038
#define DDRCTL_PORT3_PCFGIDVALUECH5_OFFSET                0x2303c
#define DDRCTL_PORT3_PCFGIDMASKCH6_OFFSET                 0x23040
#define DDRCTL_PORT3_PCFGIDVALUECH6_OFFSET                0x23044
#define DDRCTL_PORT3_PCFGIDMASKCH7_OFFSET                 0x23048
#define DDRCTL_PORT3_PCFGIDVALUECH7_OFFSET                0x2304c
#define DDRCTL_PORT3_PCFGIDMASKCH8_OFFSET                 0x23050
#define DDRCTL_PORT3_PCFGIDVALUECH8_OFFSET                0x23054
#define DDRCTL_PORT3_PCFGIDMASKCH9_OFFSET                 0x23058
#define DDRCTL_PORT3_PCFGIDVALUECH9_OFFSET                0x2305c
#define DDRCTL_PORT3_PCFGIDMASKCH10_OFFSET                0x23060
#define DDRCTL_PORT3_PCFGIDVALUECH10_OFFSET               0x23064
#define DDRCTL_PORT3_PCFGIDMASKCH11_OFFSET                0x23068
#define DDRCTL_PORT3_PCFGIDVALUECH11_OFFSET               0x2306c
#define DDRCTL_PORT3_PCFGIDMASKCH12_OFFSET                0x23070
#define DDRCTL_PORT3_PCFGIDVALUECH12_OFFSET               0x23074
#define DDRCTL_PORT3_PCFGIDMASKCH13_OFFSET                0x23078
#define DDRCTL_PORT3_PCFGIDVALUECH13_OFFSET               0x2307c
#define DDRCTL_PORT3_PCFGIDMASKCH14_OFFSET                0x23080
#define DDRCTL_PORT3_PCFGIDVALUECH14_OFFSET               0x23084
#define DDRCTL_PORT3_PCFGIDMASKCH15_OFFSET                0x23088
#define DDRCTL_PORT3_PCFGIDVALUECH15_OFFSET               0x2308c
#define DDRCTL_PORT3_PCTRL_OFFSET                         0x23090
#define DDRCTL_PORT3_PCFGQOS0_OFFSET                      0x23094
#define DDRCTL_PORT3_PCFGQOS1_OFFSET                      0x23098
#define DDRCTL_PORT3_PCFGWQOS0_OFFSET                     0x2309c
#define DDRCTL_PORT3_PCFGWQOS1_OFFSET                     0x230a0
#define DDRCTL_PORT3_SARBASE0_OFFSET                      0x230c0
#define DDRCTL_PORT3_SARSIZE0_OFFSET                      0x230c4
#define DDRCTL_PORT3_SARBASE1_OFFSET                      0x230c8
#define DDRCTL_PORT3_SARSIZE1_OFFSET                      0x230cc
#define DDRCTL_PORT3_SARBASE2_OFFSET                      0x230d0
#define DDRCTL_PORT3_SARSIZE2_OFFSET                      0x230d4
#define DDRCTL_PORT3_SARBASE3_OFFSET                      0x230d8
#define DDRCTL_PORT3_SARSIZE3_OFFSET                      0x230dc
#define DDRCTL_PORT3_SBRCTL_OFFSET                        0x230e0
#define DDRCTL_PORT3_SBRSTAT_OFFSET                       0x230e4
#define DDRCTL_PORT3_SBRWDATA0_OFFSET                     0x230e8
#define DDRCTL_PORT3_SBRWDATA1_OFFSET                     0x230ec
#define DDRCTL_PORT3_SBRSTART0_OFFSET                     0x230f0
#define DDRCTL_PORT3_SBRSTART1_OFFSET                     0x230f4
#define DDRCTL_PORT3_SBRRANGE0_OFFSET                     0x230f8
#define DDRCTL_PORT3_SBRRANGE1_OFFSET                     0x230fc
#define DDRCTL_PORT3_SBRSTART0DCH1_OFFSET                 0x23100
#define DDRCTL_PORT3_SBRSTART1DCH1_OFFSET                 0x23104
#define DDRCTL_PORT3_SBRRANGE0DCH1_OFFSET                 0x23108
#define DDRCTL_PORT3_SBRRANGE1DCH1_OFFSET                 0x2310c
#define DDRCTL_PORT3_PDCH_OFFSET                          0x23110
#define DDRCTL_PORT3_PSTAT_OFFSET                         0x23114
#define DDRCTL_PORT4_PCCFG_OFFSET                         0x24000
#define DDRCTL_PORT4_PCFGR_OFFSET                         0x24004
#define DDRCTL_PORT4_PCFGW_OFFSET                         0x24008
#define DDRCTL_PORT4_PCFGIDMASKCH0_OFFSET                 0x24010
#define DDRCTL_PORT4_PCFGIDVALUECH0_OFFSET                0x24014
#define DDRCTL_PORT4_PCFGIDMASKCH1_OFFSET                 0x24018
#define DDRCTL_PORT4_PCFGIDVALUECH1_OFFSET                0x2401c
#define DDRCTL_PORT4_PCFGIDMASKCH2_OFFSET                 0x24020
#define DDRCTL_PORT4_PCFGIDVALUECH2_OFFSET                0x24024
#define DDRCTL_PORT4_PCFGIDMASKCH3_OFFSET                 0x24028
#define DDRCTL_PORT4_PCFGIDVALUECH3_OFFSET                0x2402c
#define DDRCTL_PORT4_PCFGIDMASKCH4_OFFSET                 0x24030
#define DDRCTL_PORT4_PCFGIDVALUECH4_OFFSET                0x24034
#define DDRCTL_PORT4_PCFGIDMASKCH5_OFFSET                 0x24038
#define DDRCTL_PORT4_PCFGIDVALUECH5_OFFSET                0x2403c
#define DDRCTL_PORT4_PCFGIDMASKCH6_OFFSET                 0x24040
#define DDRCTL_PORT4_PCFGIDVALUECH6_OFFSET                0x24044
#define DDRCTL_PORT4_PCFGIDMASKCH7_OFFSET                 0x24048
#define DDRCTL_PORT4_PCFGIDVALUECH7_OFFSET                0x2404c
#define DDRCTL_PORT4_PCFGIDMASKCH8_OFFSET                 0x24050
#define DDRCTL_PORT4_PCFGIDVALUECH8_OFFSET                0x24054
#define DDRCTL_PORT4_PCFGIDMASKCH9_OFFSET                 0x24058
#define DDRCTL_PORT4_PCFGIDVALUECH9_OFFSET                0x2405c
#define DDRCTL_PORT4_PCFGIDMASKCH10_OFFSET                0x24060
#define DDRCTL_PORT4_PCFGIDVALUECH10_OFFSET               0x24064
#define DDRCTL_PORT4_PCFGIDMASKCH11_OFFSET                0x24068
#define DDRCTL_PORT4_PCFGIDVALUECH11_OFFSET               0x2406c
#define DDRCTL_PORT4_PCFGIDMASKCH12_OFFSET                0x24070
#define DDRCTL_PORT4_PCFGIDVALUECH12_OFFSET               0x24074
#define DDRCTL_PORT4_PCFGIDMASKCH13_OFFSET                0x24078
#define DDRCTL_PORT4_PCFGIDVALUECH13_OFFSET               0x2407c
#define DDRCTL_PORT4_PCFGIDMASKCH14_OFFSET                0x24080
#define DDRCTL_PORT4_PCFGIDVALUECH14_OFFSET               0x24084
#define DDRCTL_PORT4_PCFGIDMASKCH15_OFFSET                0x24088
#define DDRCTL_PORT4_PCFGIDVALUECH15_OFFSET               0x2408c
#define DDRCTL_PORT4_PCTRL_OFFSET                         0x24090
#define DDRCTL_PORT4_PCFGQOS0_OFFSET                      0x24094
#define DDRCTL_PORT4_PCFGQOS1_OFFSET                      0x24098
#define DDRCTL_PORT4_PCFGWQOS0_OFFSET                     0x2409c
#define DDRCTL_PORT4_PCFGWQOS1_OFFSET                     0x240a0
#define DDRCTL_PORT4_SARBASE0_OFFSET                      0x240c0
#define DDRCTL_PORT4_SARSIZE0_OFFSET                      0x240c4
#define DDRCTL_PORT4_SARBASE1_OFFSET                      0x240c8
#define DDRCTL_PORT4_SARSIZE1_OFFSET                      0x240cc
#define DDRCTL_PORT4_SARBASE2_OFFSET                      0x240d0
#define DDRCTL_PORT4_SARSIZE2_OFFSET                      0x240d4
#define DDRCTL_PORT4_SARBASE3_OFFSET                      0x240d8
#define DDRCTL_PORT4_SARSIZE3_OFFSET                      0x240dc
#define DDRCTL_PORT4_SBRCTL_OFFSET                        0x240e0
#define DDRCTL_PORT4_SBRSTAT_OFFSET                       0x240e4
#define DDRCTL_PORT4_SBRWDATA0_OFFSET                     0x240e8
#define DDRCTL_PORT4_SBRWDATA1_OFFSET                     0x240ec
#define DDRCTL_PORT4_SBRSTART0_OFFSET                     0x240f0
#define DDRCTL_PORT4_SBRSTART1_OFFSET                     0x240f4
#define DDRCTL_PORT4_SBRRANGE0_OFFSET                     0x240f8
#define DDRCTL_PORT4_SBRRANGE1_OFFSET                     0x240fc
#define DDRCTL_PORT4_SBRSTART0DCH1_OFFSET                 0x24100
#define DDRCTL_PORT4_SBRSTART1DCH1_OFFSET                 0x24104
#define DDRCTL_PORT4_SBRRANGE0DCH1_OFFSET                 0x24108
#define DDRCTL_PORT4_SBRRANGE1DCH1_OFFSET                 0x2410c
#define DDRCTL_PORT4_PDCH_OFFSET                          0x24110
#define DDRCTL_PORT4_PSTAT_OFFSET                         0x24114
#define DDRCTL_ADDRMAP0_OFFSET                            0x30000
#define DDRCTL_ADDRMAP1_OFFSET                            0x30004
#define DDRCTL_ADDRMAP3_OFFSET                            0x3000c
#define DDRCTL_ADDRMAP4_OFFSET                            0x30010
#define DDRCTL_ADDRMAP5_OFFSET                            0x30014
#define DDRCTL_ADDRMAP6_OFFSET                            0x30018
#define DDRCTL_ADDRMAP7_OFFSET                            0x3001c
#define DDRCTL_ADDRMAP8_OFFSET                            0x30020
#define DDRCTL_ADDRMAP9_OFFSET                            0x30024
#define DDRCTL_ADDRMAP10_OFFSET                           0x30028
#define DDRCTL_ADDRMAP11_OFFSET                           0x3002c
#define DDRCTL_ADDRMAP12_OFFSET                           0x30030
#define DDRCTL_ADDRMAPLUTCFG_OFFSET                       0x30080
#define DDRCTL_ADDRMAPLUTCTRL_OFFSET                      0x30084
#define DDRCTL_ADDRMAPLUTRDATA_OFFSET                     0x30088
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG0_OFFSET              0x100000
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG1_OFFSET              0x100004
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG2_OFFSET              0x100008
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG3_OFFSET              0x10000c
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG4_OFFSET              0x100010
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG5_OFFSET              0x100014
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG6_OFFSET              0x100018
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG7_OFFSET              0x10001c
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG9_OFFSET              0x100024
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG12_OFFSET             0x100030
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG13_OFFSET             0x100034
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG14_OFFSET             0x100038
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG17_OFFSET             0x100044
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG23_OFFSET             0x10005c
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG24_OFFSET             0x100060
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG25_OFFSET             0x100064
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG30_OFFSET             0x100078
#define DDRCTL_FREQ1_CH0_DRAMSET1TMG32_OFFSET             0x100080
#define DDRCTL_FREQ1_CH0_INITMR0_OFFSET                   0x100500
#define DDRCTL_FREQ1_CH0_INITMR1_OFFSET                   0x100504
#define DDRCTL_FREQ1_CH0_INITMR2_OFFSET                   0x100508
#define DDRCTL_FREQ1_CH0_INITMR3_OFFSET                   0x10050c
#define DDRCTL_FREQ1_CH0_DFITMG0_OFFSET                   0x100580
#define DDRCTL_FREQ1_CH0_DFITMG1_OFFSET                   0x100584
#define DDRCTL_FREQ1_CH0_DFITMG2_OFFSET                   0x100588
#define DDRCTL_FREQ1_CH0_DFITMG4_OFFSET                   0x100590
#define DDRCTL_FREQ1_CH0_DFITMG5_OFFSET                   0x100594
#define DDRCTL_FREQ1_CH0_DFILPTMG0_OFFSET                 0x1005a0
#define DDRCTL_FREQ1_CH0_DFILPTMG1_OFFSET                 0x1005a4
#define DDRCTL_FREQ1_CH0_DFIUPDTMG0_OFFSET                0x1005a8
#define DDRCTL_FREQ1_CH0_DFIUPDTMG1_OFFSET                0x1005ac
#define DDRCTL_FREQ1_CH0_DFIMSGTMG0_OFFSET                0x1005b0
#define DDRCTL_FREQ1_CH0_DFIUPDTMG2_OFFSET                0x1005b4
#define DDRCTL_FREQ1_CH0_RFSHSET1TMG0_OFFSET              0x100600
#define DDRCTL_FREQ1_CH0_RFSHSET1TMG1_OFFSET              0x100604
#define DDRCTL_FREQ1_CH0_RFSHSET1TMG2_OFFSET              0x100608
#define DDRCTL_FREQ1_CH0_RFSHSET1TMG3_OFFSET              0x10060c
#define DDRCTL_FREQ1_CH0_RFSHSET1TMG4_OFFSET              0x100610
#define DDRCTL_FREQ1_CH0_RFSHSET1TMG5_OFFSET              0x100614
#define DDRCTL_FREQ1_CH0_RFMSET1TMG0_OFFSET               0x100650
#define DDRCTL_FREQ1_CH0_ZQSET1TMG0_OFFSET                0x100800
#define DDRCTL_FREQ1_CH0_ZQSET1TMG1_OFFSET                0x100804
#define DDRCTL_FREQ1_CH0_ZQSET1TMG2_OFFSET                0x100808
#define DDRCTL_FREQ1_CH0_DQSOSCCTL0_OFFSET                0x100a80
#define DDRCTL_FREQ1_CH0_DERATEINT_OFFSET                 0x100b00
#define DDRCTL_FREQ1_CH0_DERATEVAL0_OFFSET                0x100b04
#define DDRCTL_FREQ1_CH0_DERATEVAL1_OFFSET                0x100b08
#define DDRCTL_FREQ1_CH0_HWLPTMG0_OFFSET                  0x100b80
#define DDRCTL_FREQ1_CH0_SCHEDTMG0_OFFSET                 0x100c00
#define DDRCTL_FREQ1_CH0_PERFHPR1_OFFSET                  0x100c80
#define DDRCTL_FREQ1_CH0_PERFLPR1_OFFSET                  0x100c84
#define DDRCTL_FREQ1_CH0_PERFWR1_OFFSET                   0x100c88
#define DDRCTL_FREQ1_CH0_TMGCFG_OFFSET                    0x100d00
#define DDRCTL_FREQ1_CH0_RANKTMG0_OFFSET                  0x100d04
#define DDRCTL_FREQ1_CH0_RANKTMG1_OFFSET                  0x100d08
#define DDRCTL_FREQ1_CH0_PWRTMG_OFFSET                    0x100d0c
#define DDRCTL_FREQ1_CH0_LNKECCCTL0_OFFSET                0x100d80
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG0_OFFSET              0x101000
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG1_OFFSET              0x101004
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG2_OFFSET              0x101008
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG3_OFFSET              0x10100c
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG4_OFFSET              0x101010
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG5_OFFSET              0x101014
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG6_OFFSET              0x101018
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG7_OFFSET              0x10101c
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG9_OFFSET              0x101024
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG12_OFFSET             0x101030
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG13_OFFSET             0x101034
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG14_OFFSET             0x101038
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG17_OFFSET             0x101044
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG23_OFFSET             0x10105c
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG24_OFFSET             0x101060
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG25_OFFSET             0x101064
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG30_OFFSET             0x101078
#define DDRCTL_FREQ1_CH1_DRAMSET1TMG32_OFFSET             0x101080
#define DDRCTL_FREQ1_CH1_INITMR0_OFFSET                   0x101500
#define DDRCTL_FREQ1_CH1_INITMR1_OFFSET                   0x101504
#define DDRCTL_FREQ1_CH1_INITMR2_OFFSET                   0x101508
#define DDRCTL_FREQ1_CH1_INITMR3_OFFSET                   0x10150c
#define DDRCTL_FREQ1_CH1_DFITMG0_OFFSET                   0x101580
#define DDRCTL_FREQ1_CH1_DFITMG1_OFFSET                   0x101584
#define DDRCTL_FREQ1_CH1_DFITMG2_OFFSET                   0x101588
#define DDRCTL_FREQ1_CH1_DFITMG4_OFFSET                   0x101590
#define DDRCTL_FREQ1_CH1_DFITMG5_OFFSET                   0x101594
#define DDRCTL_FREQ1_CH1_DFILPTMG0_OFFSET                 0x1015a0
#define DDRCTL_FREQ1_CH1_DFILPTMG1_OFFSET                 0x1015a4
#define DDRCTL_FREQ1_CH1_DFIUPDTMG0_OFFSET                0x1015a8
#define DDRCTL_FREQ1_CH1_DFIUPDTMG1_OFFSET                0x1015ac
#define DDRCTL_FREQ1_CH1_DFIMSGTMG0_OFFSET                0x1015b0
#define DDRCTL_FREQ1_CH1_DFIUPDTMG2_OFFSET                0x1015b4
#define DDRCTL_FREQ1_CH1_RFSHSET1TMG0_OFFSET              0x101600
#define DDRCTL_FREQ1_CH1_RFSHSET1TMG1_OFFSET              0x101604
#define DDRCTL_FREQ1_CH1_RFSHSET1TMG2_OFFSET              0x101608
#define DDRCTL_FREQ1_CH1_RFSHSET1TMG3_OFFSET              0x10160c
#define DDRCTL_FREQ1_CH1_RFSHSET1TMG4_OFFSET              0x101610
#define DDRCTL_FREQ1_CH1_RFSHSET1TMG5_OFFSET              0x101614
#define DDRCTL_FREQ1_CH1_RFMSET1TMG0_OFFSET               0x101650
#define DDRCTL_FREQ1_CH1_ZQSET1TMG0_OFFSET                0x101800
#define DDRCTL_FREQ1_CH1_ZQSET1TMG1_OFFSET                0x101804
#define DDRCTL_FREQ1_CH1_ZQSET1TMG2_OFFSET                0x101808
#define DDRCTL_FREQ1_CH1_DQSOSCCTL0_OFFSET                0x101a80
#define DDRCTL_FREQ1_CH1_DERATEINT_OFFSET                 0x101b00
#define DDRCTL_FREQ1_CH1_DERATEVAL0_OFFSET                0x101b04
#define DDRCTL_FREQ1_CH1_DERATEVAL1_OFFSET                0x101b08
#define DDRCTL_FREQ1_CH1_HWLPTMG0_OFFSET                  0x101b80
#define DDRCTL_FREQ1_CH1_SCHEDTMG0_OFFSET                 0x101c00
#define DDRCTL_FREQ1_CH1_PERFHPR1_OFFSET                  0x101c80
#define DDRCTL_FREQ1_CH1_PERFLPR1_OFFSET                  0x101c84
#define DDRCTL_FREQ1_CH1_PERFWR1_OFFSET                   0x101c88
#define DDRCTL_FREQ1_CH1_TMGCFG_OFFSET                    0x101d00
#define DDRCTL_FREQ1_CH1_RANKTMG0_OFFSET                  0x101d04
#define DDRCTL_FREQ1_CH1_RANKTMG1_OFFSET                  0x101d08
#define DDRCTL_FREQ1_CH1_PWRTMG_OFFSET                    0x101d0c
#define DDRCTL_FREQ1_CH1_LNKECCCTL0_OFFSET                0x101d80
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG0_OFFSET              0x200000
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG1_OFFSET              0x200004
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG2_OFFSET              0x200008
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG3_OFFSET              0x20000c
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG4_OFFSET              0x200010
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG5_OFFSET              0x200014
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG6_OFFSET              0x200018
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG7_OFFSET              0x20001c
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG9_OFFSET              0x200024
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG12_OFFSET             0x200030
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG13_OFFSET             0x200034
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG14_OFFSET             0x200038
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG17_OFFSET             0x200044
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG23_OFFSET             0x20005c
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG24_OFFSET             0x200060
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG25_OFFSET             0x200064
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG30_OFFSET             0x200078
#define DDRCTL_FREQ2_CH0_DRAMSET1TMG32_OFFSET             0x200080
#define DDRCTL_FREQ2_CH0_INITMR0_OFFSET                   0x200500
#define DDRCTL_FREQ2_CH0_INITMR1_OFFSET                   0x200504
#define DDRCTL_FREQ2_CH0_INITMR2_OFFSET                   0x200508
#define DDRCTL_FREQ2_CH0_INITMR3_OFFSET                   0x20050c
#define DDRCTL_FREQ2_CH0_DFITMG0_OFFSET                   0x200580
#define DDRCTL_FREQ2_CH0_DFITMG1_OFFSET                   0x200584
#define DDRCTL_FREQ2_CH0_DFITMG2_OFFSET                   0x200588
#define DDRCTL_FREQ2_CH0_DFITMG4_OFFSET                   0x200590
#define DDRCTL_FREQ2_CH0_DFITMG5_OFFSET                   0x200594
#define DDRCTL_FREQ2_CH0_DFILPTMG0_OFFSET                 0x2005a0
#define DDRCTL_FREQ2_CH0_DFILPTMG1_OFFSET                 0x2005a4
#define DDRCTL_FREQ2_CH0_DFIUPDTMG0_OFFSET                0x2005a8
#define DDRCTL_FREQ2_CH0_DFIUPDTMG1_OFFSET                0x2005ac
#define DDRCTL_FREQ2_CH0_DFIMSGTMG0_OFFSET                0x2005b0
#define DDRCTL_FREQ2_CH0_DFIUPDTMG2_OFFSET                0x2005b4
#define DDRCTL_FREQ2_CH0_RFSHSET1TMG0_OFFSET              0x200600
#define DDRCTL_FREQ2_CH0_RFSHSET1TMG1_OFFSET              0x200604
#define DDRCTL_FREQ2_CH0_RFSHSET1TMG2_OFFSET              0x200608
#define DDRCTL_FREQ2_CH0_RFSHSET1TMG3_OFFSET              0x20060c
#define DDRCTL_FREQ2_CH0_RFSHSET1TMG4_OFFSET              0x200610
#define DDRCTL_FREQ2_CH0_RFSHSET1TMG5_OFFSET              0x200614
#define DDRCTL_FREQ2_CH0_RFMSET1TMG0_OFFSET               0x200650
#define DDRCTL_FREQ2_CH0_ZQSET1TMG0_OFFSET                0x200800
#define DDRCTL_FREQ2_CH0_ZQSET1TMG1_OFFSET                0x200804
#define DDRCTL_FREQ2_CH0_ZQSET1TMG2_OFFSET                0x200808
#define DDRCTL_FREQ2_CH0_DQSOSCCTL0_OFFSET                0x200a80
#define DDRCTL_FREQ2_CH0_DERATEINT_OFFSET                 0x200b00
#define DDRCTL_FREQ2_CH0_DERATEVAL0_OFFSET                0x200b04
#define DDRCTL_FREQ2_CH0_DERATEVAL1_OFFSET                0x200b08
#define DDRCTL_FREQ2_CH0_HWLPTMG0_OFFSET                  0x200b80
#define DDRCTL_FREQ2_CH0_SCHEDTMG0_OFFSET                 0x200c00
#define DDRCTL_FREQ2_CH0_PERFHPR1_OFFSET                  0x200c80
#define DDRCTL_FREQ2_CH0_PERFLPR1_OFFSET                  0x200c84
#define DDRCTL_FREQ2_CH0_PERFWR1_OFFSET                   0x200c88
#define DDRCTL_FREQ2_CH0_TMGCFG_OFFSET                    0x200d00
#define DDRCTL_FREQ2_CH0_RANKTMG0_OFFSET                  0x200d04
#define DDRCTL_FREQ2_CH0_RANKTMG1_OFFSET                  0x200d08
#define DDRCTL_FREQ2_CH0_PWRTMG_OFFSET                    0x200d0c
#define DDRCTL_FREQ2_CH0_LNKECCCTL0_OFFSET                0x200d80
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG0_OFFSET              0x201000
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG1_OFFSET              0x201004
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG2_OFFSET              0x201008
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG3_OFFSET              0x20100c
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG4_OFFSET              0x201010
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG5_OFFSET              0x201014
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG6_OFFSET              0x201018
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG7_OFFSET              0x20101c
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG9_OFFSET              0x201024
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG12_OFFSET             0x201030
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG13_OFFSET             0x201034
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG14_OFFSET             0x201038
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG17_OFFSET             0x201044
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG23_OFFSET             0x20105c
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG24_OFFSET             0x201060
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG25_OFFSET             0x201064
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG30_OFFSET             0x201078
#define DDRCTL_FREQ2_CH1_DRAMSET1TMG32_OFFSET             0x201080
#define DDRCTL_FREQ2_CH1_INITMR0_OFFSET                   0x201500
#define DDRCTL_FREQ2_CH1_INITMR1_OFFSET                   0x201504
#define DDRCTL_FREQ2_CH1_INITMR2_OFFSET                   0x201508
#define DDRCTL_FREQ2_CH1_INITMR3_OFFSET                   0x20150c
#define DDRCTL_FREQ2_CH1_DFITMG0_OFFSET                   0x201580
#define DDRCTL_FREQ2_CH1_DFITMG1_OFFSET                   0x201584
#define DDRCTL_FREQ2_CH1_DFITMG2_OFFSET                   0x201588
#define DDRCTL_FREQ2_CH1_DFITMG4_OFFSET                   0x201590
#define DDRCTL_FREQ2_CH1_DFITMG5_OFFSET                   0x201594
#define DDRCTL_FREQ2_CH1_DFILPTMG0_OFFSET                 0x2015a0
#define DDRCTL_FREQ2_CH1_DFILPTMG1_OFFSET                 0x2015a4
#define DDRCTL_FREQ2_CH1_DFIUPDTMG0_OFFSET                0x2015a8
#define DDRCTL_FREQ2_CH1_DFIUPDTMG1_OFFSET                0x2015ac
#define DDRCTL_FREQ2_CH1_DFIMSGTMG0_OFFSET                0x2015b0
#define DDRCTL_FREQ2_CH1_DFIUPDTMG2_OFFSET                0x2015b4
#define DDRCTL_FREQ2_CH1_RFSHSET1TMG0_OFFSET              0x201600
#define DDRCTL_FREQ2_CH1_RFSHSET1TMG1_OFFSET              0x201604
#define DDRCTL_FREQ2_CH1_RFSHSET1TMG2_OFFSET              0x201608
#define DDRCTL_FREQ2_CH1_RFSHSET1TMG3_OFFSET              0x20160c
#define DDRCTL_FREQ2_CH1_RFSHSET1TMG4_OFFSET              0x201610
#define DDRCTL_FREQ2_CH1_RFSHSET1TMG5_OFFSET              0x201614
#define DDRCTL_FREQ2_CH1_RFMSET1TMG0_OFFSET               0x201650
#define DDRCTL_FREQ2_CH1_ZQSET1TMG0_OFFSET                0x201800
#define DDRCTL_FREQ2_CH1_ZQSET1TMG1_OFFSET                0x201804
#define DDRCTL_FREQ2_CH1_ZQSET1TMG2_OFFSET                0x201808
#define DDRCTL_FREQ2_CH1_DQSOSCCTL0_OFFSET                0x201a80
#define DDRCTL_FREQ2_CH1_DERATEINT_OFFSET                 0x201b00
#define DDRCTL_FREQ2_CH1_DERATEVAL0_OFFSET                0x201b04
#define DDRCTL_FREQ2_CH1_DERATEVAL1_OFFSET                0x201b08
#define DDRCTL_FREQ2_CH1_HWLPTMG0_OFFSET                  0x201b80
#define DDRCTL_FREQ2_CH1_SCHEDTMG0_OFFSET                 0x201c00
#define DDRCTL_FREQ2_CH1_PERFHPR1_OFFSET                  0x201c80
#define DDRCTL_FREQ2_CH1_PERFLPR1_OFFSET                  0x201c84
#define DDRCTL_FREQ2_CH1_PERFWR1_OFFSET                   0x201c88
#define DDRCTL_FREQ2_CH1_TMGCFG_OFFSET                    0x201d00
#define DDRCTL_FREQ2_CH1_RANKTMG0_OFFSET                  0x201d04
#define DDRCTL_FREQ2_CH1_RANKTMG1_OFFSET                  0x201d08
#define DDRCTL_FREQ2_CH1_PWRTMG_OFFSET                    0x201d0c
#define DDRCTL_FREQ2_CH1_LNKECCCTL0_OFFSET                0x201d80
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG0_OFFSET              0x300000
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG1_OFFSET              0x300004
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG2_OFFSET              0x300008
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG3_OFFSET              0x30000c
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG4_OFFSET              0x300010
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG5_OFFSET              0x300014
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG6_OFFSET              0x300018
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG7_OFFSET              0x30001c
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG9_OFFSET              0x300024
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG12_OFFSET             0x300030
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG13_OFFSET             0x300034
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG14_OFFSET             0x300038
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG17_OFFSET             0x300044
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG23_OFFSET             0x30005c
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG24_OFFSET             0x300060
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG25_OFFSET             0x300064
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG30_OFFSET             0x300078
#define DDRCTL_FREQ3_CH0_DRAMSET1TMG32_OFFSET             0x300080
#define DDRCTL_FREQ3_CH0_INITMR0_OFFSET                   0x300500
#define DDRCTL_FREQ3_CH0_INITMR1_OFFSET                   0x300504
#define DDRCTL_FREQ3_CH0_INITMR2_OFFSET                   0x300508
#define DDRCTL_FREQ3_CH0_INITMR3_OFFSET                   0x30050c
#define DDRCTL_FREQ3_CH0_DFITMG0_OFFSET                   0x300580
#define DDRCTL_FREQ3_CH0_DFITMG1_OFFSET                   0x300584
#define DDRCTL_FREQ3_CH0_DFITMG2_OFFSET                   0x300588
#define DDRCTL_FREQ3_CH0_DFITMG4_OFFSET                   0x300590
#define DDRCTL_FREQ3_CH0_DFITMG5_OFFSET                   0x300594
#define DDRCTL_FREQ3_CH0_DFILPTMG0_OFFSET                 0x3005a0
#define DDRCTL_FREQ3_CH0_DFILPTMG1_OFFSET                 0x3005a4
#define DDRCTL_FREQ3_CH0_DFIUPDTMG0_OFFSET                0x3005a8
#define DDRCTL_FREQ3_CH0_DFIUPDTMG1_OFFSET                0x3005ac
#define DDRCTL_FREQ3_CH0_DFIMSGTMG0_OFFSET                0x3005b0
#define DDRCTL_FREQ3_CH0_DFIUPDTMG2_OFFSET                0x3005b4
#define DDRCTL_FREQ3_CH0_RFSHSET1TMG0_OFFSET              0x300600
#define DDRCTL_FREQ3_CH0_RFSHSET1TMG1_OFFSET              0x300604
#define DDRCTL_FREQ3_CH0_RFSHSET1TMG2_OFFSET              0x300608
#define DDRCTL_FREQ3_CH0_RFSHSET1TMG3_OFFSET              0x30060c
#define DDRCTL_FREQ3_CH0_RFSHSET1TMG4_OFFSET              0x300610
#define DDRCTL_FREQ3_CH0_RFSHSET1TMG5_OFFSET              0x300614
#define DDRCTL_FREQ3_CH0_RFMSET1TMG0_OFFSET               0x300650
#define DDRCTL_FREQ3_CH0_ZQSET1TMG0_OFFSET                0x300800
#define DDRCTL_FREQ3_CH0_ZQSET1TMG1_OFFSET                0x300804
#define DDRCTL_FREQ3_CH0_ZQSET1TMG2_OFFSET                0x300808
#define DDRCTL_FREQ3_CH0_DQSOSCCTL0_OFFSET                0x300a80
#define DDRCTL_FREQ3_CH0_DERATEINT_OFFSET                 0x300b00
#define DDRCTL_FREQ3_CH0_DERATEVAL0_OFFSET                0x300b04
#define DDRCTL_FREQ3_CH0_DERATEVAL1_OFFSET                0x300b08
#define DDRCTL_FREQ3_CH0_HWLPTMG0_OFFSET                  0x300b80
#define DDRCTL_FREQ3_CH0_SCHEDTMG0_OFFSET                 0x300c00
#define DDRCTL_FREQ3_CH0_PERFHPR1_OFFSET                  0x300c80
#define DDRCTL_FREQ3_CH0_PERFLPR1_OFFSET                  0x300c84
#define DDRCTL_FREQ3_CH0_PERFWR1_OFFSET                   0x300c88
#define DDRCTL_FREQ3_CH0_TMGCFG_OFFSET                    0x300d00
#define DDRCTL_FREQ3_CH0_RANKTMG0_OFFSET                  0x300d04
#define DDRCTL_FREQ3_CH0_RANKTMG1_OFFSET                  0x300d08
#define DDRCTL_FREQ3_CH0_PWRTMG_OFFSET                    0x300d0c
#define DDRCTL_FREQ3_CH0_LNKECCCTL0_OFFSET                0x300d80
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG0_OFFSET              0x301000
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG1_OFFSET              0x301004
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG2_OFFSET              0x301008
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG3_OFFSET              0x30100c
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG4_OFFSET              0x301010
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG5_OFFSET              0x301014
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG6_OFFSET              0x301018
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG7_OFFSET              0x30101c
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG9_OFFSET              0x301024
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG12_OFFSET             0x301030
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG13_OFFSET             0x301034
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG14_OFFSET             0x301038
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG17_OFFSET             0x301044
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG23_OFFSET             0x30105c
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG24_OFFSET             0x301060
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG25_OFFSET             0x301064
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG30_OFFSET             0x301078
#define DDRCTL_FREQ3_CH1_DRAMSET1TMG32_OFFSET             0x301080
#define DDRCTL_FREQ3_CH1_INITMR0_OFFSET                   0x301500
#define DDRCTL_FREQ3_CH1_INITMR1_OFFSET                   0x301504
#define DDRCTL_FREQ3_CH1_INITMR2_OFFSET                   0x301508
#define DDRCTL_FREQ3_CH1_INITMR3_OFFSET                   0x30150c
#define DDRCTL_FREQ3_CH1_DFITMG0_OFFSET                   0x301580
#define DDRCTL_FREQ3_CH1_DFITMG1_OFFSET                   0x301584
#define DDRCTL_FREQ3_CH1_DFITMG2_OFFSET                   0x301588
#define DDRCTL_FREQ3_CH1_DFITMG4_OFFSET                   0x301590
#define DDRCTL_FREQ3_CH1_DFITMG5_OFFSET                   0x301594
#define DDRCTL_FREQ3_CH1_DFILPTMG0_OFFSET                 0x3015a0
#define DDRCTL_FREQ3_CH1_DFILPTMG1_OFFSET                 0x3015a4
#define DDRCTL_FREQ3_CH1_DFIUPDTMG0_OFFSET                0x3015a8
#define DDRCTL_FREQ3_CH1_DFIUPDTMG1_OFFSET                0x3015ac
#define DDRCTL_FREQ3_CH1_DFIMSGTMG0_OFFSET                0x3015b0
#define DDRCTL_FREQ3_CH1_DFIUPDTMG2_OFFSET                0x3015b4
#define DDRCTL_FREQ3_CH1_RFSHSET1TMG0_OFFSET              0x301600
#define DDRCTL_FREQ3_CH1_RFSHSET1TMG1_OFFSET              0x301604
#define DDRCTL_FREQ3_CH1_RFSHSET1TMG2_OFFSET              0x301608
#define DDRCTL_FREQ3_CH1_RFSHSET1TMG3_OFFSET              0x30160c
#define DDRCTL_FREQ3_CH1_RFSHSET1TMG4_OFFSET              0x301610
#define DDRCTL_FREQ3_CH1_RFSHSET1TMG5_OFFSET              0x301614
#define DDRCTL_FREQ3_CH1_RFMSET1TMG0_OFFSET               0x301650
#define DDRCTL_FREQ3_CH1_ZQSET1TMG0_OFFSET                0x301800
#define DDRCTL_FREQ3_CH1_ZQSET1TMG1_OFFSET                0x301804
#define DDRCTL_FREQ3_CH1_ZQSET1TMG2_OFFSET                0x301808
#define DDRCTL_FREQ3_CH1_DQSOSCCTL0_OFFSET                0x301a80
#define DDRCTL_FREQ3_CH1_DERATEINT_OFFSET                 0x301b00
#define DDRCTL_FREQ3_CH1_DERATEVAL0_OFFSET                0x301b04
#define DDRCTL_FREQ3_CH1_DERATEVAL1_OFFSET                0x301b08
#define DDRCTL_FREQ3_CH1_HWLPTMG0_OFFSET                  0x301b80
#define DDRCTL_FREQ3_CH1_SCHEDTMG0_OFFSET                 0x301c00
#define DDRCTL_FREQ3_CH1_PERFHPR1_OFFSET                  0x301c80
#define DDRCTL_FREQ3_CH1_PERFLPR1_OFFSET                  0x301c84
#define DDRCTL_FREQ3_CH1_PERFWR1_OFFSET                   0x301c88
#define DDRCTL_FREQ3_CH1_TMGCFG_OFFSET                    0x301d00
#define DDRCTL_FREQ3_CH1_RANKTMG0_OFFSET                  0x301d04
#define DDRCTL_FREQ3_CH1_RANKTMG1_OFFSET                  0x301d08
#define DDRCTL_FREQ3_CH1_PWRTMG_OFFSET                    0x301d0c
#define DDRCTL_FREQ3_CH1_LNKECCCTL0_OFFSET                0x301d80
// DDRCTL Full Register End

// DDRCTL Lite Register
#define DDRCTL_DRAMSET1TMG0_OFFSET                        0x0
#define DDRCTL_DRAMSET1TMG1_OFFSET                        0x4
#define DDRCTL_DRAMSET1TMG2_OFFSET                        0x8
#define DDRCTL_DRAMSET1TMG3_OFFSET                        0xc
#define DDRCTL_DRAMSET1TMG4_OFFSET                        0x10
#define DDRCTL_DRAMSET1TMG5_OFFSET                        0x14
#define DDRCTL_DRAMSET1TMG6_OFFSET                        0x18
#define DDRCTL_DRAMSET1TMG7_OFFSET                        0x1c
#define DDRCTL_DRAMSET1TMG9_OFFSET                        0x24
#define DDRCTL_DRAMSET1TMG12_OFFSET                       0x30
#define DDRCTL_DRAMSET1TMG13_OFFSET                       0x34
#define DDRCTL_DRAMSET1TMG14_OFFSET                       0x38
#define DDRCTL_DRAMSET1TMG17_OFFSET                       0x44
#define DDRCTL_DRAMSET1TMG23_OFFSET                       0x5c
#define DDRCTL_DRAMSET1TMG24_OFFSET                       0x60
#define DDRCTL_DRAMSET1TMG25_OFFSET                       0x64
#define DDRCTL_DRAMSET1TMG30_OFFSET                       0x78
#define DDRCTL_DRAMSET1TMG32_OFFSET                       0x80
#define DDRCTL_INITMR0_OFFSET                             0x500
#define DDRCTL_INITMR1_OFFSET                             0x504
#define DDRCTL_INITMR2_OFFSET                             0x508
#define DDRCTL_INITMR3_OFFSET                             0x50c
#define DDRCTL_DFITMG0_OFFSET                             0x580
#define DDRCTL_DFITMG1_OFFSET                             0x584
#define DDRCTL_DFITMG2_OFFSET                             0x588
#define DDRCTL_DFITMG4_OFFSET                             0x590
#define DDRCTL_DFITMG5_OFFSET                             0x594
#define DDRCTL_DFILPTMG0_OFFSET                           0x5a0
#define DDRCTL_DFILPTMG1_OFFSET                           0x5a4
#define DDRCTL_DFIUPDTMG0_OFFSET                          0x5a8
#define DDRCTL_DFIUPDTMG1_OFFSET                          0x5ac
#define DDRCTL_DFIMSGTMG0_OFFSET                          0x5b0
#define DDRCTL_DFIUPDTMG2_OFFSET                          0x5b4
#define DDRCTL_RFSHSET1TMG0_OFFSET                        0x600
#define DDRCTL_RFSHSET1TMG1_OFFSET                        0x604
#define DDRCTL_RFSHSET1TMG2_OFFSET                        0x608
#define DDRCTL_RFSHSET1TMG3_OFFSET                        0x60c
#define DDRCTL_RFSHSET1TMG4_OFFSET                        0x610
#define DDRCTL_RFSHSET1TMG5_OFFSET                        0x614
#define DDRCTL_RFMSET1TMG0_OFFSET                         0x650
#define DDRCTL_ZQSET1TMG0_OFFSET                          0x800
#define DDRCTL_ZQSET1TMG1_OFFSET                          0x804
#define DDRCTL_ZQSET1TMG2_OFFSET                          0x808
#define DDRCTL_DQSOSCCTL0_OFFSET                          0xa80
#define DDRCTL_DERATEINT_OFFSET                           0xb00
#define DDRCTL_DERATEVAL0_OFFSET                          0xb04
#define DDRCTL_DERATEVAL1_OFFSET                          0xb08
#define DDRCTL_HWLPTMG0_OFFSET                            0xb80
#define DDRCTL_SCHEDTMG0_OFFSET                           0xc00
#define DDRCTL_PERFHPR1_OFFSET                            0xc80
#define DDRCTL_PERFLPR1_OFFSET                            0xc84
#define DDRCTL_PERFWR1_OFFSET                             0xc88
#define DDRCTL_TMGCFG_OFFSET                              0xd00
#define DDRCTL_RANKTMG0_OFFSET                            0xd04
#define DDRCTL_RANKTMG1_OFFSET                            0xd08
#define DDRCTL_PWRTMG_OFFSET                              0xd0c
#define DDRCTL_LNKECCCTL0_OFFSET                          0xd80
#define DDRCTL_MSTR0_OFFSET                               0x10000
#define DDRCTL_MSTR2_OFFSET                               0x10008
#define DDRCTL_MSTR4_OFFSET                               0x10010
#define DDRCTL_STAT_OFFSET                                0x10014
#define DDRCTL_MRCTRL0_OFFSET                             0x10080
#define DDRCTL_MRCTRL1_OFFSET                             0x10084
#define DDRCTL_MRSTAT_OFFSET                              0x10090
#define DDRCTL_MRRDATA0_OFFSET                            0x10094
#define DDRCTL_MRRDATA1_OFFSET                            0x10098
#define DDRCTL_DERATECTL0_OFFSET                          0x10100
#define DDRCTL_DERATECTL1_OFFSET                          0x10104
#define DDRCTL_DERATECTL2_OFFSET                          0x10108
#define DDRCTL_DERATECTL5_OFFSET                          0x10114
#define DDRCTL_DERATECTL6_OFFSET                          0x10118
#define DDRCTL_DERATESTAT0_OFFSET                         0x1011c
#define DDRCTL_DERATEDBGCTL_OFFSET                        0x10124
#define DDRCTL_DERATEDBGSTAT_OFFSET                       0x10128
#define DDRCTL_PWRCTL_OFFSET                              0x10180
#define DDRCTL_HWLPCTL_OFFSET                             0x10184
#define DDRCTL_CLKGATECTL_OFFSET                          0x1018c
#define DDRCTL_RFSHMOD0_OFFSET                            0x10200
#define DDRCTL_RFSHCTL0_OFFSET                            0x10208
#define DDRCTL_RFMMOD0_OFFSET                             0x10220
#define DDRCTL_RFMCTL_OFFSET                              0x10228
#define DDRCTL_RFMSTAT_OFFSET                             0x1022c
#define DDRCTL_ZQCTL0_OFFSET                              0x10280
#define DDRCTL_ZQCTL1_OFFSET                              0x10284
#define DDRCTL_ZQCTL2_OFFSET                              0x10288
#define DDRCTL_ZQSTAT_OFFSET                              0x1028c
#define DDRCTL_DQSOSCRUNTIME_OFFSET                       0x10300
#define DDRCTL_DQSOSCSTAT0_OFFSET                         0x10304
#define DDRCTL_DQSOSCCFG0_OFFSET                          0x10308
#define DDRCTL_SCHED0_OFFSET                              0x10380
#define DDRCTL_SCHED1_OFFSET                              0x10384
#define DDRCTL_SCHED3_OFFSET                              0x1038c
#define DDRCTL_SCHED4_OFFSET                              0x10390
#define DDRCTL_SCHED5_OFFSET                              0x10394
#define DDRCTL_HWFFCCTL_OFFSET                            0x10400
#define DDRCTL_HWFFCSTAT_OFFSET                           0x10404
#define DDRCTL_DFILPCFG0_OFFSET                           0x10500
#define DDRCTL_DFIUPD0_OFFSET                             0x10508
#define DDRCTL_DFIMISC_OFFSET                             0x10510
#define DDRCTL_DFISTAT_OFFSET                             0x10514
#define DDRCTL_DFIPHYMSTR_OFFSET                          0x10518
#define DDRCTL_DFI0MSGCTL0_OFFSET                         0x10520
#define DDRCTL_DFI0MSGSTAT0_OFFSET                        0x10524
#define DDRCTL_POISONCFG_OFFSET                           0x10580
#define DDRCTL_POISONSTAT_OFFSET                          0x10584
#define DDRCTL_ECCCFG0_OFFSET                             0x10600
#define DDRCTL_ECCCFG1_OFFSET                             0x10604
#define DDRCTL_ECCSTAT_OFFSET                             0x10608
#define DDRCTL_ECCCTL_OFFSET                              0x1060c
#define DDRCTL_ECCERRCNT_OFFSET                           0x10610
#define DDRCTL_ECCCADDR0_OFFSET                           0x10614
#define DDRCTL_ECCCADDR1_OFFSET                           0x10618
#define DDRCTL_ECCCSYN0_OFFSET                            0x1061c
#define DDRCTL_ECCCSYN1_OFFSET                            0x10620
#define DDRCTL_ECCCSYN2_OFFSET                            0x10624
#define DDRCTL_ECCBITMASK0_OFFSET                         0x10628
#define DDRCTL_ECCBITMASK1_OFFSET                         0x1062c
#define DDRCTL_ECCBITMASK2_OFFSET                         0x10630
#define DDRCTL_ECCUADDR0_OFFSET                           0x10634
#define DDRCTL_ECCUADDR1_OFFSET                           0x10638
#define DDRCTL_ECCUSYN0_OFFSET                            0x1063c
#define DDRCTL_ECCUSYN1_OFFSET                            0x10640
#define DDRCTL_ECCUSYN2_OFFSET                            0x10644
#define DDRCTL_ECCPOISONADDR0_OFFSET                      0x10648
#define DDRCTL_ECCPOISONADDR1_OFFSET                      0x1064c
#define DDRCTL_ECCAPSTAT_OFFSET                           0x10664
#define DDRCTL_OCPARCFG0_OFFSET                           0x10680
#define DDRCTL_OCPARCFG1_OFFSET                           0x10684
#define DDRCTL_OCPARSTAT0_OFFSET                          0x10688
#define DDRCTL_OCPARSTAT1_OFFSET                          0x1068c
#define DDRCTL_OCPARSTAT2_OFFSET                          0x10690
#define DDRCTL_OCPARSTAT3_OFFSET                          0x10694
#define DDRCTL_OCPARSTAT4_OFFSET                          0x10698
#define DDRCTL_OCPARSTAT5_OFFSET                          0x1069c
#define DDRCTL_OCPARSTAT6_OFFSET                          0x106a0
#define DDRCTL_OCPARSTAT7_OFFSET                          0x106a4
#define DDRCTL_OCPARSTAT8_OFFSET                          0x106a8
#define DDRCTL_OCSAPCFG0_OFFSET                           0x106b0
#define DDRCTL_OCECCCFG0_OFFSET                           0x10700
#define DDRCTL_OCECCCFG1_OFFSET                           0x10704
#define DDRCTL_OCECCSTAT0_OFFSET                          0x10708
#define DDRCTL_OCECCSTAT1_OFFSET                          0x1070c
#define DDRCTL_OCECCSTAT2_OFFSET                          0x10710
#define DDRCTL_OCCAPCFG_OFFSET                            0x10780
#define DDRCTL_OCCAPSTAT_OFFSET                           0x10784
#define DDRCTL_OCCAPCFG1_OFFSET                           0x10788
#define DDRCTL_OCCAPSTAT1_OFFSET                          0x1078c
#define DDRCTL_OCCAPCFG2_OFFSET                           0x10790
#define DDRCTL_OCCAPSTAT2_OFFSET                          0x10794
#define DDRCTL_REGPARCFG_OFFSET                           0x10880
#define DDRCTL_REGPARSTAT_OFFSET                          0x10884
#define DDRCTL_LNKECCCTL1_OFFSET                          0x10984
#define DDRCTL_LNKECCPOISONCTL0_OFFSET                    0x10988
#define DDRCTL_LNKECCPOISONSTAT_OFFSET                    0x1098c
#define DDRCTL_LNKECCINDEX_OFFSET                         0x10990
#define DDRCTL_LNKECCERRCNT0_OFFSET                       0x10994
#define DDRCTL_LNKECCERRSTAT_OFFSET                       0x10998
#define DDRCTL_OPCTRL0_OFFSET                             0x10b80
#define DDRCTL_OPCTRL1_OFFSET                             0x10b84
#define DDRCTL_OPCTRLCAM_OFFSET                           0x10b88
#define DDRCTL_OPCTRLCMD_OFFSET                           0x10b8c
#define DDRCTL_OPCTRLSTAT_OFFSET                          0x10b90
#define DDRCTL_OPCTRLCAM1_OFFSET                          0x10b94
#define DDRCTL_OPREFCTRL0_OFFSET                          0x10b98
#define DDRCTL_OPREFCTRL1_OFFSET                          0x10b9c
#define DDRCTL_OPREFSTAT0_OFFSET                          0x10ba0
#define DDRCTL_OPREFSTAT1_OFFSET                          0x10ba4
#define DDRCTL_SWCTL_OFFSET                               0x10c80
#define DDRCTL_SWSTAT_OFFSET                              0x10c84
#define DDRCTL_RANKCTL_OFFSET                             0x10c90
#define DDRCTL_DBICTL_OFFSET                              0x10c94
#define DDRCTL_ODTMAP_OFFSET                              0x10c9c
#define DDRCTL_DATACTL0_OFFSET                            0x10ca0
#define DDRCTL_SWCTLSTATIC_OFFSET                         0x10ca4
#define DDRCTL_INITTMG0_OFFSET                            0x10d00
#define DDRCTL_PPT2CTRL0_OFFSET                           0x10f00
#define DDRCTL_PPT2STAT0_OFFSET                           0x10f10
#define DDRCTL_DDRCTL_CH0TL_VER_NUMBER_OFFSET             0x10ff8
#define DDRCTL_DDRCTL_CH0TL_VER_TYPE_OFFSET               0x10ffc
#define DDRCTL_PCCFG_OFFSET                               0x20000
#define DDRCTL_PCFGR_OFFSET                               0x20004
#define DDRCTL_PCFGW_OFFSET                               0x20008
#define DDRCTL_PCFGIDMASKCH0_OFFSET                       0x20010
#define DDRCTL_PCFGIDVALUECH0_OFFSET                      0x20014
#define DDRCTL_PCFGIDMASKCH1_OFFSET                       0x20018
#define DDRCTL_PCFGIDVALUECH1_OFFSET                      0x2001c
#define DDRCTL_PCFGIDMASKCH2_OFFSET                       0x20020
#define DDRCTL_PCFGIDVALUECH2_OFFSET                      0x20024
#define DDRCTL_PCFGIDMASKCH3_OFFSET                       0x20028
#define DDRCTL_PCFGIDVALUECH3_OFFSET                      0x2002c
#define DDRCTL_PCFGIDMASKCH4_OFFSET                       0x20030
#define DDRCTL_PCFGIDVALUECH4_OFFSET                      0x20034
#define DDRCTL_PCFGIDMASKCH5_OFFSET                       0x20038
#define DDRCTL_PCFGIDVALUECH5_OFFSET                      0x2003c
#define DDRCTL_PCFGIDMASKCH6_OFFSET                       0x20040
#define DDRCTL_PCFGIDVALUECH6_OFFSET                      0x20044
#define DDRCTL_PCFGIDMASKCH7_OFFSET                       0x20048
#define DDRCTL_PCFGIDVALUECH7_OFFSET                      0x2004c
#define DDRCTL_PCFGIDMASKCH8_OFFSET                       0x20050
#define DDRCTL_PCFGIDVALUECH8_OFFSET                      0x20054
#define DDRCTL_PCFGIDMASKCH9_OFFSET                       0x20058
#define DDRCTL_PCFGIDVALUECH9_OFFSET                      0x2005c
#define DDRCTL_PCFGIDMASKCH10_OFFSET                      0x20060
#define DDRCTL_PCFGIDVALUECH10_OFFSET                     0x20064
#define DDRCTL_PCFGIDMASKCH11_OFFSET                      0x20068
#define DDRCTL_PCFGIDVALUECH11_OFFSET                     0x2006c
#define DDRCTL_PCFGIDMASKCH12_OFFSET                      0x20070
#define DDRCTL_PCFGIDVALUECH12_OFFSET                     0x20074
#define DDRCTL_PCFGIDMASKCH13_OFFSET                      0x20078
#define DDRCTL_PCFGIDVALUECH13_OFFSET                     0x2007c
#define DDRCTL_PCFGIDMASKCH14_OFFSET                      0x20080
#define DDRCTL_PCFGIDVALUECH14_OFFSET                     0x20084
#define DDRCTL_PCFGIDMASKCH15_OFFSET                      0x20088
#define DDRCTL_PCFGIDVALUECH15_OFFSET                     0x2008c
#define DDRCTL_PCTRL_OFFSET                               0x20090
#define DDRCTL_PORT0_PCTRL_OFFSET                         0x20090
#define DDRCTL_PCFGQOS0_OFFSET                            0x20094
#define DDRCTL_PCFGQOS1_OFFSET                            0x20098
#define DDRCTL_PCFGWQOS0_OFFSET                           0x2009c
#define DDRCTL_PCFGWQOS1_OFFSET                           0x200a0
#define DDRCTL_SARBASE0_OFFSET                            0x200c0
#define DDRCTL_SARSIZE0_OFFSET                            0x200c4
#define DDRCTL_SARBASE1_OFFSET                            0x200c8
#define DDRCTL_SARSIZE1_OFFSET                            0x200cc
#define DDRCTL_SARBASE2_OFFSET                            0x200d0
#define DDRCTL_SARSIZE2_OFFSET                            0x200d4
#define DDRCTL_SARBASE3_OFFSET                            0x200d8
#define DDRCTL_SARSIZE3_OFFSET                            0x200dc
#define DDRCTL_SBRCTL_OFFSET                              0x200e0
#define DDRCTL_SBRSTAT_OFFSET                             0x200e4
#define DDRCTL_SBRWDATA0_OFFSET                           0x200e8
#define DDRCTL_SBRWDATA1_OFFSET                           0x200ec
#define DDRCTL_SBRSTART0_OFFSET                           0x200f0
#define DDRCTL_SBRSTART1_OFFSET                           0x200f4
#define DDRCTL_SBRRANGE0_OFFSET                           0x200f8
#define DDRCTL_SBRRANGE1_OFFSET                           0x200fc
#define DDRCTL_PDCH_OFFSET                                0x20110
#define DDRCTL_PSTAT_OFFSET                               0x20114
#define DDRCTL_PORT1_PCTRL_OFFSET                         0x21090
#define DDRCTL_PORT2_PCTRL_OFFSET                         0x22090
#define DDRCTL_ADDRMAP0_OFFSET                            0x30000
#define DDRCTL_ADDRMAP1_OFFSET                            0x30004
#define DDRCTL_ADDRMAP3_OFFSET                            0x3000c
#define DDRCTL_ADDRMAP4_OFFSET                            0x30010
#define DDRCTL_ADDRMAP5_OFFSET                            0x30014
#define DDRCTL_ADDRMAP6_OFFSET                            0x30018
#define DDRCTL_ADDRMAP7_OFFSET                            0x3001c
#define DDRCTL_ADDRMAP8_OFFSET                            0x30020
#define DDRCTL_ADDRMAP9_OFFSET                            0x30024
#define DDRCTL_ADDRMAP10_OFFSET                           0x30028
#define DDRCTL_ADDRMAP11_OFFSET                           0x3002c
#define DDRCTL_ADDRMAP12_OFFSET                           0x30030
#define DDRCTL_ADDRMAPLUTCFG_OFFSET                       0x30080
#define DDRCTL_ADDRMAPLUTCTRL_OFFSET                      0x30084
#define DDRCTL_ADDRMAPLUTRDATA_OFFSET                     0x30088
// DDRCTL Lite Register End

/*********************************************************************
 ***************************** Structures  ***************************
 *********************************************************************/
union reg_dramset1tmg0 {
	struct {
		volatile uint32_t t_ras_min : 8;
		volatile uint32_t t_ras_max : 8;
		volatile uint32_t t_faw     : 8;
		volatile uint32_t wr2pre    : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg1 {
	struct {
		volatile uint32_t t_rc        : 8;
		volatile uint32_t rd2pre      : 8;
		volatile uint32_t t_xp        : 6;
		volatile uint32_t reserved_0  : 2;
		volatile uint32_t t_rcd_write : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg2 {
	struct {
		volatile uint32_t wr2rd         : 8;
		volatile uint32_t rd2wr         : 8;
		volatile uint32_t read_latency  : 7;
		volatile uint32_t reserved_0    : 1;
		volatile uint32_t write_latency : 7;
		volatile uint32_t reserved_1    : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg3 {
	struct {
		volatile uint32_t wr2mr      : 8;
		volatile uint32_t rd2mr      : 8;
		volatile uint32_t t_mr       : 7;
		volatile uint32_t reserved_0 : 9;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg4 {
	struct {
		volatile uint32_t t_rp       : 7;
		volatile uint32_t reserved_0 : 1;
		volatile uint32_t t_rrd      : 6;
		volatile uint32_t reserved_1 : 2;
		volatile uint32_t t_ccd      : 6;
		volatile uint32_t reserved_2 : 2;
		volatile uint32_t t_rcd      : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg5 {
	struct {
		volatile uint32_t t_cke      : 6;
		volatile uint32_t reserved_0 : 2;
		volatile uint32_t t_ckesr    : 7;
		volatile uint32_t reserved_1 : 1;
		volatile uint32_t t_cksre    : 7;
		volatile uint32_t reserved_2 : 1;
		volatile uint32_t t_cksrx    : 6;
		volatile uint32_t reserved_3 : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg6 {
	struct {
		volatile uint32_t t_ckcsx    : 6;
		volatile uint32_t reserved_0 : 26;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg7 {
	struct {
		volatile uint32_t t_csh      : 4;
		volatile uint32_t reserved_0 : 28;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg9 {
	struct {
		volatile uint32_t wr2rd_s    : 8;
		volatile uint32_t t_rrd_s    : 6;
		volatile uint32_t reserved_0 : 2;
		volatile uint32_t t_ccd_s    : 5;
		volatile uint32_t reserved_1 : 11;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg12 {
	struct {
		volatile uint32_t reserved_0 : 16;
		volatile uint32_t t_cmdcke   : 4;
		volatile uint32_t reserved_1 : 12;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg13 {
	struct {
		volatile uint32_t t_ppd      : 4;
		volatile uint32_t reserved_0 : 12;
		volatile uint32_t t_ccd_mw   : 7;
		volatile uint32_t reserved_1 : 1;
		volatile uint32_t odtloff    : 7;
		volatile uint32_t reserved_2 : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg14 {
	struct {
		volatile uint32_t t_xsr      : 12;
		volatile uint32_t reserved_0 : 4;
		volatile uint32_t t_osco     : 9;
		volatile uint32_t reserved_1 : 7;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg17 {
	struct {
		volatile uint32_t t_vrcg_disable : 10;
		volatile uint32_t reserved_0     : 6;
		volatile uint32_t t_vrcg_enable  : 10;
		volatile uint32_t reserved_1     : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg23 {
	struct {
		volatile uint32_t t_pdn           : 12;
		volatile uint32_t reserved_0      : 4;
		volatile uint32_t t_xsr_dsm_x1024 : 8;
		volatile uint32_t reserved_1      : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg24 {
	struct {
		volatile uint32_t max_wr_sync : 8;
		volatile uint32_t max_rd_sync : 8;
		volatile uint32_t rd2wr_s     : 8;
		volatile uint32_t bank_org    : 2;
		volatile uint32_t reserved_0  : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg25 {
	struct {
		volatile uint32_t rda2pre                  : 8;
		volatile uint32_t wra2pre                  : 8;
		volatile uint32_t lpddr4_diff_bank_rwa2pre : 3;
		volatile uint32_t reserved_0               : 13;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg30 {
	struct {
		volatile uint32_t mrr2rd     : 8;
		volatile uint32_t mrr2wr     : 8;
		volatile uint32_t mrr2mrw    : 8;
		volatile uint32_t reserved_0 : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dramset1tmg32 {
	struct {
		volatile uint32_t ws_fs2wck_sus : 4;
		volatile uint32_t reserved_0    : 4;
		volatile uint32_t t_wcksus      : 4;
		volatile uint32_t reserved_1    : 4;
		volatile uint32_t ws_off2ws_fs  : 4;
		volatile uint32_t reserved_2    : 12;
	} bits;
	volatile uint32_t configs;
};

union reg_initmr0 {
	struct {
		volatile uint32_t emr : 16;
		volatile uint32_t mr  : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_initmr1 {
	struct {
		volatile uint32_t emr3 : 16;
		volatile uint32_t emr2 : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_initmr2 {
	struct {
		volatile uint32_t mr5 : 16;
		volatile uint32_t mr4 : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_initmr3 {
	struct {
		volatile uint32_t mr6  : 16;
		volatile uint32_t mr22 : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_dfitmg0 {
	struct {
		volatile uint32_t dfi_tphy_wrlat   : 7;
		volatile uint32_t reserved_0       : 1;
		volatile uint32_t dfi_tphy_wrdata  : 6;
		volatile uint32_t reserved_1       : 2;
		volatile uint32_t dfi_t_rddata_en  : 7;
		volatile uint32_t reserved_2       : 1;
		volatile uint32_t dfi_t_ctrl_delay : 5;
		volatile uint32_t reserved_3       : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_dfitmg1 {
	struct {
		volatile uint32_t dfi_t_dram_clk_enable  : 5;
		volatile uint32_t reserved_0             : 3;
		volatile uint32_t dfi_t_dram_clk_disable : 5;
		volatile uint32_t reserved_1             : 3;
		volatile uint32_t dfi_t_wrdata_delay     : 5;
		volatile uint32_t reserved_2             : 11;
	} bits;
	volatile uint32_t configs;
};

union reg_dfitmg2 {
	struct {
		volatile uint32_t dfi_tphy_wrcslat : 7;
		volatile uint32_t reserved_0       : 1;
		volatile uint32_t dfi_tphy_rdcslat : 7;
		volatile uint32_t reserved_1       : 1;
		volatile uint32_t dfi_twck_delay   : 6;
		volatile uint32_t reserved_2       : 10;
	} bits;
	volatile uint32_t configs;
};

union reg_dfitmg4 {
	struct {
		volatile uint32_t dfi_twck_dis   : 8;
		volatile uint32_t dfi_twck_en_fs : 8;
		volatile uint32_t dfi_twck_en_wr : 8;
		volatile uint32_t dfi_twck_en_rd : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dfitmg5 {
	struct {
		volatile uint32_t dfi_twck_toggle_post : 8;
		volatile uint32_t dfi_twck_toggle_cs   : 8;
		volatile uint32_t dfi_twck_toggle      : 8;
		volatile uint32_t dfi_twck_fast_toggle : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dfilptmg0 {
	struct {
		volatile uint32_t dfi_lp_wakeup_pd  : 5;
		volatile uint32_t reserved_0        : 3;
		volatile uint32_t dfi_lp_wakeup_sr  : 5;
		volatile uint32_t reserved_1        : 3;
		volatile uint32_t dfi_lp_wakeup_dsm : 5;
		volatile uint32_t reserved_2        : 11;
	} bits;
	volatile uint32_t configs;
};

union reg_dfilptmg1 {
	struct {
		volatile uint32_t dfi_lp_wakeup_data : 5;
		volatile uint32_t reserved_0         : 3;
		volatile uint32_t dfi_tlp_resp       : 5;
		volatile uint32_t reserved_1         : 19;
	} bits;
	volatile uint32_t configs;
};

union reg_dfiupdtmg0 {
	struct {
		volatile uint32_t dfi_t_ctrlup_min : 10;
		volatile uint32_t reserved_0       : 6;
		volatile uint32_t dfi_t_ctrlup_max : 10;
		volatile uint32_t reserved_1       : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_dfiupdtmg1 {
	struct {
		volatile uint32_t dfi_t_ctrlupd_interval_max_x1024 : 8;
		volatile uint32_t reserved_0                       : 8;
		volatile uint32_t dfi_t_ctrlupd_interval_min_x1024 : 8;
		volatile uint32_t reserved_1                       : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dfimsgtmg0 {
	struct {
		volatile uint32_t dfi_t_ctrlmsg_resp : 8;
		volatile uint32_t reserved_0         : 24;
	} bits;
	volatile uint32_t configs;
};

union reg_dfiupdtmg2 {
	struct {
		volatile uint32_t dfi_t_ctrlupd_interval_type1      : 12;
		volatile uint32_t reserved_0                        : 17;
		volatile uint32_t ppt2_en                           : 1;
		volatile uint32_t dfi_t_ctrlupd_interval_type1_unit : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshset1tmg0 {
	struct {
		volatile uint32_t t_refi_x1_x32     : 16;
		volatile uint32_t refresh_to_x1_x32 : 6;
		volatile uint32_t reserved_0        : 2;
		volatile uint32_t refresh_margin    : 4;
		volatile uint32_t reserved_1        : 2;
		volatile uint32_t refresh_to_x1_sel : 1;
		volatile uint32_t t_refi_x1_sel     : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshset1tmg1 {
	struct {
		volatile uint32_t t_rfc_min    : 12;
		volatile uint32_t reserved_0   : 4;
		volatile uint32_t t_rfc_min_ab : 12;
		volatile uint32_t reserved_1   : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshset1tmg2 {
	struct {
		volatile uint32_t reserved_0 : 16;
		volatile uint32_t t_pbr2pbr  : 8;
		volatile uint32_t t_pbr2act  : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshset1tmg3 {
	struct {
		volatile uint32_t reserved_0        : 24;
		volatile uint32_t refresh_to_ab_x32 : 6;
		volatile uint32_t reserved_1        : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshset1tmg4 {
	struct {
		volatile uint32_t refresh_timer0_start_value_x32 : 12;
		volatile uint32_t reserved_0                     : 4;
		volatile uint32_t refresh_timer1_start_value_x32 : 12;
		volatile uint32_t reserved_1                     : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshset1tmg5 {
	struct {
		volatile uint32_t refresh_timer2_start_value_x32 : 12;
		volatile uint32_t reserved_0                     : 4;
		volatile uint32_t refresh_timer3_start_value_x32 : 12;
		volatile uint32_t reserved_1                     : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_rfmset1tmg0 {
	struct {
		volatile uint32_t t_rfmpb    : 12;
		volatile uint32_t reserved_0 : 20;
	} bits;
	volatile uint32_t configs;
};

union reg_zqset1tmg0 {
	struct {
		volatile uint32_t t_zq_long_nop  : 14;
		volatile uint32_t reserved_0     : 2;
		volatile uint32_t t_zq_short_nop : 10;
		volatile uint32_t reserved_1     : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_zqset1tmg1 {
	struct {
		volatile uint32_t t_zq_short_interval_x1024 : 20;
		volatile uint32_t t_zq_reset_nop            : 10;
		volatile uint32_t reserved_0                : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_zqset1tmg2 {
	struct {
		volatile uint32_t t_zq_stop  : 7;
		volatile uint32_t reserved_0 : 25;
	} bits;
	volatile uint32_t configs;
};

union reg_dqsoscctl0 {
	struct {
		volatile uint32_t dqsosc_enable        : 1;
		volatile uint32_t reserved_0           : 1;
		volatile uint32_t dqsosc_interval_unit : 1;
		volatile uint32_t reserved_1           : 1;
		volatile uint32_t dqsosc_interval      : 12;
		volatile uint32_t reserved_2           : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_derateint {
	struct {
		volatile uint32_t mr4_read_interval : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_derateval0 {
	struct {
		volatile uint32_t derated_t_rrd     : 6;
		volatile uint32_t reserved_0        : 2;
		volatile uint32_t derated_t_rp      : 7;
		volatile uint32_t reserved_1        : 1;
		volatile uint32_t derated_t_ras_min : 8;
		volatile uint32_t derated_t_rcd     : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_derateval1 {
	struct {
		volatile uint32_t derated_t_rc        : 8;
		volatile uint32_t derated_t_rcd_write : 8;
		volatile uint32_t reserved_0          : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_hwlptmg0 {
	struct {
		volatile uint32_t reserved_0     : 16;
		volatile uint32_t hw_lp_idle_x32 : 12;
		volatile uint32_t reserved_1     : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_schedtmg0 {
	struct {
		volatile uint32_t pageclose_timer : 8;
		volatile uint32_t rdwr_idle_gap   : 7;
		volatile uint32_t reserved_0      : 17;
	} bits;
	volatile uint32_t configs;
};

union reg_perfhpr1 {
	struct {
		volatile uint32_t hpr_max_starve      : 16;
		volatile uint32_t reserved_0          : 8;
		volatile uint32_t hpr_xact_run_length : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_perflpr1 {
	struct {
		volatile uint32_t lpr_max_starve      : 16;
		volatile uint32_t reserved_0          : 8;
		volatile uint32_t lpr_xact_run_length : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_perfwr1 {
	struct {
		volatile uint32_t w_max_starve      : 16;
		volatile uint32_t reserved_0        : 8;
		volatile uint32_t w_xact_run_length : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_tmgcfg {
	struct {
		volatile uint32_t frequency_ratio : 1;
		volatile uint32_t reserved_0      : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_ranktmg0 {
	struct {
		volatile uint32_t diff_rank_rd_gap : 8;
		volatile uint32_t diff_rank_wr_gap : 8;
		volatile uint32_t reserved_0       : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_ranktmg1 {
	struct {
		volatile uint32_t wr2rd_dr   : 8;
		volatile uint32_t rd2wr_dr   : 8;
		volatile uint32_t reserved_0 : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_pwrtmg {
	struct {
		volatile uint32_t powerdown_to_x32 : 7;
		volatile uint32_t reserved_0       : 9;
		volatile uint32_t selfref_to_x32   : 10;
		volatile uint32_t reserved_1       : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccctl0 {
	struct {
		volatile uint32_t wr_link_ecc_enable : 1;
		volatile uint32_t rd_link_ecc_enable : 1;
		volatile uint32_t reserved_0         : 30;
	} bits;
	volatile uint32_t configs;
};

union reg_mstr0 {
	struct {
		volatile uint32_t reserved_0     : 1;
		volatile uint32_t lpddr4         : 1;
		volatile uint32_t reserved_1     : 1;
		volatile uint32_t lpddr5         : 1;
		volatile uint32_t reserved_2     : 4;
		volatile uint32_t burst_mode     : 1;
		volatile uint32_t reserved_3     : 2;
		volatile uint32_t lpddr5x        : 1;
		volatile uint32_t data_bus_width : 2;
		volatile uint32_t reserved_4     : 2;
		volatile uint32_t burst_rdwr     : 5;
		volatile uint32_t reserved_5     : 3;
		volatile uint32_t active_ranks   : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_mstr2 {
	struct {
		volatile uint32_t target_frequency : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_mstr4 {
	struct {
		volatile uint32_t wck_on         : 1;
		volatile uint32_t reserved_0     : 3;
		volatile uint32_t wck_suspend_en : 1;
		volatile uint32_t reserved_1     : 3;
		volatile uint32_t ws_off_en      : 1;
		volatile uint32_t reserved_2     : 23;
	} bits;
	volatile uint32_t configs;
};

union reg_stat {
	struct {
		volatile uint32_t operating_mode        : 3;
		volatile uint32_t reserved_0            : 1;
		volatile uint32_t selfref_type          : 8;
		volatile uint32_t selfref_state         : 3;
		volatile uint32_t reserved_1            : 1;
		volatile uint32_t selfref_cam_not_empty : 1;
		volatile uint32_t reserved_2            : 15;
	} bits;
	volatile uint32_t configs;
};

union reg_mrctrl0 {
	struct {
		volatile uint32_t mr_type      : 1;
		volatile uint32_t reserved_0   : 2;
		volatile uint32_t sw_init_int  : 1;
		volatile uint32_t mr_rank      : 8;
		volatile uint32_t mr_addr      : 4;
		volatile uint32_t reserved_1   : 8;
		volatile uint32_t mrr_done_clr : 1;
		volatile uint32_t reserved_2   : 6;
		volatile uint32_t mr_wr        : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_mrctrl1 {
	struct {
		volatile uint32_t mr_data : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_mrstat {
	struct {
		volatile uint32_t mr_wr_busy : 1;
		volatile uint32_t reserved_0 : 15;
		volatile uint32_t mrr_done   : 1;
		volatile uint32_t reserved_1 : 15;
	} bits;
	volatile uint32_t configs;
};

union reg_mrrdata0 {
	struct {
		volatile uint32_t mrr_data_lwr : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_mrrdata1 {
	struct {
		volatile uint32_t mrr_data_upr : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_deratectl0 {
	struct {
		volatile uint32_t derate_enable           : 1;
		volatile uint32_t lpddr4_refresh_mode     : 1;
		volatile uint32_t derate_mr4_pause_fc     : 1;
		volatile uint32_t dis_trefi_x6x8          : 1;
		volatile uint32_t dis_trefi_x0125         : 1;
		volatile uint32_t use_slow_rm_in_low_temp : 1;
		volatile uint32_t reserved_0              : 26;
	} bits;
	volatile uint32_t configs;
};

union reg_deratectl1 {
	struct {
		volatile uint32_t active_derate_byte_rank0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_deratectl2 {
	struct {
		volatile uint32_t active_derate_byte_rank1 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_deratectl5 {
	struct {
		volatile uint32_t derate_temp_limit_intr_en    : 1;
		volatile uint32_t derate_temp_limit_intr_clr   : 1;
		volatile uint32_t derate_temp_limit_intr_force : 1;
		volatile uint32_t reserved_0                   : 29;
	} bits;
	volatile uint32_t configs;
};

union reg_deratectl6 {
	struct {
		volatile uint32_t derate_mr4_tuf_dis : 1;
		volatile uint32_t reserved_0         : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_deratestat0 {
	struct {
		volatile uint32_t derate_temp_limit_intr : 1;
		volatile uint32_t reserved_0             : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_deratedbgctl {
	struct {
		volatile uint32_t dbg_mr4_grp_sel  : 3;
		volatile uint32_t reserved_0       : 1;
		volatile uint32_t dbg_mr4_rank_sel : 2;
		volatile uint32_t reserved_1       : 26;
	} bits;
	volatile uint32_t configs;
};

union reg_deratedbgstat {
	struct {
		volatile uint32_t dbg_mr4_byte0 : 8;
		volatile uint32_t dbg_mr4_byte1 : 8;
		volatile uint32_t dbg_mr4_byte2 : 8;
		volatile uint32_t dbg_mr4_byte3 : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_pwrctl {
	struct {
		volatile uint32_t selfref_en              : 4;
		volatile uint32_t powerdown_en            : 5;
		volatile uint32_t en_dfi_dram_clk_disable : 1;
		volatile uint32_t reserved_0              : 1;
		volatile uint32_t selfref_sw              : 1;
		volatile uint32_t reserved_1              : 3;
		volatile uint32_t stay_in_selfref         : 1;
		volatile uint32_t dis_cam_drain_selfref   : 1;
		volatile uint32_t lpddr4_sr_allowed       : 1;
		volatile uint32_t dsm_en                  : 1;
		volatile uint32_t reserved_2              : 13;
	} bits;
	volatile uint32_t configs;
};

union reg_hwlpctl {
	struct {
		volatile uint32_t hw_lp_en           : 1;
		volatile uint32_t hw_lp_exit_idle_en : 1;
		volatile uint32_t hw_lp_ctrl         : 1;
		volatile uint32_t reserved_0         : 29;
	} bits;
	volatile uint32_t configs;
};

union reg_clkgatectl {
	struct {
		volatile uint32_t bsm_clk_on : 6;
		volatile uint32_t reserved_0 : 26;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshmod0 {
	struct {
		volatile uint32_t refresh_burst           : 6;
		volatile uint32_t auto_refab_en           : 2;
		volatile uint32_t per_bank_refresh        : 1;
		volatile uint32_t per_bank_refresh_opt_en : 1;
		volatile uint32_t reserved_0              : 22;
	} bits;
	volatile uint32_t configs;
};

union reg_rfshctl0 {
	struct {
		volatile uint32_t dis_auto_refresh     : 1;
		volatile uint32_t reserved_0           : 3;
		volatile uint32_t refresh_update_level : 1;
		volatile uint32_t reserved_1           : 27;
	} bits;
	volatile uint32_t configs;
};

union reg_rfmmod0 {
	struct {
		volatile uint32_t rfm_en       : 1;
		volatile uint32_t reserved_0   : 3;
		volatile uint32_t rfmsbc       : 1;
		volatile uint32_t reserved_1   : 3;
		volatile uint32_t raaimt       : 5;
		volatile uint32_t reserved_2   : 3;
		volatile uint32_t raamult      : 2;
		volatile uint32_t raadec       : 2;
		volatile uint32_t reserved_3   : 4;
		volatile uint32_t rfmth_rm_thr : 5;
		volatile uint32_t reserved_4   : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_rfmctl {
	struct {
		volatile uint32_t dbg_raa_rank    : 4;
		volatile uint32_t dbg_raa_bg_bank : 28;
	} bits;
	volatile uint32_t configs;
};

union reg_rfmstat {
	struct {
		volatile uint32_t rank_raa_cnt_gt0 : 16;
		volatile uint32_t dbg_raa_cnt      : 11;
		volatile uint32_t reserved_0       : 5;
	} bits;
	volatile uint32_t configs;
};

union reg_zqctl0 {
	struct {
		volatile uint32_t reserved_0         : 29;
		volatile uint32_t zq_resistor_shared : 1;
		volatile uint32_t reserved_1         : 1;
		volatile uint32_t dis_auto_zq        : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_zqctl1 {
	struct {
		volatile uint32_t zq_reset   : 1;
		volatile uint32_t reserved_0 : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_zqctl2 {
	struct {
		volatile uint32_t dis_srx_zqcl       : 1;
		volatile uint32_t dis_srx_zqcl_hwffc : 1;
		volatile uint32_t reserved_0         : 30;
	} bits;
	volatile uint32_t configs;
};

union reg_zqstat {
	struct {
		volatile uint32_t zq_reset_busy : 1;
		volatile uint32_t reserved_0    : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_dqsoscruntime {
	struct {
		volatile uint32_t dqsosc_runtime  : 8;
		volatile uint32_t reserved_0      : 8;
		volatile uint32_t wck2dqo_runtime : 8;
		volatile uint32_t reserved_1      : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dqsoscstat0 {
	struct {
		volatile uint32_t dqsosc_state         : 3;
		volatile uint32_t reserved_0           : 1;
		volatile uint32_t dqsosc_per_rank_stat : 28;
	} bits;
	volatile uint32_t configs;
};

union reg_dqsosccfg0 {
	struct {
		volatile uint32_t dis_dqsosc_srx : 1;
		volatile uint32_t reserved_0     : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_sched0 {
	struct {
		volatile uint32_t dis_opt_wrecc_collision_flush : 1;
		volatile uint32_t prefer_write                  : 1;
		volatile uint32_t pageclose                     : 1;
		volatile uint32_t rdwr_switch_policy_sel        : 1;
		volatile uint32_t opt_wrcam_fill_level          : 1;
		volatile uint32_t dis_opt_ntt_by_act            : 1;
		volatile uint32_t dis_opt_ntt_by_pre            : 1;
		volatile uint32_t autopre_rmw                   : 1;
		volatile uint32_t lpr_num_entries               : 7;
		volatile uint32_t lpddr4_opt_act_timing         : 1;
		volatile uint32_t lpddr5_opt_act_timing         : 1;
		volatile uint32_t reserved_0                    : 10;
		volatile uint32_t opt_act_lat                   : 1;
		volatile uint32_t reserved_1                    : 1;
		volatile uint32_t prefer_read                   : 1;
		volatile uint32_t dis_speculative_act           : 1;
		volatile uint32_t opt_vprw_sch                  : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_sched1 {
	struct {
		volatile uint32_t reserved_0              : 12;
		volatile uint32_t delay_switch_write      : 4;
		volatile uint32_t visible_window_limit_wr : 3;
		volatile uint32_t reserved_1              : 1;
		volatile uint32_t visible_window_limit_rd : 3;
		volatile uint32_t reserved_2              : 1;
		volatile uint32_t page_hit_limit_wr       : 3;
		volatile uint32_t reserved_3              : 1;
		volatile uint32_t page_hit_limit_rd       : 3;
		volatile uint32_t opt_hit_gt_hpr          : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_sched3 {
	struct {
		volatile uint32_t wrcam_lowthresh     : 8;
		volatile uint32_t wrcam_highthresh    : 8;
		volatile uint32_t wr_pghit_num_thresh : 8;
		volatile uint32_t rd_pghit_num_thresh : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_sched4 {
	struct {
		volatile uint32_t rd_act_idle_gap    : 8;
		volatile uint32_t wr_act_idle_gap    : 8;
		volatile uint32_t rd_page_exp_cycles : 8;
		volatile uint32_t wr_page_exp_cycles : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_sched5 {
	struct {
		volatile uint32_t wrecc_cam_lowthresh                 : 8;
		volatile uint32_t wrecc_cam_highthresh                : 20;
		volatile uint32_t dis_opt_loaded_wrecc_cam_fill_level : 1;
		volatile uint32_t dis_opt_valid_wrecc_cam_fill_level  : 1;
		volatile uint32_t reserved_0                          : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_hwffcctl {
	struct {
		volatile uint32_t hwffc_en               : 2;
		volatile uint32_t reserved_0             : 2;
		volatile uint32_t init_fsp               : 1;
		volatile uint32_t init_vrcg              : 1;
		volatile uint32_t target_vrcg            : 1;
		volatile uint32_t cke_power_down_mode    : 1;
		volatile uint32_t power_saving_ctrl_word : 4;
		volatile uint32_t ctrl_word_num          : 4;
		volatile uint32_t reserved_1             : 8;
		volatile uint32_t skip_mrw_odtvref       : 1;
		volatile uint32_t skip_zq_stop_start     : 1;
		volatile uint32_t zq_interval            : 2;
		volatile uint32_t reserved_2             : 3;
		volatile uint32_t hwffc_mode             : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_hwffcstat {
	struct {
		volatile uint32_t hwffc_in_progress    : 1;
		volatile uint32_t hwffc_operating_mode : 1;
		volatile uint32_t reserved_0           : 2;
		volatile uint32_t current_frequency    : 4;
		volatile uint32_t current_fsp          : 1;
		volatile uint32_t current_vrcg         : 1;
		volatile uint32_t reserved_1           : 22;
	} bits;
	volatile uint32_t configs;
};

union reg_dfilpcfg0 {
	struct {
		volatile uint32_t dfi_lp_en_pd       : 1;
		volatile uint32_t reserved_0         : 3;
		volatile uint32_t dfi_lp_en_sr       : 1;
		volatile uint32_t reserved_1         : 3;
		volatile uint32_t dfi_lp_en_dsm      : 1;
		volatile uint32_t reserved_2         : 7;
		volatile uint32_t dfi_lp_en_data     : 1;
		volatile uint32_t reserved_3         : 3;
		volatile uint32_t dfi_lp_data_req_en : 1;
		volatile uint32_t reserved_4         : 11;
	} bits;
	volatile uint32_t configs;
};

union reg_dfiupd0 {
	struct {
		volatile uint32_t reserved_0           : 15;
		volatile uint32_t dfi_phyupd_en        : 1;
		volatile uint32_t reserved_1           : 13;
		volatile uint32_t ctrlupd_pre_srx      : 1;
		volatile uint32_t dis_auto_ctrlupd_srx : 1;
		volatile uint32_t dis_auto_ctrlupd     : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_dfimisc {
	struct {
		volatile uint32_t dfi_init_complete_en : 1;
		volatile uint32_t phy_dbi_mode         : 1;
		volatile uint32_t dfi_data_cs_polarity : 1;
		volatile uint32_t reserved_0           : 1;
		volatile uint32_t dfi_reset_n          : 1;
		volatile uint32_t dfi_init_start       : 1;
		volatile uint32_t reserved_1           : 1;
		volatile uint32_t lp_optimized_write   : 1;
		volatile uint32_t dfi_frequency        : 5;
		volatile uint32_t reserved_2           : 1;
		volatile uint32_t dfi_freq_fsp         : 2;
		volatile uint32_t dfi_channel_mode     : 2;
		volatile uint32_t reserved_3           : 14;
	} bits;
	volatile uint32_t configs;
};

union reg_dfistat {
	struct {
		volatile uint32_t dfi_init_complete    : 1;
		volatile uint32_t dfi_lp_ctrl_ack_stat : 1;
		volatile uint32_t dfi_lp_data_ack_stat : 1;
		volatile uint32_t reserved_0           : 29;
	} bits;
	volatile uint32_t configs;
};

union reg_dfiphymstr {
	struct {
		volatile uint32_t dfi_phymstr_en          : 1;
		volatile uint32_t reserved_0              : 23;
		volatile uint32_t dfi_phymstr_blk_ref_x32 : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dfi0msgctl0 {
	struct {
		volatile uint32_t dfi0_ctrlmsg_data     : 16;
		volatile uint32_t dfi0_ctrlmsg_cmd      : 8;
		volatile uint32_t dfi0_ctrlmsg_tout_clr : 1;
		volatile uint32_t reserved_0            : 6;
		volatile uint32_t dfi0_ctrlmsg_req      : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_dfi0msgstat0 {
	struct {
		volatile uint32_t dfi0_ctrlmsg_req_busy  : 1;
		volatile uint32_t reserved_0             : 15;
		volatile uint32_t dfi0_ctrlmsg_resp_tout : 1;
		volatile uint32_t reserved_1             : 15;
	} bits;
	volatile uint32_t configs;
};

union reg_poisoncfg {
	struct {
		volatile uint32_t wr_poison_slverr_en : 1;
		volatile uint32_t reserved_0          : 3;
		volatile uint32_t wr_poison_intr_en   : 1;
		volatile uint32_t reserved_1          : 3;
		volatile uint32_t wr_poison_intr_clr  : 1;
		volatile uint32_t reserved_2          : 7;
		volatile uint32_t rd_poison_slverr_en : 1;
		volatile uint32_t reserved_3          : 3;
		volatile uint32_t rd_poison_intr_en   : 1;
		volatile uint32_t reserved_4          : 3;
		volatile uint32_t rd_poison_intr_clr  : 1;
		volatile uint32_t reserved_5          : 7;
	} bits;
	volatile uint32_t configs;
};

union reg_poisonstat {
	struct {
		volatile uint32_t wr_poison_intr_0  : 1;
		volatile uint32_t wr_poison_intr_1  : 1;
		volatile uint32_t wr_poison_intr_2  : 1;
		volatile uint32_t wr_poison_intr_3  : 1;
		volatile uint32_t wr_poison_intr_4  : 1;
		volatile uint32_t wr_poison_intr_5  : 1;
		volatile uint32_t wr_poison_intr_6  : 1;
		volatile uint32_t wr_poison_intr_7  : 1;
		volatile uint32_t wr_poison_intr_8  : 1;
		volatile uint32_t wr_poison_intr_9  : 1;
		volatile uint32_t wr_poison_intr_10 : 1;
		volatile uint32_t wr_poison_intr_11 : 1;
		volatile uint32_t wr_poison_intr_12 : 1;
		volatile uint32_t wr_poison_intr_13 : 1;
		volatile uint32_t wr_poison_intr_14 : 1;
		volatile uint32_t wr_poison_intr_15 : 1;
		volatile uint32_t rd_poison_intr_0  : 1;
		volatile uint32_t rd_poison_intr_1  : 1;
		volatile uint32_t rd_poison_intr_2  : 1;
		volatile uint32_t rd_poison_intr_3  : 1;
		volatile uint32_t rd_poison_intr_4  : 1;
		volatile uint32_t rd_poison_intr_5  : 1;
		volatile uint32_t rd_poison_intr_6  : 1;
		volatile uint32_t rd_poison_intr_7  : 1;
		volatile uint32_t rd_poison_intr_8  : 1;
		volatile uint32_t rd_poison_intr_9  : 1;
		volatile uint32_t rd_poison_intr_10 : 1;
		volatile uint32_t rd_poison_intr_11 : 1;
		volatile uint32_t rd_poison_intr_12 : 1;
		volatile uint32_t rd_poison_intr_13 : 1;
		volatile uint32_t rd_poison_intr_14 : 1;
		volatile uint32_t rd_poison_intr_15 : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccfg0 {
	struct {
		volatile uint32_t ecc_mode                  : 3;
		volatile uint32_t test_mode                 : 1;
		volatile uint32_t reserved_0                : 2;
		volatile uint32_t ecc_ap_en                 : 1;
		volatile uint32_t ecc_region_remap_en       : 1;
		volatile uint32_t ecc_region_map            : 7;
		volatile uint32_t reserved_1                : 1;
		volatile uint32_t blk_channel_idle_time_x32 : 6;
		volatile uint32_t reserved_2                : 2;
		volatile uint32_t ecc_ap_err_threshold      : 5;
		volatile uint32_t ecc_region_map_other      : 1;
		volatile uint32_t ecc_region_map_granu      : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccfg1 {
	struct {
		volatile uint32_t data_poison_en          : 1;
		volatile uint32_t data_poison_bit         : 1;
		volatile uint32_t reserved_0              : 2;
		volatile uint32_t ecc_region_parity_lock  : 1;
		volatile uint32_t ecc_region_waste_lock   : 1;
		volatile uint32_t reserved_1              : 1;
		volatile uint32_t blk_channel_active_term : 1;
		volatile uint32_t active_blk_channel      : 5;
		volatile uint32_t reserved_2              : 19;
	} bits;
	volatile uint32_t configs;
};

union reg_eccstat {
	struct {
		volatile uint32_t ecc_corrected_bit_num : 7;
		volatile uint32_t reserved_0            : 1;
		volatile uint32_t ecc_corrected_err     : 8;
		volatile uint32_t ecc_uncorrected_err   : 8;
		volatile uint32_t sbr_read_ecc_ce       : 1;
		volatile uint32_t sbr_read_ecc_ue       : 1;
		volatile uint32_t reserved_1            : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_eccctl {
	struct {
		volatile uint32_t ecc_corrected_err_clr          : 1;
		volatile uint32_t ecc_uncorrected_err_clr        : 1;
		volatile uint32_t ecc_corr_err_cnt_clr           : 1;
		volatile uint32_t ecc_uncorr_err_cnt_clr         : 1;
		volatile uint32_t ecc_ap_err_intr_clr            : 1;
		volatile uint32_t reserved_0                     : 3;
		volatile uint32_t ecc_corrected_err_intr_en      : 1;
		volatile uint32_t ecc_uncorrected_err_intr_en    : 1;
		volatile uint32_t ecc_ap_err_intr_en             : 1;
		volatile uint32_t reserved_1                     : 5;
		volatile uint32_t ecc_corrected_err_intr_force   : 1;
		volatile uint32_t ecc_uncorrected_err_intr_force : 1;
		volatile uint32_t ecc_ap_err_intr_force          : 1;
		volatile uint32_t reserved_2                     : 13;
	} bits;
	volatile uint32_t configs;
};

union reg_eccerrcnt {
	struct {
		volatile uint32_t ecc_corr_err_cnt   : 16;
		volatile uint32_t ecc_uncorr_err_cnt : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccaddr0 {
	struct {
		volatile uint32_t ecc_corr_row  : 24;
		volatile uint32_t ecc_corr_rank : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccaddr1 {
	struct {
		volatile uint32_t ecc_corr_col  : 11;
		volatile uint32_t reserved_0    : 5;
		volatile uint32_t ecc_corr_bank : 8;
		volatile uint32_t ecc_corr_bg   : 4;
		volatile uint32_t ecc_corr_cid  : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccsyn0 {
	struct {
		volatile uint32_t ecc_corr_syndromes_31_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccsyn1 {
	struct {
		volatile uint32_t ecc_corr_syndromes_63_32 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ecccsyn2 {
	struct {
		volatile uint32_t ecc_corr_syndromes_71_64 : 8;
		volatile uint32_t ecc_corr_syndromes_79_72 : 8;
		volatile uint32_t cb_corr_syndrome         : 8;
		volatile uint32_t reserved_0               : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_eccbitmask0 {
	struct {
		volatile uint32_t ecc_corr_bit_mask_31_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_eccbitmask1 {
	struct {
		volatile uint32_t ecc_corr_bit_mask_63_32 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_eccbitmask2 {
	struct {
		volatile uint32_t ecc_corr_bit_mask_71_64 : 8;
		volatile uint32_t ecc_corr_bit_mask_79_72 : 8;
		volatile uint32_t reserved_0              : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_eccuaddr0 {
	struct {
		volatile uint32_t ecc_uncorr_row  : 24;
		volatile uint32_t ecc_uncorr_rank : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_eccuaddr1 {
	struct {
		volatile uint32_t ecc_uncorr_col  : 11;
		volatile uint32_t reserved_0      : 5;
		volatile uint32_t ecc_uncorr_bank : 8;
		volatile uint32_t ecc_uncorr_bg   : 4;
		volatile uint32_t ecc_uncorr_cid  : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_eccusyn0 {
	struct {
		volatile uint32_t ecc_uncorr_syndromes_31_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_eccusyn1 {
	struct {
		volatile uint32_t ecc_uncorr_syndromes_63_32 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_eccusyn2 {
	struct {
		volatile uint32_t ecc_uncorr_syndromes_71_64 : 8;
		volatile uint32_t ecc_uncorr_syndromes_79_72 : 8;
		volatile uint32_t cb_uncorr_syndrome         : 8;
		volatile uint32_t reserved_0                 : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_eccpoisonaddr0 {
	struct {
		volatile uint32_t ecc_poison_col  : 12;
		volatile uint32_t reserved_0      : 4;
		volatile uint32_t ecc_poison_cid  : 8;
		volatile uint32_t ecc_poison_rank : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_eccpoisonaddr1 {
	struct {
		volatile uint32_t ecc_poison_row  : 24;
		volatile uint32_t ecc_poison_bank : 4;
		volatile uint32_t ecc_poison_bg   : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_eccapstat {
	struct {
		volatile uint32_t ecc_ap_err : 1;
		volatile uint32_t reserved_0 : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparcfg0 {
	struct {
		volatile uint32_t oc_parity_en                  : 1;
		volatile uint32_t oc_parity_type                : 1;
		volatile uint32_t reserved_0                    : 2;
		volatile uint32_t par_wdata_err_intr_en         : 1;
		volatile uint32_t par_wdata_slverr_en           : 1;
		volatile uint32_t par_wdata_err_intr_clr        : 1;
		volatile uint32_t par_wdata_err_intr_force      : 1;
		volatile uint32_t par_wdata_axi_check_bypass_en : 1;
		volatile uint32_t reserved_1                    : 3;
		volatile uint32_t par_rdata_slverr_en           : 1;
		volatile uint32_t par_rdata_err_intr_en         : 1;
		volatile uint32_t par_rdata_err_intr_clr        : 1;
		volatile uint32_t par_rdata_err_intr_force      : 1;
		volatile uint32_t reserved_2                    : 4;
		volatile uint32_t par_addr_slverr_en            : 1;
		volatile uint32_t par_waddr_err_intr_en         : 1;
		volatile uint32_t par_waddr_err_intr_clr        : 1;
		volatile uint32_t par_raddr_err_intr_en         : 1;
		volatile uint32_t par_raddr_err_intr_clr        : 1;
		volatile uint32_t par_waddr_err_intr_force      : 1;
		volatile uint32_t par_raddr_err_intr_force      : 1;
		volatile uint32_t reserved_3                    : 5;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparcfg1 {
	struct {
		volatile uint32_t par_poison_en               : 1;
		volatile uint32_t reserved_0                  : 1;
		volatile uint32_t par_poison_loc_rd_dfi       : 1;
		volatile uint32_t par_poison_loc_rd_iecc_type : 1;
		volatile uint32_t par_poison_loc_rd_port      : 4;
		volatile uint32_t par_poison_loc_wr_port      : 4;
		volatile uint32_t reserved_1                  : 4;
		volatile uint32_t par_poison_byte_num         : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat0 {
	struct {
		volatile uint32_t par_waddr_err_intr_0  : 1;
		volatile uint32_t par_waddr_err_intr_1  : 1;
		volatile uint32_t par_waddr_err_intr_2  : 1;
		volatile uint32_t par_waddr_err_intr_3  : 1;
		volatile uint32_t par_waddr_err_intr_4  : 1;
		volatile uint32_t par_waddr_err_intr_5  : 1;
		volatile uint32_t par_waddr_err_intr_6  : 1;
		volatile uint32_t par_waddr_err_intr_7  : 1;
		volatile uint32_t par_waddr_err_intr_8  : 1;
		volatile uint32_t par_waddr_err_intr_9  : 1;
		volatile uint32_t par_waddr_err_intr_10 : 1;
		volatile uint32_t par_waddr_err_intr_11 : 1;
		volatile uint32_t par_waddr_err_intr_12 : 1;
		volatile uint32_t par_waddr_err_intr_13 : 1;
		volatile uint32_t par_waddr_err_intr_14 : 1;
		volatile uint32_t par_waddr_err_intr_15 : 1;
		volatile uint32_t par_raddr_err_intr_0  : 1;
		volatile uint32_t par_raddr_err_intr_1  : 1;
		volatile uint32_t par_raddr_err_intr_2  : 1;
		volatile uint32_t par_raddr_err_intr_3  : 1;
		volatile uint32_t par_raddr_err_intr_4  : 1;
		volatile uint32_t par_raddr_err_intr_5  : 1;
		volatile uint32_t par_raddr_err_intr_6  : 1;
		volatile uint32_t par_raddr_err_intr_7  : 1;
		volatile uint32_t par_raddr_err_intr_8  : 1;
		volatile uint32_t par_raddr_err_intr_9  : 1;
		volatile uint32_t par_raddr_err_intr_10 : 1;
		volatile uint32_t par_raddr_err_intr_11 : 1;
		volatile uint32_t par_raddr_err_intr_12 : 1;
		volatile uint32_t par_raddr_err_intr_13 : 1;
		volatile uint32_t par_raddr_err_intr_14 : 1;
		volatile uint32_t par_raddr_err_intr_15 : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat1 {
	struct {
		volatile uint32_t par_wdata_in_err_intr_0  : 1;
		volatile uint32_t par_wdata_in_err_intr_1  : 1;
		volatile uint32_t par_wdata_in_err_intr_2  : 1;
		volatile uint32_t par_wdata_in_err_intr_3  : 1;
		volatile uint32_t par_wdata_in_err_intr_4  : 1;
		volatile uint32_t par_wdata_in_err_intr_5  : 1;
		volatile uint32_t par_wdata_in_err_intr_6  : 1;
		volatile uint32_t par_wdata_in_err_intr_7  : 1;
		volatile uint32_t par_wdata_in_err_intr_8  : 1;
		volatile uint32_t par_wdata_in_err_intr_9  : 1;
		volatile uint32_t par_wdata_in_err_intr_10 : 1;
		volatile uint32_t par_wdata_in_err_intr_11 : 1;
		volatile uint32_t par_wdata_in_err_intr_12 : 1;
		volatile uint32_t par_wdata_in_err_intr_13 : 1;
		volatile uint32_t par_wdata_in_err_intr_14 : 1;
		volatile uint32_t par_wdata_in_err_intr_15 : 1;
		volatile uint32_t par_rdata_err_intr_0     : 1;
		volatile uint32_t par_rdata_err_intr_1     : 1;
		volatile uint32_t par_rdata_err_intr_2     : 1;
		volatile uint32_t par_rdata_err_intr_3     : 1;
		volatile uint32_t par_rdata_err_intr_4     : 1;
		volatile uint32_t par_rdata_err_intr_5     : 1;
		volatile uint32_t par_rdata_err_intr_6     : 1;
		volatile uint32_t par_rdata_err_intr_7     : 1;
		volatile uint32_t par_rdata_err_intr_8     : 1;
		volatile uint32_t par_rdata_err_intr_9     : 1;
		volatile uint32_t par_rdata_err_intr_10    : 1;
		volatile uint32_t par_rdata_err_intr_11    : 1;
		volatile uint32_t par_rdata_err_intr_12    : 1;
		volatile uint32_t par_rdata_err_intr_13    : 1;
		volatile uint32_t par_rdata_err_intr_14    : 1;
		volatile uint32_t par_rdata_err_intr_15    : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat2 {
	struct {
		volatile uint32_t par_wdata_out_err_intr    : 4;
		volatile uint32_t par_rdata_in_err_ecc_intr : 1;
		volatile uint32_t reserved_0                : 3;
		volatile uint32_t par_rdata_log_port_num    : 4;
		volatile uint32_t reserved_1                : 20;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat3 {
	struct {
		volatile uint32_t par_rdata_log_byte_num : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat4 {
	struct {
		volatile uint32_t par_waddr_log_low : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat5 {
	struct {
		volatile uint32_t par_waddr_log_high     : 28;
		volatile uint32_t par_waddr_log_port_num : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat6 {
	struct {
		volatile uint32_t par_raddr_log_low : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat7 {
	struct {
		volatile uint32_t par_raddr_log_high     : 28;
		volatile uint32_t par_raddr_log_port_num : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_ocparstat8 {
	struct {
		volatile uint32_t par_rdata_log_high_byte_num : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ocsapcfg0 {
	struct {
		volatile uint32_t ocsap_par_en              : 1;
		volatile uint32_t reserved_0                : 7;
		volatile uint32_t ocsap_poison_en           : 1;
		volatile uint32_t reserved_1                : 3;
		volatile uint32_t wdataram_addr_poison_loc  : 1;
		volatile uint32_t rdataram_addr_poison_loc  : 1;
		volatile uint32_t reserved_2                : 2;
		volatile uint32_t wdataram_addr_poison_ctl  : 3;
		volatile uint32_t reserved_3                : 5;
		volatile uint32_t rdataram_addr_poison_ctl  : 3;
		volatile uint32_t reserved_4                : 1;
		volatile uint32_t rdataram_addr_poison_port : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_ocecccfg0 {
	struct {
		volatile uint32_t ocecc_en                         : 1;
		volatile uint32_t reserved_0                       : 3;
		volatile uint32_t ocecc_uncorrected_err_intr_en    : 1;
		volatile uint32_t ocecc_wdata_slverr_en            : 1;
		volatile uint32_t ocecc_uncorrected_err_intr_clr   : 1;
		volatile uint32_t ocecc_uncorrected_err_intr_force : 1;
		volatile uint32_t reserved_1                       : 5;
		volatile uint32_t ocecc_rdata_slverr_en            : 1;
		volatile uint32_t reserved_2                       : 18;
	} bits;
	volatile uint32_t configs;
};

union reg_ocecccfg1 {
	struct {
		volatile uint32_t ocecc_poison_en                    : 1;
		volatile uint32_t ocecc_poison_egen_mr_rd_0          : 1;
		volatile uint32_t ocecc_poison_egen_mr_rd_0_byte_num : 5;
		volatile uint32_t ocecc_poison_egen_xpi_rd_out       : 1;
		volatile uint32_t ocecc_poison_port_num              : 4;
		volatile uint32_t ocecc_poison_egen_mr_rd_1          : 1;
		volatile uint32_t ocecc_poison_egen_mr_rd_1_byte_num : 5;
		volatile uint32_t ocecc_poison_egen_xpi_rd_0         : 1;
		volatile uint32_t ocecc_poison_ecc_corr_uncorr       : 2;
		volatile uint32_t ocecc_poison_pgen_rd               : 1;
		volatile uint32_t reserved_0                         : 1;
		volatile uint32_t ocecc_poison_pgen_mr_ecc           : 1;
		volatile uint32_t reserved_1                         : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_oceccstat0 {
	struct {
		volatile uint32_t ocecc_uncorrected_err : 1;
		volatile uint32_t reserved_0            : 16;
		volatile uint32_t ocecc_err_ddrc_mr_rd  : 1;
		volatile uint32_t reserved_1            : 1;
		volatile uint32_t par_err_mr_ecc        : 1;
		volatile uint32_t par_err_rd            : 1;
		volatile uint32_t reserved_2            : 11;
	} bits;
	volatile uint32_t configs;
};

union reg_oceccstat1 {
	struct {
		volatile uint32_t ocecc_err_xpi_wr_in_0  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_1  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_2  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_3  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_4  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_5  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_6  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_7  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_8  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_9  : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_10 : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_11 : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_12 : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_13 : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_14 : 1;
		volatile uint32_t ocecc_err_xpi_wr_in_15 : 1;
		volatile uint32_t ocecc_err_xpi_rd_0     : 1;
		volatile uint32_t ocecc_err_xpi_rd_1     : 1;
		volatile uint32_t ocecc_err_xpi_rd_2     : 1;
		volatile uint32_t ocecc_err_xpi_rd_3     : 1;
		volatile uint32_t ocecc_err_xpi_rd_4     : 1;
		volatile uint32_t ocecc_err_xpi_rd_5     : 1;
		volatile uint32_t ocecc_err_xpi_rd_6     : 1;
		volatile uint32_t ocecc_err_xpi_rd_7     : 1;
		volatile uint32_t ocecc_err_xpi_rd_8     : 1;
		volatile uint32_t ocecc_err_xpi_rd_9     : 1;
		volatile uint32_t ocecc_err_xpi_rd_10    : 1;
		volatile uint32_t ocecc_err_xpi_rd_11    : 1;
		volatile uint32_t ocecc_err_xpi_rd_12    : 1;
		volatile uint32_t ocecc_err_xpi_rd_13    : 1;
		volatile uint32_t ocecc_err_xpi_rd_14    : 1;
		volatile uint32_t ocecc_err_xpi_rd_15    : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_oceccstat2 {
	struct {
		volatile uint32_t ocecc_err_ddrc_mr_rd_byte_num : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_occapcfg {
	struct {
		volatile uint32_t occap_en                      : 1;
		volatile uint32_t reserved_0                    : 15;
		volatile uint32_t occap_arb_intr_en             : 1;
		volatile uint32_t occap_arb_intr_clr            : 1;
		volatile uint32_t occap_arb_intr_force          : 1;
		volatile uint32_t reserved_1                    : 5;
		volatile uint32_t occap_arb_cmp_poison_seq      : 1;
		volatile uint32_t occap_arb_cmp_poison_parallel : 1;
		volatile uint32_t occap_arb_cmp_poison_err_inj  : 1;
		volatile uint32_t occap_arb_raq_poison_en       : 1;
		volatile uint32_t reserved_2                    : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_occapstat {
	struct {
		volatile uint32_t reserved_0                        : 16;
		volatile uint32_t occap_arb_err_intr                : 1;
		volatile uint32_t occap_arb_cmp_poison_complete     : 1;
		volatile uint32_t reserved_1                        : 6;
		volatile uint32_t occap_arb_cmp_poison_seq_err      : 1;
		volatile uint32_t occap_arb_cmp_poison_parallel_err : 1;
		volatile uint32_t reserved_2                        : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_occapcfg1 {
	struct {
		volatile uint32_t occap_ddrc_data_intr_en         : 1;
		volatile uint32_t occap_ddrc_data_intr_clr        : 1;
		volatile uint32_t occap_ddrc_data_intr_force      : 1;
		volatile uint32_t reserved_0                      : 5;
		volatile uint32_t occap_ddrc_data_poison_seq      : 1;
		volatile uint32_t occap_ddrc_data_poison_parallel : 1;
		volatile uint32_t occap_ddrc_data_poison_err_inj  : 1;
		volatile uint32_t reserved_1                      : 5;
		volatile uint32_t occap_ddrc_ctrl_intr_en         : 1;
		volatile uint32_t occap_ddrc_ctrl_intr_clr        : 1;
		volatile uint32_t occap_ddrc_ctrl_intr_force      : 1;
		volatile uint32_t reserved_2                      : 5;
		volatile uint32_t occap_ddrc_ctrl_poison_seq      : 1;
		volatile uint32_t occap_ddrc_ctrl_poison_parallel : 1;
		volatile uint32_t occap_ddrc_ctrl_poison_err_inj  : 1;
		volatile uint32_t reserved_3                      : 5;
	} bits;
	volatile uint32_t configs;
};

union reg_occapstat1 {
	struct {
		volatile uint32_t occap_ddrc_data_err_intr            : 1;
		volatile uint32_t occap_ddrc_data_poison_complete     : 1;
		volatile uint32_t reserved_0                          : 6;
		volatile uint32_t occap_ddrc_data_poison_seq_err      : 1;
		volatile uint32_t occap_ddrc_data_poison_parallel_err : 1;
		volatile uint32_t reserved_1                          : 6;
		volatile uint32_t occap_ddrc_ctrl_err_intr            : 1;
		volatile uint32_t occap_ddrc_ctrl_poison_complete     : 1;
		volatile uint32_t reserved_2                          : 6;
		volatile uint32_t occap_ddrc_ctrl_poison_seq_err      : 1;
		volatile uint32_t occap_ddrc_ctrl_poison_parallel_err : 1;
		volatile uint32_t reserved_3                          : 6;
	} bits;
	volatile uint32_t configs;
};

union reg_occapcfg2 {
	struct {
		volatile uint32_t occap_dfiic_intr_en    : 1;
		volatile uint32_t occap_dfiic_intr_clr   : 1;
		volatile uint32_t occap_dfiic_intr_force : 1;
		volatile uint32_t reserved_0             : 29;
	} bits;
	volatile uint32_t configs;
};

union reg_occapstat2 {
	struct {
		volatile uint32_t occap_dfiic_err_intr : 1;
		volatile uint32_t reserved_0           : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_regparcfg {
	struct {
		volatile uint32_t reg_par_en             : 1;
		volatile uint32_t reg_par_err_intr_en    : 1;
		volatile uint32_t reg_par_err_intr_clr   : 1;
		volatile uint32_t reg_par_err_intr_force : 1;
		volatile uint32_t reserved_0             : 4;
		volatile uint32_t reg_par_poison_en      : 1;
		volatile uint32_t reserved_1             : 23;
	} bits;
	volatile uint32_t configs;
};

union reg_regparstat {
	struct {
		volatile uint32_t reg_par_err_intr : 1;
		volatile uint32_t reserved_0       : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccctl1 {
	struct {
		volatile uint32_t rd_link_ecc_corr_intr_en      : 1;
		volatile uint32_t rd_link_ecc_corr_intr_clr     : 1;
		volatile uint32_t rd_link_ecc_corr_cnt_clr      : 1;
		volatile uint32_t rd_link_ecc_corr_intr_force   : 1;
		volatile uint32_t rd_link_ecc_uncorr_intr_en    : 1;
		volatile uint32_t rd_link_ecc_uncorr_intr_clr   : 1;
		volatile uint32_t rd_link_ecc_uncorr_cnt_clr    : 1;
		volatile uint32_t rd_link_ecc_uncorr_intr_force : 1;
		volatile uint32_t reserved_0                    : 24;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccpoisonctl0 {
	struct {
		volatile uint32_t linkecc_poison_inject_en : 1;
		volatile uint32_t linkecc_poison_type      : 1;
		volatile uint32_t linkecc_poison_rw        : 1;
		volatile uint32_t reserved_0               : 13;
		volatile uint32_t linkecc_poison_dmi_sel   : 8;
		volatile uint32_t linkecc_poison_byte_sel  : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccpoisonstat {
	struct {
		volatile uint32_t linkecc_poison_complete : 1;
		volatile uint32_t reserved_0              : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccindex {
	struct {
		volatile uint32_t rd_link_ecc_err_byte_sel : 3;
		volatile uint32_t reserved_0               : 1;
		volatile uint32_t rd_link_ecc_err_rank_sel : 2;
		volatile uint32_t reserved_1               : 26;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccerrcnt0 {
	struct {
		volatile uint32_t rd_link_ecc_err_syndrome : 9;
		volatile uint32_t reserved_0               : 7;
		volatile uint32_t rd_link_ecc_corr_cnt     : 8;
		volatile uint32_t rd_link_ecc_uncorr_cnt   : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_lnkeccerrstat {
	struct {
		volatile uint32_t rd_link_ecc_corr_err_int   : 4;
		volatile uint32_t reserved_0                 : 4;
		volatile uint32_t rd_link_ecc_uncorr_err_int : 4;
		volatile uint32_t reserved_1                 : 20;
	} bits;
	volatile uint32_t configs;
};

union reg_opctrl0 {
	struct {
		volatile uint32_t dis_wc              : 1;
		volatile uint32_t dis_rd_bypass       : 1;
		volatile uint32_t dis_act_bypass      : 1;
		volatile uint32_t reserved_0          : 3;
		volatile uint32_t dis_max_rank_rd_opt : 1;
		volatile uint32_t dis_max_rank_wr_opt : 1;
		volatile uint32_t reserved_1          : 24;
	} bits;
	volatile uint32_t configs;
};

union reg_opctrl1 {
	struct {
		volatile uint32_t dis_dq     : 1;
		volatile uint32_t dis_hif    : 1;
		volatile uint32_t reserved_0 : 30;
	} bits;
	volatile uint32_t configs;
};

union reg_opctrlcam {
	struct {
		volatile uint32_t dbg_hpr_q_depth        : 8;
		volatile uint32_t dbg_lpr_q_depth        : 8;
		volatile uint32_t dbg_w_q_depth          : 8;
		volatile uint32_t dbg_stall              : 1;
		volatile uint32_t dbg_rd_q_empty         : 1;
		volatile uint32_t dbg_wr_q_empty         : 1;
		volatile uint32_t reserved_0             : 1;
		volatile uint32_t rd_data_pipeline_empty : 1;
		volatile uint32_t wr_data_pipeline_empty : 1;
		volatile uint32_t dbg_stall_wr           : 1;
		volatile uint32_t dbg_stall_rd           : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_opctrlcmd {
	struct {
		volatile uint32_t reserved_0     : 16;
		volatile uint32_t zq_calib_short : 1;
		volatile uint32_t ctrlupd        : 1;
		volatile uint32_t reserved_1     : 13;
		volatile uint32_t hw_ref_zq_en   : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_opctrlstat {
	struct {
		volatile uint32_t reserved_0          : 16;
		volatile uint32_t zq_calib_short_busy : 1;
		volatile uint32_t ctrlupd_busy        : 1;
		volatile uint32_t reserved_1          : 14;
	} bits;
	volatile uint32_t configs;
};

union reg_opctrlcam1 {
	struct {
		volatile uint32_t dbg_wrecc_q_depth : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_oprefctrl0 {
	struct {
		volatile uint32_t rank0_refresh  : 1;
		volatile uint32_t rank1_refresh  : 1;
		volatile uint32_t rank2_refresh  : 1;
		volatile uint32_t rank3_refresh  : 1;
		volatile uint32_t rank4_refresh  : 1;
		volatile uint32_t rank5_refresh  : 1;
		volatile uint32_t rank6_refresh  : 1;
		volatile uint32_t rank7_refresh  : 1;
		volatile uint32_t rank8_refresh  : 1;
		volatile uint32_t rank9_refresh  : 1;
		volatile uint32_t rank10_refresh : 1;
		volatile uint32_t rank11_refresh : 1;
		volatile uint32_t rank12_refresh : 1;
		volatile uint32_t rank13_refresh : 1;
		volatile uint32_t rank14_refresh : 1;
		volatile uint32_t rank15_refresh : 1;
		volatile uint32_t rank16_refresh : 1;
		volatile uint32_t rank17_refresh : 1;
		volatile uint32_t rank18_refresh : 1;
		volatile uint32_t rank19_refresh : 1;
		volatile uint32_t rank20_refresh : 1;
		volatile uint32_t rank21_refresh : 1;
		volatile uint32_t rank22_refresh : 1;
		volatile uint32_t rank23_refresh : 1;
		volatile uint32_t rank24_refresh : 1;
		volatile uint32_t rank25_refresh : 1;
		volatile uint32_t rank26_refresh : 1;
		volatile uint32_t rank27_refresh : 1;
		volatile uint32_t rank28_refresh : 1;
		volatile uint32_t rank29_refresh : 1;
		volatile uint32_t rank30_refresh : 1;
		volatile uint32_t rank31_refresh : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_oprefctrl1 {
	struct {
		volatile uint32_t rank32_refresh : 1;
		volatile uint32_t rank33_refresh : 1;
		volatile uint32_t rank34_refresh : 1;
		volatile uint32_t rank35_refresh : 1;
		volatile uint32_t rank36_refresh : 1;
		volatile uint32_t rank37_refresh : 1;
		volatile uint32_t rank38_refresh : 1;
		volatile uint32_t rank39_refresh : 1;
		volatile uint32_t rank40_refresh : 1;
		volatile uint32_t rank41_refresh : 1;
		volatile uint32_t rank42_refresh : 1;
		volatile uint32_t rank43_refresh : 1;
		volatile uint32_t rank44_refresh : 1;
		volatile uint32_t rank45_refresh : 1;
		volatile uint32_t rank46_refresh : 1;
		volatile uint32_t rank47_refresh : 1;
		volatile uint32_t rank48_refresh : 1;
		volatile uint32_t rank49_refresh : 1;
		volatile uint32_t rank50_refresh : 1;
		volatile uint32_t rank51_refresh : 1;
		volatile uint32_t rank52_refresh : 1;
		volatile uint32_t rank53_refresh : 1;
		volatile uint32_t rank54_refresh : 1;
		volatile uint32_t rank55_refresh : 1;
		volatile uint32_t rank56_refresh : 1;
		volatile uint32_t rank57_refresh : 1;
		volatile uint32_t rank58_refresh : 1;
		volatile uint32_t rank59_refresh : 1;
		volatile uint32_t rank60_refresh : 1;
		volatile uint32_t rank61_refresh : 1;
		volatile uint32_t rank62_refresh : 1;
		volatile uint32_t rank63_refresh : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_oprefstat0 {
	struct {
		volatile uint32_t rank0_refresh_busy  : 1;
		volatile uint32_t rank1_refresh_busy  : 1;
		volatile uint32_t rank2_refresh_busy  : 1;
		volatile uint32_t rank3_refresh_busy  : 1;
		volatile uint32_t rank4_refresh_busy  : 1;
		volatile uint32_t rank5_refresh_busy  : 1;
		volatile uint32_t rank6_refresh_busy  : 1;
		volatile uint32_t rank7_refresh_busy  : 1;
		volatile uint32_t rank8_refresh_busy  : 1;
		volatile uint32_t rank9_refresh_busy  : 1;
		volatile uint32_t rank10_refresh_busy : 1;
		volatile uint32_t rank11_refresh_busy : 1;
		volatile uint32_t rank12_refresh_busy : 1;
		volatile uint32_t rank13_refresh_busy : 1;
		volatile uint32_t rank14_refresh_busy : 1;
		volatile uint32_t rank15_refresh_busy : 1;
		volatile uint32_t rank16_refresh_busy : 1;
		volatile uint32_t rank17_refresh_busy : 1;
		volatile uint32_t rank18_refresh_busy : 1;
		volatile uint32_t rank19_refresh_busy : 1;
		volatile uint32_t rank20_refresh_busy : 1;
		volatile uint32_t rank21_refresh_busy : 1;
		volatile uint32_t rank22_refresh_busy : 1;
		volatile uint32_t rank23_refresh_busy : 1;
		volatile uint32_t rank24_refresh_busy : 1;
		volatile uint32_t rank25_refresh_busy : 1;
		volatile uint32_t rank26_refresh_busy : 1;
		volatile uint32_t rank27_refresh_busy : 1;
		volatile uint32_t rank28_refresh_busy : 1;
		volatile uint32_t rank29_refresh_busy : 1;
		volatile uint32_t rank30_refresh_busy : 1;
		volatile uint32_t rank31_refresh_busy : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_oprefstat1 {
	struct {
		volatile uint32_t rank32_refresh_busy : 1;
		volatile uint32_t rank33_refresh_busy : 1;
		volatile uint32_t rank34_refresh_busy : 1;
		volatile uint32_t rank35_refresh_busy : 1;
		volatile uint32_t rank36_refresh_busy : 1;
		volatile uint32_t rank37_refresh_busy : 1;
		volatile uint32_t rank38_refresh_busy : 1;
		volatile uint32_t rank39_refresh_busy : 1;
		volatile uint32_t rank40_refresh_busy : 1;
		volatile uint32_t rank41_refresh_busy : 1;
		volatile uint32_t rank42_refresh_busy : 1;
		volatile uint32_t rank43_refresh_busy : 1;
		volatile uint32_t rank44_refresh_busy : 1;
		volatile uint32_t rank45_refresh_busy : 1;
		volatile uint32_t rank46_refresh_busy : 1;
		volatile uint32_t rank47_refresh_busy : 1;
		volatile uint32_t rank48_refresh_busy : 1;
		volatile uint32_t rank49_refresh_busy : 1;
		volatile uint32_t rank50_refresh_busy : 1;
		volatile uint32_t rank51_refresh_busy : 1;
		volatile uint32_t rank52_refresh_busy : 1;
		volatile uint32_t rank53_refresh_busy : 1;
		volatile uint32_t rank54_refresh_busy : 1;
		volatile uint32_t rank55_refresh_busy : 1;
		volatile uint32_t rank56_refresh_busy : 1;
		volatile uint32_t rank57_refresh_busy : 1;
		volatile uint32_t rank58_refresh_busy : 1;
		volatile uint32_t rank59_refresh_busy : 1;
		volatile uint32_t rank60_refresh_busy : 1;
		volatile uint32_t rank61_refresh_busy : 1;
		volatile uint32_t rank62_refresh_busy : 1;
		volatile uint32_t rank63_refresh_busy : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_swctl {
	struct {
		volatile uint32_t sw_done    : 1;
		volatile uint32_t reserved_0 : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_swstat {
	struct {
		volatile uint32_t sw_done_ack : 1;
		volatile uint32_t reserved_0  : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_rankctl {
	struct {
		volatile uint32_t max_rank_rd         : 4;
		volatile uint32_t reserved_0          : 8;
		volatile uint32_t max_rank_wr         : 4;
		volatile uint32_t max_logical_rank_rd : 4;
		volatile uint32_t max_logical_rank_wr : 4;
		volatile uint32_t reserved_1          : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_dbictl {
	struct {
		volatile uint32_t dm_en      : 1;
		volatile uint32_t wr_dbi_en  : 1;
		volatile uint32_t rd_dbi_en  : 1;
		volatile uint32_t reserved_0 : 29;
	} bits;
	volatile uint32_t configs;
};

union reg_odtmap {
	struct {
		volatile uint32_t rank0_wr_odt : 4;
		volatile uint32_t rank0_rd_odt : 4;
		volatile uint32_t rank1_wr_odt : 4;
		volatile uint32_t rank1_rd_odt : 4;
		volatile uint32_t rank2_wr_odt : 4;
		volatile uint32_t rank2_rd_odt : 4;
		volatile uint32_t rank3_wr_odt : 4;
		volatile uint32_t rank3_rd_odt : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_datactl0 {
	struct {
		volatile uint32_t reserved_0      : 16;
		volatile uint32_t rd_data_copy_en : 1;
		volatile uint32_t wr_data_copy_en : 1;
		volatile uint32_t wr_data_x_en    : 1;
		volatile uint32_t reserved_1      : 13;
	} bits;
	volatile uint32_t configs;
};

union reg_swctlstatic {
	struct {
		volatile uint32_t sw_static_unlock : 1;
		volatile uint32_t reserved_0       : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_inittmg0 {
	struct {
		volatile uint32_t pre_cke_x1024  : 13;
		volatile uint32_t reserved_0     : 3;
		volatile uint32_t post_cke_x1024 : 10;
		volatile uint32_t reserved_1     : 4;
		volatile uint32_t skip_dram_init : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_ppt2ctrl0 {
	struct {
		volatile uint32_t ppt2_burst_num        : 10;
		volatile uint32_t reserved_0            : 2;
		volatile uint32_t ppt2_ctrlupd_num_dfi0 : 6;
		volatile uint32_t ppt2_ctrlupd_num_dfi1 : 6;
		volatile uint32_t reserved_1            : 4;
		volatile uint32_t ppt2_burst            : 1;
		volatile uint32_t reserved_2            : 2;
		volatile uint32_t ppt2_wait_ref         : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_ppt2stat0 {
	struct {
		volatile uint32_t ppt2_state      : 4;
		volatile uint32_t reserved_0      : 24;
		volatile uint32_t ppt2_burst_busy : 1;
		volatile uint32_t reserved_1      : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_ddrctl_ver_number {
	struct {
		volatile uint32_t ver_number : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_ddrctl_ver_type {
	struct {
		volatile uint32_t ver_type : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_pccfg {
	struct {
		volatile uint32_t go2critical_en  : 1;
		volatile uint32_t reserved_0      : 3;
		volatile uint32_t pagematch_limit : 1;
		volatile uint32_t reserved_1      : 27;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgr {
	struct {
		volatile uint32_t rd_port_priority       : 10;
		volatile uint32_t reserved_0             : 1;
		volatile uint32_t read_reorder_bypass_en : 1;
		volatile uint32_t rd_port_aging_en       : 1;
		volatile uint32_t rd_port_urgent_en      : 1;
		volatile uint32_t rd_port_pagematch_en   : 1;
		volatile uint32_t reserved_1             : 1;
		volatile uint32_t rdwr_ordered_en        : 1;
		volatile uint32_t reserved_2             : 3;
		volatile uint32_t rrb_lock_threshold     : 4;
		volatile uint32_t reserved_3             : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgw {
	struct {
		volatile uint32_t wr_port_priority     : 10;
		volatile uint32_t reserved_0           : 2;
		volatile uint32_t wr_port_aging_en     : 1;
		volatile uint32_t wr_port_urgent_en    : 1;
		volatile uint32_t wr_port_pagematch_en : 1;
		volatile uint32_t snf_mode             : 1;
		volatile uint32_t reserved_1           : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgidmaskchc {
	struct {
		volatile uint32_t id_mask : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgidvaluechc {
	struct {
		volatile uint32_t id_value : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_pctrl {
	struct {
		volatile uint32_t port_en    : 1;
		volatile uint32_t reserved_0 : 31;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgqos0 {
	struct {
		volatile uint32_t rqos_map_level1  : 8;
		volatile uint32_t rqos_map_level2  : 8;
		volatile uint32_t rqos_map_region0 : 4;
		volatile uint32_t rqos_map_region1 : 4;
		volatile uint32_t rqos_map_region2 : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgqos1 {
	struct {
		volatile uint32_t rqos_map_timeoutb : 16;
		volatile uint32_t rqos_map_timeoutr : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgwqos0 {
	struct {
		volatile uint32_t wqos_map_level1  : 8;
		volatile uint32_t wqos_map_level2  : 8;
		volatile uint32_t wqos_map_region0 : 4;
		volatile uint32_t wqos_map_region1 : 4;
		volatile uint32_t wqos_map_region2 : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_pcfgwqos1 {
	struct {
		volatile uint32_t wqos_map_timeout1 : 16;
		volatile uint32_t wqos_map_timeout2 : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_sarbases {
	struct {
		volatile uint32_t base_addr : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sarsizes {
	struct {
		volatile uint32_t nblocks : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrctl {
	struct {
		volatile uint32_t scrub_en              : 1;
		volatile uint32_t scrub_during_lowpower : 1;
		volatile uint32_t reserved_0            : 1;
		volatile uint32_t scrub_en_dch1         : 1;
		volatile uint32_t scrub_burst_length_nm : 3;
		volatile uint32_t reserved_1            : 1;
		volatile uint32_t scrub_interval        : 16;
		volatile uint32_t scrub_cmd_type        : 2;
		volatile uint32_t reserved_2            : 2;
		volatile uint32_t scrub_burst_length_lp : 3;
		volatile uint32_t reserved_3            : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrstat {
	struct {
		volatile uint32_t scrub_busy      : 1;
		volatile uint32_t scrub_done      : 1;
		volatile uint32_t reserved_0      : 14;
		volatile uint32_t scrub_busy_dch1 : 1;
		volatile uint32_t scrub_done_dch1 : 1;
		volatile uint32_t reserved_1      : 14;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrwdata0 {
	struct {
		volatile uint32_t scrub_pattern0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrwdata1 {
	struct {
		volatile uint32_t scrub_pattern1 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrstart0 {
	struct {
		volatile uint32_t sbr_address_start_mask_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrstart1 {
	struct {
		volatile uint32_t sbr_address_start_mask_1 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrrange0 {
	struct {
		volatile uint32_t sbr_address_range_mask_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrrange1 {
	struct {
		volatile uint32_t sbr_address_range_mask_1 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrstart0dch1 {
	struct {
		volatile uint32_t sbr_address_start_mask_dch1_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrstart1dch1 {
	struct {
		volatile uint32_t sbr_address_start_mask_dch1_1 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrrange0dch1 {
	struct {
		volatile uint32_t sbr_address_range_mask_dch1_0 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_sbrrange1dch1 {
	struct {
		volatile uint32_t sbr_address_range_mask_dch1_1 : 32;
	} bits;
	volatile uint32_t configs;
};

union reg_pdch {
	struct {
		volatile uint32_t port_data_channel_0  : 1;
		volatile uint32_t port_data_channel_1  : 1;
		volatile uint32_t port_data_channel_2  : 1;
		volatile uint32_t port_data_channel_3  : 1;
		volatile uint32_t port_data_channel_4  : 1;
		volatile uint32_t port_data_channel_5  : 1;
		volatile uint32_t port_data_channel_6  : 1;
		volatile uint32_t port_data_channel_7  : 1;
		volatile uint32_t port_data_channel_8  : 1;
		volatile uint32_t port_data_channel_9  : 1;
		volatile uint32_t port_data_channel_10 : 1;
		volatile uint32_t port_data_channel_11 : 1;
		volatile uint32_t port_data_channel_12 : 1;
		volatile uint32_t port_data_channel_13 : 1;
		volatile uint32_t port_data_channel_14 : 1;
		volatile uint32_t port_data_channel_15 : 1;
		volatile uint32_t reserved_0           : 16;
	} bits;
	volatile uint32_t configs;
};

union reg_pstat {
	struct {
		volatile uint32_t rd_port_busy_0  : 1;
		volatile uint32_t rd_port_busy_1  : 1;
		volatile uint32_t rd_port_busy_2  : 1;
		volatile uint32_t rd_port_busy_3  : 1;
		volatile uint32_t rd_port_busy_4  : 1;
		volatile uint32_t rd_port_busy_5  : 1;
		volatile uint32_t rd_port_busy_6  : 1;
		volatile uint32_t rd_port_busy_7  : 1;
		volatile uint32_t rd_port_busy_8  : 1;
		volatile uint32_t rd_port_busy_9  : 1;
		volatile uint32_t rd_port_busy_10 : 1;
		volatile uint32_t rd_port_busy_11 : 1;
		volatile uint32_t rd_port_busy_12 : 1;
		volatile uint32_t rd_port_busy_13 : 1;
		volatile uint32_t rd_port_busy_14 : 1;
		volatile uint32_t rd_port_busy_15 : 1;
		volatile uint32_t wr_port_busy_0  : 1;
		volatile uint32_t wr_port_busy_1  : 1;
		volatile uint32_t wr_port_busy_2  : 1;
		volatile uint32_t wr_port_busy_3  : 1;
		volatile uint32_t wr_port_busy_4  : 1;
		volatile uint32_t wr_port_busy_5  : 1;
		volatile uint32_t wr_port_busy_6  : 1;
		volatile uint32_t wr_port_busy_7  : 1;
		volatile uint32_t wr_port_busy_8  : 1;
		volatile uint32_t wr_port_busy_9  : 1;
		volatile uint32_t wr_port_busy_10 : 1;
		volatile uint32_t wr_port_busy_11 : 1;
		volatile uint32_t wr_port_busy_12 : 1;
		volatile uint32_t wr_port_busy_13 : 1;
		volatile uint32_t wr_port_busy_14 : 1;
		volatile uint32_t wr_port_busy_15 : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap0 {
	struct {
		volatile uint32_t addrmap_dch_bit0 : 6;
		volatile uint32_t reserved_0       : 26;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap1 {
	struct {
		volatile uint32_t addrmap_cs_bit0 : 6;
		volatile uint32_t reserved_0      : 2;
		volatile uint32_t addrmap_cs_bit1 : 6;
		volatile uint32_t reserved_1      : 2;
		volatile uint32_t addrmap_cs_bit2 : 6;
		volatile uint32_t reserved_2      : 2;
		volatile uint32_t addrmap_cs_bit3 : 6;
		volatile uint32_t reserved_3      : 2;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap3 {
	struct {
		volatile uint32_t addrmap_bank_b0 : 6;
		volatile uint32_t reserved_0      : 2;
		volatile uint32_t addrmap_bank_b1 : 6;
		volatile uint32_t reserved_1      : 2;
		volatile uint32_t addrmap_bank_b2 : 6;
		volatile uint32_t reserved_2      : 10;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap4 {
	struct {
		volatile uint32_t addrmap_bg_b0 : 6;
		volatile uint32_t reserved_0    : 2;
		volatile uint32_t addrmap_bg_b1 : 6;
		volatile uint32_t reserved_1    : 18;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap5 {
	struct {
		volatile uint32_t addrmap_col_b7  : 5;
		volatile uint32_t reserved_0      : 3;
		volatile uint32_t addrmap_col_b8  : 5;
		volatile uint32_t reserved_1      : 3;
		volatile uint32_t addrmap_col_b9  : 5;
		volatile uint32_t reserved_2      : 3;
		volatile uint32_t addrmap_col_b10 : 5;
		volatile uint32_t reserved_3      : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap6 {
	struct {
		volatile uint32_t addrmap_col_b3 : 4;
		volatile uint32_t reserved_0     : 4;
		volatile uint32_t addrmap_col_b4 : 4;
		volatile uint32_t reserved_1     : 4;
		volatile uint32_t addrmap_col_b5 : 4;
		volatile uint32_t reserved_2     : 4;
		volatile uint32_t addrmap_col_b6 : 4;
		volatile uint32_t reserved_3     : 4;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap7 {
	struct {
		volatile uint32_t addrmap_row_b14 : 5;
		volatile uint32_t reserved_0      : 3;
		volatile uint32_t addrmap_row_b15 : 5;
		volatile uint32_t reserved_1      : 3;
		volatile uint32_t addrmap_row_b16 : 5;
		volatile uint32_t reserved_2      : 3;
		volatile uint32_t addrmap_row_b17 : 5;
		volatile uint32_t reserved_3      : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap8 {
	struct {
		volatile uint32_t addrmap_row_b10 : 5;
		volatile uint32_t reserved_0      : 3;
		volatile uint32_t addrmap_row_b11 : 5;
		volatile uint32_t reserved_1      : 3;
		volatile uint32_t addrmap_row_b12 : 5;
		volatile uint32_t reserved_2      : 3;
		volatile uint32_t addrmap_row_b13 : 5;
		volatile uint32_t reserved_3      : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap9 {
	struct {
		volatile uint32_t addrmap_row_b6 : 5;
		volatile uint32_t reserved_0     : 3;
		volatile uint32_t addrmap_row_b7 : 5;
		volatile uint32_t reserved_1     : 3;
		volatile uint32_t addrmap_row_b8 : 5;
		volatile uint32_t reserved_2     : 3;
		volatile uint32_t addrmap_row_b9 : 5;
		volatile uint32_t reserved_3     : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap10 {
	struct {
		volatile uint32_t addrmap_row_b2 : 5;
		volatile uint32_t reserved_0     : 3;
		volatile uint32_t addrmap_row_b3 : 5;
		volatile uint32_t reserved_1     : 3;
		volatile uint32_t addrmap_row_b4 : 5;
		volatile uint32_t reserved_2     : 3;
		volatile uint32_t addrmap_row_b5 : 5;
		volatile uint32_t reserved_3     : 3;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap11 {
	struct {
		volatile uint32_t addrmap_row_b0 : 5;
		volatile uint32_t reserved_0     : 3;
		volatile uint32_t addrmap_row_b1 : 5;
		volatile uint32_t reserved_1     : 19;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmap12 {
	struct {
		volatile uint32_t nonbinary_device_density : 3;
		volatile uint32_t reserved_0               : 1;
		volatile uint32_t bank_hash_en             : 1;
		volatile uint32_t reserved_1               : 27;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmaplutcfg {
	struct {
		volatile uint32_t addrmap_lut_bypass                     : 1;
		volatile uint32_t addrmap_use_lut_cs                     : 1;
		volatile uint32_t reserved_0                             : 2;
		volatile uint32_t addrmap_lut_rank_type                  : 4;
		volatile uint32_t addrmap_lut_bit0                       : 3;
		volatile uint32_t reserved_1                             : 2;
		volatile uint32_t addrmap_lut_bit0_valid                 : 1;
		volatile uint32_t addrmap_lut_bit1                       : 3;
		volatile uint32_t reserved_2                             : 2;
		volatile uint32_t addrmap_lut_bit1_valid                 : 1;
		volatile uint32_t addrmap_lut_max_active_hif_addr_offset : 4;
		volatile uint32_t reserved_3                             : 8;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmaplutctrl {
	struct {
		volatile uint32_t addrmap_lut_wdata0   : 8;
		volatile uint32_t addrmap_lut_wdata1   : 8;
		volatile uint32_t reserved_0           : 8;
		volatile uint32_t addrmap_lut_addr     : 6;
		volatile uint32_t addrmap_lut_rw_type  : 1;
		volatile uint32_t addrmap_lut_rw_start : 1;
	} bits;
	volatile uint32_t configs;
};

union reg_addrmaplutrdata {
	struct {
		volatile uint32_t addrmap_lut_rdata0 : 8;
		volatile uint32_t addrmap_lut_rdata1 : 8;
		volatile uint32_t addrmap_rank_valid : 16;
	} bits;
	volatile uint32_t configs;
};

struct reg_tmg_top {
	union reg_dramset1tmg0 dramset1tmg0;
	union reg_dramset1tmg1 dramset1tmg1;
	union reg_dramset1tmg2 dramset1tmg2;
	union reg_dramset1tmg3 dramset1tmg3;
	union reg_dramset1tmg4 dramset1tmg4;
	union reg_dramset1tmg5 dramset1tmg5;
	union reg_dramset1tmg6 dramset1tmg6;
	union reg_dramset1tmg7 dramset1tmg7;
	volatile uint32_t reservred0[1];
	union reg_dramset1tmg9 dramset1tmg9;
	volatile uint32_t reservred1[2];
	union reg_dramset1tmg12 dramset1tmg12;
	union reg_dramset1tmg13 dramset1tmg13;
	union reg_dramset1tmg14 dramset1tmg14;
	volatile uint32_t reservred2[2];
	union reg_dramset1tmg17 dramset1tmg17;
	volatile uint32_t reservred3[5];
	union reg_dramset1tmg23 dramset1tmg23;
	union reg_dramset1tmg24 dramset1tmg24;
	union reg_dramset1tmg25 dramset1tmg25;
	volatile uint32_t reservred4[4];
	union reg_dramset1tmg30 dramset1tmg30;
	volatile uint32_t reservred5[1];
	union reg_dramset1tmg32 dramset1tmg32;
	volatile uint32_t reservred6[287];
	union reg_initmr0 initmr0;
	union reg_initmr1 initmr1;
	union reg_initmr2 initmr2;
	union reg_initmr3 initmr3;
	volatile uint32_t reservred7[28];
	union reg_dfitmg0 dfitmg0;
	union reg_dfitmg1 dfitmg1;
	union reg_dfitmg2 dfitmg2;
	volatile uint32_t reservred8[1];
	union reg_dfitmg4 dfitmg4;
	union reg_dfitmg5 dfitmg5;
	volatile uint32_t reservred9[2];
	union reg_dfilptmg0 dfilptmg0;
	union reg_dfilptmg1 dfilptmg1;
	union reg_dfiupdtmg0 dfiupdtmg0;
	union reg_dfiupdtmg1 dfiupdtmg1;
	union reg_dfimsgtmg0 dfimsgtmg0;
	union reg_dfiupdtmg2 dfiupdtmg2;
	volatile uint32_t reservred10[18];
	union reg_rfshset1tmg0 rfshset1tmg0;
	union reg_rfshset1tmg1 rfshset1tmg1;
	union reg_rfshset1tmg2 rfshset1tmg2;
	union reg_rfshset1tmg3 rfshset1tmg3;
	union reg_rfshset1tmg4 rfshset1tmg4;
	union reg_rfshset1tmg5 rfshset1tmg5;
	volatile uint32_t reservred11[14];
	union reg_rfmset1tmg0 rfmset1tmg0;
	volatile uint32_t reservred12[107];
	union reg_zqset1tmg0 zqset1tmg0;
	union reg_zqset1tmg1 zqset1tmg1;
	union reg_zqset1tmg2 zqset1tmg2;
	volatile uint32_t reservred13[157];
	union reg_dqsoscctl0 dqsoscctl0;
	volatile uint32_t reservred14[31];
	union reg_derateint derateint;
	union reg_derateval0 derateval0;
	union reg_derateval1 derateval1;
	volatile uint32_t reservred15[29];
	union reg_hwlptmg0 hwlptmg0;
	volatile uint32_t reservred16[31];
	union reg_schedtmg0 schedtmg0;
	volatile uint32_t reservred17[31];
	union reg_perfhpr1 perfhpr1;
	union reg_perflpr1 perflpr1;
	union reg_perfwr1 perfwr1;
	volatile uint32_t reservred18[29];
	union reg_tmgcfg tmgcfg;
	union reg_ranktmg0 ranktmg0;
	union reg_ranktmg1 ranktmg1;
	union reg_pwrtmg pwrtmg;
	volatile uint32_t reservred19[28];
	union reg_lnkeccctl0 lnkeccctl0;
};

struct reg_ctrl_top {
	union reg_mstr0 mstr0;
	volatile uint32_t reservred21[1];
	union reg_mstr2 mstr2;
	volatile uint32_t reservred22[1];
	union reg_mstr4 mstr4;
	union reg_stat stat;
	volatile uint32_t reservred23[26];
	union reg_mrctrl0 mrctrl0;
	union reg_mrctrl1 mrctrl1;
	volatile uint32_t reservred24[2];
	union reg_mrstat mrstat;
	union reg_mrrdata0 mrrdata0;
	union reg_mrrdata1 mrrdata1;
	volatile uint32_t reservred25[25];
	union reg_deratectl0 deratectl0;
	union reg_deratectl1 deratectl1;
	union reg_deratectl2 deratectl2;
	volatile uint32_t reservred26[2];
	union reg_deratectl5 deratectl5;
	union reg_deratectl6 deratectl6;
	union reg_deratestat0 deratestat0;
	volatile uint32_t reservred27[1];
	union reg_deratedbgctl deratedbgctl;
	union reg_deratedbgstat deratedbgstat;
	volatile uint32_t reservred28[21];
	union reg_pwrctl pwrctl;
	union reg_hwlpctl hwlpctl;
	volatile uint32_t reservred29[1];
	union reg_clkgatectl clkgatectl;
	volatile uint32_t reservred30[28];
	union reg_rfshmod0 rfshmod0;
	volatile uint32_t reservred31[1];
	union reg_rfshctl0 rfshctl0;
	volatile uint32_t reservred32[5];
	union reg_rfmmod0 rfmmod0;
	volatile uint32_t reservred33[1];
	union reg_rfmctl rfmctl;
	union reg_rfmstat rfmstat;
	volatile uint32_t reservred34[20];
	union reg_zqctl0 zqctl0;
	union reg_zqctl1 zqctl1;
	union reg_zqctl2 zqctl2;
	union reg_zqstat zqstat;
	volatile uint32_t reservred35[28];
	union reg_dqsoscruntime dqsoscruntime;
	union reg_dqsoscstat0 dqsoscstat0;
	union reg_dqsosccfg0 dqsosccfg0;
	volatile uint32_t reservred36[29];
	union reg_sched0 sched0;
	union reg_sched1 sched1;
	volatile uint32_t reservred37[1];
	union reg_sched3 sched3;
	union reg_sched4 sched4;
	union reg_sched5 sched5;
	volatile uint32_t reservred38[26];
	union reg_hwffcctl hwffcctl;
	union reg_hwffcstat hwffcstat;
	volatile uint32_t reservred39[62];
	union reg_dfilpcfg0 dfilpcfg0;
	volatile uint32_t reservred40[1];
	union reg_dfiupd0 dfiupd0;
	volatile uint32_t reservred41[1];
	union reg_dfimisc dfimisc;
	union reg_dfistat dfistat;
	union reg_dfiphymstr dfiphymstr;
	volatile uint32_t reservred42[1];
	union reg_dfi0msgctl0 dfi0msgctl0;
	union reg_dfi0msgstat0 dfi0msgstat0;
	volatile uint32_t reservred43[22];
	union reg_poisoncfg poisoncfg;
	union reg_poisonstat poisonstat;
	volatile uint32_t reservred44[30];
	union reg_ecccfg0 ecccfg0;
	union reg_ecccfg1 ecccfg1;
	union reg_eccstat eccstat;
	union reg_eccctl eccctl;
	union reg_eccerrcnt eccerrcnt;
	union reg_ecccaddr0 ecccaddr0;
	union reg_ecccaddr1 ecccaddr1;
	union reg_ecccsyn0 ecccsyn0;
	union reg_ecccsyn1 ecccsyn1;
	union reg_ecccsyn2 ecccsyn2;
	union reg_eccbitmask0 eccbitmask0;
	union reg_eccbitmask1 eccbitmask1;
	union reg_eccbitmask2 eccbitmask2;
	union reg_eccuaddr0 eccuaddr0;
	union reg_eccuaddr1 eccuaddr1;
	union reg_eccusyn0 eccusyn0;
	union reg_eccusyn1 eccusyn1;
	union reg_eccusyn2 eccusyn2;
	union reg_eccpoisonaddr0 eccpoisonaddr0;
	union reg_eccpoisonaddr1 eccpoisonaddr1;
	volatile uint32_t reservred45[5];
	union reg_eccapstat eccapstat;
	volatile uint32_t reservred46[6];
	union reg_ocparcfg0 ocparcfg0;
	union reg_ocparcfg1 ocparcfg1;
	union reg_ocparstat0 ocparstat0;
	union reg_ocparstat1 ocparstat1;
	union reg_ocparstat2 ocparstat2;
	union reg_ocparstat3 ocparstat3;
	union reg_ocparstat4 ocparstat4;
	union reg_ocparstat5 ocparstat5;
	union reg_ocparstat6 ocparstat6;
	union reg_ocparstat7 ocparstat7;
	union reg_ocparstat8 ocparstat8;
	volatile uint32_t reservred47[1];
	union reg_ocsapcfg0 ocsapcfg0;
	volatile uint32_t reservred48[19];
	union reg_ocecccfg0 ocecccfg0;
	union reg_ocecccfg1 ocecccfg1;
	union reg_oceccstat0 oceccstat0;
	union reg_oceccstat1 oceccstat1;
	union reg_oceccstat2 oceccstat2;
	volatile uint32_t reservred49[27];
	union reg_occapcfg occapcfg;
	union reg_occapstat occapstat;
	union reg_occapcfg1 occapcfg1;
	union reg_occapstat1 occapstat1;
	union reg_occapcfg2 occapcfg2;
	union reg_occapstat2 occapstat2;
	volatile uint32_t reservred50[58];
	union reg_regparcfg regparcfg;
	union reg_regparstat regparstat;
	volatile uint32_t reservred51[63];
	union reg_lnkeccctl1 lnkeccctl1;
	union reg_lnkeccpoisonctl0 lnkeccpoisonctl0;
	union reg_lnkeccpoisonstat lnkeccpoisonstat;
	union reg_lnkeccindex lnkeccindex;
	union reg_lnkeccerrcnt0 lnkeccerrcnt0;
	union reg_lnkeccerrstat lnkeccerrstat;
	volatile uint32_t reservred52[121];
	union reg_opctrl0 opctrl0;
	union reg_opctrl1 opctrl1;
	union reg_opctrlcam opctrlcam;
	union reg_opctrlcmd opctrlcmd;
	union reg_opctrlstat opctrlstat;
	union reg_opctrlcam1 opctrlcam1;
	union reg_oprefctrl0 oprefctrl0;
	union reg_oprefctrl1 oprefctrl1;
	union reg_oprefstat0 oprefstat0;
	union reg_oprefstat1 oprefstat1;
	volatile uint32_t reservred53[54];
	union reg_swctl swctl;
	union reg_swstat swstat;
	volatile uint32_t reservred54[2];
	union reg_rankctl rankctl;
	union reg_dbictl dbictl;
	volatile uint32_t reservred55[1];
	union reg_odtmap odtmap;
	union reg_datactl0 datactl0;
	union reg_swctlstatic swctlstatic;
	volatile uint32_t reservred56[22];
	union reg_inittmg0 inittmg0;
	volatile uint32_t reservred57[127];
	union reg_ppt2ctrl0 ppt2ctrl0;
	volatile uint32_t reservred58[3];
	union reg_ppt2stat0 ppt2stat0;
	volatile uint32_t reservred59[57];
	union reg_ddrctl_ver_number ddrctl_ver_number;
	union reg_ddrctl_ver_type ddrctl_ver_type;
};

struct reg_port_top {
	union reg_pccfg pccfg;
	union reg_pcfgr pcfgr;
	union reg_pcfgw pcfgw;
	volatile uint32_t reservred84[1];
	union reg_pcfgidmaskchc pcfgidmaskchc;
	union reg_pcfgidvaluechc pcfgidvaluechc;
	volatile uint32_t reservred85[30];
	union reg_pctrl pctrl;
	union reg_pcfgqos0 pcfgqos0;
	union reg_pcfgqos1 pcfgqos1;
	union reg_pcfgwqos0 pcfgwqos0;
	union reg_pcfgwqos1 pcfgwqos1;
	volatile uint32_t reservred86[7];
	union reg_sarbases sarbases;
	union reg_sarsizes sarsizes;
	volatile uint32_t reservred87[6];
	union reg_sbrctl sbrctl;
	union reg_sbrstat sbrstat;
	union reg_sbrwdata0 sbrwdata0;
	union reg_sbrwdata1 sbrwdata1;
	union reg_sbrstart0 sbrstart0;
	union reg_sbrstart1 sbrstart1;
	union reg_sbrrange0 sbrrange0;
	union reg_sbrrange1 sbrrange1;
	union reg_sbrstart0dch1 sbrstart0dch1;
	union reg_sbrstart1dch1 sbrstart1dch1;
	union reg_sbrrange0dch1 sbrrange0dch1;
	union reg_sbrrange1dch1 sbrrange1dch1;
	union reg_pdch pdch;
	union reg_pstat pstat;
};

struct reg_address_top {
	union reg_addrmap0 addrmap0;
	union reg_addrmap1 addrmap1;
	volatile uint32_t reservred89[1];
	union reg_addrmap3 addrmap3;
	union reg_addrmap4 addrmap4;
	union reg_addrmap5 addrmap5;
	union reg_addrmap6 addrmap6;
	union reg_addrmap7 addrmap7;
	union reg_addrmap8 addrmap8;
	union reg_addrmap9 addrmap9;
	union reg_addrmap10 addrmap10;
	union reg_addrmap11 addrmap11;
	union reg_addrmap12 addrmap12;
	volatile uint32_t reservred90[19];
	union reg_addrmaplutcfg addrmaplutcfg;
	union reg_addrmaplutctrl addrmaplutctrl;
	union reg_addrmaplutrdata addrmaplutrdata;
};

/*********************************************************************
 ************************* Function Declaration  *********************
 *********************************************************************/
#endif  // SNPS_DDRCTL_REG_H_
