//! @copyright 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "DataElementProxy.h"

#include <algorithm>

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

namespace {

using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest;

}

DataElementProxy::DataElementProxy( std::vector<ProcessProxyHandler>&& f_processProxyHandlerLst, std::uint32_t f_maxResponseLength )
   : IDataIdentifierReader(),
     m_processProxyHandlerVec( std::move( f_processProxyHandlerLst ) ),
     m_maxResponseLength( f_maxResponseLength )
{
}

ara::core::Future<ServiceResponse> DataElementProxy::read( const std::shared_ptr<ukernel::Message> f_message ) const
{
   DIA_TR_SCOPE();

   if( m_processProxyHandlerVec.empty() )
   {
      // Either the data elements are all internal data elements or reserved
      return ServiceResponse::MakeReadyServiceResponse( ara::core::Vector<uint8_t>( m_maxResponseLength ) );
   }

   const auto& lastDataElement = m_processProxyHandlerVec.back();

   size_t minResponseLength {};

   if( lastDataElement.minDataElementLength > 0U )
   {
      // Last element is of fixed size. Consider a gap at the end.
      minResponseLength = m_maxResponseLength;
   }
   else
   {
      // Last element is of variable size.
      minResponseLength = lastDataElement.byteOffset;
   }

   auto              responseFuture = ServiceResponse::MakeReadyServiceResponse( ara::core::Vector<uint8_t>( minResponseLength ) );
   UdsServiceRequest udsRequest { UdsServiceRequest::Type::ReadDataElement, {}, f_message };

   for(const auto& proxyHandler : m_processProxyHandlerVec)
   {
      auto dataElementFuture = proxyHandler.processProxy->process(
         proxyHandler.araDiagInstanceSpecifier,
         udsRequest
         );

      responseFuture = responseFuture.then(
         [&proxyHandler = proxyHandler, dataElementFuture = std::move( dataElementFuture )](auto responseFuture) mutable -> ara::core::Future<ServiceResponse>
                  {
                     auto responseResult = std::move( responseFuture ).GetResult();

                     // This future shall always have a value as it is set from onServiceResponse. This condition is added as a part of fail-safe system.
                     if( !responseResult.HasValue() )
                     {
                        DIA_TR_ERR( "Error getting response while processing data element with instance specifier %s: %s", proxyHandler.araDiagInstanceSpecifier.c_str(), responseResult.Error().Message() );

                        return ServiceResponse::MakeReadyServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject );
                     }

                     auto response = std::move( responseResult ).Value();

                     if( response.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
                     {
                        DIA_TR_DBG( "Forwarding negative response while processing data element with instance specifier %s.", proxyHandler.araDiagInstanceSpecifier.c_str() );

                        return ServiceResponse::MakeReadyServiceResponse( std::move( response ) );
                     }

                     return dataElementFuture.then( std::bind( &DataElementProxy::onServiceResponse, std::move( response ), proxyHandler, std::placeholders::_1, ara::core::nullopt ) );
                  }
         );
   }

   responseFuture = responseFuture.then( [maxResponseLength = m_maxResponseLength](auto responseFuture)
               {
                  DIA_TR_SCOPE();

                  auto responseResult = std::move( responseFuture ).GetResult();

                  // This future shall always have a value as it is set from onServiceResponse. This condition is added as a part of fail-safe system.
                  if( !responseResult.HasValue() )
                  {
                     DIA_TR_ERR( "Error getting response while assembling response: %s", responseResult.Error().Message() );

                     return ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject };
                  }

                  auto response = std::move( responseResult ).Value();

                  if( ( response.getResponseCode() == UdsServiceNegativeResponseCode::kPositiveResponse ) &&
                      ( response.getResponseData().size() > maxResponseLength ) )
                  {
                     DIA_TR_WRN( "Response length for data element of type vector is greater than configured size. Total Response Size: (%d). Configured total response size: (%d).", response.getResponseData().size(), maxResponseLength );

                     return ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong );
                  }

                  return response;
               } );

   return responseFuture;
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> DataElementProxy::onServiceResponse(
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse                    f_finalResponse,
   const ProcessProxyHandler&                                                f_proxyHandler,
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> f_responseFuture,
   ara::core::Optional<std::uint8_t>                                         f_padding )
{
   DIA_TR_SCOPE();

   UdsServiceNegativeResponseCode responseCode;

   auto& responseData = std::move( f_finalResponse ).getResponseData();

   auto dataElementResult = std::move( f_responseFuture ).GetResult();

   if( !dataElementResult.HasValue() )
   {
      DIA_TR_ERR( "Error getting response while processing data element with instance specifier %s: %s", f_proxyHandler.araDiagInstanceSpecifier.c_str(), dataElementResult.Error().Message() );

      responseCode = UdsServiceNegativeResponseCode::kGeneralReject;
   }
   else
   {
      auto dataElementResponse = std::move( dataElementResult ).Value();

      if( dataElementResponse.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
      {
         DIA_TR_INF( "Got negative response for data element with instance specifier %s.", f_proxyHandler.araDiagInstanceSpecifier.c_str() );

         responseCode = dataElementResponse.getResponseCode();
      }
      else
      {
         auto& dataElementData = dataElementResponse.getResponseData();

         if( ( f_proxyHandler.minDataElementLength != 0U ) && ( dataElementData.size() != f_proxyHandler.minDataElementLength ) )
         {
            DIA_TR_WRN( "Response length (%d) for fixed size data element is not equal to configured size (%d).", dataElementData.size(), f_proxyHandler.minDataElementLength );

            responseCode = UdsServiceNegativeResponseCode::kGeneralReject;
         }
         else
         {
            // Ensure that responseData is large enough to contain dataElementData
            size_t requiredResponseSize { f_proxyHandler.byteOffset + dataElementData.size() };

            if( responseData.size() < requiredResponseSize )
            {
               responseData.resize( requiredResponseSize );
            }

            std::copy( dataElementData.begin(), dataElementData.end(), responseData.begin() + f_proxyHandler.byteOffset );

            responseCode = UdsServiceNegativeResponseCode::kPositiveResponse;
         }
      }
   }

   if( responseCode != UdsServiceNegativeResponseCode::kPositiveResponse )
   {
      if( f_padding.has_value() )
      {
         DIA_TR_WRN( "Failed to read data element %s. Filling the missing data with padding. NRC: %X", f_proxyHandler.araDiagInstanceSpecifier.c_str(), static_cast<std::uint8_t>( responseCode ) );
      }
      else
      {
         return ServiceResponse::MakeReadyServiceResponse( responseCode );
      }
   }

   return ServiceResponse::MakeReadyServiceResponse( std::move( responseData ) );
}

ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> DataElementProxy::readWithPadding( const std::shared_ptr<ukernel::Message> f_message, std::uint8_t paddingValue ) const
{
   DIA_TR_SCOPE();

   // Create a response buffer with maximum response length and initialize it with padding value such that filling with padding
   // value for individual data element in later point of time is not needed.
   auto responseFuture = ServiceResponse::MakeReadyServiceResponse( ara::core::Vector<uint8_t>( m_maxResponseLength, paddingValue ) );

   UdsServiceRequest udsRequest { UdsServiceRequest::Type::ReadDataElement, {}, f_message };

   for(const auto& proxyHandler : m_processProxyHandlerVec)
   {
      auto dataElementFuture = proxyHandler.processProxy->process(
         proxyHandler.araDiagInstanceSpecifier,
         udsRequest
         );

      responseFuture = responseFuture.then(
         [&proxyHandler = proxyHandler, dataElementFuture = std::move( dataElementFuture ), paddingValue](auto responseFuture) mutable -> ara::core::Future<ServiceResponse>
                  {
                     auto responseResult = std::move( responseFuture ).GetResult();

                     // This future shall always have a value as it is set from onServiceResponse. This condition is added as a part of fail-safe system.
                     if( !responseResult.HasValue() )
                     {
                        DIA_TR_ERR( "Error getting response while processing data element with instance specifier %s: %s", proxyHandler.araDiagInstanceSpecifier.c_str(), responseResult.Error().Message() );

                        return ServiceResponse::MakeReadyServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject );
                     }

                     auto response = std::move( responseResult ).Value();

                     if( response.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
                     {
                        DIA_TR_DBG( "Forwarding negative response while processing data element with instance specifier %s.", proxyHandler.araDiagInstanceSpecifier.c_str() );

                        return ServiceResponse::MakeReadyServiceResponse( std::move( response ) );
                     }

                     return dataElementFuture.then( std::bind( &DataElementProxy::onServiceResponse, std::move( response ), proxyHandler, std::placeholders::_1, paddingValue ) );
                  }
         );
   }

   responseFuture = responseFuture.then( [maxResponseLength = m_maxResponseLength, & processProxyList = m_processProxyHandlerVec, paddingValue](auto responseFuture)
               {
                  DIA_TR_SCOPE();

                  auto responseResult = std::move( responseFuture ).GetResult();

                  // This future shall always have a value as it is set from onServiceResponse. This condition is added as a part of fail-safe system.
                  if( !responseResult.HasValue() )
                  {
                     DIA_TR_ERR( "Error getting response while assembling response: %s", responseResult.Error().Message() );

                     return ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject };
                  }

                  auto response = std::move( responseResult ).Value();

                  // For the case where the data element varies in size and the response bytes are fewer than the configured value, padding bytes are already added at the beginning of the buffer.
                  // Therefore, the total number of response bytes will always match the value set for maxResponseLength.
                  if( ( response.getResponseCode() == UdsServiceNegativeResponseCode::kPositiveResponse ) &&
                      ( response.getResponseData().size() != maxResponseLength ) )
                  {
                     DIA_TR_WRN( "Response length for data element of type vector is not equal to the configured size. Total Response Size: (%d). Configured total response size: (%d).", response.getResponseData().size(), maxResponseLength );
                     // Variable sized data element can only be present at last.
                     auto vectorDataElementPxy = processProxyList.back();
                     auto& responseData        = response.getResponseData();
                     // In cases where the data element is of variable size and the response bytes exceed the configured value, the response will be deemed invalid.
                     // Therefore, the bytes of the response for the variable-sized data element should be discarded, and padding should be added to meet the maximum size of the variable-sized data element
                     responseData.resize( vectorDataElementPxy.byteOffset );
                     responseData.resize( maxResponseLength, paddingValue );
                  }

                  return response;
               } );

   return responseFuture;
}

void DataElementProxy::cancel() const
{
   DIA_TR_SCOPE();

   for(auto& processProxyHandler : m_processProxyHandlerVec)
   {
      processProxyHandler.processProxy->cancel( processProxyHandler.araDiagInstanceSpecifier );
   }
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
