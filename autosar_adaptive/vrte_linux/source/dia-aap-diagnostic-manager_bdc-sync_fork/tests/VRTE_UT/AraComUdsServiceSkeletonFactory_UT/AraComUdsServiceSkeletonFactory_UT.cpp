//! @copyright 2018-2023 ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>

using ::testing::Matcher;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Eq;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using ::testing::SetArgumentPointee;
using ::testing::An;
using ::testing::Test;

#include <dia_ConfigurationItem.h>
#define private   public
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeletonFactory.h>
#undef private
#include <map>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

class AraComUdsServiceSkeletonFactoryMock
   : public AraComUdsServiceSkeletonFactory
{
public:
   AraComUdsServiceSkeletonFactoryMock()
      : AraComUdsServiceSkeletonFactory()
   {
   }

   virtual ~AraComUdsServiceSkeletonFactoryMock()
   {
   }

   std::weak_ptr<AraComUdsServiceSkeleton> getProcessSkeleton()
   {
      return processSkeleton;
   }

   void resetProcessSkeleton()
   {
      processSkeleton.reset();
   }
};

class AraComUdsServiceSkeletonFactory_UT
   : public Test
{
public:
   AraComUdsServiceSkeletonFactory_UT()
   {
   }

   virtual ~AraComUdsServiceSkeletonFactory_UT()
   {
   }

protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }

   bosch::vrte::exm::ExecutionClientExtMock mock_exm;
};

/// Test getSkeleton.
/// The right skeleton for the given identifier and request type is returned.
TEST_F( AraComUdsServiceSkeletonFactory_UT, getSkeleton )
{
   AraComUdsServiceSkeletonFactoryMock factory;

   EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "process_identifier" ) );
   ASSERT_EQ( nullptr, factory.getProcessSkeleton().lock().get() );
   auto udsServiceSkeleton1 = factory.getSkeleton( "identifier", bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );

   ASSERT_NE( nullptr, udsServiceSkeleton1.get() );
   ASSERT_NE( nullptr, factory.getProcessSkeleton().lock().get() );
   auto udsServiceSkeleton2 = factory.getSkeleton( "identifier", bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );

   ASSERT_NE( nullptr, udsServiceSkeleton2.get() );
   ASSERT_EQ( udsServiceSkeleton1.get(), udsServiceSkeleton2.get() );
}

/// Test getSkeleton with empty Process Identifier.
/// Verify that Abort is invoked.
TEST_F( AraComUdsServiceSkeletonFactory_UT, getSkeleton_With_Empty_ProcessIdentifier )
{
   AraComUdsServiceSkeletonFactoryMock factory;

   EXPECT_DEATH(
                  {
                     EXPECT_CALL( mock_exm, GetProcessIdentifier() ).WillOnce( Return( "" ) );
                     ASSERT_EQ( nullptr, factory.getProcessSkeleton().lock().get() );
                     auto udsServiceSkeleton1 = factory.getSkeleton( "identifier", bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );
                  },
      "Could not get process identifier for AraComUdsServiceSkeleton" );
}

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
