##################
Integration advice
##################

***********
Constraints
***********

**AccessControlList**

**1. Permissions array size:**
The acl permissions are stored in an std::array with fixed size in pipc/psx/AccessControlList.hpp in order for it to avoid using heap allocation. The fixed size is the constant PIPC_MAX_PERMISSION_ENTRIES (64Users + 1Provider + 3BasicEntries = 68 entries).
Trying to exceed this limit leads to overflow and will generate an error while also dropping the new entry.

**2. Adding entries:**
ACL entries should only be added during initialization. Writing to file/fd can be done at a later time.

**Sockets**

**1. Usage:**
The pipc_sa::pimp::Socket shall only be used for point-to-point communication.

