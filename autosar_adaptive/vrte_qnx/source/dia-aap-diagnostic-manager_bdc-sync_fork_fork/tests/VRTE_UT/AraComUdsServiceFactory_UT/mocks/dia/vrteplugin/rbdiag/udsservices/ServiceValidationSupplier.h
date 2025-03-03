//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONSUPPLIER_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONSUPPLIER_H_INCLUDED

#include <dia_IActivatable.h>
#include <dia/vrte/rbdiag/diagnosticservices/IUdsServiceHandlerWrapper.h>
#include <ara/core/string.h>

#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class ServiceValidationSupplier
   : public dia::ukernel::IActivatable
{
public:
   ServiceValidationSupplier( std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>, ara::core::String )
   {
   }

   virtual ~ServiceValidationSupplier()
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

   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> m_processProxy;
   ara::core::String                                                                 m_araDiagInstanceSpecifier;
   uint8_t                                                                           m_requestType;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEFACTORY_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SERVICEVALIDATIONSUPPLIER_H_INCLUDED
