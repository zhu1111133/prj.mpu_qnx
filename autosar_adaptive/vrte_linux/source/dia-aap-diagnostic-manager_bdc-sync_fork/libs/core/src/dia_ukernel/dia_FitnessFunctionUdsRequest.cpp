/*!
 * \file
 *
 * \brief      FitnessFunctionUdsRequest
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_FitnessFunctionUdsRequest.h>

namespace dia {

namespace ukernel {

void FitnessFunctionUdsRequest::logCsv( std::stringstream& f_sStream ) const
{
   DIA_TR_SCOPE();
   auto meteringPointUids = sort( m_meteringPointUIDs );

   // UDS Request
   logMeteringPointUidsVector_csv
   (
      f_sStream,
      meteringPointUids,
      METERPT_GRP_UDSREQUEST,
         {
            { METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST, METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE }
         }
   );
}

} // namespace ukernel

} // namespace dia
