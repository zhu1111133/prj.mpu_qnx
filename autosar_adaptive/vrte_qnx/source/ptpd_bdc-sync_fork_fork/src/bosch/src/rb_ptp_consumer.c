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

#include <stdio.h>
#include <string.h>

#include "bosch/inc/rb_ptp_arith.h"
#include "bosch/inc/rb_ptp_common.h"

/** @brief  The structure that is used to store the information for computation
 * of globalTime */
Rb_PtpConsumerDataType consumerData;

/** @brief Type for storing the configuration information and information that
 * is derived from the configuration. Configuration info mainly comes from the
 * command line.
 */
extern Rb_PtpConfigType ptpConfig;

/** @brief Function to update the follow-up information received .
 * @details
 * This function stores the follow-up information into a global data structure.
 * The information is originally received from the follow-up message.
 * @param[in]  originTimeIn          Precise Origin Time.
 * @param[in]  corrTimeIn            Correction field.
 * @param[in]  fupInfoIn             Pointer to buffer containing fup info.
 * @return None.
 */
void Rb_PtpReadFupInfoFromBuffer(const uint8_t *originTimeIn, const uint8_t *corrTimeIn, const uint8_t *fupInfoIn) {
    if ((NULL != fupInfoIn) && (NULL != originTimeIn)) {
        /* Type cast the information received to TimeStamp type */
        TSync_TimeStampType *correctionField = (TSync_TimeStampType *)corrTimeIn;

        Rb_PtpTimeStampType *originTime = (Rb_PtpTimeStampType *)originTimeIn;

        /* Proceed only if a valid Sync message VLT was updated earlier */
        if (RB_PTP_STATE_SYNC_RCVD == consumerData.syncState) {
            /* Update the Correction Field Value in Consumer structure */
            consumerData.correctionField.ts.secondsHi = correctionField->secondsHi;
            consumerData.correctionField.ts.seconds = correctionField->seconds;
            consumerData.correctionField.ts.nanoseconds = correctionField->nanoseconds;

            /* Set default sign of the time to POSITIVE */
            consumerData.correctionField.sign = RB_PTP_POSITIVE;

            /* Update the Origin Time in Consumer structure */
            consumerData.followUpMsg.preciseOriginTimestamp.ts.secondsHi = originTime->secondsHi;
            consumerData.followUpMsg.preciseOriginTimestamp.ts.seconds = originTime->seconds;
            consumerData.followUpMsg.preciseOriginTimestamp.ts.nanoseconds = originTime->nanoseconds;

            /* Set default sign of the time to POSITIVE */
            consumerData.followUpMsg.preciseOriginTimestamp.sign = RB_PTP_POSITIVE;

            /* Forward the time values to ara-timesync only if SubTLVs were read successfully */
            if (Rb_PtpReadSubTlvFromBuffer(fupInfoIn)) {
                Rb_PtpBusSetGlobalTime();
            } else {
                fprintf(
                    stderr,
                    "[ERROR] rb-aptpd2: Autosar SubTLV Validation failure. Follow-Up message will be dropped. \n");
            }
        } else {
            fprintf(stderr,
                    "[ERROR] rb-aptpd2: The Sync-State is not in SYNC-RECEIVED. FUP message will not be processed \n");
        }
    }
} /* End of function Rb_PtpReadFupInfoFromBuffer */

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
void Rb_PtpReadIngressVlt(Rb_PtpIngressVltType vltIngress) {
    TSync_ReturnType returnValue = E_NOT_OK;
    TSync_VirtualLocalTimeType virtualLocalTime = {RB_PTP_ZERO, RB_PTP_ZERO};

    /* Get the Current Virtual Local Time */
    returnValue = TSync_GetCurrentVirtualLocalTime(ptpConfig.timebaseHandle, &virtualLocalTime);

    if (E_NOT_OK == returnValue) {
        fprintf(
            stderr,
            "[ERROR] rb-aptpd2: In function Rb_PtpReadIngressVlt, failed to get Virtual Local Time from tsync-ptp-lib\n");

        /* Update the Sync-State to Invalid */
        consumerData.syncState = RB_PTP_STATE_INVALID;
    } else {
        /* Get TSync Time Stamp and update in the appropriate field */
        switch (vltIngress) {
            case RB_PTP_INGRESS_T1:
                consumerData.t1Vlt.nanosecondsHi = virtualLocalTime.nanosecondsHi;

                consumerData.t1Vlt.nanosecondsLo = virtualLocalTime.nanosecondsLo;

                /* Update the Sync-State to Sync-Received */
                consumerData.syncState = RB_PTP_STATE_SYNC_RCVD;
                break;

            case RB_PTP_INGRESS_T2:
                consumerData.t2Vlt.nanosecondsHi = virtualLocalTime.nanosecondsHi;

                consumerData.t2Vlt.nanosecondsLo = virtualLocalTime.nanosecondsLo;

                /* Update the Sync-State to Fup received */
                consumerData.syncState = RB_PTP_STATE_FUP_RCVD;
                break;
            default:
                break;
        }
    }
} /* End of function Rb_PtpReadIngressVlt */

/** @brief Computes the globalTime and calls BusSetGlobalTime.
 * @details
 * This functions performs the globalTime computation and makes call to
 * BusSetGlobalTime. The fomula for globalTime computation is:
 *    globalTime = PreciseOriginTime + correctionfield + (T2vlt-T1vlt) + Pdelay;
 *    localTime = T2vlt,
 *    measureData = Pdelay
 * @param None
 * @return None.
 */
