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

#ifndef RB_PTP_COMMON_H
#define RB_PTP_COMMON_H

#include <errno.h>
#include <pthread.h>
#include "bosch/inc/rb_ptp_config.h"
#include "rb_ptp_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Init function to update configuration information.
 * @details
 * This function stores the configuration information into a global structure.
 * The information is received from the command line options.
 * @param[in]  pdelay        Static Propagation delay.
 * @param[in]  domainNumber  Time Base Identifier.
 * @param[in]  isProvider    If the ptpd instance is Provider.
 * @return Rb_PtpReturnType  RB_PTP_E_OK for successful initialization
 *                             RB_PTP_E_NOT_OK otherwise.
 */
Rb_PtpReturnType Rb_PtpInitialize(double pdelay, uint16_t domainNumber, Rb_PtpBooleanType isProvider);

/** @brief Deinit function to perform graceful shutdown.
 * @details
 * This functions performs all the activities associated with graceful shutdown
 * - Like close the connection with TSync, set the tsync handle to NULL.
 * @param None.
 * @return None.
 */
void Rb_PtpDeinitialize(void);

/** @brief Update the VirtualLocalTime for given message type.
 * @details
 * This functions gets the Virtual local Time from the TSync and updates it in
 * the consumer data structure. Dependending on the argument - Sync or FUP
 * the VLT will be updated in the respective variable. These values are T1 and
 * T2 for the globalTime computation.
 * @param vltIngress    RB_PTP_INGRESS_T1 for updating T1
 *                      RB_PTP_INGRESS_T2 for updating T2.
 * @return None.
 */
void Rb_PtpReadIngressVlt(Rb_PtpIngressVltType vltIngress);

/** @brief Update the VirtualLocalTime for given message type.
 * @details
 * This functions gets the Virtual local Time from the TSync and updates it in
 * the provider data structure. Dependending on the argument - Sync or FUP
 * the VLT will be updated in the respective variable. These values are T0 and
 * T2 for the preciseOriginTime computation.
 * @param vltEgress     RB_PTP_EGRESS_T0 for updating T0
 *                      RB_PTP_EGRESS_T4 for updating T4.
 * @return None.
 */
void Rb_PtpReadEgressVLT(Rb_PtpEgressVltType vltEgress);

/** @brief Function to update the follow-up information received .
 * @details
 * This function stores the follow-up information into a global data structure.
 * The information is originally received from the follow-up message.
 * @param[in]  originTimeIn          Precise Origin Time.
 * @param[in]  corrTimeIn            Correction field.
 * @param[in]  fupInfoIn             Pointer to buffer containing fup info.
 * @return None.
 */
void Rb_PtpReadFupInfoFromBuffer(const uint8_t *originTimeIn, const uint8_t *corrTimeIn, const uint8_t *fupInfoIn);

/** @brief Computes the GlobalTime and calls BusSetGlobalTime.
 * @details
 * This functions performs the globalTime computation and makes call to
 * BusSetGlobalTime. The fomula for globalTime computation is:
 *    globalTime = PreciseOriginTime + correctionfield + (T2vlt-T1vlt) + Pdelay;
 *    localTime = T2vlt,
 *    measureData = Pdelay
 * @param None.
 * @return None.
 */
void Rb_PtpBusSetGlobalTime(void);

/** @brief Update the GlobalTime and VirtualLocalTime for T0 and T0Vlt
 * respectively.
 * @details
 * This function gets the Virtual local Time and GlobalTime from TSync and
 * store it as T0 and T0Vlt. These values are used later to compute OriginTime.
 * @param None.
 * @return None.
 */
void Rb_PtpBusGetGlobalTime(void);

/** @brief Fetch T4Vlt and compute PreciseOriginTime .
 * @details
 * This functions fetches T4Vlt from tsync. Then based on T4Vlt and T0Vlt
 * (which is stored previously in Provider information), T0
 * is interpolated to compute the PreciseOriginTime.
 * @param None.
 * @return None.
 */
void Rb_PtpProviderComputeOriginTime(void);

/** @brief Fetch PreciseOriginTime from Provider data-structure.
 * @details
 * This functions fetches origin time that was computed and stored in provider
 * data-structure based on T4Vlt and T0Vlt
 * @param originTimeIn      Pointer to store the computed origin time.
 * @return None.
 */
void Rb_PtpWriteOriginTimeToBuffer(uint8_t *originTimeIn, uint8_t originTimeSize);

/** @brief Callback function to indicate Immediate time transmission.
 * @details
 * This function is called by TSync to indicate that immediate time transmission
 * is needed. It sets triggerTime variable to TRUE. This will enable the time
 * transmission on the Bus in the next cycle.
 * @param[in]  domainId        The domain id for which time has to be
 * transmitted.
 * @return E_OK if successful, E_NOT_OK otherwise.
 */
TSync_ReturnType Rb_PtpTransmitGlobalTimeCallback(TSync_SynchronizedTimeBaseType domainId);

/** @brief Returns if Immediate time transmission is set to TRUE.
 * @details
 * This function returns if the Immediate time transmission is set to TRUE.
 * @param[in]  None
 * @return TRUE if Immediate time transmission is TRUE, FALSE otherwise.
 */
Rb_PtpBooleanType Rb_PtpIsImmediateTimeTriggerTrue(void);

/** @brief Resets the Immediate time transmission flag to FALSE.
 * @details
 * This function resets the Immediate time transmission flag to FALSE. It shall
 * be called as soon as the transmission is initiated.
 * @param[in]  None.
 * @return None.
 */
void Rb_PtpResetImmediateTimeTrigger(void);

/** @brief Configure function to read configuration from tsync-ptp-lib.
 * @details
 * This function retrieves the configuration data from tsync-ptp-lib during
 * the startup. The configuation is stored into the global configuration
 * structure.
 * @param[in]  isProvider    If the ptpd instance is Provider.
 * @return Rb_PtpReturnType  RB_PTP_E_OK for successful config update
 *                             RB_PTP_E_NOT_OK otherwise.
 */
Rb_PtpReturnType Rb_PtpConfigure(Rb_PtpBooleanType isProvider);

/** @brief Stores the followup header information.
 * @details
 * This function reads the followup header information from the ptpd data structures(open source data structure)
 * into the global structure used by RB extensions.The values in this header files are as received by the protocol
 * expect that they are converted from big endian to host format.
 * @return None.
 */
struct MsgHeaderTag;
void Rb_PtpExtractFupHeaderInfo(const struct MsgHeaderTag *followupHeaderInfoIn, Rb_PtpBooleanType isProvider);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* RB_PTP_COMMON_H */
