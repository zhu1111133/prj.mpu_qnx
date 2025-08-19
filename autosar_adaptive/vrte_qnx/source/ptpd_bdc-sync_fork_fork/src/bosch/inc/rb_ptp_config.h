//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2024] ETAS GmbH and Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef RB_PTP_CONFIG_H
#define RB_PTP_CONFIG_H

#include "rb_ptp_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Type to store all the global variables that are dependent on configuration.
 * The configuration is read from the tsync-ptp-lib. Depending on the configuration, each of the items below will be
 * intialized once during intialization and used during the lifetime.
 */
typedef struct {
    /** @brief The variable holding the length of the follow-up message.
     * The length depends on the configuration parameter "MessageCompliance" */
    uint8_t followupLength;

    /** @brief The variable holding the length of all the SubTLVs configured */
    uint8_t configSubTlvLength;

    /** @brief The variable holds the bit masks for the configured time flags */
    uint8_t crcTimeFlags;
} Rb_ConfigGlobals;

/** @brief Type for storing the configuration information and information that
 * is derived from the configuration. Configuration info mainly comes from the
 * command line.
 */
typedef struct {
    /** @brief TimeBase id associated with the current ptpd instance */
    uint16_t timebaseId;

    /** @brief The static GlobalPropogationDelay - this is statically configured
     * as per autosar requirement. */
    /* Todo: This Pdelay value must be included in TSync_TimeBaseConfiguration
    going forward - Perhaps when we support AUTOSAR 23-11 */
    Rb_PtpSignedTimeStampType pdelay;

    /**  @brief Time base handle assciated with the above TimeBase id */
    TSync_TimeBaseHandleType timebaseHandle;

    /** @brief This structure holds all the static configuration for the
     * timebase */
    TSync_TimeBaseConfiguration timebaseConfig;

    Rb_ConfigGlobals configGlobals;
} Rb_PtpConfigType;

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* RB_PTP_CONFIG_H */
