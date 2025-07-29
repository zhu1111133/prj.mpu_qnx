#include "bosch/vrte/exm/ExecutionClientExt.hpp"

namespace bosch
{
namespace vrte
{
namespace exm
{

// extern variables declared in StubExecutionClientExt.hpp
bool getProcessIdentifierWillReturnNull{false};
bool getProcessIdentifierWillReturnEmptyString{false};
bool getProcessIdentifierWillReturnInvalidIspec{false};

ExecutionClientExt::ExecutionClientExt() = default;

const char* ExecutionClientExt::GetExecutableVersion() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetlogTraceDefaultLogLevel() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetLogTraceFilePath() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetLogTraceFileSize() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetLogTraceLogMode() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetLogTraceProcessDesc() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetlogTraceProcessId() const noexcept
{
    return nullptr;
}

const char* ExecutionClientExt::GetProcessIdentifier() const noexcept
{
    if (getProcessIdentifierWillReturnNull)
    {
        return nullptr;
    }
    if (getProcessIdentifierWillReturnEmptyString)
    {
        return "";
    }
    if (getProcessIdentifierWillReturnInvalidIspec)
    {
        return "++dummy";
    }
    return "dummy";
}

} // namespace exm
} // namespace vrte
} // namespace bosch
