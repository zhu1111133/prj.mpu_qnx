//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <cstdint>
#include "src/bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h"

using ::testing::Test;
using ::testing::_;
using ::testing::Return;

using CAraComProxyFactory = bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: CAraComProxyFactory_UT
///    :id: CAraComProxyFactory_UT
///    :status: accepted
///
///   Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///   =================================================================================================
///
///      * CAraComProxyFactory::getProxyHandle(const ara::com::InstanceIdentifier& f_instanceIdentifier)
///         * Input: f_instanceIdentifier[ara::com::InstanceIdentifier&]
///            * Any: getProxyHandle_InstanceIdentifier_success
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComProxyFactory::getProxyHandles(const ara::core::InstanceSpecifier& f_instanceSpecifier)
///         * Input: instanceIds[ara::core::Result<ara::com::InstanceIdentifierContainer>]
///            * no_value: getProxyHandles_InstanceSpecifier_ResolveInstanceIDs_error
///            * empty_list: getProxyHandles_InstanceSpecifier_empty_list_of_instance_identifiers
///            * non_empty_list: getProxyHandles_InstanceSpecifier_non_empty_list_of_instance_identifiers
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * CAraComProxyFactory::getSingleProxyHandle(const ara::core::InstanceSpecifier& f_instanceSpecifier)
///         * Input: serviceHandles [ara::core::Vector<::com::ServiceHandle>]
///            * empty_list: getSingleProxyHandle_empty_list_of_instance_identifiers
///            * non_empty_list_with_one_instanceId: getSingleProxyHandle_non_empty_list_of_one_instance_identifiers
///            * non_empty_list_with_more_than_one_instanceIds: getSingleProxyHandle_non_empty_list_of_more_than_one_instance_identifiers
///
///         *Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///@endverbatim

class CAraComProxyFactory_UT
   : public Test
{
public:
   virtual ~CAraComProxyFactory_UT() = default;

   ara::com::runtime::araComRuntimeMock m_runtimeMock;
};

/// Verify that getProxyHandle properly calls the ::com APIs and returns a handle.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getProxyHandle_InstanceIdentifier_success )
{
   constexpr std::uint32_t      INSTANCE_ID { 100U };
   constexpr std::uint16_t      SERVICE_ID { 1U };
   constexpr std::uint16_t      SERVICE_ID_DUMMY { 0U };
   ara::com::InstanceIdentifier identifier { INSTANCE_ID, SERVICE_ID };

   auto handle { CAraComProxyFactory::getProxyHandle( identifier ) };

   EXPECT_EQ( handle.getInstanceId(), INSTANCE_ID );
   EXPECT_EQ( handle.getServiceId(), SERVICE_ID_DUMMY );
   EXPECT_EQ( handle.getDeploymentType(), ara::com::NetworkBindingEnum::IMPLICIT );
}

/// Verify that getProxyHandles properly calls the ::com APIs and aborts if the InstanceSpecifier cannot be resolved.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getProxyHandles_InstanceSpecifier_ResolveInstanceIDs_error )
{
   ara::core::InstanceSpecifier specifier { "context0/context1/contextN/myPortName" };

   EXPECT_DEATH(
   {
      EXPECT_CALL( m_runtimeMock, ResolveInstanceIDs( specifier ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromError( ara::com::ComErrc::kInstanceIDCouldNotBeResolved ) ) );
      auto handles { CAraComProxyFactory::getProxyHandles( specifier ) };
   }, "ResolveInstanceIDs failed !" );
}

