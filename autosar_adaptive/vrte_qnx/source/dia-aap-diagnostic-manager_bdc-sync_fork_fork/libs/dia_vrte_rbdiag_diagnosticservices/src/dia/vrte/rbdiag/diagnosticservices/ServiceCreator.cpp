//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ServiceCreator.h"

#include <dia_error.h>
#include <dia_Logger.h>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

ServiceCreator::~ServiceCreator()
{
}

dia::tDiaResult ServiceCreator::createServices( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& f_diaVrtePluginUdsservices,
                                                AbstractServiceFactory&                                   f_serviceFactory )
{
   DIA_TR_SCOPE();

   // Create Authentication service handlers
   auto authentications = f_diaVrtePluginUdsservices.authentications();

   if( nullptr != authentications )
   {
      for(const auto authentication: *authentications)
      {
         auto authenticationServiceHandler = f_serviceFactory.createAuthenticationService( *authentication );
         addActivatable( std::move( authenticationServiceHandler ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::no authentication subfunctions configured." );
   }

   // Create EcuReset services
   auto ecuResets = f_diaVrtePluginUdsservices.ecuResets();

   if( nullptr != ecuResets )
   {
      for( const auto ecuReset: *ecuResets)
      {
         auto ecuResetServiceInstance = f_serviceFactory.createEcuResetService( *ecuReset );
         addActivatable( std::move( ecuResetServiceInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::ecuResets is nullptr" );
   }

   // Create Generic services
   auto genericServices = f_diaVrtePluginUdsservices.genericServices();

   if( nullptr != genericServices )
   {
      for( const auto genericService: *genericServices)
      {
         auto genericServiceInstance = f_serviceFactory.createGenericService( *genericService );
         addActivatable( std::move( genericServiceInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::genericServices is nullptr" );
   }

   // Create ReadDataByIdentifier services
   auto readDataByIdentifiers = f_diaVrtePluginUdsservices.readDataByIdentifiers();

   if( nullptr != readDataByIdentifiers )
   {
      for( const auto readDataByIdentifier: *readDataByIdentifiers)
      {
         auto readDataByIdentifierInstance = f_serviceFactory.createReadDataByIdentifier( *readDataByIdentifier );
         addActivatable( std::move( readDataByIdentifierInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::readDataByIdentifiers is nullptr" );
   }

   // Create ReadByDataElement services
   auto readDataByElements = f_diaVrtePluginUdsservices.readDataByElements();

   if( nullptr != readDataByElements )
   {
      for( const auto readDataByElement: *readDataByElements)
      {
         auto readDataByElementInstance = f_serviceFactory.createReadDataByIdentifierElement( *readDataByElement );
         addActivatable( std::move( readDataByElementInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::readDataByElements is nullptr" );
   }

   // Create Routine services
   auto routines = f_diaVrtePluginUdsservices.routines();

   if( nullptr != routines )
   {
      for( const auto routine: *routines)
      {
         auto routineInstance = f_serviceFactory.createRoutineControl( *routine );
         addActivatable( std::move( routineInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::routines is nullptr" );
   }

   // Create SecurityLevel services
   auto securityLevels = f_diaVrtePluginUdsservices.securityLevels();

   if( nullptr != securityLevels )
   {
      for( const auto securityLevel: *securityLevels)
      {
         auto securityLevelInstance = f_serviceFactory.createSecurityAccess( *securityLevel );
         addActivatable( std::move( securityLevelInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::securityLevels is nullptr" );
   }

   // Create ServiceValidation services
   auto serviceValidations = f_diaVrtePluginUdsservices.serviceValidations();

   if( nullptr != serviceValidations )
   {
      for( const auto serviceValidation: *serviceValidations)
      {
         auto serviceValidationInstance = f_serviceFactory.createServiceValidation( *serviceValidation );
         addActivatable( std::move( serviceValidationInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::serviceValidations is nullptr" );
   }

   // Create WriteDataByIdentifier services
   auto writeDataByIdentifiers = f_diaVrtePluginUdsservices.writeDataByIdentifiers();

   if( nullptr != writeDataByIdentifiers )
   {
      for( const auto writeDataByIdentifier: *writeDataByIdentifiers)
      {
         auto writeDataByIdentifierInstance = f_serviceFactory.createWriteDataByIdentifier( *writeDataByIdentifier );
         addActivatable( std::move( writeDataByIdentifierInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::writeDataByIdentifiers is nullptr" );
   }

   return dia::DIA_SUCCESS;
}

void ServiceCreator::addActivatable( std::shared_ptr<dia::ukernel::IActivatable>&& f_activatable )
{
   if( nullptr != f_activatable )
   {
      m_activatables.push_back( std::move( f_activatable ) );
   }
}

dia::tDiaResult ServiceCreator::activateServices()
{
   auto result = dia::DIA_SUCCESS;

   for( auto const& activatable : m_activatables )
   {
      if( dia::DIA_SUCCESS != activatable->activate() )
      {
         result = dia::DIA_FAILED;
      }
   }

   return result;
}

dia::tDiaResult ServiceCreator::deactivateServices()
{
   while( !m_activatables.empty() )
   {
      (void) m_activatables.back()->deactivate();
      m_activatables.pop_back();
   }

   return dia::DIA_SUCCESS;
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
