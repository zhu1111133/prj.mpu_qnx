/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_UTILS_THREADPOOL_HPP
#define COM_UTILS_THREADPOOL_HPP

#include "gmock/gmock.h"

namespace com
{
namespace utils
{
class ThreadPool
{
public:
    MOCK_METHOD1(start, void(size_t));

    MOCK_METHOD0(stop, void());

    MOCK_METHOD0(notify, void());

    MOCK_METHOD1(registerCallback, void(std::function<bool()>));
};

} // namespace utils
} // namespace com

#endif // COM_UTILS_THREADPOOL_HPP
