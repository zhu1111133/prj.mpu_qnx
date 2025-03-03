//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#define private   public
#include <dia/vrteplugin/rbdiag/udsservices/UdsServiceRequest.h>
#undef private

using ::testing::Eq;
using ::testing::Return;
using ::testing::An;
using ::testing::Test;

class UdsServiceRequest_UT
   : public Test
{
protected:
   virtual void SetUp()
   {
      pUdsServiceReq = std::make_unique<dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( requestData ) );
      EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, pUdsServiceReq->m_type );
      EXPECT_EQ( 0xAA, pUdsServiceReq->m_data[0] );
   }

   virtual void TearDown()
   {
      pUdsServiceReq.reset();
      pUdsServiceReq = nullptr;
   }

   std::unique_ptr<dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest> pUdsServiceReq;
   std::array<const std::uint8_t, 1>                                        requestData { 0xAA };
};

/// Test for getType
/// Verify that getType() return type which is set while constructing the object.
TEST_F( UdsServiceRequest_UT, test_getType )
{
   EXPECT_EQ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, pUdsServiceReq->getType() );
}

/// Test for getData
/// Verify that getData() return data buffer which is set while constructing the object.
TEST_F( UdsServiceRequest_UT, test_getData )
{
   EXPECT_EQ( 0xAA, ( pUdsServiceReq->getData() )[0] );
}

/// Test for getMessage
/// Verify that getMessage() return pointer to ukernel::Message which is set while constructing object.
TEST_F( UdsServiceRequest_UT, test_getMessage )
{
   const auto                                              message { std::make_shared<dia::ukernel::Message>() };
   dia::vrteplugin::rbdiag::udsservices::UdsServiceRequest udsServiceReq( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, requestData, message );

   ASSERT_EQ( message.get(), ( udsServiceReq.getMessage().get() ) );
}
