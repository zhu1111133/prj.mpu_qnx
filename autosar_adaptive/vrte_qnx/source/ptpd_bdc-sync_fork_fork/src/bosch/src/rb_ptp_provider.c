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


#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <string.h>

#include "../inc/rb_ptp_subtlv.h"
#include "bosch/inc/rb_ptp_arith.h"
#include "bosch/inc/rb_ptp_common.h"

/** @brief Consolidates the all the provider timing information to compute
 * PreciseOriginTime
 */
Rb_PtpProviderDataType providerData;

/** @brief Type for storing the configuration information and information that
 * is derived from the configuration. Configuration info mainly comes from the
 * command line.
 */
extern Rb_PtpConfigType ptpConfig;

pthread_mutex_t mutexProvider = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutexImmediateTrigger = PTHREAD_MUTEX_INITIALIZER;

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
void Rb_PtpReadEgressVlt(Rb_PtpEgressVltType vltEgress) {
    TSync_ReturnType returnValue = E_NOT_OK;
    TSync_VirtualLocalTimeType virtualLocalTime = {RB_PTP_ZERO, RB_PTP_ZERO};

    /* Get the Current Virtual Local Time */
    returnValue = TSync_GetCurrentVirtualLocalTime(ptpConfig.timebaseHandle, &virtualLocalTime);

    if (E_NOT_OK == returnValue) {
        fprintf(
            stderr,
            "[ERROR] rb-aptpd2: In function Rb_PtpReadEgressVlt, failed to get Virtual Local Time from tsync-ptp-lib\n");

    } else {
        if (RB_PTP_EGRESS_T4 == vltEgress) {
            providerData.t4Vlt.nanosecondsHi = virtualLocalTime.nanosecondsHi;

            providerData.t4Vlt.nanosecondsLo = virtualLocalTime.nanosecondsLo;
        }
    }
} /* End of function Rb_PtpReadEgressVlt */

/** @brief Update the GlobalTime and VirtualLocalTime for T0 and T0Vlt
 * respectively.
 * @details
 * This function gets the Virtual local Time and GlobalTime from TSync and
 * store it as T0 and T0Vlt. These values are used later to compute OriginTime.
 * @param None.
 * @return None.
 */
void Rb_PtpBusGetGlobalTime(void) {
    int returnCode = 0;
    TSync_ReturnType returnValue = E_NOT_OK;
    TSync_UserDataType userdata;
    TSync_MeasurementType measureData;
    TSync_VirtualLocalTimeType vlt;
    TSync_TimeStampType globalTime;

    memset((void *)(&userdata), RB_PTP_ZERO, sizeof(TSync_UserDataType));
    memset((void *)(&measureData), RB_PTP_ZERO, sizeof(TSync_MeasurementType));
    memset((void *)(&vlt), RB_PTP_ZERO, sizeof(TSync_VirtualLocalTimeType));
    memset((void *)(&globalTime), RB_PTP_ZERO, sizeof(TSync_TimeStampType));

    returnValue = TSync_BusGetGlobalTime(ptpConfig.timebaseHandle, &globalTime, &userdata, &measureData, &vlt);

    if (E_NOT_OK == returnValue) {
        fprintf(stderr, "[ERROR] rb-aptpd2: Failed to get Global Time from TSync\n");
    } else {
#if PTPD_RB_DEBUG
        printf("\n [DEBUG] rb-aptpd2: Global Time Read from ara-timesync: ");
        printf("  %u", globalTime.secondsHi);
        printf(" : %u", globalTime.seconds);
        printf(" : %u", globalTime.nanoseconds);

        printf("\n [DEBUG] rb-aptpd2: Virtual Local Time: ");
        printf("  %u", vlt.nanosecondsHi);
        printf(" : %u", vlt.nanosecondsLo);

        printf("\n [DEBUG] rb-aptpd2: Userdata ");
        printf("  %u", userdata.userDataLength);
        printf("  %u", userdata.userByte0);
        printf("  %u", userdata.userByte1);
        printf(" : %u", userdata.userByte2);

#endif
        returnCode = pthread_mutex_lock(&mutexProvider);

        if (0 == returnCode) {
            providerData.t0GlobalTime.secondsHi = globalTime.secondsHi;
            providerData.t0GlobalTime.seconds = globalTime.seconds;
            providerData.t0GlobalTime.nanoseconds = globalTime.nanoseconds;

            providerData.t0Vlt.nanosecondsHi = vlt.nanosecondsHi;
            providerData.t0Vlt.nanosecondsLo = vlt.nanosecondsLo;

            /* Fetch User data */
            providerData.followUpMsg.subTlv.userdata.userDataLength = userdata.userDataLength;
            providerData.followUpMsg.subTlv.userdata.userByte0 = userdata.userByte0;
            providerData.followUpMsg.subTlv.userdata.userByte1 = userdata.userByte1;
            providerData.followUpMsg.subTlv.userdata.userByte2 = userdata.userByte2;

            returnCode = pthread_mutex_unlock(&mutexProvider);

            if (returnCode != 0) {
                fprintf(
                    stderr,
                    "[ERROR] rb-aptpd2: pthread_mutex_unlock(mutexProvider) in BusGetGlobalTime failed. Error code : %s\n",
                    strerror(returnCode));
            }
        } else {
            fprintf(
                stderr,
                "[ERROR] rb-aptpd2: pthread_mutex_lock(mutexProvider) in BusGetGlobalTime failed. Error code : %s\n",
                strerror(returnCode));
        }
    }
}

