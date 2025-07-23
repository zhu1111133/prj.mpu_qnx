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

#ifndef PIPC_UTILS_MOCK_MOCK_ACCESSCONTROLLIST_HPP
#define PIPC_UTILS_MOCK_MOCK_ACCESSCONTROLLIST_HPP

#include "pipc/ReturnCode.hpp"
#include "pipc/utils/Permission.hpp"

#include <gmock/gmock.h>
#include <sys/acl.h>

namespace pipc
{
namespace psx
{
namespace mock
{
class Mock_AccessControlList
{
public:
    /**
     * @brief Id used for Standard Categories (USER, GROUP, OTHERS).
     */
    static constexpr uid_t StandardId = static_cast<uid_t>(0xFFFFFFFF);

    template<typename... Args>
    Mock_AccessControlList(Args&&...)
    {
    }

    ~Mock_AccessControlList()
    {
    }

    ReturnCode addPermissionEntry(const acl_tag_t tag, const utils::Permission permission)
    {
        return addPermissionEntry(tag, permission, StandardId, false);
    }

    ReturnCode addPermissionEntry(const acl_tag_t tag, const utils::Permission permission, const uid_t id)
    {
        return addPermissionEntry(tag, permission, id, false);
    }

    MOCK_METHOD4(addPermissionEntry, ReturnCode(const acl_tag_t, const utils::Permission, const uid_t, const bool));

    MOCK_METHOD0(writePermissionsToFile, ReturnCode());

    MOCK_METHOD1(setFd, void(int32_t));

    MOCK_METHOD0(resetPermissions, void());
};

} // namespace mock
} // namespace psx
} // namespace pipc

#endif // PIPC_UTILS_MOCK_MOCK_ACCESSCONTROLLIST_HPP
