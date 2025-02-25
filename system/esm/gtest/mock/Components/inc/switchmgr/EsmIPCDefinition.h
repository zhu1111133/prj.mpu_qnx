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
#ifndef _ESM_IPCDEFINES_H_
#define _ESM_IPCDEFINES_H_

//==#include <sys/iofunc.h>
//==#include <sys/dispatch.h>
#include "EsmDefinition.h"


#define ESM_SERVER_PATH                "esm_server"  //Name of the channel that will be used by the external components to connect with ESM

#define UR_PROGRESS_CHANNEL_NAME       "esm_swu_response_channel"

#define MSG_GET_FW_VER_CRC             0x0001
#define MSG_UR_FW_UPDATE               0x0002

#define MSG_ACCESS_SWITCH_REG          0x1000
#define ESM_SWITCH_R                   RMU_REG_R
#define ESM_SWITCH_W                   RMU_REG_W

#define MSG_SWITCH_ATU_OPERATION       0x1010
#define MSG_SWITCH_MIB_OPERATION       0x1020


#define IPC_MSG_MAX_SIZE               256
#define IPC_MSG_HDR_SIZE               10
#define IPC_RX_BUF_SIZE                266 //(IPC_MSG_MAX_SIZE + IPC_MSG_HDR_SIZE) - 256 + 10

namespace localEsm{

typedef enum : uint16_t
{
   E_OK = 0,
   ESM_UR_SUCCESS = 0,
   ESM_UR_ERROR   = 1,
   E_NOK = 1,
   ESM_UR_WAIT_FOR_REBOOT,
   ESM_UR_FILE_NOT_FOUND,
   UR_FILE_OPERATION_ERROR,
   UR_FILE_READ_ERROR,
   EN_ESM_FW_UPDATE_FILE_SIZE_ERROR,
   ESM_UR_SEND_RMU_ERROR,
   EN_ESM_FW_UPDATE_NOT_SUPPORTED,
   UR_MEM_ALLOC_FAILURE,
   EN_ESM_FW_UPDATE_BUSY_STATE,
   ESM_UR_SECTION_PREPARE_FAILED,
   ES_ESM_FW_UPDATE_INTERNAL_ERROR,

/* Table 51: Download Response Code */
   RESPCODE_SUCCESS                = 0x0000,
   RESPCODE_UNEXPECTED_IMAGE_SIZE  = 0x000D,
   RESPCODE_UNEXPECTED_CHUNK_SIZE  = 0x000E,
   RESPCODE_UNEXPECTED_HEADER_SIZE = 0x000F,
   RESPCODE_UNEXPECTED_IMAGE_TYPE  = 0x0011,
   RESPCODE_UNEXPECTED_DATA_SIZE   = 0x0012,
   RESPCODE_GENERIC_ERROR          = 0xFFFF
} UrRespCode;

struct urStatus
{
    uint8_t       percentage;
    UrRespCode    code;
    bool          inProgress;
};

typedef struct
{
    uint8_t reg_op;
    uint16_t smi_addr;
    uint16_t reg_addr;
    uint16_t reg_value;
} SwitchRegInfo;

/* Header for QNX Pulse */
/*
typedef struct
{
   struct _pulse hdr; 
   uint32_t data;
} EsmPulseMsg;
*/
typedef struct
{
   uint16_t client_req; // explains about the request to be made towards ESM for certain operation.
   uint16_t rsvd;       // read/write operation to be performed with the switch
   uint16_t hdr_len;    // Length of the header
} EsmMsgHdr;

typedef struct
{
   EsmMsgHdr hdr;
   uint16_t len;
   uint8_t payload[IPC_MSG_MAX_SIZE]; //array to hold size of each payload in order
} EsmMsg;

}

#endif /* _ESM_IPCDEFINES_H_ */
