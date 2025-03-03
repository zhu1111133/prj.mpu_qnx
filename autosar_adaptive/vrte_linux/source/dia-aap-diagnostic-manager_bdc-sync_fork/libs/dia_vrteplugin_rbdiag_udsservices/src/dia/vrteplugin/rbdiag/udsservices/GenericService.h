//! @copyright 2018-2022 Robert Bosch GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_GENERICSERVICE_H
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_GENERICSERVICE_H

#include <dia_ServiceHandlerUDSWithSPR.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class GenericService
   : public engine::ServiceHandlerUDSWithSPR,
     public IUdsServiceListener,
     public IActivatable
{
public:
   //! Constructor for services without instance per subfunction
   GenericService( std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, uint8_t sid );

   //! Constructor for services with service instance per subfunction
   GenericService( std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, uint8_t sid, uint8_t subfunction_id );

   //! Destructor
   ~GenericService() override;

   //!@{ overriding ServiceHandlerUDS methods
   //! ProcessRequest method
   virtual void vProcessRequest( const std::vector<tArgsType>& ) override;

   //! Method case if the service is canceled
   virtual void vOnCancel() override;

   //! Method called when the response from the application is received
   //! \param[in] serviceResponse
   //!@}
   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ) override;


   //!@{ implementation of IActivable methods
   //! Called by the core to activate the service
   //!
   //! \retval DIA_SUCCESS if service was activated
   virtual dia::tDiaResult activate() override;

   //! Called by the core to deactivate the service
   //!
   //! \retval DIA_SUCCESS if service was deactivated
   virtual dia::tDiaResult deactivate() override;

   //!@}

private:

   //! Process proxy pointer of the UdsServiceHandlerWrapper
   std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;

   //! Instance specifier string
   ara::core::String araDiagInstanceSpecifier;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif
