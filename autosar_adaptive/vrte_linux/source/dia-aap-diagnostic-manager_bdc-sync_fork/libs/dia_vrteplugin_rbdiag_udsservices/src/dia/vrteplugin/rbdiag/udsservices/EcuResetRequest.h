//! @copyright 2021-2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_

#include <ara/core/string.h>
#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceHandlerWrapper.h>
#include <dia/vrteplugin/rbdiag/udsservices/IUdsServiceListener.h>
#include <dia_EcuReset.h>
#include <dia_EcuResetManager.h>
#include <dia_EcuResetStrategyImmediate.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class EcuResetRequest
   : public dia::ecureset::EcuResetStrategyImmediate,
     public IUdsServiceListener,
     public IActivatable
{
public:
   EcuResetRequest( const std::string& reset_name, dia::ecureset::ResetType reset_type, std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier );

   ~EcuResetRequest() override;

   void vFsmPreProcessReset( void* /*pArg*/ ) override;
   void vFsmProcessReset( void* /*pArg*/ ) override;
   void vFsmCancelProcessing( void* /*pArg*/ ) override;
   dia::tDiaResult activate() override;
   dia::tDiaResult deactivate() override;
   void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse ) override;

private:
   std::shared_ptr<dia::ecureset::EcuResetStrategy> getPtr()
   {
      return shared_from_this();
   }

   std::shared_ptr<IUdsServiceHandlerWrapper>                   processProxy;
   ara::core::String                                            araDiagInstanceSpecifier;
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType m_requestType;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia


#endif /* LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_ */
