/*!
 * \file  AraComUdsServiceFactory.h
 *
 * \brief UnitTests for VrtePluginRbDiagUdsServices Class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup tests/VRTE_UT
 *
 * \copyright (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_

#include <dia/vrteplugin/rbdiag/udsservices/AbstractUdsServiceFactory.h>
#include <memory>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

class AraComUdsServiceFactory
   : public AbstractUdsServiceFactory
{
public:
   AraComUdsServiceFactory()
   {
   }

   virtual ~AraComUdsServiceFactory()
   {
   }

   std::shared_ptr<IActivatable> createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createGenericService( const ARADIAGDFlatBuffer::GenericService& ) override
   {
      return nullptr;
   }

   virtual std::shared_ptr<IActivatable> createReadExtDataRecordByDataElement( const ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement& )
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createRoutineControl( const ARADIAGDFlatBuffer::Routine& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& ) override
   {
      return nullptr;
   }

   std::shared_ptr<IActivatable> createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& ) override
   {
      return nullptr;
   }
};

} //namespace udsservices

} //namespace rbdiag

} //namespace vrteplugin

} //namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_ARACOMUDSSERVICEFACTORY_H_
