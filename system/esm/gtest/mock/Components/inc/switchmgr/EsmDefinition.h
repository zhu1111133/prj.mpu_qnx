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
#ifndef ESM_DEFINES_H
#define ESM_DEFINES_H

using namespace std;    // PRQA S 2519, 2521
#include <vector>
#include <iostream>
#include <semaphore.h>
//==#include <sys/slog2.h>
#include "esmLog.h"
#include <cstdio>    /* PRQA S 5188 #RB_DEVIATION_PJ-W3_ascm_5188 */

#if 1

/* Fix QAC4500 - Null statement does not occur on a line by itself */
#define ESM_LOG_SHUTDOWN(...)      {  \
                                        std::mutex logStat;  \
                                        std::lock_guard<std::mutex> lockGuard(logStat);  \
                                        static_cast<void>(snprintf(static_cast<char_t *>(logBufPt), sizeof(logBuf), ##__VA_ARGS__)); \
                                        ESM_LOG_E() << logBufPt;  \
                                   }
                                  
#define ESM_LOG_CRITICAL(...)      {  \
                                        std::mutex logStat;  \
                                        std::lock_guard<std::mutex> lockGuard(logStat);  \
                                        static_cast<void>(snprintf(static_cast<char_t *>(logBufPt), sizeof(logBuf), ##__VA_ARGS__)); \
                                        ESM_LOG_E() << logBufPt;  \
                                   }

#define ESM_LOG_ERROR(...)         {  \
                                        std::mutex logStat;  \
                                        std::lock_guard<std::mutex> lockGuard(logStat);  \
                                        static_cast<void>(snprintf(static_cast<char_t *>(logBufPt), sizeof(logBuf), ##__VA_ARGS__)); \
                                        ESM_LOG_E() << logBufPt;  \
                                   }

#define ESM_LOG_WARNING(...)       {  \
                                        std::mutex logStat;  \
                                        std::lock_guard<std::mutex> lockGuard(logStat);  \
                                        static_cast<void>(snprintf(static_cast<char_t *>(logBufPt), sizeof(logBuf), ##__VA_ARGS__)); \
                                        ESM_LOG_W() << logBufPt;  \
                                   }

#define ESM_LOG_NOTICE(...)        {  \
                                        std::mutex logStat;  \
                                        std::lock_guard<std::mutex> lockGuard(logStat);  \
                                        static_cast<void>(snprintf(static_cast<char_t *>(logBufPt), sizeof(logBuf), ##__VA_ARGS__)); \
                                        ESM_LOG_I() << logBufPt;  \
                                   }

#define ESM_LOG_INFO(...)          {  \
                                        std::mutex logStat;  \
                                        std::lock_guard<std::mutex> lockGuard(logStat);  \
                                        static_cast<void>(snprintf(static_cast<char_t *>(logBufPt), sizeof(logBuf), ##__VA_ARGS__)); \
                                        ESM_LOG_I() << logBufPt;  \
                                   }

#define ESM_LOG_DEBUG1(...)       

#define ESM_LOG_DEBUG2(...)       

//  { snprintf(logBuf, 1000, ##__VA_ARGS__); ESM_LOG_I() << logBuf; }

#else

#define ESM_LOG_SHUTDOWN(...) \
    slog2f(nullptr, 0, SLOG2_SHUTDOWN, ##__VA_ARGS__);

#define ESM_LOG_CRITICAL(...) \
    slog2f(nullptr, 0, SLOG2_CRITICAL, ##__VA_ARGS__);

#define ESM_LOG_ERROR(...) \
    slog2f(nullptr, 0, SLOG2_ERROR,    ##__VA_ARGS__);

#define ESM_LOG_WARNING(...) \
    slog2f(nullptr, 0, SLOG2_WARNING,  ##__VA_ARGS__);

#define ESM_LOG_NOTICE(...) \
    slog2f(nullptr, 0, SLOG2_NOTICE,   ##__VA_ARGS__);

#define ESM_LOG_INFO(...) \
    slog2f(nullptr, 0, SLOG2_INFO,     ##__VA_ARGS__);

#define ESM_LOG_DEBUG1(...) \
    slog2f(nullptr, 0, SLOG2_DEBUG1,   ##__VA_ARGS__);

#define ESM_LOG_DEBUG2(...) \
    slog2f(nullptr, 0, SLOG2_DEBUG2,   ##__VA_ARGS__);

#endif



/* MACRO for Atomic operation */
//#define ESM_STATE_ATOMIC(mutexid,op) ({ std::lock_guard<std::mutex> lockGuard(mutexid);(op); })

#define ESM_CRITICAL_SECTION_START(mutexid)  { std::lock_guard<std::mutex> lockGuard(mutexid);
#define ESM_CRITICAL_SECTION_END    }

#define APP_REVERSE_16(x)   (static_cast<uint16_t>( (((x) << 8) & 0xff00) +  (((x) >> 8) & 0x00ff)))
#define APP_REVERSE_32(x)   (static_cast<uint32_t>(                                           \
        (((static_cast<uint32_t>(x)) << 24UL) & 0xff000000UL) +                    \
        (((static_cast<uint32_t>(x)) <<  8UL) & 0x00ff0000UL) +                    \
        (((static_cast<uint32_t>(x)) >>  8UL) & 0x0000ff00UL) +                    \
        (((static_cast<uint32_t>(x)) >> 24UL) & 0x000000ffUL)))

#define APP_NTOHS(x) APP_REVERSE_16(x)
#define APP_HTONS(x) APP_REVERSE_16(x)
#define APP_NTOHL(x) APP_REVERSE_32(x)
#define APP_HTONL(x) APP_REVERSE_32(x)


#define ESM_ETH_IF                     "mgbe2_0"
#define ETH_MAC_LEN                    6

#define SWITCH_TARGET_DEVICE_ID        8

#define SHIFT_24_BITS                  24u
#define SHIFT_16_BITS                  16
#define SHIFT_8_BITS                   8
#define BYTE_HEX                       0xFF
#define TWO_BYTE_HEX                   0xFFFF





//RMU Commands applicable only for Hardware RMU Requests
#define RMU_REG_W                      1
#define RMU_REG_R                      2
#define RMU_WAIT_1                     3
#define RMU_WAIT_0                     0
#define RMU_CMD_NA                     0xF


// Client Class IDs for RMU protocol
#define ESM_CLASS_ID_NWMGR             1
#define ESM_CLASS_ID_EFUSE             2
#define ESM_CLASS_ID_DIAG              3
#define ESM_CLASS_ID_UR                4

/*------- req_id definition for client class ------- */

// misc class req_ids
#define GET_DEV_ID                     0x0001

#define RW_SWITCH_REG                  0x1000

// diag class req_ids
#define DUMP_ATU                       0x1010
#define WRITE_ATU                      0x1011
#define DUMP_MIB                       0x1020
#define FLUSH_MIB                      0x1021


// ur class req_ids
#define GET_BUILD_STR                  0x2000
#define GET_FW_VERSION                 0x2001
#define GET_EHSM_STATE                 0x2002

#define GET_EFUSE_INFO                 0x2100

#define UR_HANDSHAKE                   0x2200
#define UR_DATA                        0x2201

/*------ end of req_id definition for client class ---- */



#define ESM_ERR_REQID                  1


#define ESM_SUCCESS                    0
#define ESM_FAILURE                    5

#endif /* ESM_DEFINES_H */
