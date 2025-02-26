//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "../inc/rb_ptp_subtlv.h"

#include <arpa/inet.h>
#include <string.h>

/** @brief Consolidates the all the provider timing information to compute
 * PreciseOriginTime
 */
extern Rb_PtpProviderDataType providerData;

/** @brief  The structure that is used to store the information for computation
 * of globalTime */
extern Rb_PtpConsumerDataType consumerData;

/** @brief Type for storing the configuration information and information that
 * is derived from the configuration. Configuration info mainly comes from the
 * command line.
 */
extern Rb_PtpConfigType ptpConfig;

extern pthread_mutex_t mutexProvider;

/** @brief Function to generate the DataId for the given sequenceId
 * @details
 * This function generates the DataId for the given sequenceId.
 * First the mod 16 operation is carried out on the sequenceId. Then the remainder
 * is used as index to fetch the FupDataId from the configured list of values.
 * @param[in]  number Sequence Id for the followup message(Provider or Consumer)
 * @return  Calculated DataId
 */
static inline uint8_t Rb_PtpGetDataId(uint16_t sequenceId) {
    /* [PRS_TS_00112] The DataID shall be calculated as: DataID = DataIDList
    [Follow_Up.sequenceId mod 16], where DataIDList is given by configuration
    for the Follow_Up.(RS_TS_20061) */
    return ptpConfig.timebaseConfig.fupDataIdList[sequenceId % 16];
}

/** @brief Function to flip the bytes for 16 bit unsigned values.
 * @details
 * This function flips the 16bit value from host to network byte order.
 * @param[in]  number  16 bit unsigned number in host byte order
 * @return  16 bit unsigned number in network byte order.
 */
static inline uint16_t Rb_PtpFlip16(uint16_t number) {
    return htons(number);
}

/** @brief Updates the SubTlvTimeSecured information into the ptpd buffer.
 * @details
 * This function is used by Provider to write the TimeSecured information to
 * outgoing buffer.
 * @param[out]  timeSecuredOut    Pointer to timeSecured array.
 * @return  Returns number of bytes written.
 */
