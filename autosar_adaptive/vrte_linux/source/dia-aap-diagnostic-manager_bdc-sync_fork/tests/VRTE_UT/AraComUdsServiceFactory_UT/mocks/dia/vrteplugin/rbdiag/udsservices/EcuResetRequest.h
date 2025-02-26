#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_

#include <ara/core/string.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <dia_error.h>
#include <dia_EcuReset.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class EcuResetRequest
   : public IActivatable
{
public:
   EcuResetRequest( const std::string& /*reset_name*/, dia::ecureset::ResetType /*reset_type*/, std::shared_ptr<IUdsServiceHandlerWrapper> /*process_proxy*/, ara::core::String /*ara_diag_instance_specifier*/ )
   {
   }

   virtual ~EcuResetRequest()
   {
   }

   virtual void vFsmPreProcessReset( void* /*pArg*/ )
   {
   }

   virtual void vFsmProcessReset( void* /*pArg*/ )
   {
   }

   virtual dia::tDiaResult activate()
   {
      return DIA_SUCCESS;
   }

   virtual dia::tDiaResult deactivate()
   {
      return DIA_SUCCESS;
   }

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse /*serviceResponse*/ )
   {
   }

private:

   std::shared_ptr<IUdsServiceHandlerWrapper>                   processProxy;
   ara::core::String                                            araDiagInstanceSpecifier;
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType request_type;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia


#endif /* LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_ */
