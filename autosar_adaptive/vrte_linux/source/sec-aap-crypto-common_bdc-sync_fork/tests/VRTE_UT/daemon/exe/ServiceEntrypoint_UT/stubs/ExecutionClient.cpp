#include "ara/exec/execution_client.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace ut
{

bool exmClientReportStateFails = false;

}
} // namespace daemon
} // namespace crypto
} // namespace ara

namespace exm
{
namespace exclt
{

class ExecutionClientImpl final
{
};

} // namespace exclt
} // namespace exm

namespace ara
{
namespace exec
{

exm::exclt::ExecutionClientImpl impl;

ExecutionClient::ExecutionClient() noexcept: client(impl)
{
}

ExecutionClient::~ExecutionClient() noexcept = default;

core::Result<void> ExecutionClient::ReportExecutionState(ExecutionState state) const noexcept
{
    if (crypto::daemon::ut::exmClientReportStateFails)
        return core::Result<void>::FromError(exec::ExecErrc::kInvalidTransition);
    return {};
}

} // namespace exec
} // namespace ara
