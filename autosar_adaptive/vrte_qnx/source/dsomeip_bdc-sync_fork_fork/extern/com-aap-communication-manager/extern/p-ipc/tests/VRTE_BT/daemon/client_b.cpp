//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "DataContainer.hpp"
#include "common.hpp"
#include "pipc/Config.hpp"
#include "pipc/rpc/LoanClientFireAndForget.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"

#include "gtest/gtest.h"
#include <deque>

using namespace pipc;
using namespace pipc::session;

/// @defgroup BT_Daemon_Client_B_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Daemon_Client_B
///     :id: TS_BT_DAEMON_CLIENT_B
///     :status: accepted
///     :tests: SB_EXE_PIPC_DAEMON, SB_LIB_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_req_based, test_interface
///
///     .. doxygengroup:: BT_Daemon_Client_B_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class BT_Daemon_Client_B : public testing::Test
{
};

/// @addtogroup BT_Daemon_Client_B_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register maximum users for single provider with single client**
///
/// **Test Steps**
///
///  #. Wait until client a finished.
///
/// **Expected Result**
///
/// @endverbatim
TEST_F(BT_Daemon_Client_B, registerMaxUsersForProviderSingleClient)
{
    // Synchronize both clients before exit
    barrier.wait();
}

/// @addtogroup BT_Daemon_Client_B_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register maximum users for single provider**
///
/// **Test Steps**
///
///  #. Wait until client a is done with registration.
///  #. Get the runtime instance with name "client_b".
///  #. Create PIPC_MAX_USERS_PER_PROVIDER LoanClientFireAndForget instances.
///  #. Release the created LoanClientFireAndForget instances.
///  #. Wait until client a finished.
///
/// **Expected Result**
///
///     Loan Client FireAndForget instances are successfully registered and
///     their source port is not invalid.
///
/// @endverbatim
TEST_F(BT_Daemon_Client_B, registerMaxUsersForProviderMultiClient)
{
    // Wait until client a has registered and unregistered all users
    barrier.wait();

    auto& runtime = sd::Runtime::GetInstance("client_b");

    ProviderId publisherId{12, 2, 1};
    {
        std::deque<sd::App<rpc::LoanClientFireAndForget<int>>> apps;

        for (std::size_t i = 0; i < PIPC_MAX_USERS_PER_PROVIDER; ++i)
        {
            apps.emplace_back(publisherId, runtime);

            EXPECT_NE(apps.back().getTransportLayer().getSrcPort(), transport::INVALID_PORT);
        }
    }

    // Synchronize both clients before exit
    barrier.wait();
}

/// @addtogroup BT_Daemon_Client_B_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register more than maximum users for single provider**
///
/// **Test Steps**
///
///  #. Wait until client a finished.
///
/// **Expected Result**
///
///     Client A finishes the execution.
///
/// @endverbatim
TEST_F(BT_Daemon_Client_B, registerTooManyUsersForProvider)
{
    // Synchronize both clients before exit
    barrier.wait();
}
