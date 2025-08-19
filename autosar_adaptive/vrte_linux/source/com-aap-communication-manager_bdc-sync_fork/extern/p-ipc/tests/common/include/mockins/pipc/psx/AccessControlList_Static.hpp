#ifndef PIPC_PSX_ACCESSCONTROLLIST_HPP
#define PIPC_PSX_ACCESSCONTROLLIST_HPP

#include "mocks/pipc/psx/Mock_AccessControlList.hpp"
#include "pipc/Logger.hpp"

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

    bool addPermissionEntry(const acl_tag_t tag,
                            const utils::Permission permission,
                            const uid_t id        = StandardId,
                            const bool validateId = false)
    {
        PIPC_LOG_VERBOSE() << "Calling static mock wrapper.." << std::endl;
        return MockAccessControlList->addPermissionEntry(tag, permission, id, validateId);
    }

    bool writePermissionsToFile()
    {
        return MockAccessControlList->writePermissionsToFile();
    }

    static mock::Mock_AccessControlList* MockAccessControlList;
};

} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_ACCESSCONTROLLIST_HPP
