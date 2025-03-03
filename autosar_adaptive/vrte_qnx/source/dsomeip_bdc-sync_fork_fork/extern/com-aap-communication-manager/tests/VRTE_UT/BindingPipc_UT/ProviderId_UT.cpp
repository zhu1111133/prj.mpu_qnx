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
/// @defgroup ProviderId_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProviderId_UT
///     :id: TS_UT_PROVIDERID
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          IpcAndSomeipProviderIdFormat struct.
///
///      **Test Design**
///
///          Call the various member functions of the IpcAndSomeipProviderIdFormat
///          struct.
///
///     .. doxygengroup:: ProviderId_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class ProviderId_UT : public ::testing::Test
{
public:
    const uint16_t serviceId    = 1;
    const InstanceId instanceId = 2;
    const uint16_t componentId  = 3;
    const uint8_t majorVersion  = 4;
};

/// @addtogroup ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call the init functions of IpcAndSomeipProviderIdFormat**
///
/// **Test Steps**
///
///  1. Call init() with all values.
///  2. Call init() with a baseProviderId.
///
/// **Expected Result**
///
///  1. The fields are initialized with the values that were passed.
///
/// @endverbatim
TEST_F(ProviderId_UT, IpcAndSomeipProviderIdFormat_init)
{
    internal::IpcAndSomeipProviderIdFormat format;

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
        pipc::rte::CustomProviderId<internal::IpcAndSomeipProviderIdFormat, 42> baseProviderId{serviceId,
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