/** @brief Fetch T4Vlt and compute PreciseOriginTime .
 * @details
 * This functions fetches T4Vlt from tsync. Then based on T4Vlt and T0Vlt
 * (which is stored previously in Provider information), T0
 * is interpolated to compute the PreciseOriginTime.
 * @param None.
 * @return None.
 */
void Rb_PtpProviderComputeOriginTime(void) {
    int returnCode = 0;
    Rb_PtpSignedTimeStampType globalTimeDiff;

    memset((void *)(&globalTimeDiff.ts), RB_PTP_ZERO, sizeof(TSync_TimeStampType));
    globalTimeDiff.sign = RB_PTP_POSITIVE;

    returnCode = pthread_mutex_lock(&mutexProvider);

    if (returnCode == 0) {
        Rb_PtpReadEgressVlt(RB_PTP_EGRESS_T4);

        globalTimeDiff.ts.secondsHi = providerData.t0GlobalTime.secondsHi;
        globalTimeDiff.ts.seconds = providerData.t0GlobalTime.seconds;
        globalTimeDiff.ts.nanoseconds = providerData.t0GlobalTime.nanoseconds;

        Rb_PtpInterpolateTime(&providerData.t4Vlt, &providerData.t0Vlt, &globalTimeDiff, &providerData.followUpMsg.preciseOriginTimestamp);

#if PTPD_RB_DEBUG
        printf("Interpolated time to send");
        printf(" SecondsHI: %u",providerData.followUpMsg.preciseOriginTimestamp.ts.secondsHi);
        printf(" Seconds: %u", providerData.followUpMsg.preciseOriginTimestamp.ts.seconds);
        printf(" Nanoseconds : %u\n", providerData.followUpMsg.preciseOriginTimestamp.ts.nanoseconds);

#endif

        returnCode = pthread_mutex_unlock(&mutexProvider);
        if (returnCode != 0) {
            fprintf(
                stderr,
                "[ERROR] rb-aptpd2: pthread_mutex_unlock(mutexProvider) in ComputeOriginTime failed. Error code : %s\n",
                strerror(returnCode));
        }
    } else {
        fprintf(stderr,
                "[ERROR] rb-aptpd2: pthread_mutex_lock(mutexProvider) in ComputeOriginTime failed. Error code : %s\n",
                strerror(returnCode));
    }
}

/** @brief Fetch PreciseOriginTime from Provider data-structure.
 * @details
 * This functions fetches origin time that was computed and stored in provider
 * data-structure based on T4Vlt and T0Vlt
 * @param originTimeIn      Pointer to store the computed origin time.
 * @return None.
 */
