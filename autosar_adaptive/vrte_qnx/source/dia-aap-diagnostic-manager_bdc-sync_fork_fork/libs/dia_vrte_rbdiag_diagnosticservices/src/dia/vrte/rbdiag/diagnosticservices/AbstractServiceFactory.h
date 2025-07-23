//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ABSTRACTSERVICEFACTORY_H_INCLUDED
#define LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ABSTRACTSERVICEFACTORY_H_INCLUDED

#include <aradiagd_flatcfg_generated.h>
#include <dia_IActivatable.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

class AbstractServiceFactory
{
public:

   //! Destructor
   virtual ~AbstractServiceFactory()
   {
   }

   //! Create ReadDataByIdentifier service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& ) = 0;

   //! Create ReadDataByIdentifierElement service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& ) = 0;

   //! Create WriteDataByIdentifier service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& ) = 0;

   //! Create RoutineControl service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createRoutineControl( const ARADIAGDFlatBuffer::Routine& ) = 0;

   //! Create Generic service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createGenericService( const ARADIAGDFlatBuffer::GenericService& ) = 0;

   //! Create SecurityAccess service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& ) = 0;

   //! Create EcuReset service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& ) = 0;

   //! Create ServiceValidation service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& ) = 0;

   //! Create Authentication service -- abstract method
   virtual std::shared_ptr<dia::ukernel::IActivatable> createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& ) = 0;
};

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia

#endif // LIBS_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_SRC_DIA_VRTE_RBDIAG_DIAGNOSTICSERVICES_ABSTRACTSERVICEFACTORY_H_INCLUDED