static uint16_t Rb_PtpWriteSubTLVTimeSecured(uint8_t *timeSecuredOut) {
    unsigned int index = RB_PTP_ZERO;
    uint8_t dataID = RB_PTP_ZERO;
    Rb_PtpSubtlvTimeSecuredType timeSecured;
    uint8_t crcInputStream0[RB_PTP_TIMESECURED_CRC_TIME_0_STREAM_LENGTH];
    uint8_t crcInputStream1[RB_PTP_TIMESECURED_CRC_TIME_1_STREAM_LENGTH];

    memset(crcInputStream0, RB_PTP_ZERO, RB_PTP_TIMESECURED_CRC_TIME_0_STREAM_LENGTH);
    memset(crcInputStream1, RB_PTP_ZERO, RB_PTP_TIMESECURED_CRC_TIME_1_STREAM_LENGTH);

    timeSecured.subtlvType = RB_PTP_FUP_SUBTLV_TYPE_TIMESECURED;
    timeSecured.subtlvLength = RB_PTP_FUP_SUBTLV_LEN_FIELD_TIMESECURED;

    timeSecured.crcTimeFlags = ptpConfig.configGlobals.crcTimeFlags;

    /* Update timeflags in crc stream */
    crcInputStream0[index++] = ptpConfig.configGlobals.crcTimeFlags;

    /* Update the remaining configuration elements in crc stream */
    if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_DOMAIN_NUMBER_MASK)) {
        /*[PRS_TS_00184] If applying the CRC calculation on multibyte message data, the
        byte order shall be in ascending order of the octets, i.e., the octet with the lowest offset
        shall be used first.*/
        crcInputStream0[index++] = (ptpConfig.timebaseId & RB_PTP_LOWER_BYTE_MASK);
        crcInputStream0[index++] = ((ptpConfig.timebaseId & RB_PTP_HIGHER_BYTE_MASK) >> 8);
    }
    if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_SOURCE_PORT_ID_MASK)) {
        memcpy(&crcInputStream0[index], &providerData.followUpMsg.followupHeaderInfo.sourcePortIdentity,
               RB_PTP_FUP_MESSAGE_HEADER_PORT_IDENTITY_LENGTH);
        index += RB_PTP_FUP_MESSAGE_HEADER_PORT_IDENTITY_LENGTH;
    }
    if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_PRECISE_ORIGIN_TIME_MASK)) {
        memcpy(&crcInputStream0[index], &providerData.followUpMsg.preciseOriginTimestamp,
               RB_PTP_FUP_MESSAGE_PRECISE_ORIGIN_TIME_LENGTH);
        index += RB_PTP_FUP_MESSAGE_PRECISE_ORIGIN_TIME_LENGTH;
    }
    /* Finally, update DataID in crc stream */
    dataID = Rb_PtpGetDataId(providerData.followUpMsg.followupHeaderInfo.sequenceId);
    crcInputStream0[index++] = dataID;

    /* Is the stream length always 5 or it depends on the configuration */
    timeSecured.crcTime0 = Crc_CalculateCRC8H2F((uint8_t *)(&crcInputStream0[0]), index, RB_PTP_ZERO, RB_PTP_TRUE);

    /* Reset the index for next stream */
    index = RB_PTP_ZERO;

    /* Update timeflags in crc stream */
    crcInputStream1[index++] = ptpConfig.configGlobals.crcTimeFlags;

    if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_MESSAGE_LENGTH_MASK)) {
        crcInputStream1[index++] = (providerData.followUpMsg.followupHeaderInfo.messageLength & RB_PTP_LOWER_BYTE_MASK);
        crcInputStream1[index++] =
            ((providerData.followUpMsg.followupHeaderInfo.messageLength & RB_PTP_HIGHER_BYTE_MASK) >> 8);
    }
    if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_CORRECTION_FIELD_MASK)) {
        memcpy(&crcInputStream1[index], &providerData.followUpMsg.followupHeaderInfo.correctionField,
               RB_PTP_FUP_MESSAGE_HEADER_CORRECTION_FIELD_LENGTH);
        index += RB_PTP_FUP_MESSAGE_HEADER_CORRECTION_FIELD_LENGTH;
    }
    if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_SEQUENCE_ID_MASK)) {
        crcInputStream1[index++] = (providerData.followUpMsg.followupHeaderInfo.sequenceId & RB_PTP_LOWER_BYTE_MASK);
        crcInputStream1[index++] =
            ((providerData.followUpMsg.followupHeaderInfo.sequenceId & RB_PTP_HIGHER_BYTE_MASK) >> 8);
    }

    /* Finally, update DataID in crc stream */
    crcInputStream1[index++] = dataID;

    timeSecured.crcTime1 =
        Crc_CalculateCRC8H2F((uint8_t *)(&crcInputStream1[0]), (uint8_t)(index), RB_PTP_ZERO, RB_PTP_TRUE);

    memcpy((void *)(timeSecuredOut), (void *)(&timeSecured), sizeof(Rb_PtpSubtlvTimeSecuredType));
    return ((uint16_t)(sizeof(Rb_PtpSubtlvTimeSecuredType)));
}

/** @brief Updates the SubTlv Userdata information into the ptpd buffer.
 * @details
 * This function is used by Provider to write the Userdata information to
 * outgoing buffer.
 * @param[out]  userdataOut    Pointer to userdata array.
 * @return Returns number of bytes written.
 */
