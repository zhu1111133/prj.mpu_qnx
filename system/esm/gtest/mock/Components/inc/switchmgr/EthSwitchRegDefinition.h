/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef ETH_SWITCH_REG_DEFINITION_H
#define ETH_SWITCH_REG_DEFINITION_H


#define DEV_GLB1                       0x1B
#define DEV_GLB2                       0x1C

/* GLB1 registers overview */
#define REG_SWITCH_GLB_STATUS          0x00

#define REG_ATU_OP                     0x0B
#define REG_ATU_FID                    0x01
#define REG_ATU_DATA                   0x0C
#define REG_ATU_MAC_ADDR_BYTES0_1      0x0D
#define REG_ATU_MAC_ADDR_BYTES2_3      0x0E
#define REG_ATU_MAC_ADDR_BYTES4_5      0x0F


/* MGMT Extension Bits
   Placing data that written to the extended fields of extended registers,
   and read from extended fields of extended registers.

   Writing of any non-extended registers will have this field been ignored.

   Reading of any non-extended registers will have this field been updated with all 0. (except GLB2, 0x18)

*/
#define REG_MGMT_EXTENSION             0x16




#define REG_STAT_OP                    0x1D
#define REG_STAT_CNT_BYTES3_2          0x1E
#define REG_STAT_CNT_BYTES1_0          0x1F



/* GLB2 registers overview */
#define REG_AHB_MASTER_BLOCK           0x11



#endif /* ETH_SWITCH_REG_DEFINITION_H */
