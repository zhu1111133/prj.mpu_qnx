// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  The reproduction, distribution and utilization of this file as
//  well as the communication of its contents to others without express
//  authorization is prohibited. Offenders will be held liable for the
//  payment of damages. All rights reserved in the event of the grant
//  of a patent, utility model or design.
// =============================================================================

/// @file         ucm/lib/upd/object_store.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_STORE_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_STORE_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/upd/object.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace upd {

class ObjectStore final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_upd_ObjectStore, CTor);
    FRIEND_TEST(Test_ucm_lib_upd_ObjectStore, currobj_next_overflow);
#endif

public:
    explicit ObjectStore(const fun::string& fsroot);
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    ObjectStore(ObjectStore&&) noexcept   = default;
    ObjectStore& operator=(ObjectStore&&) = default;

    ObjectStore(const ObjectStore&)            = delete;
    ObjectStore& operator=(const ObjectStore&) = delete;

    ~ObjectStore() = default;

    fun::vector<Object>& objects() & noexcept;
    Object& currobj() & noexcept;

    const fun::string& fsroot() const& noexcept;
    const fun::vector<Object>& objects() const& noexcept;
    const Object& currobj() const& noexcept;

    lib::err::Error currobj_next() noexcept;

private:
    size_t currobj_{0U};
    fun::string fsroot_;  // folder for the files
    fun::vector<Object> objects_{};
};

inline fun::vector<Object>& ObjectStore::objects() & noexcept
{
    return objects_;
}

inline Object& ObjectStore::currobj() & noexcept
{
    // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    return objects_.at(currobj_);
}

inline const fun::string& ObjectStore::fsroot() const& noexcept
{
    return fsroot_;
}

inline const fun::vector<Object>& ObjectStore::objects() const& noexcept
{
    return objects_;
}

inline const Object& ObjectStore::currobj() const& noexcept
{
    // coverity[UNCAUGHT_EXCEPT] this exception happen only when qnx7 binaries are linked to qnx8 c++ lib, in which case we abort
    return objects_.at(currobj_);
}

}  // namespace upd
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UPD__OBJECT_STORE_H_
