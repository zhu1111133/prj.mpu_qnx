//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include "AraComUdsServiceFactory.h"
#include <dia/vrteplugin/rbdiag/udsservices/AraComUdsServiceHandlerWrapper.h>
#include <dia/vrteplugin/rbdiag/udsservices/AuthenticationService.h>
#include <dia/vrteplugin/rbdiag/udsservices/EcuResetRequest.h>
#include <dia/vrteplugin/rbdiag/udsservices/GenericService.h>
#include <dia/vrteplugin/rbdiag/udsservices/ReadByDataElement.h>
#include <dia/vrteplugin/rbdiag/udsservices/ReadDataByIdentifier.h>
#include <dia/vrteplugin/rbdiag/udsservices/ReadExtDataRecordByDataElement.h>
#include <dia/vrteplugin/rbdiag/udsservices/RoutineControl.h>
#include <dia/vrteplugin/rbdiag/udsservices/SecurityLevelAccess.h>
#include <dia/vrteplugin/rbdiag/udsservices/ServiceValidationManufacturer.h>
#include <dia/vrteplugin/rbdiag/udsservices/ServiceValidationSupplier.h>
#include <dia/vrteplugin/rbdiag/udsservices/WriteDataByIdentifier.h>
#include <dia_SecurityLevelConfiguration.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

AraComUdsServiceFactory::AraComUdsServiceFactory()
   : AbstractUdsServiceFactory()
{
}

