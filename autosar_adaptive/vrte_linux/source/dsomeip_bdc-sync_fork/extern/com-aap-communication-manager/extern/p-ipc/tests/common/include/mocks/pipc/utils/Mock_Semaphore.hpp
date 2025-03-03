#ifndef PIPC_UTILS_MOCK_MOCK_SEMAPHORE_HPP
#define PIPC_UTILS_MOCK_MOCK_SEMAPHORE_HPP

#include "pipc/utils/TimeSpec.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace utils
{
namespace mock
{
class Mock_Semaphore
{
public:
    template<typename... Args>
    Mock_Semaphore(Args&&...)
    {
    }

    MOCK_METHOD0(wait, void());

    template<typename T>
    bool waitFor(T)
    {
        return waitFor_();
    }
    MOCK_METHOD0(waitFor_, bool());

    MOCK_METHOD0(post, void());
};

} // namespace mock
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_MOCK_MOCK_SEMAPHORE_HPP