static uint16_t Rb_PtpWriteSubTLVUserdata(uint8_t *userdataOut) {
    Rb_PtpSubtlvUserdataType userdata;
    uint8_t crcInputStream[RB_PTP_USERDATA_CRC_STREAM_LENGTH];
    memset(crcInputStream, RB_PTP_ZERO, RB_PTP_USERDATA_CRC_STREAM_LENGTH);

    /* Length of the Subtlv type - User data length */
    userdata.userdataLen = providerData.followUpMsg.subTlv.userdata.userDataLength;

    /* User data byte 0 */
    userdata.userdataByte0 = providerData.followUpMsg.subTlv.userdata.userByte0;

    /* User data byte 1 */
    userdata.userdataByte1 = providerData.followUpMsg.subTlv.userdata.userByte1;

    /* User data byte 2 */
    userdata.userdataByte2 = providerData.followUpMsg.subTlv.userdata.userByte2;

    if (TSYNC_CRC_SUPPORTED == ptpConfig.timebaseConfig.crcSupport) {
        /* SubTLV type */
        userdata.subtlvType = RB_PTP_FUP_SUBTLV_TYPE_USERDATA_WITH_CRC;

        crcInputStream[0] = userdata.userdataLen;
        crcInputStream[1] = userdata.userdataByte0;
        crcInputStream[2] = userdata.userdataByte1;
        crcInputStream[3] = userdata.userdataByte2;

        if (ptpConfig.timebaseConfig.numFupDataIdEntries > RB_PTP_ZERO) {
            crcInputStream[4] = Rb_PtpGetDataId(providerData.followUpMsg.followupHeaderInfo.sequenceId);
        }
        userdata.crcUserdata = Crc_CalculateCRC8H2F((uint8_t *)(&crcInputStream[0]), RB_PTP_USERDATA_CRC_STREAM_LENGTH,
                                                    RB_PTP_ZERO, RB_PTP_TRUE);
    } else {
        /* SubTLV type */
        userdata.subtlvType = RB_PTP_FUP_SUBTLV_TYPE_USERDATA_WITHOUT_CRC;

        /* Reserved field - CRC not supported */
        userdata.crcUserdata = RB_PTP_ZERO;
    }

    /* SubTLV length */
    userdata.subtlvLength = RB_PTP_FUP_SUBTLV_LEN_FIELD_USERDATA;

    memcpy((void *)(userdataOut), (void *)(&userdata), sizeof(Rb_PtpSubtlvUserdataType));
    return ((uint16_t)(sizeof(Rb_PtpSubtlvUserdataType)));
}

/** @brief Updates the Autosar TLV information into the ptpd buffer.
 * @details
 * This function is used by Provider to write the Autosar TLV information to
 * outgoing buffer.
 * @param[out]  autosarTlvBufferOut    Pointer to buffer where Autosar TLV can
 * be updated.
 * @return None.
 */
