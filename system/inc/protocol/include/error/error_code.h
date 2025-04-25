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

#ifndef INC_ERROR_CODE_H
#define INC_ERROR_CODE_H

#include "log/logger.h"

namespace platform {
namespace inc {

/**
 * @brief return value definition for internel usage
 * 
 */
constexpr int32_t ERR_NONE                     = 0;

//file operation error
constexpr int32_t ERR_FILE_OP_BASE             = -0x100;
constexpr int32_t ERR_FILE_NOT_EXIST           = (ERR_FILE_OP_BASE - 1);
constexpr int32_t ERR_PARSE_FILE_FAILED        = (ERR_FILE_OP_BASE - 2);
constexpr int32_t ERR_FILE_INCOMPLETE          = (ERR_FILE_OP_BASE - 3);
constexpr int32_t ERR_FILE_CAN_NOT_OPEN        = (ERR_FILE_OP_BASE - 4);
constexpr int32_t ERR_FILE_CFG_INVALIDATE      = (ERR_FILE_OP_BASE - 5);

//Init status error
constexpr int32_t ERR_INIT_STATUS_OP_BASE      = -0x110;
constexpr int32_t ERR_INIT_UDP_ERROR           = (ERR_INIT_STATUS_OP_BASE - 1);
constexpr int32_t ERR_INIT_HANDSHAKE_ERROR     = (ERR_INIT_STATUS_OP_BASE - 2);
constexpr int32_t ERR_INIT_UDP_PORT_BIND_ERROR = (ERR_INIT_STATUS_OP_BASE - 3);

//config or parameter error
constexpr int32_t ERR_PARAM_BASE               = -0x200;
constexpr int32_t ERR_INVALID_NODE             = (ERR_PARAM_BASE - 1);
constexpr int32_t ERR_INVALID_CH_ID            = (ERR_PARAM_BASE - 2);
constexpr int32_t ERR_INVALID_HANDLE           = (ERR_PARAM_BASE - 3);
constexpr int32_t ERR_INVALID_FRAME_TYPE       = (ERR_PARAM_BASE - 4);
constexpr int32_t ERR_INVALID_PARAM            = (ERR_PARAM_BASE - 5);
constexpr int32_t ERR_MSG_OVERSIZE             = (ERR_PARAM_BASE - 6);
constexpr int32_t ERR_FRAME_LEN                = (ERR_PARAM_BASE - 7);
constexpr int32_t ERR_INVALID_MULTI_FRAME      = (ERR_PARAM_BASE - 8);
constexpr int32_t ERR_INVALID_NETWORK_CONFIG   = (ERR_PARAM_BASE - 9);
constexpr int32_t ERR_CH_SKELETON_NOT_EXIST    = (ERR_PARAM_BASE - 10);
constexpr int32_t ERR_INVALID_INC_TYPE         = (ERR_PARAM_BASE - 11);
constexpr int32_t ERR_INVALID_INC_NAME         = (ERR_PARAM_BASE - 12);

//tx/rx error
constexpr int32_t ERR_TRX_BASE                 = -0x300;
constexpr int32_t ERR_SEND_FAIL                = (ERR_TRX_BASE - 2);
constexpr int32_t ERR_SEND_NOT_COMPLETE        = (ERR_TRX_BASE - 3);
constexpr int32_t ERR_RECV_TIMEOUT             = (ERR_TRX_BASE - 4);
constexpr int32_t ERR_INVALID_NETWORK_PARAM    = (ERR_TRX_BASE - 5);
constexpr int32_t ERR_SEND_FAIL_NO_ACK         = (ERR_TRX_BASE - 6);


//link error
constexpr int32_t ERR_LINK_BASE                = -0x400;
constexpr int32_t ERR_LINK_NOT_SETUP           = (ERR_LINK_BASE - 1);
constexpr int32_t ERR_LINK_LOST                = (ERR_LINK_BASE - 2);

//E2E error
constexpr int32_t ERR_E2E_BASE                 = -0x500;
constexpr int32_t ERR_E2E_PROTECT              = (ERR_E2E_BASE - 1);
constexpr int32_t ERR_E2E_CHECK                = (ERR_E2E_BASE - 2);
constexpr int32_t ERR_E2E_CHECK_COUNTER        = (ERR_E2E_BASE - 3);
constexpr int32_t ERR_E2E_CHECK_CRC            = (ERR_E2E_BASE - 4);

//Warning but not real error
constexpr int32_t ERR_WARN_BASE                 = -0x600;
constexpr int32_t ERR_PROTOCOL_NOT_DECIDED     = (ERR_WARN_BASE - 1);

// other inc internal error
constexpr int32_t ERR_OTHER_INTERNAL_ERR      = -0x700;
constexpr int32_t ERR_CREATE_FRAME_FAILED     = (ERR_OTHER_INTERNAL_ERR - 1);
constexpr int32_t ERR_GEN_E2E_FAILED          = (ERR_OTHER_INTERNAL_ERR - 2);
constexpr int32_t ERR_PROTOCOL_VERSION        = (ERR_OTHER_INTERNAL_ERR - 3);
constexpr int32_t ERR_FILL_FRAME_FAILED       = (ERR_OTHER_INTERNAL_ERR - 4);


/**
 * @brief definition of EINC external error used to inform others
 *        1. used in INC_STATUS event
 *        2. used in return value of ARACOM method
 *        3. used in reporting safety error
 * 
 */
constexpr int32_t INC_EXT_ERR_NONE                =  0;
constexpr int32_t INC_EXT_ERR_E2E_COUNTER         = -1;
constexpr int32_t INC_EXT_ERR_E2E_CRC             = -2;
constexpr int32_t INC_EXT_ERR_LINK                = -3;
constexpr int32_t INC_EXT_ERR_TRX                 = -4;
constexpr int32_t INC_EXT_ERR_SYSTEM              = -5;

class IncErrorUtil {
public:
    static IncErrorUtil& getInstance()
    {
        static IncErrorUtil  instance;  /* PRQA S 2328 #RB_DEVIATION_PJ-W3_qacpp_2328 */
        return instance;
    }

