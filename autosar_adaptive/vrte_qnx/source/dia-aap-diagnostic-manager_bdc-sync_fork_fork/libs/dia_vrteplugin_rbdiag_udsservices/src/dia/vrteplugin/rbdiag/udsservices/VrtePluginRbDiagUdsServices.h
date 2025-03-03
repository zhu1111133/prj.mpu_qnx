//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_VRTEPLUGINRBDIAGUDSSERVICES_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_VRTEPLUGINRBDIAGUDSSERVICES_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/ServiceCreator.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationManager.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationValidator.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationStateHandler.h>
#include <dia/vrteplugin/rbdiag/udsservices/ConversationAdapter.h>
#include <dia_Plugin.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief VRTE plugin that forwards UDS requests to applications using the ara::diag library
class VrtePluginRbDiagUdsServices
   : public ukernel::Plugin
{
public:
   VrtePluginRbDiagUdsServices();

   ~VrtePluginRbDiagUdsServices() override = default;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override;
   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override;

private:
   dia::vrte::rbdiag::diagnosticservices::ServiceCreator serviceCreator {};

   std::unique_ptr<dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationManager>      m_authenticationManager { nullptr };
   std::unique_ptr<dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationValidator>    m_authenticationValidator { nullptr };
   std::unique_ptr<dia::vrteplugin::rbdiag::udsservices::authentication::AuthenticationStateHandler> m_authenticationStateHandler { nullptr };

   std::vector<std::shared_ptr<ConversationAdapter>> m_conversationAdapters {};
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_VRTEPLUGINRBDIAGUDSSERVICES_H_INCLUDED