void Rb_PtpWriteAutosarTlvToBuffer(uint8_t *autosarTlvBufferOut) {
    Rb_PtpAutosarTlvType autosarTlv;
    Rb_PtpAutosarTlvType *autosarTlvPtr = &autosarTlv;
    int ret_code = 0;
    uint16_t tlvLength = 0u;
    uint8_t *subTLVPtr = NULL;

    /* Include SubTLV in outgoing buffer only if message compliance is TSYNC_MC_IEEE8021AS_AUTOSAR */
    if (TSYNC_MC_IEEE8021AS_AUTOSAR == ptpConfig.timebaseConfig.messageCompliance) {
        if (NULL != autosarTlvPtr) {
            ret_code = pthread_mutex_lock(&mutexProvider);

            if (0 == ret_code) {
                /* Get the place */
                subTLVPtr = autosarTlvBufferOut + RB_PTP_FUP_AUTOSAR_TLV_INFO_LENGTH;

                /* Update information for TimeSecured SubTLV only if crcSupport is enabled */
                if ((TSYNC_CRC_SUPPORTED == ptpConfig.timebaseConfig.crcSupport) &&
                    (TSYNC_SUBTLV_SUPPORTED == ptpConfig.timebaseConfig.subTlvConfig.followUpTimeSubTLV)) {
                    tlvLength = Rb_PtpWriteSubTLVTimeSecured(subTLVPtr);
                    subTLVPtr += RB_PTP_FUP_SUBTLV_TIMESECURED_LENGTH;
                }

                /* Update information for Status SubTLV */
                if (TSYNC_SUBTLV_SUPPORTED == ptpConfig.timebaseConfig.subTlvConfig.followUpStatusSubTLV) {
                    /* Write Status subtlv to the buffer - Todo */
                    subTLVPtr += RB_PTP_FUP_SUBTLV_STATUS_LENGTH;
                }

                /* Update information for Userdata SubTLV */
                if (TSYNC_SUBTLV_SUPPORTED == ptpConfig.timebaseConfig.subTlvConfig.followUpUserDataSubTLV) {
                    tlvLength = (uint16_t)(tlvLength + Rb_PtpWriteSubTLVUserdata(subTLVPtr));
                    subTLVPtr += RB_PTP_FUP_SUBTLV_USERDATA_LENGTH;
                }

                /* AutosarTlvType */
                autosarTlvPtr->tlvType = Rb_PtpFlip16((uint16_t)(RB_PTP_FUP_AUTOSAR_TLV_TYPE));

                /* AUTOSAR OrganizationId 0x0080C2 [IEEE802.1AS] */
                autosarTlvPtr->orgId[0] = (RB_PTP_FUP_AUTOSAR_TLV_ORGAID >> 16) & 0xFF;
                autosarTlvPtr->orgId[1] = (RB_PTP_FUP_AUTOSAR_TLV_ORGAID >> 8) & 0xFF;
                autosarTlvPtr->orgId[2] = RB_PTP_FUP_AUTOSAR_TLV_ORGAID & 0xFF;

                /* AUTOSAR organizationSub-Type */
                autosarTlvPtr->orgSubType[0] = (RB_PTP_FUP_AUTOSAR_TLV_ORGSUBTYPE >> 16) & 0xFF;
                autosarTlvPtr->orgSubType[1] = (RB_PTP_FUP_AUTOSAR_TLV_ORGSUBTYPE >> 8) & 0xFF;
                autosarTlvPtr->orgSubType[2] = RB_PTP_FUP_AUTOSAR_TLV_ORGSUBTYPE & 0xFF;

                /* AUTOSAR length field = 6 + totalSubtlvLength */
                tlvLength = (uint16_t)(tlvLength + (uint16_t)(RB_PTP_FUP_AUTOSAR_TLV_ORGAID_LENGTH) +
                                       (uint16_t)(RB_PTP_FUP_AUTOSAR_TLV_ORGSUBTYPE_LENGTH));

                autosarTlvPtr->tlvLength = Rb_PtpFlip16(tlvLength);

                memcpy((void *)autosarTlvBufferOut, (void *)autosarTlvPtr, (size_t)RB_PTP_FUP_AUTOSAR_TLV_INFO_LENGTH);

                ret_code = pthread_mutex_unlock(&mutexProvider);

                if (0 != ret_code) {
                    fprintf(
                        stderr,
                        "[ERROR] rb-aptpd2: pthread_mutex_unlock(mutexProvider) failed in rb_ptp_writeSubTlv. Error code : %s\n",
                        strerror(ret_code));
                }
            } else {
                fprintf(
                    stderr,
                    "[ERROR] rb-aptpd2: pthread_mutex_lock(mutexProvider) in rb_ptp_writeSubTlv failed. Error code: %s\n",
                    strerror(ret_code));
            }
        }
    }
}

/** @brief Read the SubTlv TimeSecured information from the ptpd buffer.
 * @details
 * This function is used by Consumer to read the TimeSecured information from
 * incoming buffer.
 * @param[out]  timeSecuredIn   Pointer to timeSecured array.
 * @return int  Number of bytes read, -1 otherwise.
 */
