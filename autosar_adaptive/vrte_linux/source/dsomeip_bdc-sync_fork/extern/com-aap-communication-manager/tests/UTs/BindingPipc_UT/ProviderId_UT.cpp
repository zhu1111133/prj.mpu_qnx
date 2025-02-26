//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

#include "binding_pipc/ProviderId.hpp"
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
class ProviderId_UT : public ::testing::Test
{
public:
    const uint16_t serviceId    = 1;
    const uint16_t instanceId   = 2;
    const uint16_t componentId  = 3;
    const uint8_t majorVersion  = 4;
};

/** @test Call the init functions of SomeIpProviderIdFormat. */
TEST_F(ProviderId_UT, SomeIpProviderIdFormat_init)
{
    internal::SomeIpProviderIdFormat format;

    // Init with all values
    {
        format.init(serviceId, instanceId, componentId, majorVersion);
        EXPECT_EQ(format.serviceId, serviceId);
        EXPECT_EQ(format.instanceId, instanceId);
        EXPECT_EQ(format.componentId, componentId);
        EXPECT_EQ(format.majorVersion, majorVersion);
    }

    // Init with a baseProviderId
    {
        pipc::rte::CustomProviderId<internal::SomeIpProviderIdFormat, 42> baseProviderId{serviceId,
                                                                                         instanceId,
                                                                                         componentId,
                                                                                         majorVersion};
        format.init(baseProviderId, 10);
        EXPECT_EQ(format.serviceId, serviceId);
        EXPECT_EQ(format.instanceId, instanceId);
        EXPECT_EQ(format.componentId, 10);
        EXPECT_EQ(format.majorVersion, majorVersion);
    }
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
