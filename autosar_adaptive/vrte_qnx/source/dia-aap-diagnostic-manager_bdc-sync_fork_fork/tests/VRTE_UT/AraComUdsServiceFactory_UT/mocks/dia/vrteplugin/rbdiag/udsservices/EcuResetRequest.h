//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_INCLUDED

#include <ara/core/string.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <dia_error.h>
#include <dia_EcuReset.h>
#include <dia_IActivatable.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class EcuResetRequest
   : public dia::ukernel::IActivatable
{
public:


   EcuResetRequest( const std::string&, dia::ecureset::ResetType )
   {
   }

   virtual ~EcuResetRequest()
   {
   }

   virtual void vFsmPreProcessReset( void* )
   {
   }

   virtual void vFsmProcessReset( void* )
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
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 araDiagInstanceSpecifier;
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType                      request_type;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ECURESETREQUEST_H_INCLUDED
