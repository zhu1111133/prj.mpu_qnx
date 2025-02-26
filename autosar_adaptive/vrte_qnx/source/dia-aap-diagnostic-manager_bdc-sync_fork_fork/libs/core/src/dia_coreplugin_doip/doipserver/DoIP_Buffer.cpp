/*!
 * \file
 *
 * \brief      Helper classes for managing uint8_t arrays for
 *             buffering DoIP messages.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "DoIP_Buffer.h"
#include "DoIP_Connection.h"

namespace dia {

namespace doip {

void TransmitBuffer::prepareTxMessage( uint8_t const f_payloadData[], size_t const f_payloadLength, uint16_t const f_targetAddress, uint16_t const f_testerAddress )
{
   DIA_TR_SCOPE();
   // DoIP Header
   // PayloadLength (SduLength + SA + TA
   DoIP_Connection::setDoipHeader( static_cast<uint16_t>( DOIP_PAYLOAD_TYPE_DIAG_MSG ), static_cast<uint32_t>( f_payloadLength + DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN ), *this );

   // LogicalAddressDoIP
   setU16( DOIP_MSG_POS_CONTENT, f_targetAddress ); // SA: DoIP node address

   // LogicalAddressTester
   setU16( DOIP_MSG_POS_CONTENT + 2U, f_testerAddress ); // TA: tester address is TA for sending

   // copy the payload behind the header
   uint32_t const startIndex { DOIP_MSG_POS_CONTENT + DOIP_PAYLOAD_LENGTH_DIAG_MSG_MIN };

   DIA_TR_INF( "CopyIntoBuffer %u bytes at startIndex: %u", f_payloadLength, startIndex );
   copyIntoBuffer( f_payloadData, static_cast<uint32_t>( f_payloadLength ), startIndex );
}

} // namespace doip

} // namespace dia
