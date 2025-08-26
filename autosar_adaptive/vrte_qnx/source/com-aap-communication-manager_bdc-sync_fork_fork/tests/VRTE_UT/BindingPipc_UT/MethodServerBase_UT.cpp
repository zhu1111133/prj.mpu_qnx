/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// COM fakes
#include "fakes/com/utils/Logger.hpp"

// Unit Under Test
#define private public
#define protected public
#include "binding_pipc/MethodServerBase.hpp"
#undef private
#undef protected

// Other includes
#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;

namespace com
{
namespace binding_pipc
{
namespace testing
{
class MethodServerBase_UT : public ::testing::Test
{
public:
    using TestServer = MethodServerBase<uint32_t>;
    using RpcRequest = pipc::rpc::RequestMsg<pipc::loan::LoanId>;

    /** @brief Unit under test. */
    TestServer testServer;
};

} // namespace testing
} // namespace binding_pipc
} // namespace com