AraComUdsServiceFactory::~AraComUdsServiceFactory()
{
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createReadDataByIdentifier( const ARADIAGDFlatBuffer::ReadDataByIdentifier& f_flatBuffReadDataByIdentifier )
{
   DIA_TR_SCOPE();

   auto did = f_flatBuffReadDataByIdentifier.dataIdentifier();

   if( ( nullptr == f_flatBuffReadDataByIdentifier.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBuffReadDataByIdentifier.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "ProcessIdentifier or InstanceSpecifier is not configured properly for DID %x.", did );

      return nullptr;
   }

   auto processIdentifier        = static_cast<ara::core::String>( f_flatBuffReadDataByIdentifier.rbdiagProcessIdentifier()->str() );
   auto araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffReadDataByIdentifier.rbdiagInstanceSpecifier()->str() );
   auto processProxy             = getProcessProxy( processIdentifier );

   DIA_TR_INF( "RDBI Service created for DID 0x%x", did );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );
   DIA_TR_INF( "DID : %d bytesRespLengthMap : MinRespBytes : %d , MaxRespBytes : %d ", did, f_flatBuffReadDataByIdentifier.minResponseLength(), f_flatBuffReadDataByIdentifier.maxResponseLength() );

   return std::make_shared<ReadDataByIdentifier>( did, processProxy, araDiagInstanceSpecifier, f_flatBuffReadDataByIdentifier.minResponseLength(), f_flatBuffReadDataByIdentifier.maxResponseLength() );
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createReadDataByIdentifierElement( const ARADIAGDFlatBuffer::ReadDataByElement& f_flatBuffReadDataByElement )
{
   DIA_TR_SCOPE();

   std::vector<ProcessProxyHandler> processProxyHandlerList;
   auto                             did               = f_flatBuffReadDataByElement.dataIdentifier();
   auto                             maxResponseLength = f_flatBuffReadDataByElement.maxResponseLength();
   auto                             dataElementsVect  = f_flatBuffReadDataByElement.dataParameters();

   DIA_TR_INF( "ReadDataIdentifierByElement Service created for DID 0x%x with maxResponseLength %d ", did, maxResponseLength );

   if( nullptr == dataElementsVect )
   {
      DIA_TR_ERR( "There are no any dataElements configured for DID: 0x%x.", did );

      return nullptr;
   }

   for( auto iterator : *dataElementsVect )
   {
      if( ( nullptr == iterator ) || ( nullptr == iterator->rbdiagProcessIdentifier() ) || ( nullptr == iterator->rbdiagInstanceSpecifier() ) )
      {
         DIA_TR_ERR( "Invalid Configuration. ProcessIdentifier or InstanceSpecifier is not configured properly for DID : 0x%x ", did );

         return nullptr;
      }
      ProcessProxyHandler processProxyHandlerObj;

      auto processIdentifier = static_cast<ara::core::String>( iterator->rbdiagProcessIdentifier()->str() );
      processProxyHandlerObj.processProxy             = getProcessProxy( processIdentifier );
      processProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( iterator->rbdiagInstanceSpecifier()->str() );
      processProxyHandlerObj.minDataElementLength     = iterator->minDataElementLength();
      processProxyHandlerObj.byteOffset               = iterator->byteOffset();

      processProxyHandlerList.push_back( processProxyHandlerObj );
      DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
      DIA_TR_INF( "Instance Specifier = %s", processProxyHandlerObj.araDiagInstanceSpecifier.c_str() );
      DIA_TR_INF( "createReadDataByIdentifierElement : minDataElementLength : %d ", processProxyHandlerObj.minDataElementLength );
   }

   if( !processProxyHandlerList.empty() )
   {
      return std::make_shared<ReadByDataElement>( did, processProxyHandlerList, maxResponseLength );
   }
   else
   {
      DIA_TR_ERR( "Invalid Configuration. DataElements are not configured for DID : 0x%x ", did );

      return nullptr;
   }
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createReadExtDataRecordByDataElement( const ARADIAGDFlatBuffer::ReadExtDataRecordByDataElement& f_flatBuffReadExtendedDataRecordByElement )
{
   DIA_TR_SCOPE();
   std::vector<Process_Proxy_Handler> processProxyHandlerList;
   auto                               extDataRecNb      = f_flatBuffReadExtendedDataRecordByElement.recordNumber();
   auto                               maxResponseLength = f_flatBuffReadExtendedDataRecordByElement.maxResponseLength();
   auto                               dataElementsVect  = f_flatBuffReadExtendedDataRecordByElement.dataParameters();

   DIA_TR_INF( "ReadExtDataRecordByDataElement Service created for extDataRecNb 0x%x", extDataRecNb );

   if( nullptr == dataElementsVect )
   {
      DIA_TR_ERR( "There are no dataElements configured for RecordNumber: 0x%x.", extDataRecNb );

      return nullptr;
   }

   for( auto iterator : *dataElementsVect )
   {
      if( ( nullptr == iterator ) || ( nullptr == iterator->rbdiagProcessIdentifier() ) || ( nullptr == iterator->rbdiagInstanceSpecifier() ) )
      {
         DIA_TR_ERR( "Invalid Configuration. ProcessIdentifier or InstanceSpecifier is not configured properly for RecordNumber : 0x%x ", extDataRecNb );

         return nullptr;
      }

      Process_Proxy_Handler processProxyHandlerObj;

      auto processIdentifier = static_cast<ara::core::String>( iterator->rbdiagProcessIdentifier()->str() );
      processProxyHandlerObj.processProxy             = getProcessProxy( processIdentifier );
      processProxyHandlerObj.araDiagInstanceSpecifier = static_cast<ara::core::String>( iterator->rbdiagInstanceSpecifier()->str() );
      processProxyHandlerObj.minDataElementLength     = iterator->minDataElementLength();
      processProxyHandlerObj.byteOffset               = iterator->byteOffset();

      processProxyHandlerList.push_back( processProxyHandlerObj );
      DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
      DIA_TR_INF( "Instance Specifier = %s", processProxyHandlerObj.araDiagInstanceSpecifier.c_str() );
      DIA_TR_INF( "createReadExtDataRecordByDataElement : minDataElementLength : %d ", processProxyHandlerObj.minDataElementLength );
   }

   if( !processProxyHandlerList.empty() )
   {
      return std::make_shared<ReadExtDataRecordByDataElement>( extDataRecNb, processProxyHandlerList, maxResponseLength );
   }
   else
   {
      DIA_TR_ERR( "Invalid Configuration. DataElements are not configured for RecordNumber : 0x%x ", extDataRecNb );

      return nullptr;
   }
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createWriteDataByIdentifier( const ARADIAGDFlatBuffer::WriteDataByIdentifier& f_flatBuffWriteDataByIdentifier )
{
   DIA_TR_SCOPE();

   auto did = f_flatBuffWriteDataByIdentifier.dataIdentifier();

   if( ( nullptr == f_flatBuffWriteDataByIdentifier.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBuffWriteDataByIdentifier.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. ProcessIdentifier or InstanceSpecifier is not configured properly for DID %x.", did );

      return nullptr;
   }

   auto processIdentifier        = static_cast<ara::core::String>( f_flatBuffWriteDataByIdentifier.rbdiagProcessIdentifier()->str() );
   auto araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffWriteDataByIdentifier.rbdiagInstanceSpecifier()->str() );
   auto processProxy             = getProcessProxy( processIdentifier );

   DIA_TR_INF( "WDBI Service created for DID 0x%x", did );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   return std::make_shared<WriteDataByIdentifier>( did, processProxy, araDiagInstanceSpecifier );
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createGenericService( const ARADIAGDFlatBuffer::GenericService& f_flatBuffGenericServicePtr )
{
   DIA_TR_SCOPE();

   auto sid = f_flatBuffGenericServicePtr.serviceId();

   if( ( nullptr == f_flatBuffGenericServicePtr.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBuffGenericServicePtr.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. ProcessIdentifier or InstanceSpecifier is not configured properly for SID %x.", sid );

      return nullptr;
   }

   auto processIdentifier        = static_cast<ara::core::String>( f_flatBuffGenericServicePtr.rbdiagProcessIdentifier()->str() );
   auto araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffGenericServicePtr.rbdiagInstanceSpecifier()->str() );
   auto processProxy             = getProcessProxy( processIdentifier );

   DIA_TR_INF( "Generic Service created. SID: %0.2x", sid );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   if( f_flatBuffGenericServicePtr.hasSubFuncId() )
   {
      auto subFuncId = f_flatBuffGenericServicePtr.subFuncId();
      DIA_TR_INF( "Sub Function id = %d", subFuncId );

      return std::make_shared<GenericService>( processProxy, araDiagInstanceSpecifier, sid, subFuncId );
   }
   else
   {
      return std::make_shared<GenericService>( processProxy, araDiagInstanceSpecifier, sid );
   }
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createRoutineControl( const ARADIAGDFlatBuffer::Routine& f_flatBuffRoutineControl )
{
   DIA_TR_SCOPE();

   auto rid = f_flatBuffRoutineControl.rid();

   if( ( nullptr == f_flatBuffRoutineControl.routineName() ) || ( nullptr == f_flatBuffRoutineControl.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBuffRoutineControl.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. RoutineName or ProcessIdentifier or InstanceSpecifier is not configured properly for RID %x.", rid );

      return nullptr;
   }

   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesRespLengthMap;
   auto                                              routineName              = f_flatBuffRoutineControl.routineName()->str();
   auto                                              subFunctionPtr           = f_flatBuffRoutineControl.subfunction();
   auto                                              numOfSubFnc              = ( *subFunctionPtr ).size();
   auto                                              processIdentifier        = static_cast<ara::core::String>( f_flatBuffRoutineControl.rbdiagProcessIdentifier()->str() );
   auto                                              processProxy             = getProcessProxy( processIdentifier );
   auto                                              araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffRoutineControl.rbdiagInstanceSpecifier()->str() );
   auto                                              routineType              = ( numOfSubFnc > 1 ) ? routines::RoutineType::LONG_TERM : routines::RoutineType::SHORT_TERM;

   for( auto iterator : *subFunctionPtr )
   {
      bytesRespLengthMap.insert( std::make_pair( static_cast<uint16_t>( iterator->type() ), std::make_pair( iterator->minResponseLength(), iterator->maxResponseLength() ) ) );
   }

   DIA_TR_INF( "Routine for rid 0x%x created ", rid );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   for(auto it = bytesRespLengthMap.begin(); it != bytesRespLengthMap.end(); ++it)
   {
      DIA_TR_INF( "createRoutineControl SubFunction: %d MinLength: %d MaxLength: %d ", ( it->first ), std::get<0>( it->second ), std::get<1>( it->second ) );
   }

   return std::make_shared<RoutineControl>( routineName, rid, routineType, processProxy, araDiagInstanceSpecifier, bytesRespLengthMap );
}

/**
 * \brief instantiate an object of type SecurityLevelAccess() with the elements read from the flatcfg.
 * The entry point for this call is tDiaResult VrtePluginRbDiagUdsServices::install()
 * \param secLevelConfig -the configuration for the security level
 * \return pointer to SecurityLevelAccess() object
 */
std::shared_ptr<IActivatable> AraComUdsServiceFactory::createSecurityAccess( const ARADIAGDFlatBuffer::SecurityLevel& f_flatBuffSecurityAccess )
{
   DIA_TR_SCOPE();

   if( ( nullptr == f_flatBuffSecurityAccess.name() ) || ( nullptr == f_flatBuffSecurityAccess.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBuffSecurityAccess.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. SecLevelName or ProcessIdentifier or InstanceSpecifier is not configured properly for SecurityAccess." );

      return nullptr;
   }

   auto seedAccessType   = static_cast<uint16_t>( f_flatBuffSecurityAccess.requestSeedId() );
   auto seedSize         = f_flatBuffSecurityAccess.seedSize();
   auto keyAccessType    = f_flatBuffSecurityAccess.compareKeyId();
   auto keySize          = f_flatBuffSecurityAccess.keySize();
   auto maxLoginAttempts = f_flatBuffSecurityAccess.numFailedSecurityAccess();
   auto loginLockTime    = static_cast<uint16_t>( f_flatBuffSecurityAccess.securityDelayTime() );

   auto lSecLevelConfig = std::make_unique<security::SecurityLevelConfiguration>();

   lSecLevelConfig->setAccessTypeSeed( seedAccessType );
   lSecLevelConfig->setSeedSize( seedSize );
   lSecLevelConfig->setAccessTypeKey( keyAccessType );
   lSecLevelConfig->setKeySize( keySize );
   lSecLevelConfig->setMaxNumberOfLogins( maxLoginAttempts );
   lSecLevelConfig->setLoginLockTime( loginLockTime );

   auto secLevelName             = f_flatBuffSecurityAccess.name()->str();
   auto processIdentifier        = static_cast<ara::core::String>( f_flatBuffSecurityAccess.rbdiagProcessIdentifier()->str() );
   auto araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffSecurityAccess.rbdiagInstanceSpecifier()->str() );
   auto processProxy             = getProcessProxy( processIdentifier );

   DIA_TR_INF( "secLvlName = %s", secLevelName.c_str() );
   DIA_TR_INF( "requestSeedId = %d", seedAccessType );
   DIA_TR_INF( "seedSize = %d", seedSize );
   DIA_TR_INF( "compareKeyId = %d", keyAccessType );
   DIA_TR_INF( "keySize = %d", keySize );
   DIA_TR_INF( "numFailedSecurityAccess = %d", maxLoginAttempts );
   DIA_TR_INF( "securityDelayTime = %d", loginLockTime );
   DIA_TR_INF( "SecurityLevelAccess Service created " );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   // if the shared pointer "lSecLevelConfig" is not passed to the class memmber SecurityLevelAccess then its reference count will be 0 and configuration will be invalid
   return std::make_shared<SecurityLevelAccess>( secLevelName, std::move( lSecLevelConfig ), processProxy, araDiagInstanceSpecifier );
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createEcuResetService( const ARADIAGDFlatBuffer::EcuReset& f_flatBuffEcuReset )
{
   DIA_TR_SCOPE();

   auto resetType = f_flatBuffEcuReset.type();

   if( ( nullptr == f_flatBuffEcuReset.ecuResetName() ) || ( nullptr == f_flatBuffEcuReset.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBuffEcuReset.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. EcuResetName or ProcessIdentifier or InstanceSpecifier is not configured properly for ResetType %x.", resetType );

      return nullptr;
   }

   auto resetName                = f_flatBuffEcuReset.ecuResetName()->str();
   auto processIdentifier        = static_cast<ara::core::String>( f_flatBuffEcuReset.rbdiagProcessIdentifier()->str() );
   auto araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffEcuReset.rbdiagInstanceSpecifier()->str() );
   auto processProxy             = getProcessProxy( processIdentifier );

   DIA_TR_INF( "EcuResetService created " );
   DIA_TR_INF( "Reset Name         = %s", resetName.c_str() );
   DIA_TR_INF( "Reset Type         = %d", resetType );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   return std::make_shared<EcuResetRequest>( resetName, resetType, processProxy, araDiagInstanceSpecifier );
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createServiceValidation( const ARADIAGDFlatBuffer::ServiceValidation& f_flatBuffServiceValidationPtr )
{
   DIA_TR_SCOPE();

   if( ( nullptr == f_flatBuffServiceValidationPtr.processIdentifier() ) || ( nullptr == f_flatBuffServiceValidationPtr.instanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. ProcessIdentifier or InstanceSpecifier is not configured properly for ServiceValidation." );

      return nullptr;
   }

   auto processIdentifier        = static_cast<ara::core::String>( f_flatBuffServiceValidationPtr.processIdentifier()->str() );
   auto araDiagInstanceSpecifier = static_cast<ara::core::String>( f_flatBuffServiceValidationPtr.instanceSpecifier()->str() );
   auto processProxy             = getProcessProxy( processIdentifier );

   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   if( ARADIAGDFlatBuffer::ValidationType::ValidationType_MANUFACTURER_VALIDATION == f_flatBuffServiceValidationPtr.validationType() )
   {
      DIA_TR_INF( "ServiceValidation for Manufacturer created " );

      return std::make_shared<ServiceValidationManufacturer>( processProxy, araDiagInstanceSpecifier );
   }
   else
   {
      DIA_TR_INF( "ServiceValidation for Supplier created " );

      return std::make_shared<ServiceValidationSupplier>( processProxy, araDiagInstanceSpecifier );
   }
}

std::shared_ptr<IActivatable> AraComUdsServiceFactory::createAuthenticationService( const ARADIAGDFlatBuffer::Authentication& f_flatBufferAuthentication )
{
   DIA_TR_SCOPE();

   if( ( nullptr == f_flatBufferAuthentication.rbdiagProcessIdentifier() ) || ( nullptr == f_flatBufferAuthentication.rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "Invalid Configuration. ProcessIdentifier or InstanceSpecifier is not configured properly in Authentication Port Mapping." );

      return nullptr;
   }

   auto processIdentifier         = static_cast<ara::core::String>( f_flatBufferAuthentication.rbdiagProcessIdentifier()->str() );
   auto araDiagInstanceSpecifier  = static_cast<ara::core::String>( f_flatBufferAuthentication.rbdiagInstanceSpecifier()->str() );
   auto processProxy              = getProcessProxy( processIdentifier );
   auto authenticationSubfunction = f_flatBufferAuthentication.subFunction();

   DIA_TR_INF( "Authentication Subfunction = %x", authenticationSubfunction );
   DIA_TR_INF( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_INF( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   return std::make_shared<AuthenticationService>( authenticationSubfunction, processProxy, araDiagInstanceSpecifier );
}

std::shared_ptr<IUdsServiceHandlerWrapper> AraComUdsServiceFactory::getProcessProxy( const ara::core::String& f_processIdentifier )
{
   std::shared_ptr<IUdsServiceHandlerWrapper> processProxy;
   const auto                                 it = m_processProxies.find( f_processIdentifier );

   if( it != m_processProxies.end() )
   {
      processProxy = ( it->second ).lock();
   }
   else
   {
      processProxy                          = std::make_shared<AraComUdsServiceHandlerWrapper>( f_processIdentifier );
      m_processProxies[f_processIdentifier] = processProxy;
   }

   return processProxy;
}

} /* namespace udsservices */

} /* namespace rbdiag */

} /* namespace vrteplugin */

} /* namespace dia */
