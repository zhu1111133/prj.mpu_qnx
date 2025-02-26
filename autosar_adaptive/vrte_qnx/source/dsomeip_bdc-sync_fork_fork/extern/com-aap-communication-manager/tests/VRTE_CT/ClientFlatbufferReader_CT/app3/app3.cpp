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

/// @page CT_ClientFlatbufferReader_app3
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ClientFlatbufferReader_app3
///     :id: TS_CT_ClientFlatbufferReader_app3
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
///     .. doxygenpage:: CT_ClientFlatbufferReader_app3_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

// clang-format off
/// @page CT_ClientFlatbufferReader_app3_TestCases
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
TEST(CT_ClientFlatbufferReader_app3, TestResolveInstanceId)
{
    EXPECT_CALL(pipc::sd::Runtime::GetInstance(), setConnectionThreadPoolSize(0U)).Times(1);
    auto instance        = com::config::ClientFlatConfig::GetInstance();
    auto resolveProvided = instance
                               .ResolveInstanceIDs(ara::core::InstanceSpecifier(
                                   "exec3/app3_rootSwComp/SwComponent_3/pp_TestInterface1"))
                               .Value();
    auto resolveRequiredResult = instance.ResolveInstanceIDs(
        ara::core::InstanceSpecifier("exec3/app3_rootSwComp/SwComponent_3/rp_TestInterface2"));
    ASSERT_TRUE(resolveRequiredResult.HasValue());
    auto resolveRequired = resolveRequiredResult.Value();

    ASSERT_EQ(resolveProvided.size(), 1);
    ASSERT_EQ(resolveRequired.size(), 1);

    ara::com::InstanceIdentifier someipProvided("someip:100:11");
    ara::com::InstanceIdentifier someipRequired("someip:any:12");

    EXPECT_EQ(resolveProvided[0], someipProvided);
    EXPECT_EQ(resolveRequired[0], someipRequired);
}
} // namespace clientflatbuffer
