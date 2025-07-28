#ifndef PIPC_UTILS_MOCK_MOCK_ACCESSCONTROLLIST_HPP
#define PIPC_UTILS_MOCK_MOCK_ACCESSCONTROLLIST_HPP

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

    bool addPermissionEntry(const acl_tag_t tag, const utils::Permission permission)
    {
        return addPermissionEntry(tag, permission, StandardId, false);
    }

    bool addPermissionEntry(const acl_tag_t tag, const utils::Permission permission, const uid_t id)
    {
        return addPermissionEntry(tag, permission, id, false);
    }

    MOCK_METHOD4(addPermissionEntry, bool(const acl_tag_t, const utils::Permission, const uid_t, const bool));

    MOCK_METHOD0(writePermissionsToFile, bool());
};

} // namespace mock
} // namespace psx
} // namespace pipc

#endif // PIPC_UTILS_MOCK_MOCK_ACCESSCONTROLLIST_HPP
