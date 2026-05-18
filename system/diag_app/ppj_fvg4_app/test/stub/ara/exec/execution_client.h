#ifndef ARA_EXEC_EXECUTION_CLIENT_H_
#define ARA_EXEC_EXECUTION_CLIENT_H_

namespace ara {
namespace exec {

enum class ExecutionState {
    kRunning = 0
};

class ExecutionStateResult {
public:
    explicit ExecutionStateResult(bool ok = true) : m_ok(ok) {}

    explicit operator bool() const
    {
        return m_ok;
    }

private:
    bool m_ok;
};

class ExecutionClient {
public:
    ExecutionClient() = default;

    ExecutionStateResult ReportExecutionState(ExecutionState)
    {
        return ExecutionStateResult{true};
    }
};

} // namespace exec
} // namespace ara

#endif // ARA_EXEC_EXECUTION_CLIENT_H_