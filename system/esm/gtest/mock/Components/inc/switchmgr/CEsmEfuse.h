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

#ifndef _ESM_EFUSE_H_
#define _ESM_EFUSE_H_



#include <string>
#include <semaphore.h>
#include <iostream>
#include "ICEsmEfuse.h"
#include "esmType.h"
#include "ICRMU.h"
//#include <sstream>
using namespace std;
#define private public

using localEsm::ICEsmEfuse;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::ICRMU;       /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

//class CRMU;
class ICEsmEfuse;
class ICRMU;

#define MAX_DEVICE_ID_SUPPORT          31
#define DEVICE_ID_NOT_SUPPORT          32 //(MAX_DEVICE_ID_SUPPORT + 1)

#define EFUSE_WITH_ECC_NUM             15


#define WAIT_BUSY_BIT_15               0x0F00

#define EFUSE_RMU_PAYLOAD_CMD_CNT      39
#define EFUSE_RMU_PAYLOAD_SIZE         156

// Low speed bus unit Registers offset address
#define ESM_EFUSE_KEY1                 0
#define ESM_EFUSE_KEY2                 1
#define ESM_EFUSE_KEY3                 2
#define ESM_EFUSE_KEY4                 3
/* ECC instances */
#define ESM_EFUSE_ECC1                 4
#define ESM_EFUSE_ECC2                 5
#define ESM_EFUSE_ECC3                 6
#define ESM_EFUSE_ECC4                 7
/* keys read with error correction */
#define ESM_EFUSE_KEY1ECC              8
#define ESM_EFUSE_KEY2ECC              9
#define ESM_EFUSE_KEY3ECC              10
#define ESM_EFUSE_KEY4ECC              11
#define ESM_EFUSE_SFB                  12
/* Read Chip Configuration CC Efuse and Life Cycle Management LCM Efuse */
#define ESM_EFUSE_CONFIG_DATA          13
#define ESM_EFUSE_LCM_DATA             14



#define EFUSE_KEY1_LEN                 8
#define EFUSE_KEY2_LEN                 8
#define EFUSE_KEY3_LEN                 8
#define EFUSE_KEY4_LEN                 8
#define EFUSE_ECC1_LEN                 1
#define EFUSE_ECC2_LEN                 1
#define EFUSE_ECC3_LEN                 1
#define EFUSE_ECC4_LEN                 1
#define EFUSE_SFB_LEN                  1
#define EFUSE_KEY_CFG_LEN              2
#define EFUSE_KEY_LCM_LEN              1



/*---- Low speed bus unit Base address ----*/
//#define LSBU_BASE               0x5000F000

#define KEY_EFUSE_SFB             0x5000F400  // security FUSE bit
#define KEY_ECC1                  0x5000F414
#define KEY_ECC2                  0x5000F418
#define KEY_ECC3                  0x5000F41C
#define KEY_ECC4                  0x5000F420

#define KEY_CONFIG0               0x5000F430
#define KEY_CONFIG1               0x5000F434

#define KEY_LCM                   0x5000F438

#define KEY_DAT1_0                0x5000F450
#define KEY_DAT1_1                0x5000F454
#define KEY_DAT1_2                0x5000F458
#define KEY_DAT1_3                0x5000F45C
#define KEY_DAT1_4                0x5000F460
#define KEY_DAT1_5                0x5000F464
#define KEY_DAT1_6                0x5000F468
#define KEY_DAT1_7                0x5000F46C

#define KEY_DAT2_0                0x5000F470
#define KEY_DAT2_1                0x5000F474
#define KEY_DAT2_2                0x5000F478
#define KEY_DAT2_3                0x5000F47C
#define KEY_DAT2_4                0x5000F480
#define KEY_DAT2_5                0x5000F484
#define KEY_DAT2_6                0x5000F488
#define KEY_DAT2_7                0x5000F48C

#define KEY_DAT3_0                0x5000F490
#define KEY_DAT3_1                0x5000F494
#define KEY_DAT3_2                0x5000F498
#define KEY_DAT3_3                0x5000F49C
#define KEY_DAT3_4                0x5000F4A0
#define KEY_DAT3_5                0x5000F4A4
#define KEY_DAT3_6                0x5000F4A8
#define KEY_DAT3_7                0x5000F4AC

#define KEY_DAT4_0                0x5000F4B0
#define KEY_DAT4_1                0x5000F4B4
#define KEY_DAT4_2                0x5000F4B8
#define KEY_DAT4_3                0x5000F4BC
#define KEY_DAT4_4                0x5000F4C0
#define KEY_DAT4_5                0x5000F4C4
#define KEY_DAT4_6                0x5000F4C8
#define KEY_DAT4_7                0x5000F4CC

#define KEY_DAT1_ECC_0            0x5000F550
#define KEY_DAT1_ECC_1            0x5000F554
#define KEY_DAT1_ECC_2            0x5000F558
#define KEY_DAT1_ECC_3            0x5000F55C
#define KEY_DAT1_ECC_4            0x5000F560
#define KEY_DAT1_ECC_5            0x5000F564
#define KEY_DAT1_ECC_6            0x5000F568
#define KEY_DAT1_ECC_7            0x5000F56C

