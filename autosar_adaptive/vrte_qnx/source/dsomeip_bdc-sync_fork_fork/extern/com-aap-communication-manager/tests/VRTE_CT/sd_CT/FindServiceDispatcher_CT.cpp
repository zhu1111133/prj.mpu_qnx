//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      FindServiceDispachter_CT.cpp
/// @brief     This component test case is to verify that FindServiceDispatcher coordinates FindServiceHandler callbacks.
//==============================================================================

// Unit Under Test
#define private public
#define protected public
#include "sd/FindServiceDispatcher.hpp"
#undef private
#undef protected

// Other includes
#include "pipc/utils/Semaphore.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static FindServiceDispatcherId findServiceDispatcher0{NetworkBindingEnum::IPC, 0};

namespace test
{
namespace sd_ut
{

/// @brief Find Service Dispatcher Component Test
///
/// @page CT_FindServiceDispatcher
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FindServiceDispatcher_CT
///     :id: TS_CT_FindServiceDispatcher
///     :status: accepted
///     :tests: SC_COM_SD
///     :tags: test_interface
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of FindServiceDispacher when coordinating handlers triggered by sempahore.
///
///     **Test Design**
///
///         Call a handler which removes itself from the dispatcher.
///
///     .. doxygenpage:: CT_FindServiceDispatcher_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

class FindServiceDispatcher_CT : public Test
{
public:
    FindServiceDispatcher_CT()
    {
    }

    /** @brief Unit Under Test. */
    FindServiceDispatcher testDispatcher;
};

/// @page CT_FindServiceDispatcher_TestCases
/// @{
///
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ========================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ========================================================================================
///     1     Register a handler which removes its handle from the dispatcher upon callback.                       Code succeeds without errors like double non-recursive mutex lock.
/// ========= ================================================================================================== ========================================================================================
///
/// @endverbatim
/// @}

namespace removal
{
TEST_F(FindServiceDispatcher_CT, HandlerRemovesItself)
{
    pipc::utils::Semaphore signal{0, false};
    auto lambda = [&, this](auto, FindServiceHandle handle) {
        testDispatcher.removeFindServiceHandler(
            FindServiceDispatcherId{NetworkBindingEnum::IPC, handle.id(NetworkBindingEnum::IPC)});
        signal.post();
    };
    testDispatcher.addFindServiceHandler(findServiceDispatcher0, lambda);
    ServiceHandleContainer container;
    // start the dispatcher
    testDispatcher.start();
    // add an invocation
    testDispatcher.addFindServiceInvocation(container, findServiceDispatcher0);
    signal.wait();
    testDispatcher.stop();
}
} // namespace removal
} // namespace sd_ut
} // namespace test
