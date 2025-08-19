//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IUDSSERVICEHANDLERWRAPPER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IUDSSERVICEHANDLERWRAPPER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <ara/core/string.h>
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceRequest.h>
#include <dia_Message.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class IUdsServiceHandlerWrapper
{
public:
   virtual ~IUdsServiceHandlerWrapper()
   {
   }

   virtual void process(
      IUdsServiceListener* udsServiceListener,
      ara::core::String    ara_diag_instance_specifier,
      UdsServiceRequest&   udsServiceRequest ) = 0;

   //! \brief Cancel the process
   //!
   //! \param[in] ara_diag_instance_specifier - String of instance specifier
   //!
   //! \details Method case if the service should be canceled
   virtual void cancel( ara::core::String ara_diag_instance_specifier ) = 0;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
