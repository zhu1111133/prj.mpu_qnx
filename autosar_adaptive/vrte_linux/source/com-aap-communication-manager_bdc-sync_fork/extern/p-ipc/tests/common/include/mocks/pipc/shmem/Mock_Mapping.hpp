/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef SHMEM_MOCK_MAPPING_HPP
#define SHMEM_MOCK_MAPPING_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/utils/String.hpp"
#include "pipc/utils/StringView.hpp"

#include <fcntl.h> /* For O_* constants */
#include <gmock/gmock.h>
#include <iostream>
#include <sys/mman.h>
#include <sys/stat.h> /* For mode constants */
#include <unistd.h>

namespace pipc
{
namespace shmem
{
namespace mock
{
class Mock_Mapping
{
public:
    MOCK_METHOD0(getFd, int());

    MOCK_CONST_METHOD0(getName, const utils::String&());

    MOCK_METHOD1(setName, void(const utils::StringView&));

    MOCK_METHOD4(create, ReturnCode(const char*, int, mode_t, size_t));

    MOCK_METHOD3(create, ReturnCode(int, mode_t, size_t));

    MOCK_METHOD3(open, ReturnCode(const char*, int, size_t));

    MOCK_METHOD2(open, ReturnCode(int, size_t size));

    MOCK_METHOD0(close, ReturnCode());

    MOCK_METHOD0(get, void*());
};
} // namespace mock
} // namespace shmem
} // namespace pipc

#endif
