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
///
/// @defgroup ara_com_runtime_tests ara_com runtime UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: runtime_UT
///     :id: TS_UT_ara_com_runtime
///     :status: accepted
///     :tests: SWS_CM_00118, SC_COM_ARA_COM
///
///         **Test Design**
///
///            Testing of functions within ara com's runtime.h header.
///
///         .. doxygengroup:: ara_com_runtime_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class runtime_UT : public Test
{
};

/// @addtogroup ara_com_runtime_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the API signature of ResolveInstanceIDs**
///
/// **Test Steps**
///
///  1. Check the API signature of ResolveInstanceIDs
///
/// **Expected Result:**
///
///  ResolveInstanceIDs has one argument of type 'ara::core::InstanceSpecifier'.
///  It returns a 'ara::core::Result<ara::com::InstanceIdentifierContainer>'.
///
/// @endverbatim
//@ID{[SWS_CM_00118]}
TEST_F(runtime_UT, ApiResolveInstanceIDs)
{
    EXPECT_TRUE((is_same_v<decltype(ara::com::runtime::ResolveInstanceIDs(std::declval<ara::core::InstanceSpecifier>())),
                           ara::core::Result<ara::com::InstanceIdentifierContainer>>));
}

} // namespace ara_com_ut
} // namespace test
