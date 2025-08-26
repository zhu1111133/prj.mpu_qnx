//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_SERVICERESPONSE_H_INCLUDED
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_SERVICERESPONSE_H_INCLUDED

#include <ara/core/promise.h>
#include <ara/core/vector.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceNegativeResponseCode.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

class ServiceResponse
{
public:

   /// @brief Constructs a ServiceResponse object with the specified negative response code.
   /// @param f_negativeResponseCode The negative response code to set.
   ServiceResponse( UdsServiceNegativeResponseCode f_negativeResponseCode )
      : m_responseCode( f_negativeResponseCode )
   {
   }

   /// @brief Construct a positive UDS response with data
   /// @param f_responseData Data for the UDS response. Ownership of the data is moved to the ServiceResponse object.
   ServiceResponse( ara::core::Vector<uint8_t>&& f_responseData )
      : m_responseData( std::move( f_responseData ) )
   {
      m_responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse;
   }

   /// @brief Getter for the UDS response code
   UdsServiceNegativeResponseCode getResponseCode() const
   {
      return m_responseCode;
   }

   /// @brief access the data without modyfing
   /// @return returns a const reference to response_data
   const ara::core::Vector<uint8_t>& getResponseData() const
   {
      return m_responseData;
   }

   /// @brief access the data with modifying
   /// @return returns a reference to response_data
   ara::core::Vector<uint8_t>& getResponseData()
   {
      return m_responseData;
   }

   /// @brief Constructs a ready Future containing a ServiceResponse object with the specified negative response code.
   /// @param f_response The ServiceResponse to wrap into the Future.
   static inline ara::core::Future<ServiceResponse> MakeReadyServiceResponse( ServiceResponse&& f_response )
   {
      ara::core::Promise<ServiceResponse> serviceResponsePromise {};

      serviceResponsePromise.set_value( std::move( f_response ) );

      return serviceResponsePromise.get_future();
   }

private:
   ara::core::Vector<uint8_t>     m_responseData {};
   UdsServiceNegativeResponseCode m_responseCode {};
};

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_SERVICERESPONSE_H_INCLUDED
