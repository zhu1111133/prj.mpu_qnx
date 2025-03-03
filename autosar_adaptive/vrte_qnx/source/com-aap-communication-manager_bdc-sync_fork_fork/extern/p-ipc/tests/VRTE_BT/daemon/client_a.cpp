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

/// @defgroup BT_Daemon_Client_A_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Daemon_Client_A
///     :id: TS_BT_DAEMON_CLIENT_A
///     :status: accepted
///     :tests: SB_EXE_PIPC_DAEMON, SB_LIB_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_req_based, test_interface
///
///     .. doxygengroup:: BT_Daemon_Client_A_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class BT_Daemon_Client_A : public testing::Test
{
};

/// @addtogroup BT_Daemon_Client_A_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register maximum users for single provider with single client**
///
/// **Test Steps**
///
///  #. Get the runtime instance with name "client_a".
///  #. Create PIPC_MAX_USERS_PER_PROVIDER LoanClientFireAndForget instances.
///  #. Release the created LoanClientFireAndForget instances.
///  #. Create PIPC_MAX_USERS_PER_PROVIDER LoanClientFireAndForget instances.
///  #. Release the created LoanClientFireAndForget instances.
///  #. Wait until client b finished.
///
/// **Expected Result**
///
///  The registration of the LoanClientFireAndForget instances succeeded by
///  checking the source port against INVALID_PORT.
///
/// @endverbatim
TEST_F(BT_Daemon_Client_A, registerMaxUsersForProviderSingleClient)
{
    auto& runtime = sd::Runtime::GetInstance("client_a");

    ProviderId publisherId{12, 2, 1};
    {
        std::deque<sd::App<rpc::LoanClientFireAndForget<int>>> apps;

        for (std::size_t i = 0; i < PIPC_MAX_USERS_PER_PROVIDER; ++i)
        {
            apps.emplace_back(publisherId, runtime);

            EXPECT_NE(apps.back().getTransportLayer().getSrcPort(), transport::INVALID_PORT);
        }
    }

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

/// @addtogroup BT_Daemon_Client_A_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register maximum users for single provider with multiple clients**
///
/// **Test Steps**
///
///  #. Get the runtime instance with name "client_a".
///  #. Create PIPC_MAX_USERS_PER_PROVIDER LoanClientFireAndForget instances.
///  #. Release the created LoanClientFireAndForget instances.
///  #. Notify client b.
///  #. Wait until client b finished.
///
/// **Expected Result**
///
///  The registration of the LoanClientFireAndForget instances succeeded by
///  checking the source port against INVALID_PORT.
///
/// @endverbatim
TEST_F(BT_Daemon_Client_A, registerMaxUsersForProviderMultiClient)
{
    auto& runtime = sd::Runtime::GetInstance("client_a");

    ProviderId publisherId{12, 2, 1};
    {
        std::deque<sd::App<rpc::LoanClientFireAndForget<int>>> apps;

        for (std::size_t i = 0; i < PIPC_MAX_USERS_PER_PROVIDER; ++i)
        {
            apps.emplace_back(publisherId, runtime);

            EXPECT_NE(apps.back().getTransportLayer().getSrcPort(), transport::INVALID_PORT);
        }
    }

    // Notify client b
    barrier.wait();

    // Synchronize both clients before exit
    barrier.wait();
}

/// @addtogroup BT_Daemon_Client_A_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Register more than maximum users for single provider**
///
/// **Test Steps**
///
///  #. Get the runtime instance with name "client_a".
///  #. Create PIPC_MAX_USERS_PER_PROVIDER LoanClientFireAndForget instances.
///  #. Create another LoanClientFireAndForget instance.
///  #. Wait until client b finished.
///
/// **Expected Result**
///
///  #. The registration of the first LoanClientFireAndForget instances succeeded by checking the source port against
///     INVALID_PORT.
///  #. The registration of the last LoanClientFireAndForget instance failed by checking the source port against
///     INVALID_PORT.
///
/// @endverbatim
TEST_F(BT_Daemon_Client_A, registerTooManyUsersForProvider)
{
    auto& runtime = sd::Runtime::GetInstance("client_a");

    ProviderId publisherId{12, 2, 1};
    {
        std::deque<sd::App<rpc::LoanClientFireAndForget<int>>> apps;

        for (std::size_t i = 0; i < PIPC_MAX_USERS_PER_PROVIDER; ++i)
        {
            apps.emplace_back(publisherId, runtime);

            EXPECT_NE(apps.back().getTransportLayer().getSrcPort(), transport::INVALID_PORT);
        }

        apps.emplace_back(publisherId, runtime);

        EXPECT_EQ(apps.back().getTransportLayer().getSrcPort(), transport::INVALID_PORT);
    }
    // Synchronize both clients before exit
    barrier.wait();
}
