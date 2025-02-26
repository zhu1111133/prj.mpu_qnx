//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_INCLUDED
#define TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_INCLUDED

#include <dia/vrte/rbdiag/diagnosticservices/AbstractServiceFactory.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief Mock implementation of AraComUdsServiceFactory class.
class AraComUdsServiceFactory
   : public dia::vrte::rbdiag::diagnosticservices::AbstractServiceFactory
{
public:
   AraComUdsServiceFactory()
   {
   }

   virtual ~AraComUdsServiceFactory()
   {
   }

   std::shared_ptr<dia::ukernel::IActivatable> createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createGenericService( const ARADIAGDFlatBuffer::GenericService& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createRoutineControl( const ARADIAGDFlatBuffer::Routine& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& ) override
   {
      return nullptr;
   }

   std::shared_ptr<dia::ukernel::IActivatable> createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& ) override
   {
      return nullptr;
   }
};

} //namespace udsservices

} //namespace rbdiag

} //namespace vrteplugin

} //namespace dia

#endif // TESTS_VRTE_UT_VRTEPLUGINRBDIAGUDSSERVICES_UT_MOCKS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_INCLUDED
