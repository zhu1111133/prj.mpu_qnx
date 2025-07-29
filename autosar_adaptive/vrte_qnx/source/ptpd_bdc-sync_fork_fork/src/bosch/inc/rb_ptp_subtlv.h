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

#ifndef RB_PTP_SUBTLV_H
#define RB_PTP_SUBTLV_H

#include <string.h>
#include <vrte_crc_lib/Crc.h>

#include "inc/rb_ptp_common.h"

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Updates the Autosar TLV information into the ptpd buffer.
 * @details
 * This function is used by Provider to write the Autosar TLV information to
 * outgoing buffer.
 * @param[out]  autosarTlvBufferOut    Pointer to buffer where Autosar TLV can
 * be updated.
 * @return None.
 */
void Rb_PtpWriteAutosarTlvToBuffer(uint8_t *autosarTlvBufferOut);

/** @brief Reads the Autosar TLV information from the ptpd buffer.
 * @details
 * This function is used by Consumer to read/extract the TLV from the
 * incoming buffer.
 * @param[in]  autosarTlvBufferIn   Pointer to buffer where Autosar Tlv information
 * can be read from.
 * @return TRUE if Autosar SubTLVs were read successfully, FALSE otherwise
 */
Rb_PtpBooleanType Rb_PtpReadSubTlvFromBuffer(const uint8_t *autosarTlvBufferIn);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /* RB_PTP_SUBTLV_H */