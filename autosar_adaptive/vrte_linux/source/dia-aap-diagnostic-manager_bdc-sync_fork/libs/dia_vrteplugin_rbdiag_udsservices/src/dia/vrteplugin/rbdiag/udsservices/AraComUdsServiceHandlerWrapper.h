//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_proxy.h>
#include <ara/core/string.h>

#include <memory>
#include <mutex>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AraComUdsServiceHandlerWrapper
   : public IUdsServiceHandlerWrapper
{
public:
   AraComUdsServiceHandlerWrapper( ara::core::String process_short_name );

   ~AraComUdsServiceHandlerWrapper() override;

   virtual void process(
      IUdsServiceListener* listener,
      ara::core::String    ara_diag_instance_specifier,
      UdsServiceRequest&   udsServiceRequest ) override;

   //! \brief Cancel the process
   //!
   //! \param[in] ara_diag_instance_specifier - String of instance specifier
   //!
   //! \details Cancel the process of the service and discard the response from the service
   virtual void cancel( ara::core::String ara_diag_instance_specifier ) override;

protected:
   void subscribeService();
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType createMetaInfoFromMessage( std::shared_ptr<ukernel::Message> f_message );

   ara::core::String                                                                                           processIdentifier;
   std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy> serviceHandlerProxy;
   void onProxyFutureReady(
      IUdsServiceListener*                                                                             listener,
      ara::core::Future<void>&                                                                         cancel_future,
      ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyFuture );

   ara::core::Future<void>  m_future_onProxyFutureReady;
   ara::core::Promise<void> m_promise_cancelContinuation;
   std::atomic<uint32_t>    m_requestId { 0U };
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
