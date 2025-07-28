//! @copyright 2018-2023 ETAS GmbH. All rights reserved.


#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ABSTRACTUDSSERVICEFACTORY_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ABSTRACTUDSSERVICEFACTORY_H_

#include <dia/vrteplugin/rbdiag/udsservices/IActivatable.h>
#include <aradiagd_flatcfg_generated.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AbstractUdsServiceFactory
{
public:

   //! Destructor
   virtual ~AbstractUdsServiceFactory()
   {
   }

   //! Create ReadDataByIdentifier service -- abstract method
   virtual std::shared_ptr<IActivatable> createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& ) = 0;

   //! Create ReadDataByIdentifierElement service -- abstract method
   virtual std::shared_ptr<IActivatable> createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& ) = 0;

   virtual std::shared_ptr<IActivatable> createReadExtDataRecordByDataElement( const ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement& f_flatBuffReadExtendedDataRecordByElement ) = 0;

   //! Create WriteDataByIdentifier service -- abstract method
   virtual std::shared_ptr<IActivatable> createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& ) = 0;

   //! Create RoutineControl service -- abstract method
   virtual std::shared_ptr<IActivatable> createRoutineControl( const ARADIAGDFlatBuffer::Routine& ) = 0;

   //! Create Generic service -- abstract method
   virtual std::shared_ptr<IActivatable> createGenericService( const ARADIAGDFlatBuffer::GenericService& ) = 0;

   //! Create SecurityAccess service -- abstract method
   virtual std::shared_ptr<IActivatable> createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& ) = 0;

   //! Create EcuReset service -- abstract method
   virtual std::shared_ptr<IActivatable> createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& ) = 0;

   //! Create ServiceValidation service -- abstract method
   virtual std::shared_ptr<IActivatable> createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& ) = 0;

   //! Create Authentication service -- abstract method
   virtual std::shared_ptr<IActivatable> createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& ) = 0;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
