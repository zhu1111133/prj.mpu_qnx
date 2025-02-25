/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/initialization.h"
#include "ara/log/logger.h"
#include "esmLog.h"
/************************************************************************************************
 *                                        Local variable Define
*************************************************************************************************/
ara::log::Logger *esmLogger = nullptr;
char_t logBuf[1000];     // PRQA S 2410
char_t *logBufPt = static_cast<char_t *>(logBuf);

/***************************************************************************************
 * Summary:
 *   The diagnostic information of PHY 88Q2221M is obtained from master MCU through UDP socket
 * Parameters:
 *   
 * Returns:
 * 
 * Remarks:
 * 
****************************************************************************************/
void EsmLogInit(void)
{
    esmLogger = &(ara::log::CreateLogger("ESM", "Exe_esm", ara::log::LogLevel::kVerbose));
}

/************************************************************************************************
 *                                        End Of File
*************************************************************************************************/
