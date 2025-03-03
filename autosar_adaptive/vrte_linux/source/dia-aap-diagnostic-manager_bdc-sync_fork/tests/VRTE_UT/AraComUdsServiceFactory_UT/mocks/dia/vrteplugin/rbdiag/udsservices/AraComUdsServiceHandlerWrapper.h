//! @copyright  (c) 2018-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEHANDLERWRAPPER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AraComUdsServiceHandlerWrapper
   : public IUdsServiceHandlerWrapper
{
public:
   AraComUdsServiceHandlerWrapper( ara::core::String process_short_name )
      : processIdentifier( process_short_name )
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

   virtual void cancel(
      ara::core::String )
   {
   }

   ara::core::String processIdentifier;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
