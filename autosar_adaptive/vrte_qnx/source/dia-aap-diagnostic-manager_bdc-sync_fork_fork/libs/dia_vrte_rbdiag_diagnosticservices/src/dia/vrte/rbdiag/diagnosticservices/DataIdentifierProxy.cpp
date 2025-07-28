//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "DataIdentifierProxy.h"
#include <ara/core/promise.h>
#include <rb-diag/include/bosch/vrte/dia/code_annotation.h>
namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

namespace {

using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest;

}

DataIdentifierProxy::DataIdentifierProxy(
   const DidConfig&                                                                    f_didConfig,
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper>&& f_process_proxy,
   ara::core::String&&                                                                 f_ara_diag_instance_specifier
   )
   : IDataIdentifierReader{},
     m_did{ f_didConfig.did },
     m_minRespLength{ f_didConfig.minRespLength },
     m_maxRespLength{ f_didConfig.maxRespLength },
     m_processProxy{ std::move( f_process_proxy ) },
     m_araDiagInstanceSpecifier{ std::move( f_ara_diag_instance_specifier ) }
{
}

ara::core::Future<ServiceResponse> DataIdentifierProxy::read( std::shared_ptr<ukernel::Message> f_message ) const
{
   DIA_TR_SCOPE();

   if( !m_processProxy )
   {
      ara::core::Promise<ServiceResponse> responsePromise {};

      responsePromise.set_value( ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject } );

      return responsePromise.get_future();
   }
   constexpr std::uint8_t ZERO_BYTE { 0x00U };
   constexpr std::uint8_t BYTE_SHIFT { 8U };
   // processing the data identifier starts from the index 1 in the lib, hence the 0th index is filled with 00
   ara::core::Array<uint8_t, 3> buffer { ZERO_BYTE, static_cast<uint8_t>( m_did >> BYTE_SHIFT ), static_cast<uint8_t>( m_did ) };

   UdsServiceRequest udsServiceRequest { bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( buffer ), f_message };

   auto processFuture { m_processProxy->process( m_araDiagInstanceSpecifier, udsServiceRequest ) };

   return processFuture.then( std::bind( &DataIdentifierProxy::onResponseFutureReady, this, std::placeholders::_1 ) );
}

ara::core::Result<ServiceResponse> DataIdentifierProxy::onResponseFutureReady(
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_serviceResponse ) const
{
   DIA_TR_SCOPE();
   ServiceResponse serviceResponse { f_serviceResponse.get() };

   if( UdsServiceNegativeResponseCode::kPositiveResponse != serviceResponse.getResponseCode() )
   {
      DIA_TR_DBG( "Negative response received" );

      return serviceResponse;
   }

   constexpr std::uint32_t INVALID_RESPONSE_SIZE { 0x00U };

   if( INVALID_RESPONSE_SIZE == m_maxRespLength )
   {
      DIA_TR_INF( "bytesRespLengthMap is Empty resulting in no entry of Min and Max Response size." );

      return ServiceResponse { UdsServiceNegativeResponseCode::kGeneralReject };
   }

   DIA_TR_DBG( "minRespLength: %d , maxRespLength: %d", m_minRespLength, m_maxRespLength );
   std::uint32_t payloadLength { static_cast<uint32_t>( serviceResponse.getResponseData().size() ) };

   //Condition to check if DID contains Variable size data elements and Payload Length is either less than configured value.
   if( ( m_minRespLength != m_maxRespLength ) && ( payloadLength < m_minRespLength ) )
   {
      DIA_TR_INF( "Response length is less than Minimum Response Length Configured for variable sized data element." );

      return ServiceResponse { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject };
   }

   //Condition to check if DID contains Variable size data elements and Payload Length is greater than configured value.
   if( ( m_minRespLength != m_maxRespLength ) && ( payloadLength > m_maxRespLength ) )
   {
      DIA_TR_INF( "Response length is greater than Maximum Response Length Configured for variable sized data element." );

      return ServiceResponse { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong };
   }

   //Condition to check if DID has only FIXED size data elements and Payload Length is not equal to configured value.
   if( ( m_minRespLength == m_maxRespLength ) && ( payloadLength != m_maxRespLength ) )
   {
      DIA_TR_INF( "Response length is not equal to configured length for fixed sized data element." );

      return ServiceResponse { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject };
   }

   DIA_TR_DBG( "Positive response received." );

   return serviceResponse;
}

ara::core::Future<ServiceResponse> DataIdentifierProxy::readWithPadding( std::shared_ptr<ukernel::Message> f_message, std::uint8_t f_paddingValue ) const
{
   DIA_TR_SCOPE();

   return read( f_message ).then( [maxRespLength = m_maxRespLength, did = m_did, f_paddingValue](auto readFuture)
               {
                  DIA_TR_SCOPE();
                  auto readResponse { readFuture.GetResult().ValueOr( ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject } ) };

                  if( readResponse.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
                  {
                     DIA_TR_WRN( "Failed to read DID %X. Filling the missing data with padding. NRC: %X", did, static_cast<std::uint8_t>( readResponse.getResponseCode() ) );

                     return ServiceResponse{ ara::core::Vector<std::uint8_t>( maxRespLength, f_paddingValue ) };
                  }

                  // In case of variable length: If response shorter than maxRespLength add padding at the end.
                  readResponse.getResponseData().resize( maxRespLength, f_paddingValue );

                  return readResponse;
               } );
}

void DataIdentifierProxy::cancel() const
{
   DIA_TR_SCOPE();
   m_processProxy->cancel( m_araDiagInstanceSpecifier );
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
