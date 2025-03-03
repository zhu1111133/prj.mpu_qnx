//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "ReadVinByDid.h"
#include <dia_ConfigurationManager.h>
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapper.h>
#include <dia/vrte/rbdiag/diagnosticservices/AraComUdsServiceHandlerWrapperManager.h>
#include <dia/vrte/rbdiag/diagnosticservices/DataIdentifierProxy.h>
#include <dia_ByteBuffer.h>
#include <dia_Message.h>
#include <dia_defsUds.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

const ARADIAGDFlatBuffer::ReadDataByIdentifier* ReadVinByDid::didForVinConfigPtr()
{
   DIA_TR_SCOPE();
   const auto configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   if( nullptr == configurationManager_p )
   {
      DIA_TR_ERR( "ConfigurationManager is nullptr." );

      return nullptr;
   }

   std::vector<std::string> daemonConfigPath { "DAEMON_CFG" };

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto daemonConfigItem = configurationManager_p->queryConfigurationItem( daemonConfigPath );

   if( daemonConfigItem == nullptr )
   {
      DIA_TR_ERR( "DAEMON_CFG config item is nullptr." );

      return nullptr;
   }

   std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> flatBufferPtr {};

   (void) daemonConfigItem->getAttributeByID( "FlatBufferPointer", flatBufferPtr );

   if( flatBufferPtr == nullptr )
   {
      DIA_TR_ERR( "flatBufferPtr is nullptr." );

      return nullptr;
   }

   if( nullptr == flatBufferPtr->dia_vrteplugin_rbdiag_udsservices() )
   {
      DIA_TR_ERR( "dia_vrteplugin_rbdiag_udsservices() is nullptr." );

      return nullptr;
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto udsServicesConfig { flatBufferPtr->dia_vrteplugin_rbdiag_udsservices()->Get( 0U ) };

   if( nullptr == udsServicesConfig )
   {
      DIA_TR_ERR( "UDS services config is nullptr." );

      return nullptr;
   }

   if( nullptr == udsServicesConfig->didForVin() )
   {
      DIA_TR_ERR( "didForVin() is nullptr." );

      return nullptr;
   }

   auto didForVin { udsServicesConfig->didForVin()->Get( 0U ) };

   if( nullptr == didForVin )
   {
      DIA_TR_ERR( "UDS services config is nullptr." );

      return nullptr;
   }

   return didForVin;
}

std::string ReadVinByDid::readDynamicVIN()
{
   DIA_TR_SCOPE();

   const std::string                                      VIN_INVALIDITY_PATTERN( 17, '0' );
   const std::uint16_t                                    MAX_DELAY_TO_READ_VIN_IN_MS { 500 };
   static const ARADIAGDFlatBuffer::ReadDataByIdentifier* didForVinConfig_p;

   if( didForVinConfig_p == nullptr )
   {
      didForVinConfig_p = didForVinConfigPtr();

      if( didForVinConfig_p == nullptr )
      {
         DIA_TR_ERR( "Issue in reading configuration pointer for didForVin container. Defaulting VIN value to invalidity pattern." );

         return VIN_INVALIDITY_PATTERN;
      }
   }

   if( ( nullptr == didForVinConfig_p->rbdiagProcessIdentifier() ) || ( nullptr == didForVinConfig_p->rbdiagInstanceSpecifier() ) )
   {
      DIA_TR_ERR( "ProcessIdentifier or InstanceSpecifier is not configured properly for DID %x.", didForVinConfig_p->dataIdentifier() );

      return VIN_INVALIDITY_PATTERN;
   }

   auto                                   did { didForVinConfig_p->dataIdentifier() };
   std::array<std::uint8_t, 4>            messageVector { dia::engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, static_cast<std::uint8_t>( did >> 8 ), static_cast<std::uint8_t>( did & 0xFF ), 0x00 };
   std::shared_ptr<dia::ukernel::Message> requestMessage { std::make_shared<dia::ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( messageVector.data(), static_cast<uint32_t>( messageVector.size() ) ) ) };

   requestMessage->setPropertyUInt64( "MetaInfo_ContextType", static_cast<std::uint64_t>( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDoIP ) );

   dia::vrte::rbdiag::diagnosticservices::DidConfig didConfig {
      did,
      didForVinConfig_p->minResponseLength(),
      didForVinConfig_p->maxResponseLength() };

   auto processIdentifier { static_cast<ara::core::String>( didForVinConfig_p->rbdiagProcessIdentifier()->str() ) };
   auto processProxy { dia::vrte::rbdiag::diagnosticservices::AraComUdsServiceHandlerWrapperManager::getInstance().getProcessProxy( processIdentifier ) };

   ara::core::String araDiagInstanceSpecifier {
      static_cast<ara::core::String>( didForVinConfig_p->rbdiagInstanceSpecifier()->str() ) };

   DIA_TR_INF( "DID to read VIN : 0x%x", did );
   DIA_TR_DBG( "Process identifier = %s", processIdentifier.c_str() );
   DIA_TR_DBG( "Instance Specifier = %s", araDiagInstanceSpecifier.c_str() );

   dia::vrte::rbdiag::diagnosticservices::DataIdentifierProxy dataIdentifierProxy( didConfig, std::move( processProxy ), std::move( araDiagInstanceSpecifier ) );

   auto didDataReadyFuture { dataIdentifierProxy.read( requestMessage ) };

   auto waitStatus { didDataReadyFuture.wait_for( std::chrono::milliseconds( MAX_DELAY_TO_READ_VIN_IN_MS ) ) };

   if( ara::core::future_status::kReady != waitStatus )
   {
      DIA_TR_ERR( "Timeout while reading VIN from application. Returning invalidity pattern value." );

      return VIN_INVALIDITY_PATTERN;
   }

   auto response { didDataReadyFuture.GetResult().ValueOr( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse{ bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject } ) };

   if( response.getResponseCode() != bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse )
   {
      DIA_TR_ERR( "Negative response received while reading VIN from application. Returning invalidity pattern value." );

      return VIN_INVALIDITY_PATTERN;
   }

   std::string responseData { response.getResponseData().begin(), response.getResponseData().end() };

   DIA_TR_INF( "Positive Response received from app. VIN is : \"%s\"", responseData );

   return responseData;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
