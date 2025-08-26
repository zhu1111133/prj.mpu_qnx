//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_INCLUDED

#include <ara/core/string.h>

#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <dia_IActivatable.h>
#include <dia_SecurityLevel.h>
#include <dia_SecurityLevelConfiguration.h>

#include <memory>
#include "../../../../../../SecurityLevelAccess_UT/mocks/dia_SecurityManager.h"

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class SecurityLevelAccess
   : public dia::ukernel::IActivatable
{
public:
   SecurityLevelAccess( const std::string&, std::unique_ptr<security::SecurityLevelConfiguration>,
                        std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>, ara::core::String )
   {
   }

   virtual ~SecurityLevelAccess()
   {
   }

   virtual dia::tDiaResult getSeed( void )
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD( std::shared_ptr<ukernel::Message>, getMessage, ( ), ( const ) );

   virtual dia::tDiaResult acceptKey( std::vector<uint8_t>&, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr )
   {
      (void) f_message_sp;

      return DIA_SUCCESS;
   }

   virtual void vOnTimeout()
   {
   }

   virtual void vOnCancel()
   {
   }

   virtual void onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse )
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

   void add_sec_level( std::string, std::shared_ptr<SecurityLevelAccess> )
   {
   }

   void vFsmCalculateSeed( void* );

   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> processProxy;
   ara::core::String                                                                 araDiagInstanceSpecifier;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SECURITYLEVELACCESS_H_INCLUDED
