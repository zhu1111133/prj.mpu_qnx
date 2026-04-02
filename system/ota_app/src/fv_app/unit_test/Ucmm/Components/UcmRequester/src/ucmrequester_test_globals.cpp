#include "typesdefine.hpp"
#include "executable.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{
const UInt64 comApiTimeoutMicroSec = 1000U;
std::atomic<bool> Executable::stopMain{false};
}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
