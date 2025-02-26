/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_SHMEM_MOCK_FILE_HPP
#define PIPC_SHMEM_MOCK_FILE_HPP

#include "pipc/utils/String.hpp"

#include <gmock/gmock.h>

namespace pipc
{
namespace shmem
{
namespace mock
{
class Mock_File
{
public:
    MOCK_METHOD0(getFd, int());
    MOCK_METHOD0(getSize, size_t());
    MOCK_METHOD4(create_, bool(const utils::String&, mode_t, size_t, bool));
    bool create(const utils::String& path, mode_t mode, size_t size, bool exclusive = false)
    {
        return create_(path, mode, size, exclusive);
    }
    MOCK_METHOD0(close, int());
    MOCK_METHOD0(unlink, int());
    MOCK_CONST_METHOD0(getPath, utils::String());
};
} // namespace mock
} // namespace shmem
} // namespace pipc

#endif // PIPC_SHMEM_MOCK_FILE_HPP
