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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia_IDemListener.h>
#include <dia_ISessionListener.h>
#include <dia_SessionInfo.h>
#include <dia_defsUds.h>
#include <dia_GetterDefaultSession.h>

// C++ standard library headers
#include <vector>

namespace dia {

namespace dem_srvhdl {

constexpr uint8_t DATA_START { ( (uint8_t) ( engine::defsUds::DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U ) ) }; //!< The index where data starts in the DiagMsgBufferUds
constexpr uint8_t DTC_CONTROL_ON { 0x01U };                                                               //!< Set Control On
constexpr uint8_t DTC_CONTROL_OFF { 0x02U };                                                              //!< Set Control Off

class ServiceHandlerGenericControlFaultMemory
   : public engine::ServiceHandlerUDSWithSPR,
     public IDemListenerImpl,
     public engine::ISessionListener,
     public engine::GetterDefaultSession
{
   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( ServiceHandlerGenericControlFaultMemory );
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( ServiceHandlerGenericControlFaultMemory );

public:
   //! class constructor
   ServiceHandlerGenericControlFaultMemory( const char* f_name, uint8_t f_sid, uint8_t f_subFunc );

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

   //! method called when the session is changed
   void vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId ) override;

protected:
   std::shared_ptr<engine::SessionInfo> m_sessionInfo_sp { nullptr };

   uint8_t m_controlDtcVal { 0U };
};

} // namespace dem_srvhdl

} // namespace dia
#endif // DIA_COREPLUGIN_DEM_SRVHDL_DIA_SERVICE_HANDLER_GENERIC_CONTROL_FAULT_MEMORY_H_INCLUDED
