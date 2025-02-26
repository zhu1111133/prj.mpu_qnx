//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

using namespace bosch::vrte::dia::rb_diag_udsservices;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ServiceResponse_UT
///    :id: ServiceResponse_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ServiceResponse::ServiceResponse( UdsServiceNegativeResponseCode f_negativeResponseCode )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just initializes some members,
///              therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ServiceResponse::ServiceResponse( ara::core::Vector<uint8_t>&& f_responseData )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just initializes some members and returns a response,
///              therefore equivalence classes/boundary test technique could not be applied
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * UdsServiceNegativeResponseCode ServiceResponse::getResponseCode()
///         *Test techniques rationale:*
///            * the method just returns a response, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * const ara::core::Vector<uint8_t>& ServiceResponse::getResponseData() const
///         *Test techniques rationale:*
///            * the method just returns a response, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Vector<uint8_t>& ServiceResponse::getResponseData()
///         *Test techniques rationale:*
///            * the method just returns a response, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * static inline ara::core::Future<ServiceResponse> ServiceResponse::MakeReadyServiceResponse( ServiceResponse&& f_response )
///         *Test techniques rationale:*
///            * the method just returns a response, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

// Test constructing a ServiceResponse with a negative response code.
TEST( ServiceResponse_UT, constructor_With_NegativeResponseCode )
{
   ServiceResponse response( UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_EQ( response.getResponseCode(), UdsServiceNegativeResponseCode::kGeneralReject );
   EXPECT_TRUE( response.getResponseData().empty() );
}

// Test constructing a ServiceResponse with a positive response code and data.
TEST( ServiceResponse_UT, constructor_With_PositiveResponseCodeAndData )
{
   ara::core::Vector<uint8_t> responseData { 0x01, 0x02, 0x03 };
   ServiceResponse            response( std::move( responseData ) );

   EXPECT_EQ( response.getResponseCode(), UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_THAT( response.getResponseData(), testing::ElementsAre( 0x01, 0x02, 0x03 ) );
}

// Test getting the response code from a ServiceResponse.
TEST( ServiceResponse_UT, getResponseCode )
{
   ServiceResponse response( UdsServiceNegativeResponseCode::kPositiveResponse );

   EXPECT_EQ( response.getResponseCode(), UdsServiceNegativeResponseCode::kPositiveResponse );
}

// Test modifying the response data in ServiceResponse object with a non-const reference to the response data.
TEST( ServiceResponse_UT, getResponseData_non_Const_ref )
{
   ara::core::Vector<uint8_t> responseData { 0x01, 0x02, 0x03 };
   ServiceResponse            response( std::move( responseData ) );
   auto&                      responseDataRef = response.getResponseData();

   EXPECT_THAT( responseDataRef, testing::ElementsAre( 0x01, 0x02, 0x03 ) );

   responseDataRef[1] = 0x05;
   EXPECT_THAT( responseDataRef, testing::ElementsAre( 0x01, 0x05, 0x03 ) );
   EXPECT_EQ( responseDataRef, response.getResponseData() );
}

// Test modifying the response data in ServiceResponse object with a const reference to the response data.
TEST( ServiceResponse_UT, getResponseData_Const_ref )
{
   ara::core::Vector<uint8_t> responseData { 0x01, 0x02, 0x03 };
   ServiceResponse            response( std::move( responseData ) );
   const ServiceResponse&     rserviceResponse               = response;
   std::vector<uint8_t>       responseData_const_reference_r = rserviceResponse.getResponseData();

   EXPECT_THAT( responseData_const_reference_r, testing::ElementsAre( 0x01, 0x02, 0x03 ) );
   responseData_const_reference_r[1] = 0x05;
   EXPECT_THAT( responseData_const_reference_r, testing::ElementsAre( 0x01, 0x05, 0x03 ) );
   EXPECT_THAT( rserviceResponse.getResponseData(), testing::ElementsAre( 0x01, 0x02, 0x03 ) );
}

// Test that MakeReadyServiceResponse returns a future which is in ready state.
TEST( ServiceResponse_UT, MakeReadyServiceResponse )
{
   auto serviceResponseFuture = ServiceResponse::MakeReadyServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_TRUE( serviceResponseFuture.is_ready() );
   EXPECT_EQ( UdsServiceNegativeResponseCode::kGeneralReject, serviceResponseFuture.get().getResponseCode() );
}
