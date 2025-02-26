/*!
 * \file  ServiceResponse_UT.cpp
 *
 * \brief UnitTests for ServiceResponse Class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup tests/VRTE_UT
 *
 * \copyright (c) 2018-2023 Robert Bosch GmbH. All rights reserved.
 */
//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <bosch/vrte/dia/rb_diag_udsservices/ServiceResponse.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using ::testing::Test;

using namespace bosch::vrte::dia::rb_diag_udsservices;

///<dt>Description</dt><dd>Test constructing a ServiceResponse with a negative response code. </dd>
TEST( ServiceResponse_UT, constructor_With_NegativeResponseCode )
{
   ServiceResponse response( UdsServiceNegativeResponseCode::kGeneralReject );

   EXPECT_EQ( response.getResponseCode(), UdsServiceNegativeResponseCode::kGeneralReject );
   EXPECT_TRUE( response.getResponseData().empty() );
}

///<dt>Description</dt><dd>Test constructing a ServiceResponse with a positive response code and data. </dd>
TEST( ServiceResponse_UT, constructor_With_PositiveResponseCodeAndData )
{
   ara::core::Vector<uint8_t> responseData { 0x01, 0x02, 0x03 };
   ServiceResponse            response( std::move( responseData ) );

   EXPECT_EQ( response.getResponseCode(), UdsServiceNegativeResponseCode::kPositiveResponse );
   EXPECT_THAT( response.getResponseData(), testing::ElementsAre( 0x01, 0x02, 0x03 ) );
}

///<dt>Description</dt><dd>Test getting the response code from a ServiceResponse. </dd>
TEST( ServiceResponse_UT, getResponseCode )
{
   ServiceResponse response( UdsServiceNegativeResponseCode::kPositiveResponse );

   EXPECT_EQ( response.getResponseCode(), UdsServiceNegativeResponseCode::kPositiveResponse );
}

///<dt>Description</dt><dd>Test modifying the response data in ServiceResponse object with a non-const reference to the response data. </dd>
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

///<dt>Description</dt><dd>Test modifying the response data in ServiceResponse object with a const reference to the response data. </dd>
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