static int Rb_PtpReadSubTLVTimeSecured(const uint8_t *timeSecuredIn) {
    Rb_PtpSubtlvTimeSecuredType timeSecured;
    unsigned int index = RB_PTP_ZERO;
    uint8_t dataID = RB_PTP_ZERO;
    uint8_t crcComputedTime0 = RB_PTP_ZERO;
    uint8_t crcComputedTime1 = RB_PTP_ZERO;
    uint8_t crcInputStream0[RB_PTP_TIMESECURED_CRC_TIME_0_STREAM_LENGTH];
    uint8_t crcInputStream1[RB_PTP_TIMESECURED_CRC_TIME_1_STREAM_LENGTH];
    uint8_t processPacket;

    memcpy((void *)(&timeSecured), (void *)(timeSecuredIn), sizeof(Rb_PtpSubtlvTimeSecuredType));
    memset(crcInputStream0, RB_PTP_ZERO, RB_PTP_TIMESECURED_CRC_TIME_0_STREAM_LENGTH);
    memset(crcInputStream1, RB_PTP_ZERO, RB_PTP_TIMESECURED_CRC_TIME_1_STREAM_LENGTH);

    if (TSYNC_SUBTLV_SUPPORTED == ptpConfig.timebaseConfig.subTlvConfig.followUpTimeSubTLV) {
        if (TSYNC_CRC_NOT_VALIDATED != ptpConfig.timebaseConfig.crcValidation) {
            if (RB_PTP_FUP_SUBTLV_TYPE_TIMESECURED == timeSecured.subtlvType) {
                /* Update timeflags in crc stream */
                crcInputStream0[index++] = timeSecured.crcTimeFlags;

                /* Update the remaining configuration elements in crc stream */
                if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_DOMAIN_NUMBER_MASK)) {
                    /*[PRS_TS_00184] If applying the CRC calculation on multibyte message data, the
                    byte order shall be in ascending order of the octets, i.e., the octet with the lowest offset
                    shall be used first.*/
                    crcInputStream0[index++] = (ptpConfig.timebaseId & RB_PTP_LOWER_BYTE_MASK);
                    crcInputStream0[index++] = ((ptpConfig.timebaseId & RB_PTP_HIGHER_BYTE_MASK) >> 8);
                }
                if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_SOURCE_PORT_ID_MASK)) {
                    memcpy(&crcInputStream0[index], &consumerData.followUpMsg.followupHeaderInfo.sourcePortIdentity,
                           RB_PTP_FUP_MESSAGE_HEADER_PORT_IDENTITY_LENGTH);
                    index += RB_PTP_FUP_MESSAGE_HEADER_PORT_IDENTITY_LENGTH;
                }
                if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_PRECISE_ORIGIN_TIME_MASK)) {
                    memcpy(&crcInputStream0[index], &consumerData.followUpMsg.preciseOriginTimestamp,
                           RB_PTP_FUP_MESSAGE_PRECISE_ORIGIN_TIME_LENGTH);
                    index += RB_PTP_FUP_MESSAGE_PRECISE_ORIGIN_TIME_LENGTH;
                }
                /* Finally, update DataID in crc stream */
                dataID = Rb_PtpGetDataId(consumerData.followUpMsg.followupHeaderInfo.sequenceId);
                crcInputStream0[index++] = dataID;

                /* Compute crc_time_0 now */
                /* Is the stream length always 5 or it depends on the configuration - currentlly it is taken based on
                 * configuration */
                crcComputedTime0 =
                    Crc_CalculateCRC8H2F((uint8_t *)(&crcInputStream0[0]), index, RB_PTP_ZERO, RB_PTP_TRUE);

                /* Reset the index for next stream */
                index = RB_PTP_ZERO;

                /* Update timeflags in crc stream */
                crcInputStream1[index++] = timeSecured.crcTimeFlags;

                if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_MESSAGE_LENGTH_MASK)) {
                    crcInputStream1[index++] =
                        (consumerData.followUpMsg.followupHeaderInfo.messageLength & RB_PTP_LOWER_BYTE_MASK);
                    crcInputStream1[index++] =
                        ((consumerData.followUpMsg.followupHeaderInfo.messageLength & RB_PTP_HIGHER_BYTE_MASK) >> 8);
                }
                if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_CORRECTION_FIELD_MASK)) {
                    memcpy(&crcInputStream1[index], &consumerData.followUpMsg.followupHeaderInfo.correctionField,
                           RB_PTP_FUP_MESSAGE_HEADER_CORRECTION_FIELD_LENGTH);
                    index += RB_PTP_FUP_MESSAGE_HEADER_CORRECTION_FIELD_LENGTH;
                }
                if (RB_PTP_CHECK_BIT(ptpConfig.configGlobals.crcTimeFlags, RB_PTP_CRC_TIMEFLAG_SEQUENCE_ID_MASK)) {
                    crcInputStream1[index++] =
                        (consumerData.followUpMsg.followupHeaderInfo.sequenceId & RB_PTP_LOWER_BYTE_MASK);
                    crcInputStream1[index++] =
                        ((consumerData.followUpMsg.followupHeaderInfo.sequenceId & RB_PTP_HIGHER_BYTE_MASK) >> 8);
                }

                /* Finally, update DataID in crc stream */
                crcInputStream1[index++] = dataID;

                /* Compute crc_time_1 now */
                /* Is the stream length always 5 or it depends on the configuration - currentlly it is taken based on
                 * configuration */
                crcComputedTime1 =
                    Crc_CalculateCRC8H2F((uint8_t *)(&crcInputStream1[0]), index, RB_PTP_ZERO, RB_PTP_TRUE);

                if ((crcComputedTime0 == timeSecured.crcTime0) && (crcComputedTime1 == timeSecured.crcTime1)) {
                    processPacket = RB_PTP_TRUE;
                } else {
                    processPacket = RB_PTP_FALSE;
                    printf(
                        "\n[INFO] rb_aptpd2 : SubTLV TimeSecured has CRC inconsistencies [Incorrect CRC_Time_0 or CRC_Time_1].\n");
                }

            } else {
                processPacket = RB_PTP_FALSE;
                printf(
                    "[WARNING] rb_aptpd2 : SubTLV TimeSecured has incorrect TLVType(%X). SubTLV TimeSecured dropped. \n", timeSecured.subtlvType);
            }
        } else {
            processPacket = RB_PTP_FALSE;
            printf(
                "[WARNING] rb_aptpd2 : SubTLV TimeSecured is configured but the configuration parameter 'crcValidation' is not enabled. Please enable crcValidation inorder to receive TimeSecured SubTLV. \n");
        }

        /* Process packet only if preconditions are met */
        if (RB_PTP_TRUE == processPacket) {
            return sizeof(Rb_PtpSubtlvTimeSecuredType);
        } else {
            return -1;
        }
    } else {
        /* Skip(Seeking) the bytes if the timesecured is present in the packet */
        if (RB_PTP_FUP_SUBTLV_TYPE_TIMESECURED == timeSecured.subtlvType) {
            return sizeof(Rb_PtpSubtlvTimeSecuredType);
        }
        else {
            return 0;
        }
    }
}

