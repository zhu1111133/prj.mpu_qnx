//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/ecuresethandler_proxy.h>
#include <dia_EcuReset.h>
#include <dia_EcuResetManager.h>
#include <dia_EcuResetStrategyImmediate.h>
#include <dia_IActivatable.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class EcuResetRequest
   : public dia::ecureset::EcuResetStrategyImmediate,
     public dia::ukernel::IActivatable
{
public:
   //! Constructor for EcuResetRequestSafe
   //! \param[in] f_resetName: Reset Name
   //! \param[in] f_resetType: Reset Type
   //!
   EcuResetRequest( const std::string& f_resetName, dia::ecureset::ResetType f_resetType );

   //! Destructor
   ~EcuResetRequest() override;

   //! Method to accept an ECU Reset pre-process FSM event
   void vFsmPreProcessReset( void* ) override;

   //! Method to accept an ECU Reset process FSM event
   void vFsmProcessReset( void* ) override;

   //! Method to cancel processing
   void vFsmCancelProcessing( void* ) override;

   //! Method to activate the service
   dia::tDiaResult activate() override;

   //! Method to deactivate the service
   dia::tDiaResult deactivate() override;

private:

   tDiaResult getErrorCode( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> f_proxyFuture );
   void onProxyFuturePreProcessReset( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> f_proxyFuture );
   void onProxyFutureProcessReset( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> f_proxyFuture );
   std::uint32_t getRequestId();

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::EcuResetHandlerProxy m_processProxy;
   std::atomic<uint32_t>                                                                       m_requestId { 0U };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_INCLUDED
