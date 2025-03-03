//! @copyright 2022-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICE_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICE_H_INCLUDED

#include <dia_IActivatable.h>
#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AuthenticationService
   : public dia::ukernel::IActivatable
{
public:
   AuthenticationService( uint8_t, std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>, ara::core::String, uint16_t )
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

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICE_H_INCLUDED