/** @brief Read the SubTLV userdata information from the ptpd buffer.
 * @details
 * This function is used by Consumer to read the userdata information from
 * incoming buffer.
 * @param[out]  userdataIn   Pointer to userdata array.
 * @return int  Number of bytes read, -1 otherwise.
 */
static int Rb_PtpReadSubTLVUserdata(const uint8_t *userdataIn) {
    Rb_PtpSubtlvUserdataType userdata;
    uint8_t crcInputStream[RB_PTP_USERDATA_CRC_STREAM_LENGTH];
    uint8_t crcComputed = 0u;
    uint8_t processPacket;

    memcpy((void *)(&userdata), (void *)(userdataIn), sizeof(Rb_PtpSubtlvUserdataType));
    memset(crcInputStream, RB_PTP_ZERO, RB_PTP_USERDATA_CRC_STREAM_LENGTH);

    if (TSYNC_SUBTLV_SUPPORTED == ptpConfig.timebaseConfig.subTlvConfig.followUpUserDataSubTLV) {
        if (RB_PTP_FUP_SUBTLV_TYPE_USERDATA_WITH_CRC == userdata.subtlvType) {
            /* TSYNC_CRC_NOT_VALIDATED - CRC enabled follow-up messages must to be discarded */
            if (TSYNC_CRC_NOT_VALIDATED == ptpConfig.timebaseConfig.crcValidation) {
                processPacket = RB_PTP_FALSE;
            }
            /* TSYNC_CRC_IGNORED - Dont care for the CRC Validation, just process the SubTLV */
            else if (TSYNC_CRC_IGNORED == ptpConfig.timebaseConfig.crcValidation) {
                processPacket = RB_PTP_TRUE;
            }
            /* TSYNC_CRC_OPTIONAL  - Go for CRC Validation as the packet received is CRC enabled
               TSYNC_CRC_VALIDATED - CRC Validation is mandatory */
            else if ((TSYNC_CRC_OPTIONAL == ptpConfig.timebaseConfig.crcValidation) ||
                     (TSYNC_CRC_VALIDATED == ptpConfig.timebaseConfig.crcValidation)) {
                crcInputStream[0] = userdata.userdataLen;
                crcInputStream[1] = userdata.userdataByte0;
                crcInputStream[2] = userdata.userdataByte1;
                crcInputStream[3] = userdata.userdataByte2;
                if (ptpConfig.timebaseConfig.numFupDataIdEntries > RB_PTP_ZERO) {
                    crcInputStream[4] = Rb_PtpGetDataId(consumerData.followUpMsg.followupHeaderInfo.sequenceId);
                }

                crcComputed = Crc_CalculateCRC8H2F((uint8_t *)(&crcInputStream[0]), RB_PTP_USERDATA_CRC_STREAM_LENGTH,
                                                   RB_PTP_ZERO, RB_PTP_TRUE);

                if (crcComputed == userdata.crcUserdata) {
                    processPacket = RB_PTP_TRUE;
                } else {
                    processPacket = RB_PTP_FALSE;
                    printf("\n[INFO] rb_aptpd2 : SubTLV Userdata has CRC inconsistencies [Incorrect CRC].\n");
                }
            } else {
                processPacket = RB_PTP_FALSE;
                printf("[INFO] rb_aptpd2 : Unknown crcValidation [%d] configured for the domain-id [%d]\n",
                       ptpConfig.timebaseConfig.crcValidation, ptpConfig.timebaseId);
            }
        } else if (RB_PTP_FUP_SUBTLV_TYPE_USERDATA_WITHOUT_CRC == userdata.subtlvType) {
            if (TSYNC_CRC_VALIDATED == ptpConfig.timebaseConfig.crcValidation) {
                processPacket = RB_PTP_FALSE;
            } else {
                processPacket = RB_PTP_TRUE;
            }
        } else {
            processPacket = RB_PTP_FALSE;
            printf("[WARNING] rb_aptpd2 : SubTLV Userdata has incorrect TLVType(%X). SubTLV Userdata dropped. \n",
                   userdata.subtlvType);
        }

        if (RB_PTP_TRUE == processPacket) {
            consumerData.followUpMsg.subTlv.userdata.userDataLength = userdata.userdataLen;
            consumerData.followUpMsg.subTlv.userdata.userByte0 = userdata.userdataByte0;
            consumerData.followUpMsg.subTlv.userdata.userByte1 = userdata.userdataByte1;
            consumerData.followUpMsg.subTlv.userdata.userByte2 = userdata.userdataByte2;

            return sizeof(Rb_PtpSubtlvUserdataType);
        } else {
            return -1;
        }
    } else {
        /* Skip(Seeking) the bytes if the userdata is present in the packet */
        if ((RB_PTP_FUP_SUBTLV_TYPE_USERDATA_WITH_CRC == userdata.subtlvType) ||
            (RB_PTP_FUP_SUBTLV_TYPE_USERDATA_WITHOUT_CRC == userdata.subtlvType)) {
            return sizeof(Rb_PtpSubtlvUserdataType);
        }
        else {
            return 0;
        }
    }
}

