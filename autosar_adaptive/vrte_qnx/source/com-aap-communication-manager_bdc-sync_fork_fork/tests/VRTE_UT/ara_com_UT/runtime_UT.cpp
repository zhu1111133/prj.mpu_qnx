/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Common stubs
#include "ara/log/logger.h"

// Unit Under Test
#define private public
#define protected public
#include "ara/com/runtime/runtime.h"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"
// utils for API signature tests
#include "utils/type_traits_utils.hpp"

using namespace ::testing;
using namespace ara::com;

namespace test
{
namespace ara_com_ut
{
/// @defgroup ara_com_runtime_tests ara_com runtime UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: runtime_UT
///     :id: TS_UT_ara_com_runtime
///     :status: accepted
///     :tests: SWS_CM_EXT_00118_1, SC_COM_ARA_COM
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Testing of functions within ara com's runtime header.
///
///     **Test Design**
///
///         GoogleTest that calls the runtime´s header functions.
///
///         .. doxygengroup:: Ara_com_runtime_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class runtime_UT : public Test
{
};

/// @addtogroup Ara_com_runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the API signature of ResolveInstanceIDs**
///
/// **Test Steps**
///  1. Call ResolveInstanceIDs() with ara::core::InstanceSpecifier as parameter.
///
/// **Expected Result:**
///  ResolveInstanceIDs() returns a 'ara::core::Result<ara::com::InstanceIdentifierContainer>'.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00118_1]}
TEST_F(runtime_UT, ApiResolveInstanceIDs)
{
    EXPECT_TRUE((is_same_v<decltype(ara::com::runtime::ResolveInstanceIDs(std::declval<ara::core::InstanceSpecifier>())),
                           ara::core::Result<ara::com::InstanceIdentifierContainer>>));
}

} // namespace ara_com_ut
} // namespace test
