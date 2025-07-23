//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================
// Mockins
#include "mockins/pipc/network/Socket.hpp"
// #include "mockins/pipc/session/UserPtpLayer.hpp"

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#define private public
#include "pipc/rte/ProviderEndpoint.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

namespace test
{
namespace rte_ut
{
/// @defgroup ProviderEndpoint_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProviderEndpoint_UT
///     :id: TS_UT_ProviderEndpoint
///     :status: accepted
///     :tests: SC_PIPC_RTE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking the public methods of the ProviderEndpoint class, namely:
///
///         - allocation of the entries
///         - validity of the entries
///
///         The methods are being tested under a scenario in which sockets are disconnected one by one.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different equi classes identified for different methods. See extended rationale.
///         - **boundary testing**: applicable. Inferior limits are reached and tested, see extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The fields of the object after its initialisation are being asserted.
///
///     *Extended test techniques rationale*
///
///     - bool pipc::protocol::EndpointEntry<TEndpoint>::tryAllocate()
///         - equi class testing: not applicable. It just returns the operation ending status (whether the operation completed successfully or not).
///         - boundary testing: not applicable. No numeric values are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     - bool pipc::protocol::EndpointEntry<TEndpoint>::isValid()
///         - equi class testing: applicable. Identified equi classes:
///             - entry is not valid: method returns false (when the upper bound is reached for the reference count or when the lower bound is reached as well)
///             - entry is valid: method returns true
///
///         In this UT, both equi classes are being tested.
///         - boundary testing: applicable. The lower bound is reached when the corresponding socket is disconnected, thus the corresponding underlying flag is being set to false, and the endpoint is not valid anymore.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     .. doxygengroup:: ProviderEndpoint_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ProviderEndpoint_UT : public ::testing::Test
{
public:
    using ProviderEndpoint
        = rte::ProviderEndpoint<4U, protocol::mock::Mock_DefaultLayer, protocol::mock::Mock_DefaultLayer>;

    network::Socket socket0;
    network::Socket socket1;
    ProviderEndpoint endpoint;
};

/// @addtogroup ProviderEndpoint_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Consecutive calls to disconnect the sockets from the current endpoint.**
///
/// **Test Steps**
///     #. Expect that the first 2 sockets do not have a name anymore.
///     #. Start to initialise the entries. Make sure that, at a first step, they were allocated successfully:
///         #. The first entry will the take first socket
///         #. The second entry will take the second socket
///         #. The third entry will take the first socket also.
///
///     #. Disconnect only the second socket. Expect that the provider is informed about this.
///     #. Now check the validity of the entries.
///     #. Disconnect all the remaining entries.
///     #. Now check the validity of the entries again.
///         
/// **Expected Result**
///     #. For the first case above (when only the second socket is being disconnected), expectation is that:
///         #. First entry will remain valid
///         #. Second entry will become invalid (as its socket was disconnected previously)
///         #. Third entry will remain valid
///
/// @endverbatim
TEST_F(ProviderEndpoint_UT, disconnect)
{
    EXPECT_CALL(socket0, getName).WillRepeatedly(Return(pipc::utils::StringView{""}));
    EXPECT_CALL(socket1, getName).WillRepeatedly(Return(pipc::utils::StringView{""}));
    // Set up some endpoint entries to reach all branches
    auto& entries = endpoint.getEndpointEntries();
    // Invalid
    // entries[0]...
    // Valid and socket0
    EXPECT_TRUE(entries[1].tryAllocate());
    entries[1].getEndpoint().getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().socket_ = &socket0;
    // Valid and socket1
    EXPECT_TRUE(entries[2].tryAllocate());
    entries[2].getEndpoint().getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().socket_ = &socket1;
    // Valid and socket0
    EXPECT_TRUE(entries[3].tryAllocate());
    entries[3].getEndpoint().getLayer<static_cast<size_t>(protocol::LayerType::kNetwork)>().socket_ = &socket0;

    // Disconnect only socket1
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(), onNotification_);
    endpoint.disconnect(socket1);
    EXPECT_TRUE(entries[1].isValid());
    EXPECT_FALSE(entries[2].isValid());
    EXPECT_TRUE(entries[3].isValid());

    // Disconnect all remaining endpoints
    EXPECT_CALL(endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>(), onNotification_).Times(2);
    endpoint.disconnect();
    EXPECT_FALSE(entries[1].isValid());
    EXPECT_FALSE(entries[2].isValid());
    EXPECT_FALSE(entries[3].isValid());
}

} // namespace rte_ut
} // namespace test
