//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Unit Under test
#define private public
#define protected public
#include "pipc/sd/ProcConnectionListener.hpp"
#undef protected
#undef private

// Mocks
#include "mocks/pipc/network/Mock_MsgReceiver.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace sd;
using namespace network;
using namespace ::testing;

namespace test
{
namespace sd_ut
{
// clang-format off
/// @defgroup ProcConnectionListener_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcConnectionListener_UT
///     :id: TS_UT_ProcConnectionListener
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_interface, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check ProcConnectionListener's public class functions.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present.
///         - **interface testing** applicable, the public functions of ProcConnectionListener class are tested.
///
///     **Extended test techniques rationale**
///
///         - void pipc::sd::ProcConnectionListener::init()
///             - equivalence classes testing: not applicable, the function only updates the state value
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         - void pipc::sd::ProcConnectionListener::stop()
///             - equivalence classes testing: applicable, tested in different states of the ListenerThread object
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         - static void pipc::sd::ProcConnectionListener::Listen(ProcConnectionListener& obj)
///             - equivalence classes testing: not applicable, the function only do a redirection to the base class
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///     .. doxygengroup:: ProcConnectionListener_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class ProcConnectionListener_UT : public ::testing::Test
{
public:
    using TestListener = ProcConnectionListener<mock::Mock_MsgReceiver>;

    /** @brief The stubbed socket. */
    Socket socket;
    /** @brief The mocked msg receiver. */
    mock::Mock_MsgReceiver receiver;
    /** @brief Unit under test. */
    ProcConnectionListener<mock::Mock_MsgReceiver> listener{socket, receiver};
};

// clang-format off
/// @addtogroup ProcConnectionListener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling init() and stop().**
///
/// **Test Steps**
///     #. Call ProcConnectionListener::stop() when the state is kInit.
///     #. Check that the state remains kInit.
///     #. Call ProcConnectionListener::init().
///     #. Check that the state is kRunning.
///     #. Call ProcConnectionListener::stop() when the state is kRunning.
///     #. Check that the state is kStop.
///
/// **Expected Result**
///     #. init() and stop() works as intended.
///
/// @endverbatim
// clang-format on
TEST_F(ProcConnectionListener_UT, init_stop)
{
    // Calling stop when listener was not initialized, state should remain kInit
    listener.stop();
    EXPECT_EQ(listener.state_, TestListener::State::kInit);

    // Initialize listener and stop it
    listener.init();
    EXPECT_EQ(listener.state_, TestListener::State::kRunning);

    EXPECT_CALL(socket, notifySelf).Times(1);
    listener.stop();
    EXPECT_EQ(listener.state_, TestListener::State::kStop);
}

// clang-format off
/// @addtogroup ProcConnectionListener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling Listen()**
///
/// **Test Steps**
///     #. Expect that a wait operation will be performed on the listener socket.
///     #. Call ProcConnectionListener::Listen().
///
/// **Expected Result**
///     #. The call is redirected to the listen function from the base class.
///
/// @endverbatim
// clang-format on
TEST_F(ProcConnectionListener_UT, Listen)
{
    listener.state_ = TestListener::State::kStop;
    EXPECT_CALL(socket, wait).Times(1);
    TestListener::Listen(listener);
}

} // namespace sd_ut
} // namespace test