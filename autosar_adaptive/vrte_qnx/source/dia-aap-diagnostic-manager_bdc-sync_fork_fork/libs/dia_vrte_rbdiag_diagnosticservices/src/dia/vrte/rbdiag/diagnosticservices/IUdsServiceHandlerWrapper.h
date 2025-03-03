//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IUDSSERVICEHANDLERWRAPPER_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IUDSSERVICEHANDLERWRAPPER_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia/vrte/rbdiag/diagnosticservices/UdsServiceRequest.h>
#include <dia_Message.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class IUdsServiceHandlerWrapper
{
public:
   virtual ~IUdsServiceHandlerWrapper() = default;

   virtual void process(
      IUdsServiceListener* udsServiceListener,
      ara::core::String    ara_diag_instance_specifier,
      UdsServiceRequest&   udsServiceRequest ) = 0;

   virtual ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> process(
      ara::core::String  ara_diag_instance_specifier,
      UdsServiceRequest& udsServiceRequest ) = 0;

   //! \brief Cancel the process
   //!
   //! \param[in] ara_diag_instance_specifier - String of instance specifier
   //!
   //! \details Method case if the service should be canceled
   virtual void cancel( ara::core::String ara_diag_instance_specifier ) = 0;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_IUDSSERVICEHANDLERWRAPPER_H_INCLUDED
