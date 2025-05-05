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

#include "SecMLog.h"
/************************************************************************************************
 *                                        Local variable Define
 *************************************************************************************************/
ara::log::Logger *secmLogger = nullptr;

void SecMLogInit(void) {
    if (secmLogger == nullptr) {
        secmLogger = &(ara::log::CreateLogger("SecM", "SecManager",
                                              ara::log::LogLevel::kVerbose));
    }
}

/************************************************************************************************
 *                                        End Of File
 *************************************************************************************************/
