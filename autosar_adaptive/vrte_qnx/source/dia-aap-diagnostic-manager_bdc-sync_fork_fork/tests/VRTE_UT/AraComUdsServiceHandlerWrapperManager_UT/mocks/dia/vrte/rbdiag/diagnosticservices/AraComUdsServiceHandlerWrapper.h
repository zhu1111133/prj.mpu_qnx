//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class AraComUdsServiceHandlerWrapper
   : public IUdsServiceHandlerWrapper
{
public:
   AraComUdsServiceHandlerWrapper( ara::core::String process_short_name )
      : m_processIdentifier( process_short_name )
   {
   }

   virtual ~AraComUdsServiceHandlerWrapper()
   {
   }

   virtual void process(
      IUdsServiceListener*,
      ara::core::String,
      UdsServiceRequest& )
   {
   }

   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process( ara::core::String, UdsServiceRequest& )
   {
      return{};
   }

   virtual void cancel(
      ara::core::String )
   {
   }

   ara::core::String m_processIdentifier;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPERMANAGER_UT_MOCKS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_INCLUDED
