//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// COPYRIGHT (c) ETAS GmbH 2023, all rights reserved
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICEHANDLER_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICEHANDLER_H_

#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia_ServiceHandlerUDSWithSPR.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AuthenticationService
   : public IActivatable
{
public:
   AuthenticationService( uint8_t, std::shared_ptr<IUdsServiceHandlerWrapper>, ara::core::String )
   {
   }

   //! Destructor
   ~AuthenticationService() override = default;


   //!@{ implementation of IActivatable methods
   //! Called by the core to activate the service
   //!
   //! \retval DIA_SUCCESS if service activated successfully
   dia::tDiaResult activate() override
   {
      return DIA_SUCCESS;
   }

   //! Called by the core to deactivate the service
   //!
   //! \retval DIA_SUCCESS if service activated successfully
   //!@}
   dia::tDiaResult deactivate() override
   {
      return DIA_SUCCESS;
   }
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

# endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICEHANDLER_H_
