//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include "ServiceCreator.h"

#include "aradiagd_flatcfg_generated.h"
#include <dia_defsUds.h>
#include <dia_DemEventMemoryConfiguration.h>
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

ServiceCreator::~ServiceCreator()
{
}

dia::tDiaResult ServiceCreator::createServices( const ukernel::ConfigurationManager& f_configurationManager,
                                                AbstractUdsServiceFactory&           f_serviceFactory )
{
   DIA_TR_SCOPE();

   std::vector<std::string> daemonConfigPath { "DAEMON_CFG" };

   auto daemonConfigItem = f_configurationManager.queryConfigurationItem( daemonConfigPath );

   if( daemonConfigItem == nullptr )
   {
      DIA_TR_ERR( "ServiceCreator::createServices: daemonConfigItem is nullptr." );

      return DIA_FAILED;
   }

   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr;

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( flatBufferPtr == nullptr )
   {
      DIA_TR_ERR( "ServiceCreator::createServices: flatBufferPtr is nullptr." );

      return DIA_FAILED;
   }

   if( nullptr == flatBufferPtr->dia_vrteplugin_rbdiag_udsservices() )
   {
      DIA_TR_ERR( "ServiceCreator::createServices: dia_vrteplugin_rbdiag_udsservices() is nullptr." );

      return DIA_FAILED;
   }

   auto udsServicesConfig = flatBufferPtr->dia_vrteplugin_rbdiag_udsservices()->Get( 0 ); //nullptr check already done

   // Create Authentication service handlers

   auto authentications = udsServicesConfig->authentications();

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

   auto ecuResets = udsServicesConfig->ecuResets();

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

   auto genericServices = udsServicesConfig->genericServices();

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

   auto readDataByIdentifiers = udsServicesConfig->readDataByIdentifiers();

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

   auto readDataByElements = udsServicesConfig->readDataByElements();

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

   auto routines = udsServicesConfig->routines();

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

   auto securityLevels = udsServicesConfig->securityLevels();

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

   auto serviceValidations = udsServicesConfig->serviceValidations();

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

   auto writeDataByIdentifiers = udsServicesConfig->writeDataByIdentifiers();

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
#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_EXTENDEDDATA )
   // service instances creation for ReadExtendedDataRecordNumber services with createReadExtDataRecordByDataElement
   auto readExtDataRecordByDataElements = udsServicesConfig->readExtDataRecordByDataElements();

   if( nullptr != readExtDataRecordByDataElements )
   {
      for( const auto readExtDataRecordByDataElement: *readExtDataRecordByDataElements)
      {
         auto readExtDataRecordByDataElementInstance = f_serviceFactory.createReadExtDataRecordByDataElement( *readExtDataRecordByDataElement );
         addActivatable( std::move( readExtDataRecordByDataElementInstance ) );
      }
   }
   else
   {
      DIA_TR_MIN( "ServiceCreator::createServices::writeDataByIdentifiers is nullptr" );
   }
#endif

   return dia::DIA_SUCCESS;
}

void ServiceCreator::addActivatable( std::shared_ptr<IActivatable>&& f_activatable )
{
   if( nullptr != f_activatable )
   {
      activatables.push_back( std::move( f_activatable ) );
   }
}

dia::tDiaResult ServiceCreator::activateServices()
{
   auto result = dia::DIA_SUCCESS;

   for( auto const& activatable : activatables )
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
   while( !activatables.empty() )
   {
      (void) activatables.back()->deactivate();
      activatables.pop_back();
   }

   return dia::DIA_SUCCESS;
}

} /* namespace udsservices */

} /* namespace rbdiag */

} /* namespace vrteplugin */

} /* namespace dia */