#define KEY_DAT2_ECC_0            0x5000F570
#define KEY_DAT2_ECC_1            0x5000F574
#define KEY_DAT2_ECC_2            0x5000F578
#define KEY_DAT2_ECC_3            0x5000F57C
#define KEY_DAT2_ECC_4            0x5000F580
#define KEY_DAT2_ECC_5            0x5000F584
#define KEY_DAT2_ECC_6            0x5000F588
#define KEY_DAT2_ECC_7            0x5000F58C

#define KEY_DAT3_ECC_0            0x5000F590
#define KEY_DAT3_ECC_1            0x5000F594
#define KEY_DAT3_ECC_2            0x5000F598
#define KEY_DAT3_ECC_3            0x5000F59C
#define KEY_DAT3_ECC_4            0x5000F5A0
#define KEY_DAT3_ECC_5            0x5000F5A4
#define KEY_DAT3_ECC_6            0x5000F5A8
#define KEY_DAT3_ECC_7            0x5000F5AC

#define KEY_DAT4_ECC_0            0x5000F5B0
#define KEY_DAT4_ECC_1            0x5000F5B4
#define KEY_DAT4_ECC_2            0x5000F5B8
#define KEY_DAT4_ECC_3            0x5000F5BC
#define KEY_DAT4_ECC_4            0x5000F5C0
#define KEY_DAT4_ECC_5            0x5000F5C4
#define KEY_DAT4_ECC_6            0x5000F5C8
#define KEY_DAT4_ECC_7            0x5000F5CC


// Function IDs to Read Efuse KEY DATA, on success reponse trEfuseKeyData structure is returned
#define READ_EFUSE_KEY1                0x203A  // EFUSE KEY0
#define READ_EFUSE_KEY2                0x203B  // EFUSE KEY1
#define READ_EFUSE_KEY3                0x203C  // EFUSE KEY2
#define READ_EFUSE_KEY4                0x203D  // EFUSE KEY3
#define READ_EFUSE_CONFIG              0x203E  // EFUSE CHIP CONFIGURATION
#define READ_EFUSE_LCM                 0x203F  // EFUSE LIFE CYCLE MANAGEMENT

//efuse Key data length macros
#define EFUSE_KEY_LEN                  74 // Actual Efuse key lenght is 64 bytes , 8 additional bytes are included for adding _ seperation for every 4 bytes
#define EFUSE_ECC_LEN                  10
#define EFUSE_CFG_LEN                  20
#define EFUSE_LCM_LEN                  10



#define EFUSE_READ_OP_OFFSET_START     31
#define EFUSE_READ_OP_OFFSET_END       37

// SFB bit positions in SFB Register
#define ESM_KEY_SFB_DATA1              0
#define ESM_KEY_SFB_DATA2              1
#define ESM_KEY_SFB_ECC1               4
#define ESM_KEY_SFB_ECC2               5

#define EFUSE_NOT_FLASHED              0
#define EFUSE_FLASHED                  1

#define EFUSE_REG_CNT                  4
#define EFUSE_READ_CTL_REG_CNT         10
#define EFUSE_AHB_TRANSFER_DATA_CNT    4

#define EFUSE_ADDR_OFFSET_LEN          8

namespace localEsm{

struct efuseAddrInfo
{
    uint8_t   num_reads;
    uint32_t  offset[EFUSE_ADDR_OFFSET_LEN];
};

typedef struct EfuseKeyData
{
    char_t efusekey[EFUSE_KEY_LEN]; // efuse Key data , example format : 00000000_00000000_00000000_00000000_00000000_00000000_00000000_00000000
    char_t efuseecc[EFUSE_ECC_LEN]; // efuse ecc , exaple format : 00000000
    char_t efusekeyecc[EFUSE_KEY_LEN]; // This element is empty for EFUSE_KEY0 ,
    char_t efuseconfig[EFUSE_CFG_LEN]; // efuse chip configuration, example format : 00000000_00000000
    char_t efuselcm[EFUSE_LCM_LEN]; //efuse life cycle management, example format : 00000000
    //efuse Key ECC data , example format: 00000000_00000000_00000000_00000000_00000000_00000000_00000000_00000000
    int32_t efusesfbdata;             // values are 1/0
    int32_t efusesfbecc;              // values are 1/0
}trEfuseKeyData;

class CEsmEfuse: public ICEsmEfuse
{
public:
    void processResp(uint32_t *data, uint16_t reqid) override;
    void ReqFWeHSMState() override;
    uint8_t GetEfuseStatus(void) const override;
    CEsmEfuse(ICRMU*);
    ~CEsmEfuse() override = default;       // PRQA S 0204


private:

    uint8_t efuseStatus;

    ICRMU *mRMUIf;

   //TO DO: Member function for link status and other properties can be added once we have requirement from LCM team
   //So the cases where we have to handle the response within CEsmMisc needs to be carefully locked and synchronized
   //i.e the response which are not forwarded to CEsm
};

}

#endif
