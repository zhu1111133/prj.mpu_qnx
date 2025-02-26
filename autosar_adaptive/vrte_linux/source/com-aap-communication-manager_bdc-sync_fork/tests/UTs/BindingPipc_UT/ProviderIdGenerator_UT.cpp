//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

#include "binding_pipc/ProviderIdGenerator.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com::binding_pipc;

namespace com
{
namespace binding_pipc
{
namespace testing
{
class ProviderIdGenerator_UT : public ::testing::Test
{
public:
    const uint16_t serviceId    = 1;
    const uint16_t instanceId   = 2;
    const uint8_t majorVersion  = 4;
    const uint32_t minorVersion = 5;
    const uint16_t methodId = 7;
    const uint16_t eventId  = 8;
};

/** @test Call Generate. */
TEST_F(ProviderIdGenerator_UT, Generate)
{
    config::InstanceId instanceId{43U};
    com::config::someip::DeploymentContext someIpContext{"test",
                                                         static_cast<uint16_t>(instanceId),
                                                         serviceId,
                                                         majorVersion};
    com::config::someip::Method methodCfgSomeIp{"test", methodId, 5, 6};
    com::config::someip::Event eventCfgSomeIp{"test", eventId, 8, false, ara::com::TransportLayerProtocolEnum::TCP, 9};
    pipc::session::ProviderId methodPoviderId = ProviderIdGenerator::Generate(someIpContext, methodCfgSomeIp);
    auto format                               = reinterpret_cast<internal::SomeIpProviderIdFormat*>(&methodPoviderId);
    EXPECT_EQ(format->serviceId, serviceId);
    EXPECT_EQ(format->instanceId, instanceId);
    EXPECT_EQ(format->componentId, methodId);
    EXPECT_EQ(format->majorVersion, majorVersion);
    pipc::session::ProviderId eventPoviderId = ProviderIdGenerator::Generate(someIpContext, eventCfgSomeIp);
    format                                   = reinterpret_cast<internal::SomeIpProviderIdFormat*>(&eventPoviderId);
    EXPECT_EQ(format->serviceId, serviceId);
    EXPECT_EQ(format->instanceId, instanceId);
    EXPECT_EQ(format->componentId, eventId | 0x8000U);
    EXPECT_EQ(format->majorVersion, majorVersion);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
