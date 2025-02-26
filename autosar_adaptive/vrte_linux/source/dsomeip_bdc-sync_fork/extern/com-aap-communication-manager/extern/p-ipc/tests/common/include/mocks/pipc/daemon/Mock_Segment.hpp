/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
#ifndef PIPC_DAEMON_MOCK_SEGMENT_ENTRY_HPP
#define PIPC_DAEMON_MOCK_SEGMENT_ENTRY_HPP

#include "pipc/utils/Permission.hpp"
#include "pipc/utils/String.hpp"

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

    MOCK_METHOD0(getSize, size_t());
    MOCK_METHOD2(create, bool(const utils::String&, size_t));
    MOCK_METHOD0(hasValue, bool());
    MOCK_CONST_METHOD0(getKey, utils::String());
    MOCK_METHOD1(setKey, void(const utils::String&));
    MOCK_METHOD2(addPermissionEntry, bool(uid_t, Permission));
    MOCK_METHOD0(unlink, int());
};

} // namespace mock
} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_MOCK_SEGMENT_ENTRY_HPP
