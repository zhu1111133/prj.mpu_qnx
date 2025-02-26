//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SHMEM_MOCK_FILE_HPP
#define PIPC_SHMEM_MOCK_FILE_HPP

#include "pipc/utils/StringView.hpp"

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
    MOCK_CONST_METHOD0(getSize, size_t());
    MOCK_METHOD4(create_, bool(utils::StringView, mode_t, size_t, bool));
    bool create(utils::StringView path, mode_t mode, size_t size, bool exclusive = false)
    {
        return create_(path, mode, size, exclusive);
    }
    MOCK_METHOD0(close, int());
    MOCK_METHOD0(unlink, int());
    MOCK_CONST_METHOD0(getPath, utils::StringView());
};
} // namespace mock
} // namespace shmem
} // namespace pipc

#endif // PIPC_SHMEM_MOCK_FILE_HPP
