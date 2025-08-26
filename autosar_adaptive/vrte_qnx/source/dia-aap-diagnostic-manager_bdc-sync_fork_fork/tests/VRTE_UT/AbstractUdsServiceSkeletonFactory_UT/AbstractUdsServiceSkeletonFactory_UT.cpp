//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "AraComUdsServiceSkeletonFactoryMock.h"

#include <bosch/vrte/dia/rb_diag_udsservices/AbstractUdsServiceSkeletonFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComUdsServiceSkeletonFactory.h>

#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;

bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory::AraComUdsServiceSkeletonFactory()
   : bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory()
{
}

std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceSkeleton> bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComUdsServiceSkeletonFactory::getSkeleton( const ara::core::InstanceSpecifier& f_instanceSpecifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType )
{
   return AraComUdsServiceSkeletonFactoryMock::GetDelegatee().getSkeleton( f_instanceSpecifier, f_requestType );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: AbstractUdsServiceSkeletonFactory_UT
///    :id: AbstractUdsServiceSkeletonFactory_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * AbstractUdsServiceSkeletonFactory& AbstractUdsServiceSkeletonFactory::getConcreteFactory()
///         *Test techniques rationale:*
///            * the method does not have any input parameters, therefore equivalence classes/boundary test technique could not be applied.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

/// Test method AbstractUdsServiceSkeletonFactory::getConcreteFactory
TEST( AbstractUdsServiceSkeletonFactory_UT, getConcreteFactory )
{
   AraComUdsServiceSkeletonFactoryMock araComUdsServiceSkeletonFactoryMock;

   EXPECT_CALL( araComUdsServiceSkeletonFactoryMock, getSkeleton( _, _ ) ).WillOnce( Return( nullptr ) );

   auto&                        serviceSkeletonFactory = bosch::vrte::dia::rb_diag_udsservices::AbstractUdsServiceSkeletonFactory::getConcreteFactory();
   ara::core::InstanceSpecifier instanceSpecifier { "InstanceSpecifier" };

   ASSERT_EQ( nullptr, serviceSkeletonFactory.getSkeleton( instanceSpecifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier ) );
}
