//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#define POSIX_ACL_UT
#include "pipc/psx/Psx_Acl.hpp"

// Regular includes
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;

namespace test
{
namespace psx_ut
{
/// @defgroup Psx_Acl_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Psx_Acl_UT
///     :id: TS_UT_Psx_Acl
///
///     Tests to check for functionality of acl-posix wrapper functions.
///
///     No functionality to test, "coding for coverage".
///
///     .. doxygengroup:: Psx_Acl_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Psx_Acl_UT : public ::testing::Test
{
public:
    Psx_Acl_UT()
    {
    }
};

/// @addtogroup Psx_Acl_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: This test has the goal to cover the acl-psx-wrapper.**
///
/// **Test Steps**
///     #. Call every wrapped acl-psx function for cover the wrapper functions.
///
/// **Expected Result**
///     #. No check available, only for coverage
///
/// @endverbatim
TEST(Psx_Acl_UT, Coverage)
{
    auto acl = psx::acl_init(1);
    static_cast<void>(psx::acl_valid(acl));
    static_cast<void>(psx::acl_set_fd(0, acl));
    static_cast<void>(psx::acl_set_file("", ACL_TYPE_ACCESS, acl));
    acl_entry_t aclEntry;
    static_cast<void>(psx::acl_create_entry(&acl, &aclEntry));
    static_cast<void>(psx::acl_set_tag_type(aclEntry, ACL_USER));
    uid_t id = 1000;
    static_cast<void>(psx::acl_set_qualifier(aclEntry, &id));
    acl_permset_t permSet;
    static_cast<void>(psx::acl_get_permset(aclEntry, &permSet));
    static_cast<void>(psx::acl_add_perm(permSet, ACL_READ));
    static_cast<void>(psx::acl_free(acl));
}

} // namespace psx_ut
} // namespace test
