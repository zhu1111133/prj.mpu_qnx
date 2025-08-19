//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_proxy.h>
#include <ara/core/string.h>

#include <memory>
#include <mutex>
#include <queue>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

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

   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process(
      ara::core::String  ara_diag_instance_specifier,
      UdsServiceRequest& udsServiceRequest ) override;

   //! \brief Cancel the process
   //!
   //! \param[in] ara_diag_instance_specifier - String of instance specifier
   //!
   //! \details Cancel the process of the service and discard the response from the service
   virtual void cancel( ara::core::String ara_diag_instance_specifier ) override;

protected:
   void subscribeService();
   void processNextRequest();

   ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> onProxyFutureReady(
      ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyFuture );

   ara::core::String                                                                                           m_processIdentifier {};
   std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy> m_serviceHandlerProxy {};
   ara::core::Future<void>                                                                                     m_future_onProxyFutureReady {};
   ara::core::Promise<void>                                                                                    m_promise_cancelContinuation {};
   std::mutex                                                                                                  m_processingMutex {};
   std::atomic<uint32_t>                                                                                       m_requestId { 0U };
   struct ProcessingRequest final
   {
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType        m_instanceSpecifier;
      uint32_t                                                                              m_requestId;
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType m_requestType;
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType        m_requestData;
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType          m_metaInfo;
      ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>            m_responsePromise;
   };
   std::queue<ProcessingRequest> m_processingQueue {};
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_INCLUDED