/** @brief Read the SubTLV status information from the ptpd buffer.
 * @details
 * This function is used by Consumer to read the status information from
 * incoming buffer.
 * @param[out]  statusSubTlvIn   Pointer to status array.
 * @return int  Number of bytes read, -1 otherwise.
 */
static int Rb_PtpReadSubTLVStatus(const uint8_t *statusSubTlvIn) {

    Rb_PtpSubtlvStatusType statusSubTlv;

    memset((void *)(&statusSubTlv), RB_PTP_ZERO, sizeof(Rb_PtpSubtlvStatusType));
    memcpy((void *)(&statusSubTlv), (void *)(statusSubTlvIn), sizeof(Rb_PtpSubtlvStatusType));

    /* Gateway scenario is not yet supported by Adaptive Autosar.
    Since Status SubTLV covers gateway scenario, we ignore any StatusTLV that is received */
    if ((RB_PTP_FUP_SUBTLV_TYPE_STATUS_WITH_CRC == statusSubTlv.subtlvType) || (RB_PTP_FUP_SUBTLV_TYPE_STATUS_WITHOUT_CRC == statusSubTlv.subtlvType )) {
        printf("[INFO] rb_aptpd2 : Received a unsupported SubTLV - Status.Ignoring the contents of the SubTlv and processing the followup message.\n");
        return sizeof(Rb_PtpSubtlvStatusType);
    }

    return 0;
}

