#include "mocks/pipc/linux/Mock_UdsConnection.hpp"

namespace pipc
{
namespace lnx
{
namespace mock
{
std::function<void(Mock_UdsConnection&)> pipc::lnx::mock::Mock_UdsConnection::CtorHook;

}
} // namespace lnx
} // namespace pipc
