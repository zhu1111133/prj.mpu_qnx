/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl
 *
 * \copyright  (c) 2012-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CLEAR_DIAGNOSTIC_INFORMATION_H_INCLUDED
#define DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CLEAR_DIAGNOSTIC_INFORMATION_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia_IDemListener.h>
#include <vector>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericClearDiagnosticInformation
   : public engine::ServiceHandlerUDS,
     public IDemListenerImpl
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericClearDiagnosticInformation );

public:
   //! class constructor
   ServiceHandlerGenericClearDiagnosticInformation();

   //! class destructor
   ~ServiceHandlerGenericClearDiagnosticInformation() override;

   /**
    * \brief      handle the received request
    *
    * Function recieves the message via the oDiagMsgBuffer and send it to the SA.
    * A generic fault memory message function sends the message to the correct
    * subfunction.
    *
    * \param[in]  void*     -
    * \param[in]  void*     -
    */
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;

   //! positive response on clearing the fault memory
   void vOnClearResult() override;

   //! negative response on clearing the fault memory
   void vOnClearError( tDiaResult errCode ) override;

   void vOnTimeout() override;

   //! This function sends a positive response with its data in f_resultBuffer via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendPositiveResponseViaUDSWorker( std::vector<uint8_t> f_resultBuffer );

   //! This function sends the negative response f_negativeResponseCode via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendNegativeResponseViaUDSWorker( uint8_t f_negativeResponseCode );

   //! This function sends the negative response f_negativeResponseCode via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendErrorCodeAsNRCViaUDSWorker( uint32_t f_negativeResponseCode );

protected:
   uint32_t m_u32GroupOfDtc { 0U };
};

} // namespace dem_srvhdl

} // namespace dia
#endif // DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CLEAR_DIAGNOSTIC_INFORMATION_H_INCLUDED
