//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024  ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/ClientBase.hpp"
#undef private
#undef protected

// Regular includes
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace rpc;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/// @defgroup ClientBase_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ClientBase_UT
///     :id: TS_UT_ClientBase
///     :status: accepted
///     :tests: SC_PIPC_RPC
///     :tags: test_interface
///
///
///     **Test design**
///
///     This test is about checking different methods of the rpc ClientBase class. It tests the registering of the availability callback of the server.
///
///     *Test techniques rationale*
///
///     - **equi class testing**: not applicable. No equi classes are identified for the tested methods.
///     - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///     - **requirements testing**: not applicable. They are checked in COM.
///     - **interface testing**: applicable. However, the methods that are being tested have void return types, the internally managed fields are further being checked and used, see extended rationale.
///
///     *Extended test techniques rationale*
///
///     - void pipc::rpc::ClientBase<TClientPtpLayer>::registerServerAvailabilityCbk(pipc::utils::Command<void \*, void (void \*, bool)> cbk)
///         - equi class testing: not applicable. The registration is possible only on the app layer, and the method's input does not lead to different equi classes. 
///         - boundary testing: not applicable. The method does not use any numeric values.
///         - interface testing: applicable. In the underlying implementation, the registration is called on the app layer, where the callback is saved into a certain field which is used further.
///
///     .. doxygengroup:: ClientBase_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class ClientBase_UT : public ::testing::Test
{
public:
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief Unit under Test. */
    ClientBase<> client{MyProviderId, runtime};
};

/// @addtogroup ClientBase_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: call to registerServerAvailabilityCbk (just for coverage purposes only).**
///
/// **Test Steps**
///     #. Create and initialise an empty command.
///     #. Register the availability callback on the current client.
///
/// **Expected Result**
///     #. The availability callback is successfully registered on the current client.
///
/// @endverbatim
TEST_F(ClientBase_UT, registerServerAvailabilityCbk)
{
    utils::Command<void(utils::Placeholder&, bool)> cbk{};
    client.registerServerAvailabilityCbk(cbk);
}

} // namespace rpc_ut
} // namespace test
