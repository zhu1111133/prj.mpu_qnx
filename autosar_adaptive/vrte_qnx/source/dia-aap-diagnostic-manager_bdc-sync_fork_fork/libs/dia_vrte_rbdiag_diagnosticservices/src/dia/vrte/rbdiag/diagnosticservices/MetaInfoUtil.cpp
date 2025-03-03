/// @copyright 2024 ETAS GmbH. All rights reserved.

#include "MetaInfoUtil.h"
#include <sstream>
#include <iomanip>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType MetaInfoUtil::createMetaInfoFromMessage( std::shared_ptr<ukernel::Message> f_message )
{
   DIA_TR_SCOPE();

   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo {
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDiagnosticCommunication,
      { '0', '0', '0', '0' },
      { '0', '0', '0', '0' },
      bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kInvalid,
      { '\0', '\0', '\0', '\0', '\0', '\0' },
      { '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0' },
      { '\0', '\0', '\0', '\0', '\0', '\0' },
      { '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0', '\0' },
      { '\0', '\0', '\0', '\0', '\0', '\0' },
      { '0', '0', '0', '0', '0', '0' }
   };

   if( nullptr == f_message )
   {
      DIA_TR_INF( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: invalid message" );

      return metaInfo;
   }

   uint64_t contextType { 0U };

   if( DIA_SUCCESS == f_message->getPropertyUInt64( "MetaInfo_ContextType", contextType ) )
   {
      if( static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType>( contextType ) == bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDoIP )
      {
         DIA_TR_INF( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: Context Type is set to kDoIP." );
         metaInfo.m_Context = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType::kDoIP;

         return metaInfo;
      }
      else
      {
         DIA_TR_INF( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: ContextType is set to %d ", static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ContextType>( contextType ) );
      }
   }

   uint64_t testerAddressProperty { 0U };

   if( DIA_SUCCESS != f_message->getPropertyUInt64( "TesterAddress", testerAddressProperty ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: TesterAddress retrieval failed" );

      return metaInfo;
   }

   uint64_t targetAddressProperty { 0U };

   if( DIA_SUCCESS != f_message->getPropertyUInt64( "TargetAddress", targetAddressProperty ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: TargetAddress retrieval failed" );

      return metaInfo;
   }

   bool isFunctionalAddressed { false };

   if( DIA_SUCCESS != f_message->getPropertyBool( "FunctionalAddressed", isFunctionalAddressed ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: TA Type retrieval failed" );

      return metaInfo;
   }

   uint64_t requestHandle { 0U };

   if( DIA_SUCCESS != f_message->getPropertyUInt64( "RequestHandle", requestHandle ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: RequestHandle retrieval failed" );

      return metaInfo;
   }

   std::string localIP;

   if( DIA_SUCCESS != f_message->getPropertyString( "LocalIPAddress", localIP ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: Local IP retrieval failed" );

      return metaInfo;
   }

   uint64_t localPortNumber { 0U };

   if( DIA_SUCCESS != f_message->getPropertyUInt64( "LocalPortNumber", localPortNumber ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: Local Port Number retrieval failed" );

      return metaInfo;
   }

   std::string remoteIP;

   if( DIA_SUCCESS != f_message->getPropertyString( "RemoteIPAddress", remoteIP ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: Remote IP retrieval failed" );

      return metaInfo;
   }

   uint64_t remotePortNumber { 0U };

   if( DIA_SUCCESS != f_message->getPropertyUInt64( "RemotePortNumber", remotePortNumber ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: Remote Port Number retrieval failed" );

      return metaInfo;
   }

   metaInfo.m_TAType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kPhysical;

   if( isFunctionalAddressed )
   {
      metaInfo.m_TAType = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::TaType::kFunctional;
   }

   std::stringstream byteStreamSourceAddress;
   std::stringstream byteStreamTargetAddress;
   std::stringstream byteStreamRequestHandle;
   std::stringstream byteStreamLocalIP;
   std::stringstream byteStreamLocalPortNumber;
   std::stringstream byteStreamRemoteIP;
   std::stringstream byteStreamRemotePortNumber;

   byteStreamSourceAddress << std::setw( 4 ) << std::setfill( '0' ) << std::hex << std::uppercase << static_cast<uint16_t>( testerAddressProperty );
   byteStreamTargetAddress << std::setw( 4 ) << std::setfill( '0' ) << std::hex << std::uppercase << static_cast<uint16_t>( targetAddressProperty );
   byteStreamRequestHandle << std::left << std::setw( 6 ) << std::setfill( '\0' ) << std::hex << std::uppercase << static_cast<uint16_t>( requestHandle );
   byteStreamLocalIP << std::left << std::setw( 46 ) << std::setfill( '\0' ) << std::hex << std::uppercase << localIP;
   byteStreamLocalPortNumber << std::left << std::setw( 6 ) << std::setfill( '\0' ) << static_cast<uint16_t>( localPortNumber );
   byteStreamRemoteIP << std::left << std::setw( 46 ) << std::setfill( '\0' ) << std::hex << std::uppercase << remoteIP;
   byteStreamRemotePortNumber << std::left << std::setw( 6 ) << std::setfill( '\0' ) << static_cast<uint16_t>( remotePortNumber );

   std::copy( std::istreambuf_iterator<char>( byteStreamSourceAddress ), std::istreambuf_iterator<char>(), metaInfo.m_SA.begin() );
   std::copy( std::istreambuf_iterator<char>( byteStreamTargetAddress ), std::istreambuf_iterator<char>(), metaInfo.m_TA.begin() );
   std::copy( std::istreambuf_iterator<char>( byteStreamRequestHandle ), std::istreambuf_iterator<char>(), metaInfo.m_RequestHandle.begin() );
   std::copy( std::istreambuf_iterator<char>( byteStreamLocalIP ), std::istreambuf_iterator<char>(), metaInfo.m_LocalIP.begin() );
   std::copy( std::istreambuf_iterator<char>( byteStreamLocalPortNumber ), std::istreambuf_iterator<char>(), metaInfo.m_LocalPort.begin() );
   std::copy( std::istreambuf_iterator<char>( byteStreamRemoteIP ), std::istreambuf_iterator<char>(), metaInfo.m_RemoteIP.begin() );
   std::copy( std::istreambuf_iterator<char>( byteStreamRemotePortNumber ), std::istreambuf_iterator<char>(), metaInfo.m_RemotePort.begin() );

   return metaInfo;
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