/** @brief Reads the Autosar TLV information from the ptpd buffer.
 * @details
 * This function is used by Consumer to read/extract the TLV from the
 * incoming buffer.
 * @param[in]  autosarTlvBufferIn   Pointer to buffer where Autosar Tlv information
 * can be read from.
 * @return TRUE if Autosar SubTLVs were read successfully, FALSE otherwise
 */
Rb_PtpBooleanType Rb_PtpReadSubTlvFromBuffer(const uint8_t *autosarTlvBufferIn) {
    Rb_PtpAutosarTlvType *autosarTlvPtr = NULL;
    const uint8_t *subTLVPtr = NULL;
    int subTlvLength = 0;
    uint16_t expectedLenField = (uint16_t)(ptpConfig.configGlobals.configSubTlvLength + (uint16_t)(RB_PTP_FUP_AUTOSAR_TLV_ORGAID_LENGTH) +
                                           (uint16_t)(RB_PTP_FUP_AUTOSAR_TLV_ORGSUBTYPE_LENGTH));

    /* Read SubTLV from incoming buffer only if message compliance is TSYNC_MC_IEEE8021AS_AUTOSAR */
    if (TSYNC_MC_IEEE8021AS_AUTOSAR == ptpConfig.timebaseConfig.messageCompliance) {
        if (NULL != autosarTlvBufferIn) {
            autosarTlvPtr = (Rb_PtpAutosarTlvType *)(autosarTlvBufferIn);

            /* Check if any SubTLVs are configured */
            if (RB_PTP_ZERO < ptpConfig.configGlobals.configSubTlvLength) {
                /* We are expecting ATLEAST our configured SubTLVs to be available in the followup packet */
                if (expectedLenField <= Rb_PtpFlip16(autosarTlvPtr->tlvLength)) {
                    subTLVPtr = autosarTlvBufferIn + RB_PTP_FUP_AUTOSAR_TLV_INFO_LENGTH;
                    /* Update information for TimeSecured SubTLV */
                    subTlvLength = Rb_PtpReadSubTLVTimeSecured(subTLVPtr);

                    if (0 <= subTlvLength) {
                        subTLVPtr += subTlvLength;
                    } else {
                        /* Entire Follow-up message must be dropped when CRC validation(within SubTLVs) was not
                         * successful */
                        return RB_PTP_FALSE;
                    }

                    /* We dont support status SubTLV, this only serves as default handling */
                    subTlvLength += Rb_PtpReadSubTLVStatus(subTLVPtr);

                    /* Update information for Userdata SubTLV */
                    subTlvLength = Rb_PtpReadSubTLVUserdata(subTLVPtr);
                    if (0 <= subTlvLength) {
                        subTLVPtr += subTlvLength;
                    } else {
                        /* Entire Follow-up message must be dropped when CRC validation(within SubTLVs) was not
                         * successful */
                        return RB_PTP_FALSE;
                    }
                } else {
                    printf(
                        "[WARNING] rb-aptpd2: Dropped the autosar TLV as the SubTLVs received do not match the configured SubTLVs.\n");
                        return RB_PTP_FALSE;
                }
            } else {
                /* The consumer has no SubTLV configured. Proceed further to process only origin time */
                return RB_PTP_TRUE;
            }
        }
    }
    /* Control reaches here only when the subtlv parsing is successful. Hence packet does not get dropped */
    return RB_PTP_TRUE;
}