/// Verify that getProxyHandles properly calls the ::com APIs and returns an empty list of instance identifiers.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getProxyHandles_InstanceSpecifier_empty_list_of_instance_identifiers )
{
   ara::core::InstanceSpecifier          specifier { "context0/context1/contextN/myPortName" };
   ara::com::InstanceIdentifierContainer container {};

   EXPECT_CALL( m_runtimeMock, ResolveInstanceIDs( specifier ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );
   auto handles = CAraComProxyFactory::getProxyHandles( specifier );

   EXPECT_EQ( handles.size(), 0U );
}

/// Verify that getProxyHandles properly calls the ::com APIs and returns a list of instance identifiers.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getProxyHandles_InstanceSpecifier_non_empty_list_of_instance_identifiers )
{
   ara::core::InstanceSpecifier          specifier { "context0/context1/contextN/myPortName" };
   ara::com::InstanceIdentifierContainer container {};
   ara::com::InstanceIdentifier          identifier { 100U, 1U, ara::com::NetworkBindingEnum::IPC };//create instance identifier from instance, and service id and deployment type
   ara::com::InstanceIdentifier          identifier1 { 101U, 2U, ara::com::NetworkBindingEnum::IPC };

   container.emplace_back( identifier );
   container.emplace_back( identifier1 );

   EXPECT_CALL( m_runtimeMock, ResolveInstanceIDs( specifier ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );
   auto handles { CAraComProxyFactory::getProxyHandles( specifier ) };

   EXPECT_EQ( handles.size(), 2U );
   EXPECT_EQ( handles[0].getInstanceId(), 100U );
   EXPECT_EQ( handles[0].getServiceId(), 1U );
   EXPECT_EQ( handles[0].getDeploymentType(), ara::com::NetworkBindingEnum::IPC );

   EXPECT_EQ( handles[1].getInstanceId(), 101U );
   EXPECT_EQ( handles[1].getServiceId(), 2U );
   EXPECT_EQ( handles[1].getDeploymentType(), ara::com::NetworkBindingEnum::IPC );
}

/// Verify that the function getSingleProxyHandle correctly invokes the ::com APIs and aborts if list of instance identifiers is empty.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getSingleProxyHandle_empty_list_of_instance_identifiers )
{
   ara::core::InstanceSpecifier          specifier { "context0/context1/contextN/myPortName" };
   ara::com::InstanceIdentifierContainer container {};

   EXPECT_DEATH(
   {
      EXPECT_CALL( m_runtimeMock, ResolveInstanceIDs( specifier ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );
      auto handles { CAraComProxyFactory::getSingleProxyHandle( specifier ) };
   }, "No instance IDs found !" );
}

/// Verify that the function getSingleProxyHandle correctly invokes the ::com APIs and, when there is only one item in the container, it returns the first instance identifier.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getSingleProxyHandle_non_empty_list_of_one_instance_identifiers )
{
   ara::core::InstanceSpecifier          specifier { "context0/context1/contextN/myPortName" };
   ara::com::InstanceIdentifierContainer container {};
   ara::com::InstanceIdentifier          identifier { 100U, 1U, ara::com::NetworkBindingEnum::IPC };//create instance identifier from instance, and service id and deployment type

   container.emplace_back( identifier );

   EXPECT_CALL( m_runtimeMock, ResolveInstanceIDs( specifier ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );
   auto handle { CAraComProxyFactory::getSingleProxyHandle( specifier ) };

   EXPECT_EQ( handle.getInstanceId(), 100U );
   EXPECT_EQ( handle.getServiceId(), 1U );
   EXPECT_EQ( handle.getDeploymentType(), ara::com::NetworkBindingEnum::IPC );
}

/// Verify that the function getSingleProxyHandle correctly invokes the ::com APIs and even there are more than one items in the container, it returns the first instance identifier.
///
/// Test Methods:
/// test_equi_class
TEST_F( CAraComProxyFactory_UT, getSingleProxyHandle_non_empty_list_of_more_than_one_instance_identifiers )
{
   ara::core::InstanceSpecifier          specifier { "context0/context1/contextN/myPortName" };
   ara::com::InstanceIdentifierContainer container {};
   ara::com::InstanceIdentifier          identifier { 100U, 1U, ara::com::NetworkBindingEnum::IPC };//create instance identifier from instance, and service id and deployment type
   ara::com::InstanceIdentifier          identifier1 { 101U, 2U, ara::com::NetworkBindingEnum::IPC };

   container.emplace_back( identifier );
   container.emplace_back( identifier1 );

   EXPECT_CALL( m_runtimeMock, ResolveInstanceIDs( specifier ) ).WillOnce( Return( ara::core::Result<ara::com::InstanceIdentifierContainer>::FromValue( container ) ) );
   auto handle { CAraComProxyFactory::getSingleProxyHandle( specifier ) };

   EXPECT_EQ( handle.getInstanceId(), 100U );
   EXPECT_EQ( handle.getServiceId(), 1U );
   EXPECT_EQ( handle.getDeploymentType(), ara::com::NetworkBindingEnum::IPC );
}
