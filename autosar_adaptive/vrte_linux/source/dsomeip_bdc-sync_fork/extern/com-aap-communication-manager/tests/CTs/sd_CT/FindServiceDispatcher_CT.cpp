/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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

static constexpr FindServiceHandle findServiceHandle0{NetworkBindingEnum::IPC, 0};
static constexpr FindServiceHandle findServiceHandle1{NetworkBindingEnum::IPC, 1};

namespace test
{
namespace sd_ut
{
class FindServiceDispatcher_CT : public Test
{
public:
    FindServiceDispatcher_CT()
    {
    }

    /** @brief Unit Under Test. */
    FindServiceDispatcher testDispatcher;
};

/**
 * @test Call a handler which removes itself from the dispatcher.
 *
 * Register a handler which removes its handle from the dispatcher upon callback.
 * Then start the dispatcher, add an invocation and make sure the code succeeds
 * without errors like double non-recursive mutex lock.
 */
TEST_F(FindServiceDispatcher_CT, HandlerRemovesItself)
{
    pipc::utils::Semaphore signal{0, false};
    auto lambda = [&, this](auto, FindServiceHandle handle) {
        testDispatcher.removeFindServiceHandler(handle);
        signal.post();
    };
    testDispatcher.addFindServiceHandler(findServiceHandle0, lambda);
    ServiceHandleContainer container;
    testDispatcher.start();
    testDispatcher.addFindServiceInvocation(container, findServiceHandle0);
    signal.wait();
    testDispatcher.stop();
}

} // namespace sd_ut
} // namespace test
