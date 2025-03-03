//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeletonFactory.h>

#include <gtest/gtest.h>
#include <mock_delegatee.h>

using ::testing::_;
using ::testing::Return;

class AraComUdsServiceSkeletonFactoryMock
   : public MockDelegatee<AraComUdsServiceSkeletonFactoryMock>
{
public:
   static inline const char* GetMockName()
   {
      return "AraComUdsServiceSkeletonFactoryMock";
   }

   static AraComUdsServiceSkeletonFactoryMock& GetDelegatee()
   {
      return MockDelegatee<AraComUdsServiceSkeletonFactoryMock>::GetDelegatee();
   }

   MOCK_METHOD( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton>, getSkeleton, ( const ara::core::InstanceSpecifier&, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType ) );
};

bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory::AraComUdsServiceSkeletonFactory()
   : bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory()
{
}

std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton> bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory::getSkeleton( const ara::core::InstanceSpecifier& f_instanceSpecifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType )
{
   return AraComUdsServiceSkeletonFactoryMock::GetDelegatee().getSkeleton( f_instanceSpecifier, f_requestType );
}

// Test method AbstractUdsServiceSkeletonFactory::getConcreteFactory
TEST( AbstractUdsServiceSkeletonFactory, getConcreteFactory )
{
   AraComUdsServiceSkeletonFactoryMock araComUdsServiceSkeletonFactoryMock;

   EXPECT_CALL( araComUdsServiceSkeletonFactoryMock, getSkeleton( _, _ ) ).WillOnce( Return( nullptr ) );

   auto&                        serviceSkeletonFactory = bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory::getConcreteFactory();
   ara::core::InstanceSpecifier instanceSpecifier { "InstanceSpecifier" };

   ASSERT_EQ( nullptr, serviceSkeletonFactory.getSkeleton( instanceSpecifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
}