    static bool needUpdateIncStatus(int32_t intl_err)
    {
        bool ret = true;

        switch(intl_err)
        {
        case ERR_INVALID_NODE:
        case ERR_INVALID_CH_ID:
        case ERR_INVALID_HANDLE:
        case ERR_INVALID_FRAME_TYPE:
        case ERR_INVALID_PARAM:
        case ERR_MSG_OVERSIZE:
        case ERR_FRAME_LEN:
        case ERR_INVALID_MULTI_FRAME:
        {
            ret = false;
            break;
        }
            
        default:
        {
            break;
        }

        }

        return ret;
    }

    static int32_t intlToExtErr(int32_t intl_err)
    {
        int32_t ext_err = INC_EXT_ERR_NONE;

        const int32_t base_err = static_cast<int32_t>(static_cast<uint32_t>(intl_err) & 0xff00);  /* PRQA S 3135 #RB_DEVIATION_PJ-W3_qacpp_3135 */

        switch(base_err)
        {
            case ERR_FILE_OP_BASE:
            case ERR_PARAM_BASE:
            {
                ext_err = INC_EXT_ERR_SYSTEM;
                break;
            }
                
            case ERR_TRX_BASE:
            {
                ext_err = INC_EXT_ERR_TRX;
                break;
            }
                
            case ERR_LINK_BASE:
            {
                ext_err = INC_EXT_ERR_LINK;
                break;
            }

            case ERR_E2E_BASE:
            {
                if(ERR_E2E_CHECK_COUNTER == intl_err)
                {
                    ext_err = INC_EXT_ERR_E2E_COUNTER;
                }
                else if(ERR_E2E_CHECK_CRC == intl_err)
                {
                    ext_err = INC_EXT_ERR_E2E_CRC;
                }
                else
                {
                    ext_err = INC_EXT_ERR_SYSTEM;
                }
                break;
            }

            default:
            {
                //INC_LOGE << "intlToExtErr, no need change, internal error id" << HexFormat(intl_err);
                break;
            }

        }

        if(ext_err != INC_EXT_ERR_NONE)
        {
            INC_LOGI << "IncErrorUtil::intlToExtErr, internal error id" << HexFormat(intl_err) << ", external error id" << ext_err;
        }

        return ext_err;
    }

    static uint8_t intlToAckResult(int32_t intl_err)
    {
        uint8_t ack_result = 0;

        switch(intl_err)
        {
            case ERR_NONE:
            {
                ack_result = 0;
                break;
            }
            case ERR_E2E_CHECK_COUNTER:
            {
                ack_result = 1;
                break;
            }
                
            case ERR_E2E_CHECK_CRC:
            {
                ack_result = 2;
                break;
            }
                
            default:
            {
                ack_result = 3;
                break;
            }
            
        }

        return ack_result;
    }

private:
    IncErrorUtil() = default;
    ~IncErrorUtil() = default;

    IncErrorUtil(const IncErrorUtil&);
    IncErrorUtil& operator=(const IncErrorUtil&)&;
};

}
}

#endif
