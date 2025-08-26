//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// © 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include "mockins/pipc/sd/Runtime.hpp"

#include "ClientFlatConfig.cpp"

#include "gtest/gtest.h"

using namespace ::testing;

/// @page CT_ClientFlatbufferReader_app2
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ClientFlatbufferReader_app2
///     :id: TS_CT_ClientFlatbufferReader_app2
///     :status: accepted
///     :tests: SWS_CM_EXT_00403, SWS_CM_EXT_00211, SC_COM_CONFIG_CLIENT_FLATCFG
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that Client flatcfg.bin contains the correct information.
///
///
///     **Test Design**
///
///         Call com::config::ClientFlatConfig API to resolve the InstanceSpecifiers.
///         Compare the Flatbuffer instances with the expected instance.
///
///     .. doxygenpage:: CT_ClientFlatbufferReader_app2_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

// clang-format off
/// @page CT_ClientFlatbufferReader_app2_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ======================================== ========================================================================================
/// Case      Test Case                                Expected result
/// ========= ======================================== ========================================================================================
///     1     Compare InstanceSpecifier information.   The Client flatcfg.bin contains the same InstanceSpecifiers as configured in .arxmls
/// ========= ======================================== ========================================================================================
///
/// **Test Steps**
///     1. Call com::config::ClientFlatConfig::ResolveInstanceIDs().
///     2. Compare that the return is correct.
///    
/// @endverbatim
/// @}
// clang-format on
namespace clientflatbuffer
{
TEST(CT_ClientFlatbufferReader_app2, TestResolveInstanceId)
{
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize(0U)).Times(1);
    auto instance         = com::config::ClientFlatConfig::GetInstance();
    auto resultProvided1  = instance.ResolveInstanceIDs(
        ara::core::InstanceSpecifier("exec2/app2_rootSwComp/SwComponent_1/SwComponent_3/pp_TestInterface1"));
    ASSERT_TRUE(resultProvided1.HasValue());
    auto resolveProvided1 = resultProvided1.Value();
    auto resultProvided2  = instance.ResolveInstanceIDs(
        ara::core::InstanceSpecifier("exec2/app2_rootSwComp/SwComponent_2/pp_TestInterface1"));
    ASSERT_TRUE(resultProvided2.HasValue());
    auto resolveProvided2 = resultProvided2.Value();
    auto resultRequired1  = instance.ResolveInstanceIDs(
        ara::core::InstanceSpecifier("exec2/app2_rootSwComp/SwComponent_1/SwComponent_3/rp_TestInterface2"));
    ASSERT_TRUE(resultRequired1.HasValue());
    auto resolveRequired1 = resultRequired1.Value();
    auto resultRequired2  = instance.ResolveInstanceIDs(
        ara::core::InstanceSpecifier("exec2/app2_rootSwComp/SwComponent_2/rp_TestInterface2"));
    ASSERT_TRUE(resultRequired2.HasValue());
    auto resolveRequired2 = resultRequired2.Value();

    ASSERT_EQ(resolveProvided1.size(), 1);
    ASSERT_EQ(resolveProvided2.size(), 1);
    ASSERT_EQ(resolveRequired1.size(), 1);
    ASSERT_EQ(resolveRequired2.size(), 1);

    ara::com::InstanceIdentifier someipProvided1("someip:88:11");
    ara::com::InstanceIdentifier someipProvided2("someip:99:11");
    ara::com::InstanceIdentifier someipRequired1("someip:any:12");
    ara::com::InstanceIdentifier someipRequired2("someip:123:12");

    EXPECT_EQ(resolveProvided1[0], someipProvided1);
    EXPECT_EQ(resolveProvided2[0], someipProvided2);
    EXPECT_EQ(resolveRequired1[0], someipRequired1);
    EXPECT_EQ(resolveRequired2[0], someipRequired2);
}

// clang-format off
/// @page CT_ClientFlatbufferReader_app2_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ============================================== ========================================================================================
/// Case      Test Case                                      Expected result
/// ========= ============================================== ========================================================================================
///     1     Verify the default size for the thread pool.   The default size should be 0.
/// ========= ============================================== ========================================================================================
///
/// **Test Steps**
///     1. Call com::config::ClientFlatConfig::getThreadPoolSize().
///     2. Check if the value is correct.
///    
/// @endverbatim
/// @}
// clang-format on
TEST(CT_ClientFlatbufferReader_app2, checkDefaultThreadPoolSize)
{
    auto instance         = com::config::ClientFlatConfig::GetInstance();
    EXPECT_EQ(instance.getThreadPoolSize(), 0U);
}
} // namespace clientflatbuffer
