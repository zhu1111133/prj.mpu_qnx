//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICE_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICE_H_INCLUDED

#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationManager.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceListener.h>
#include <dia_IActivatable.h>
#include <dia_ServiceHandlerUDSWithSPR.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AuthenticationService
   : public engine::ServiceHandlerUDSWithSPR,
     public dia::vrte::rbdiag::diagnosticservices::IUdsServiceListener,
     public dia::ukernel::IActivatable
{
public:
   //! Constructor for AuthenticationService
   //! \param[in] f_subfunction: Authentication subfunction
   //! \param[in] f_processProxy: Proxy instance associated with the application providing the port
   //! \param[in] f_araDiagInstanceSpecifier : Instance specifier of the provided port
   //!
   AuthenticationService( uint8_t f_subfunction, std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> f_processProxy, ara::core::String f_araDiagInstanceSpecifier, uint16_t f_certificateEvaluationId );

   //! Destructor
   ~AuthenticationService() override;

   //!@{ overriding ServiceHandlerUDS methods
   //! ProcessRequest method
   void vProcessRequest( const std::vector<tArgsType>& ) override;

   //! Method to cancel the ongoing request
   void vOnCancel() override;

   //! Method called to propagate service response to core
   //! \param[in] f_serviceResponse: Asynchronous response received from application
   //!@}
   void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse f_serviceResponse ) override;

   //!@{ implementation of IActivatable methods
   //! Called by the core to activate the service
   //!
   //! \retval DIA_SUCCESS if service activated successfully
   dia::tDiaResult activate() override;

   //! Called by the core to deactivate the service
   //!
   //! \retval DIA_SUCCESS if service activated successfully
   //!@}
   dia::tDiaResult deactivate() override;

private:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( AuthenticationService );

   // delete move constructor and move assignment operator
   AuthenticationService( AuthenticationService&& ) = delete;

   //! Process DeAuthentication
   void processDeAuthentication();

   //! Function to determine if certificate evaluation id is supported for subfunction 0x04
   //!
   //! \retval DIA_SUCCESS if evaluation id is supported
   tDiaResult isEvaluationIdSupported( const uint16_t& f_evaluationId );

   AuthenticationService& operator=( AuthenticationService&& ) = delete;

   //! Process proxy pointer of the UdsServiceHandlerWrapper
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> m_processProxy;

   //! Instance specifier string
   ara::core::String m_araDiagInstanceSpecifier;

   //! This stores the manager object for IAuthenticationStateListener.
   dia::vrteplugin::rbdiag::udsservices::authentication::IAuthenticationManager* m_authenticationManager_p { nullptr };

   uint16_t m_certificateEvaluationId;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATIONSERVICE_H_INCLUDED