void Rb_PtpWriteOriginTimeToBuffer(uint8_t *originTimeIn, uint8_t originTimeSize) {
    int returnCode = 0;
    Rb_PtpTimeStampType *originTimeStamp = NULL;

    if ((NULL != originTimeIn) && (originTimeSize == sizeof(Rb_PtpTimeStampType))) {
        originTimeStamp = (Rb_PtpTimeStampType *)(originTimeIn);

        returnCode = pthread_mutex_lock(&mutexProvider);
        if (returnCode == 0) {
            originTimeStamp->secondsHi = providerData.followUpMsg.preciseOriginTimestamp.ts.secondsHi;
            originTimeStamp->seconds = providerData.followUpMsg.preciseOriginTimestamp.ts.seconds;
            originTimeStamp->nanoseconds = providerData.followUpMsg.preciseOriginTimestamp.ts.nanoseconds;

            (void)pthread_mutex_unlock(&mutexProvider);

            if (returnCode != 0) {
                fprintf(
                    stderr,
                    "[ERROR] rb-aptpd2: pthread_mutex_unlock(mutexProvider) failed in Rb_PtpWriteOriginTimeToBuffer. Error code : %s\n",
                    strerror(returnCode));
            }
        } else {
            fprintf(stderr,
                    "[ERROR] rb-aptpd2: pthread_mutex_lock(mutexProvider) failed in Rb_PtpWriteOriginTimeToBuffer. Error code : %s\n",
                    strerror(returnCode));
        }
    }
}

/** @brief Callback function to indicate Immediate time transmission.
 * @details
 * This function is called by TSync to indicate that immediate time transmission
 * is needed. It sets triggerTime variable to TRUE. This will enable the time
 * transmission on the Bus in the next cycle.
 * @param[in]  domainId        The domain id for which time has to be
 * transmitted.
 * @return E_OK if successful, E_NOT_OK otherwise.
 */
TSync_ReturnType Rb_PtpTransmitGlobalTimeCallback(TSync_SynchronizedTimeBaseType domainId) {
    int returnCode = 0;
    TSync_ReturnType returnValue = E_NOT_OK;

    /* This condition is not really necessary, since the ptpd instance is always
    run for single domain */
    if (domainId == ptpConfig.timebaseId) {
        /* Acquire the lock to change the TriggerTime variable */
        returnCode = pthread_mutex_lock(&mutexImmediateTrigger);

        if (0 == returnCode) {
            /* New time update received from TSync. Immediately send the time
            over Ethernet bus */
            providerData.triggerTime = RB_PTP_TRUE;

            returnCode = pthread_mutex_unlock(&mutexImmediateTrigger);

            if (returnCode != 0) {
                fprintf(
                    stderr,
                    "[ERROR] rb-aptpd2: pthread_mutex_unlock(gMutex_ImmTrig) failed in TransmitGlobalTimeCallback. Error code : %s\n",
                    strerror(returnCode));
            }
            returnValue = E_OK;
        } else {
            fprintf(
                stderr,
                "[ERROR] rb-aptpd2: pthread_mutex_lock(gMutex_ImmTrig) in TransmitGlobalTimeCallback failed. Error code: %s\n",
                strerror(returnCode));
        }
    }

    return returnValue;
}

/** @brief Returns if Immediate time transmission is set to TRUE.
 * @details
 * This function returns if the Immediate time transmission is set to TRUE.
 * @param[in]  None
 * @return TRUE if Immediate time transmission is TRUE, FALSE otherwise.
 */
Rb_PtpBooleanType Rb_PtpIsImmediateTimeTriggerTrue(void) {
    return providerData.triggerTime;
}

/** @brief Resets the Immediate time transmission flag to FALSE.
 * @details
 * This function resets the Immediate time transmission flag to FALSE. It shall
 * be called as soon as the transmission is initiated.
 * @param None.
 * @return None.
 */
void Rb_PtpResetImmediateTimeTrigger(void) {
    int returnCode = 0;

    returnCode = pthread_mutex_lock(&mutexImmediateTrigger);

    if (0 == returnCode) {
        /* Time info will sent on the bus. Now reset the Immediate time transmission flag to FALSE */
        providerData.triggerTime = RB_PTP_FALSE;

        returnCode = pthread_mutex_unlock(&mutexImmediateTrigger);
        if (0 != returnCode) {
            fprintf(
                stderr,
                "[ERROR] rb-aptpd2: pthread_mutex_unlock(gMutex_ImmTrig) failed in ResetImmediateTimeTrigger. Error code : %s\n",
                strerror(returnCode));
        }
    } else {
        fprintf(
            stderr,
            "[ERROR] rb-aptpd2: pthread_mutex_lock(gMutex_ImmTrig) in ResetImmediateTimeTrigger failed. Error code: %s\n",
            strerror(returnCode));
    }
}
