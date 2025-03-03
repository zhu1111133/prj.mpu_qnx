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
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED

#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_IDemListener.h>
#include <vector>

namespace dia {

namespace dem_srvhdl {

class ServiceHandlerGenericControlFaultMemory
   : public engine::ServiceHandlerUDSWithSPR,
     public IDemListenerImpl
{
   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( ServiceHandlerGenericControlFaultMemory );
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericControlFaultMemory );

public:
   //! class constructor
//    ServiceHandlerGenericControlFaultMemory ( const uint8_t  did );
   ServiceHandlerGenericControlFaultMemory( const char* name, uint8_t sid, uint8_t subFunc );

   //! class destructor
   ~ServiceHandlerGenericControlFaultMemory() override;

   /**
    * \brief   handle the received request
    *
    *          Function receives the message via the oDiagMsgBuffer and send it to the SA.
    *          A generic fault memory message function sends the message to the correct
    *          subfunction.
    */
   void vProcessRequest( const std::vector<tArgsType>& vecArgs ) override;
   void vOnControlDTCSettingResult( uint8_t DTCStettingType ) override;

   void vOnTimeout() override;

   //! This function sends a positive response with its data in f_resultBuffer via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendPositiveResponseViaUDSWorker( std::vector<uint8_t> f_resultBuffer );

   //! This function sends the negative response f_negativeResponseCode via the UDS worker thread
   //! to ensure a synchronization of the responses
   void vSendErrorCodeAsNRCViaUDSWorker( uint32_t f_negativeResponseCode );
};

} // namespace dem_srvhdl

} // namespace dia
#endif // DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED
