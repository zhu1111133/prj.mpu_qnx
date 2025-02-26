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

#ifndef PIPC_DAEMON_MOCK_SEGMENT_ENTRY_HPP
#define PIPC_DAEMON_MOCK_SEGMENT_ENTRY_HPP

#include "pipc/utils/Permission.hpp"
#include "pipc/utils/StringView.hpp"

#include <gmock/gmock.h>
#include <unistd.h>

namespace pipc
{
namespace daemon
{
namespace mock
{
class Mock_Segment
{
public:
    using Permission = utils::Permission;

    MOCK_METHOD(size_t, getSize, (), (const));
    MOCK_METHOD(utils::StringView, getPath, (), (const));
    MOCK_METHOD(bool, create, (utils::StringView, size_t));
    MOCK_METHOD(bool, hasValue, ());
    MOCK_METHOD(bool, addPermissionEntry, (uid_t, Permission));
    MOCK_METHOD(void, closeAndUnlink, ());
};

} // namespace mock
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_MOCK_SEGMENT_ENTRY_HPP
