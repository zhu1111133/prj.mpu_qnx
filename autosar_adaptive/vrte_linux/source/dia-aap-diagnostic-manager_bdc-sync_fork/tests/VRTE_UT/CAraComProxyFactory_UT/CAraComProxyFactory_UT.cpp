/**
 * \file       CAraComProxyFactory_UT.cpp
 *
 * \brief      Contains unit tests for class CAraComProxyFactory_UT
 *
 * \details   Component Testing for CAraComProxyFactory_UT Functionality
 *
 * \component  rb-diag
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstdint>

#include "src/bosch/vrte/dia/rb_diag_eventmanagement/ara_com/CAraComProxyFactory.h"

using ::testing::Test;
using ::testing::_;

using CAraComProxyFactory = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::CAraComProxyFactory;


class CAraComProxyFactory_UT
   : public Test
{
protected:
   com::ComMockDelegatee m_comMock;
};

// Test that getProxyHandle properly calls the ::com APIs and returns a handle
TEST_F( CAraComProxyFactory_UT, getProxyHandle )
{
   ara::com::InstanceIdentifier identifier { "Foo" };
   constexpr std::uint32_t      TEST_ID { 42 };

   EXPECT_CALL( m_comMock, SetDeploymentType( identifier, ara::com::DeploymentType::IPC ) ).WillOnce(
      [](auto& f_identifier, auto f_deploymentType)
   {
      f_identifier.deploymentType_ = f_deploymentType;
      f_identifier.id_             = TEST_ID;
   } );

   auto handle = CAraComProxyFactory::getProxyHandle( identifier );

   EXPECT_EQ( handle.getDeploymentType(), ara::com::DeploymentType::IPC );
   EXPECT_EQ( static_cast<std::uint32_t>( handle ), TEST_ID );
}

// Test that getProxyHandleAsync returns a ready future containing a proper handle
TEST_F( CAraComProxyFactory_UT, getProxyHandleAsync )
{
   ara::com::InstanceIdentifier identifier { "Bar" };
   constexpr std::uint32_t      TEST_ID { 1000 };

   ON_CALL( m_comMock, SetDeploymentType( identifier, ara::com::DeploymentType::IPC ) ).WillByDefault(
      [](auto& f_identifier, auto f_deploymentType)
   {
      f_identifier.deploymentType_ = f_deploymentType;
      f_identifier.id_             = TEST_ID;
   } );

   auto handleFuture = CAraComProxyFactory::getProxyHandleAsync( identifier );

   EXPECT_TRUE( handleFuture.is_ready() );

   auto handle = handleFuture.get();

   EXPECT_EQ( handle.getDeploymentType(), ara::com::DeploymentType::IPC );
   EXPECT_EQ( static_cast<std::uint32_t>( handle ), TEST_ID );
}