void Rb_PtpBusSetGlobalTime(void) {
    TSync_ReturnType returnValue = E_NOT_OK;

    Rb_PtpSignedTimeStampType timeStampDiff = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    Rb_PtpSignedTimeStampType offset = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    Rb_PtpSignedTimeStampType syncTime = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    Rb_PtpSignedTimeStampType addedTime = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    Rb_PtpSignedTimeStampType finalGlobalTime = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    Rb_PtpSignedTimeStampType syncTimeStamp = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    Rb_PtpSignedTimeStampType fupTimeStamp = {{RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO}, RB_PTP_POSITIVE};
    uint64_t syncRxTimeStamp = RB_PTP_ZERO;
    uint64_t fupRxTimeStamp = RB_PTP_ZERO;

    /* Variables that are used to send time to TSync Lib */
    TSync_TimeStampType globalTime = {RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO};
    TSync_UserDataType userdata = {RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO, RB_PTP_ZERO};
    TSync_MeasurementType measureData = {RB_PTP_ZERO};
    TSync_VirtualLocalTimeType localTime = {RB_PTP_ZERO, RB_PTP_ZERO};

    /* Update the T2 Time - Virtual Local Time Type */
    Rb_PtpReadIngressVlt(RB_PTP_INGRESS_T2);

    /* Proceed only if a valid FUP message VLT was successful */
    /* Protection to variable consumerData is not needed as the
    control-flow is synchronous */
    if (RB_PTP_STATE_FUP_RCVD == consumerData.syncState) {
        /* Update the pdelay */
        measureData.pathDelay = ptpConfig.pdelay.ts.nanoseconds;

        /* Update the virtual local time to send to TSync-Lib */
        localTime.nanosecondsLo = consumerData.t2Vlt.nanosecondsLo;
        localTime.nanosecondsHi = consumerData.t2Vlt.nanosecondsHi;

        /* Left shift nanoseconds high position by 32 times and perform OR operation with nanoseconds low value -- for
         * T1 */
        syncRxTimeStamp = (uint64_t)((((uint64_t)consumerData.t1Vlt.nanosecondsHi) << RB_PTP_THIRTYTWO) |
                                     consumerData.t1Vlt.nanosecondsLo);

        /* Left shift nanoseconds high position by 32 times and perform OR operation with nanoseconds low value -- for
         * T2 */
        fupRxTimeStamp = (uint64_t)((((uint64_t)consumerData.t2Vlt.nanosecondsHi) << RB_PTP_THIRTYTWO) |
                                    consumerData.t2Vlt.nanosecondsLo);

        /* Convert and store the current time in Eth_TimeIntDiffType structure */
        Rb_PtpConvertToTimeStamp(syncRxTimeStamp, RB_PTP_ZERO, &timeStampDiff);

        syncTimeStamp.ts = timeStampDiff.ts;

        /* Convert and store the current time in Eth_TimeIntDiffType structure */
        Rb_PtpConvertToTimeStamp(fupRxTimeStamp, RB_PTP_ZERO, &timeStampDiff);

        fupTimeStamp.ts = timeStampDiff.ts;

        /* Obtain time difference between Provider and Consumer by subtracting Ingress Time from PreciseOriginTimeStamp
         * obtained in Followup frame */
        Rb_PtpCalculateTimeDiff(&fupTimeStamp, &syncTimeStamp, &offset);

        /* Add the offset time to Consumer to sync time with Providers's */
        Rb_PtpCalculateTimeSum(&consumerData.followUpMsg.preciseOriginTimestamp, &offset, &syncTime);

        /* Add Path delay to the time obtained*/
        Rb_PtpCalculateTimeSum(&syncTime, &ptpConfig.pdelay, &addedTime);

        /* Add CorrectionField to the time difference */
        Rb_PtpCalculateTimeSum(&addedTime, &consumerData.correctionField, &finalGlobalTime);

        /* Assign the obtained time to a variable of type TSync_TimeStampType */
        globalTime.nanoseconds = finalGlobalTime.ts.nanoseconds;
        globalTime.seconds = finalGlobalTime.ts.seconds;
        globalTime.secondsHi = finalGlobalTime.ts.secondsHi;

        userdata.userDataLength = consumerData.followUpMsg.subTlv.userdata.userDataLength;
        userdata.userByte0 = consumerData.followUpMsg.subTlv.userdata.userByte0;
        userdata.userByte1 = consumerData.followUpMsg.subTlv.userdata.userByte1;
        userdata.userByte2 = consumerData.followUpMsg.subTlv.userdata.userByte2;

#if PTPD_RB_DEBUG
        printf("\n[DEBUG] rb-aptpd2: Sending the Global Time to TSync %u secondsHI, %u seconds and %u nanoseconds",
               globalTime.secondsHi, globalTime.seconds, globalTime.nanoseconds);

        printf("\n[DEBUG] rb-aptpd2: Virtual Local Time to TSync %u nanosecondsLo, %u nanosecondsHi",
               localTime.nanosecondsLo, localTime.nanosecondsHi);

        printf(
            "\n[DEBUG] rb-aptpd2: User Data Length = %u, userdata.userByte0 = %u, userdata.userByte1 = %u, userdata.userByte2 = %u",
            userdata.userDataLength, userdata.userByte0, userdata.userByte1, userdata.userByte2);
#endif

        returnValue =
            TSync_BusSetGlobalTime(ptpConfig.timebaseHandle, &globalTime, &userdata, &measureData, &localTime);

        if (E_NOT_OK == returnValue) {
            fprintf(stderr, "[ERROR] rb-aptpd2: Call to TSync_BusSetGlobalTime failed\n");
        }
    } /* End of conditon Sync-State */
    else {
        fprintf(stderr, "[ERROR] rb-aptpd2: The Sync-State is not in FUP-RECEIVED. No BusSetGlobalTime called \n");
    }
} /* End of function Rb_PtpBusSetGlobalTime */
