#ifndef ARA_CORE_INITIALIZATION_H_
#define ARA_CORE_INITIALIZATION_H_

#include "ara/core/error_code.h"
#include "ara/core/result.h"

namespace ara {
namespace core {

template <>
class Result<void, ErrorCode> {
public:
    Result() : m_hasValue(true), m_error(static_cast<int>(0)) {}
    explicit Result(const ErrorCode& error) : m_hasValue(false), m_error(error) {}

    bool HasValue() const
    {
        return m_hasValue;
    }

    ErrorCode& Error()
    {
        return m_error;
    }

private:
    bool m_hasValue;
    ErrorCode m_error;
};

inline Result<void> Initialize()
{
    return Result<void>{};
}

inline Result<void> Deinitialize()
{
    return Result<void>{};
}

} // namespace core
} // namespace ara

#endif // ARA_CORE_INITIALIZATION_H_