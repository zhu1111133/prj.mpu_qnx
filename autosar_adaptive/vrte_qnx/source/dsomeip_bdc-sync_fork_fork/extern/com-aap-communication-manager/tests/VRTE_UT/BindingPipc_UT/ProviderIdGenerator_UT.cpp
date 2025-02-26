//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

#include "Configs.hpp"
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
/// @defgroup ProviderIdGenerator_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ProviderIdGenerator_UT
///     :id: TS_UT_PROVIDERIDGENERATOR
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          ProviderIdGenerator class.
///
///      **Test Design**
///
///          Call the various member functions of the ProviderIdGenerator class.
///
///     .. doxygengroup:: ProviderIdGenerator_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class ProviderIdGenerator_UT : public ::testing::Test
{
public:
    ProviderIdGenerator_UT()
    {
        commonExpects();
    }

    const uint16_t serviceId    = 1;
    const InstanceId instanceId = 2;
    const uint8_t majorVersion  = 4;
    const uint32_t minorVersion = 5;
    const uint16_t methodId     = 7;
    const uint16_t eventId      = 8;
};

/// @addtogroup ProviderIdGenerator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call Generate**
///
/// **Test Steps**
///
///  1. Call Generate() with a method configuration.
///  2. Call Generate() with an event configuration.
///
/// **Expected Result**
///
///  1. The fields of the returned ProviderId are set according to the
///     arguments.
///
/// @endverbatim
TEST_F(ProviderIdGenerator_UT, Generate)
{
    contextSomeIp.instanceId                  = 2;
    pipc::session::ProviderId methodPoviderId = ProviderIdGenerator::Generate(contextSomeIp, methodCfgSomeIp);
    auto format = reinterpret_cast<internal::IpcAndSomeipProviderIdFormat*>(&methodPoviderId);
    EXPECT_EQ(format->serviceId, serviceId);
    EXPECT_EQ(format->instanceId, instanceId);
    EXPECT_EQ(format->componentId, methodId);
    EXPECT_EQ(format->majorVersion, majorVersion);
    pipc::session::ProviderId eventPoviderId = ProviderIdGenerator::Generate(contextSomeIp, eventCfgSomeIp);
    format = reinterpret_cast<internal::IpcAndSomeipProviderIdFormat*>(&eventPoviderId);
    EXPECT_EQ(format->serviceId, serviceId);
    EXPECT_EQ(format->instanceId, instanceId);
    EXPECT_EQ(format->componentId, eventId | 0x8000U);
    EXPECT_EQ(format->majorVersion, majorVersion);
}

/// @addtogroup ProviderIdGenerator_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Call Generate with instance ID larger than size of 16bit**
///
/// **Test Steps**
///
///  1. Call ImplicitIPC Generate() with an event and a method configuration, with instance ID 65537.
///
/// **Expected Result**
///
///  1. The instance ID is not rounded to 1, stays 65537.
///
/// @endverbatim
TEST_F(ProviderIdGenerator_UT, Generate_InstanceID_Over_16bit)
{
    contextImplicit.instanceId                         = 65537;
    pipc::session::ProviderId implicitMethodProviderId = ProviderIdGenerator::Generate(contextImplicit,
                                                                                       methodCfgImplicit);
    auto implicitFormat = reinterpret_cast<pipc::rte::ProviderIdFormat*>(&implicitMethodProviderId);
    EXPECT_EQ(implicitFormat->instanceId, 65537);

    pipc::session::ProviderId implicitEventProviderId = ProviderIdGenerator::Generate(contextImplicit, eventCfgImplicit);
    implicitFormat = reinterpret_cast<pipc::rte::ProviderIdFormat*>(&implicitEventProviderId);
    EXPECT_EQ(implicitFormat->instanceId, 65537);
}

} // namespace testing
} // namespace binding_pipc
} // namespace com
