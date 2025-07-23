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

#ifndef PIPC_PSX_ACCESSCONTROLLIST_HPP
#define PIPC_PSX_ACCESSCONTROLLIST_HPP

#include "mocks/pipc/psx/Mock_AccessControlList.hpp"

namespace pipc
{
namespace psx
{
/** @brief Wrapper to call the static object's functions. */
class AccessControlList
{
    static constexpr uid_t StandardId = mock::Mock_AccessControlList::StandardId;

public:
    template<typename... Args>
    AccessControlList(Args&&...)
    {
    }

    ReturnCode addPermissionEntry(const acl_tag_t tag,
                                  const utils::Permission permission,
                                  const uid_t id        = StandardId,
                                  const bool validateId = false)
    {
        return MockAccessControlList->addPermissionEntry(tag, permission, id, validateId);
    }

    ReturnCode writePermissionsToFile()
    {
        return MockAccessControlList->writePermissionsToFile();
    }

    void setFd(int32_t fd)
    {
        MockAccessControlList->setFd(fd);
    }

    void resetPermissions()
    {
        MockAccessControlList->resetPermissions();
    }

    static mock::Mock_AccessControlList* MockAccessControlList;
};

} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_ACCESSCONTROLLIST_HPP
