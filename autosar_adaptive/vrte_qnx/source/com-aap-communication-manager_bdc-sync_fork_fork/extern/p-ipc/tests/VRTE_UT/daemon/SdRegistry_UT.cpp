//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "mockins/pipc/network/Listener.hpp"
#include "mockins/pipc/network/Socket.hpp"

// Units under test
#include "pipc/daemon/SdRegistry.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace daemon;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup SdRegistry_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SdRegistry_UT
///     :id: TS_UT_SdRegistry
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the SD Registry class. It tests various public methods of the class, namely:
///
///         - getting the SD entry
///         - finding an SD entry in the registry
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the class. See extended rationale for more details.
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::daemon::SdEntry \*pipc::daemon::SdRegistry::get(const pipc::session::ProviderId \&key, bool \&created)
///         - equi class testing: applicable. Identified equi classes:
///             - the object is already created
///             - the object is not created yet
/// 
///           In this UT, all the equi classes above are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///     - pipc::daemon::SdEntry \*pipc::daemon::SdRegistry::find(const pipc::session::ProviderId \&key)
///         - equi class testing: applicable. Identified equi classes:
///             - the sd entry is present in the registry
///             - the sd entry is not present in the registry
///
///           In this UT, both equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are tested.
///         - interface testing: applicable. The method's return value is being asserted.
///
///     .. doxygengroup:: SdRegistry_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class SdRegistry_UT : public ::testing::Test
{
public:
    SdRegistry_UT()
    {
    }

    /**
     * @brief SdRegistry.
     *
     * @remark The SdRegistry cannot be made local in the test function because its too big(~20MB).
     */
    SdRegistry sdRegistry;
};

// clang-format off
/// @addtogroup SdRegistry_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic operations of the SdRegistry.**
///
/// **Test Steps**
///     #. Create 2 different session provider IDs with their data and their namespaces.
///         #. Set both data elements to 1 and 2 respectively, for the 2 objects.
///         #. Set both namespaces to 1 and 2 respectively, for the 2 objects.
///
///     #. Call get twice on the first provider, with the flag that indicates if the object was created or not.
///
/// **Expected Result:**
///     #. For a correct session provider ID object, the get method and the creation work accordingly.
///     #. If get is called twice (the first one being for creation) then after the second call the flag of the creation is being reset.
///     #. If the object is created, expect that it's found in the registry. Otherwise, expect that it's not found.
///
/// @endverbatim
// clang-format on
TEST_F(SdRegistry_UT, BasicTests)
{
    session::ProviderId providerId1{1, 1, 1};
    session::ProviderId providerId2{2, 2, 2};

    bool created = false;
    ASSERT_NE(sdRegistry.get(providerId1, created), nullptr);
    ASSERT_TRUE(created);
    ASSERT_NE(sdRegistry.get(providerId1, created), nullptr);
    ASSERT_FALSE(created);

    ASSERT_NE(sdRegistry.find(providerId1), nullptr);
    ASSERT_EQ(sdRegistry.find(providerId2), nullptr);
}

} // namespace daemon_ut
} // namespace test
