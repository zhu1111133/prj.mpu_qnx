//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/pipc/psx/AccessControlList.hpp"
#include "mockins/pipc/shmem/File.hpp"

#include <sys/types.h>

// File under test
#define private public
#include "pipc/daemon/Segment.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace daemon;
using namespace ::testing;

namespace test
{
namespace daemon_ut
{
// clang-format off
/// @defgroup Segment_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Segment_UT
///     :id: TS_UT_Daemon_Segment
///     :status: accepted
///     :tests: SC_PIPC_DAEMON
///     :tags: test_equi_class, test_boundary, test_interface
///
///     **Test Design**
///
///         Scope of this UT is to test how segments work in PIPC. It tests various scenarios, the segment
///         having at it's roots a file. It creates the file, by providing a certain path, some permissions,
///         it's size and if it should be created exclusively or not. It initially creates the file under
///         various scenarios, first scenario consisting of the failure of creation of the file, second one
///         representing the success of creation of the file with the given permissions. Next off, for a
///         fresh created segment, it checks that it has no value allocated at the beginning. In the next
///         tests, the API is tested how well it works with adding the permissions. Permissions are added
///         to a certain user, so an UID is used. For that UID, repeatedly, it is added the permission
///         of writing to the segment, which at each step returns a different result. First, it returns
///         that no permissions are set, then that the permission is already set, then it confirms that
///         the permission was reset (that access is denied for writing). In the end, it is tested that
///         operations for closing and removing the segment works, and in the
///         last place, testing that the path was set properly.
///
///     *Test techniques rationale:*
///
///         - **equi class testing** is applicable, different equi classes for different public methods of the class are identified.
///         - **boundary testing method** is applicable, different superior and inferior limits are checked.
///         - **requirement based method** is not applicable, the requirements are tested in COM.
///         - **interface testing** is applicable, different public methods of the class are asserted for their return values.
///
///     *Extended test techniques rationale*
///         
///         - size_t pipc::daemon::Segment::getSize()
///             - equi class testing: applicable. identified equi classes:
///                 - daemon has its segment size 0
///                 - daemon has its segment size \>= 0
///
///             In this UT, both of the equi classes above are being tested.
///             - boundary testing: applicable. the inferior limit is tested when the segment size is 0, since its type is size\_t it cannot have a negative integer assigned.
///             - interface testing: applicable. the return value of the method is being asserted.
///
///         - bool pipc::shmem::File::create(pipc::utils::StringView path, mode\_t mode, size\_t size, bool exclusive = false)
///             - equi class testing: applicable. identified equi classes:
///                 - create the object if
///                     - hasValue\_ is set to true: the object is already created (returns false)
///                     - permissions issues (returns false)
///                         - a certain permission is already added (kPermissionAlreadyAdded is returned)
///                         - the id is invalid for user or group (kInvalidInput is returned)
///                         - other errors (UID or GID are not set): errno is converted to the corresponding pipc return code
///                         - permissions array overflow: the upper limit is reached (*PIPC\_MAX\_PERMISSION\_ENTRIES*)
///
///                     - creation succeeds
///
///             In this UT, all the equi classes above are being tested.
///             - boundary testing: applicable. the upper limit (*PIPC\_MAX\_PERMISSION\_ENTRIES*) is reached in the last sub class of the second equi class, although the method that is called (addEntryPermissions) leads to this result.
///             - interface testing: applicable. the return value of the method is being asserted. 
///
///         - bool pipc::daemon::Segment::hasValue()
///             - equi class testing: applicable. identified equi classes:
///                 - hasValue{true} if the creation of the file is happening successfully
///                 - hasValue{false} otherwise
///
///             In this UT, both equi classes above are being tested.
///             - boundary testing: not applicable. No superior nor inferior limits are being tested.
///             - interface testing: applicable. the return value of the method is being asserted.
///
///         - bool pipc::daemon::Segment::addPermissionEntry(uid_t uid, pipc::daemon::Segment::Permission permission)
///             - equi class testing: applicable. Add permission entry if
///                 - uid{valid}
///                     - no permission
///                     - read only permission
///                     - write only permission
///                     - read and write permission
///
///                 - permissions array is not full
///                 - permissions array is full: the upper limit is reached (*PIPC\_MAX\_PERMISSION\_ENTRIES*), returns kPermissionArrayOverflow
///                 - uid{invalid}
///                     - with all the sub cases above
///
///
///             In this UT, only the first 3 equi classes are being tested.
///             - boundary testing: applicable. the upper limit (*PIPC\_MAX\_PERMISSION\_ENTRIES*) is reached in the third equi class.
///             - interface testing: applicable. the return code of the method is being asserted. 
///
///         - void pipc::daemon::Segment::closeAndUnlink()
///             - equi class testing: applicable. Identified equi classes:
///                 - close and unlink if
///                     - object exists: will succeed (if no additional errors occur)
///                     - object does not exist: will fail (and will set the corresponding pipc return code)
///
///             - boundary testing: not applicable. no superior nor inferior limits are involved.
///             - interface testing: not applicable. the method is void type (does not have a return value)
///
///         - pipc::utils::StringView pipc::daemon::Segment::getPath()
///             - equi class testing: not applicable. the method is just a getter for the file's path.
///             - boundary testing: not applicable. no superior nor inferior limits are involved.
///             - interface testing: applicable. the returned value is being asserted.
///
///     .. doxygengroup:: UT_Daemon_Segment_Test_Cases
///        :project: PIPC
///
/// @endverbatim
// clang-format on
class Segment_UT : public ::testing::Test
{
public:
    using Permission = utils::Permission;

    Segment_UT()
    {
    }
    /** @brief Unit Under Test. */
    Segment segment;
};
// clang-format off
/// @addtogroup UT_Daemon_Segment_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The method that retrieves segment's size is invoked. Test checks the size of the segment.**
///
/// **Test Steps**
///     #. Access the segment associated file
///     #. Call the getSize function to retrieve the actual size of the segment file, that is set to 1337
///     #. Get the size of the segment's associated file, expect it to be 1337
///     #. Repeat the steps above for the case when the segment's size is 0.
///
/// **Expected Result:**
///     #. Segment's initial size is 1337. getSize will return the same value.
///     #. The same happens for the case when the segment's initial size is 0. 
///
/// @endverbatim
// clang-format on
TEST_F(Segment_UT, getSize)
{
    EXPECT_CALL(segment.file_, getSize).WillOnce(Return(1337));

    EXPECT_EQ(segment.getSize(), 1337);

    // the case when the segment's size is 0
    EXPECT_CALL(segment.file_, getSize).WillOnce(Return(0));

    EXPECT_EQ(segment.getSize(), 0);
}

// clang-format off
/// @addtogroup UT_Daemon_Segment_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The method that creates the segment's associated file is invoked. Test creates the segment's file. Then tries to create again the file and will not be able to (since it exists). Second case is the opposite, since the fd is reserved and segment can be created.**
///
/// **Test Steps**
///     #. Check that segment has no value set yet.
///     #. Create the file with path set to uise, permissions set to 0700 and size set to 1337, exclusively.
///     #. Make sure that the fd was not set, because here getFd was not invoked.
///     #. Make sure that new segment cannot be created with a file on the same path since the file already exists.
///     #. Make sure that after the attempt to create a new segment on the same parameters, it has no value (it has not been created).
///     #. Make sure that segment has not a value set initially.
///     #. Create the file with path set to uise, permissions set to 0700 and size set to 1337, exclusively.
///     #. Create and allocate a file descriptor (fd) to the file, make sure it was set to 9 in this case.
///     #. Provide permissions to the created file.
///     #. Make sure that segment was created accordingly.
///     #. Make sure that the segment has a value allocated in this case.
///
/// **Expected Result:**
///     #. In first case, segment is not created because the corresponding file has not an allocated file descriptor.
///     #. In second case, segment is created properly since the corresponding file has an allocated file descriptor, and the segment has it's own value set.
///     #. In the other cases: the allowed permissions entries will be added, and the last attempt will lead to the permissions entries array overflow. Thus, the segment will not be created.
///
/// @endverbatim
// clang-format on
TEST_F(Segment_UT, create)
{
    // Initial create with file creation failure
    {
        EXPECT_FALSE(segment.hasValue_);
        EXPECT_CALL(segment.file_, create_)
            .WillOnce([](utils::StringView path, mode_t mode, size_t size, bool exclusive) {
                EXPECT_EQ(path, pipc::utils::StringView{"uise"});
                EXPECT_EQ(mode, 0700);
                EXPECT_EQ(size, 1337);
                EXPECT_TRUE(exclusive);
                return false;
            });

        EXPECT_CALL(segment.acl_, setFd(_)).Times(0);

        EXPECT_FALSE(segment.create(pipc::utils::StringView{"uise"}, 1337));
        EXPECT_FALSE(segment.hasValue_);
    }

    // Initial create with file creation success
    {
        EXPECT_FALSE(segment.hasValue_);
        EXPECT_CALL(segment.file_, create_)
            .WillOnce([](utils::StringView path, mode_t mode, size_t size, bool exclusive) {
                EXPECT_EQ(path, pipc::utils::StringView{"uise"});
                EXPECT_EQ(mode, 0700);
                EXPECT_EQ(size, 1337);
                EXPECT_TRUE(exclusive);
                return true;
            });
        EXPECT_CALL(segment.file_, getFd).WillOnce(Return(9));
        EXPECT_CALL(segment.acl_, setFd(_)).Times(1);
        EXPECT_CALL(segment.acl_, addPermissionEntry(_, _, _, _)).Times(3);

        EXPECT_TRUE(segment.create(pipc::utils::StringView{"uise"}, 1337));
        EXPECT_TRUE(segment.hasValue_);
    }

    // Create should return false if hasValue_ is true
    {
        EXPECT_FALSE(segment.create(pipc::utils::StringView{"uise"}, 1337));
    }

    // Create should return false when addPermissionEntry returns kPermissionArrayOverflow
    {
        segment.hasValue_ = false;
        EXPECT_CALL(segment.file_, create_)
            .WillOnce([](utils::StringView path, mode_t mode, size_t size, bool exclusive) {
                EXPECT_EQ(path, pipc::utils::StringView{"uise"});
                EXPECT_EQ(mode, 0700);
                EXPECT_EQ(size, 1337);
                EXPECT_TRUE(exclusive);
                return true;
            });
        EXPECT_CALL(segment.file_, getFd).WillOnce(Return(9));
        EXPECT_CALL(segment.acl_, setFd(_)).Times(1);
        EXPECT_CALL(segment.acl_, addPermissionEntry(_, _, _, _)).WillOnce(Return(ReturnCode::kPermissionArrayOverflow));

        ASSERT_FALSE(segment.create(pipc::utils::StringView{"uise"}, 1337));
    }

    {
        segment.hasValue_ = false;
        EXPECT_CALL(segment.file_, create_)
            .WillOnce([](utils::StringView path, mode_t mode, size_t size, bool exclusive) {
                EXPECT_EQ(path, pipc::utils::StringView{"uise"});
                EXPECT_EQ(mode, 0700);
                EXPECT_EQ(size, 1337);
                EXPECT_TRUE(exclusive);
                return true;
            });
        EXPECT_CALL(segment.file_, getFd).WillOnce(Return(9));
        EXPECT_CALL(segment.acl_, setFd(_)).Times(1);
        EXPECT_CALL(segment.acl_, addPermissionEntry(_, _, _, _))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));

        ASSERT_FALSE(segment.create(pipc::utils::StringView{"uise"}, 1337));
    }

    {
        segment.hasValue_ = false;
        EXPECT_CALL(segment.file_, create_)
            .WillOnce([](utils::StringView path, mode_t mode, size_t size, bool exclusive) {
                EXPECT_EQ(path, pipc::utils::StringView{"uise"});
                EXPECT_EQ(mode, 0700);
                EXPECT_EQ(size, 1337);
                EXPECT_TRUE(exclusive);
                return true;
            });
        EXPECT_CALL(segment.file_, getFd).WillOnce(Return(9));
        EXPECT_CALL(segment.acl_, setFd(_)).Times(1);
        EXPECT_CALL(segment.acl_, addPermissionEntry(_, _, _, _))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kOk))
            .WillOnce(Return(ReturnCode::kPermissionArrayOverflow));

        ASSERT_FALSE(segment.create(pipc::utils::StringView{"uise"}, 1337));
    }
}

// clang-format off
/// @addtogroup UT_Daemon_Segment_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The method that retrieves segment's value is invoked. Test checks the existence of the segment's value.**
///
/// **Test Steps**
///     #. Make sure that segment has not a value set, initially.
///     #. Set the underlying hasValue flag of the segment to true.
///     #. Call the method for checking the status of the underlying flag. Expect it to be set to true.
///
/// **Expected Result:**
///     #. Segment's initial value is not set. After being set, the method for checking the status of the underlying flag returns true.
///
/// @endverbatim
// clang-format on
TEST_F(Segment_UT, hasValue)
{
    EXPECT_FALSE(segment.hasValue());

    segment.hasValue_ = true;
    EXPECT_TRUE(segment.hasValue());
}

// clang-format off
/// @addtogroup UT_Daemon_Segment_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test add permission entry.**
///
/// **Test Steps**
///     #. Set the UID to 18.
///     #. Case 1:
///         #. State that both adding permission entry and writing the permissions to the file work accordingly.
///         #. Add writing permission for the user with UID above.
///
///     #. Case 2:
///         #. Repeat the steps from case 1 but with a difference: writing the permissions to the file is not possible (returns kPermissionDenied).
///
///     #. Case 3:
///         #. Adding the permission entry is not possible, since it's already added (the method returns kPermissionAlreadyAdded).
///         #. Expect that writing the permissions to the file is not happening (the method is not called).
///
///     #. Case 4:
///         #. Repeat the steps from case 3, but with a difference: the permission entry cannot be added due to the lack of permissions (the method returns kPermissionDenied).
/// 
///     #. Case 5:
///         #. Repeat the steps from case 3, but with a difference: the permission entry cannot be added due to the overflow of the permissions entries array (the method returns kPermissionArrayOverflow).
///
/// **Expected Result:**
///     #. In Cases 1 and 3, adding the writing permission for the user with the UID set at the first step works as intended.
///     #. In Cases 2, 4 and 5, adding the writing permission for the user with the UID set at the first step does not work (see test steps for the underlying reasons). 
///
/// @endverbatim
// clang-format on
TEST_F(Segment_UT, addPermissionEntry)
{
    uid_t uid = 18;

    // Case 1: "good" case
    {
        EXPECT_CALL(segment.acl_, addPermissionEntry).WillOnce(Return(ReturnCode::kOk));
        EXPECT_CALL(segment.acl_, writePermissionsToFile).WillOnce(Return(ReturnCode::kOk));
        EXPECT_TRUE(segment.addPermissionEntry(uid, Permission::kWrite));
    }

    // Case 2: writePermissionsToFile returns kPermissionDenied
    {
        EXPECT_CALL(segment.acl_, addPermissionEntry).WillOnce(Return(ReturnCode::kOk));
        EXPECT_CALL(segment.acl_, writePermissionsToFile).WillOnce(Return(ReturnCode::kPermissionDenied));
        EXPECT_FALSE(segment.addPermissionEntry(uid, Permission::kWrite));
    }

    // Case 3: writePermissionsToFile is not called because the permission is already added
    {
        EXPECT_CALL(segment.acl_, addPermissionEntry).WillOnce(Return(ReturnCode::kPermissionAlreadyAdded));
        EXPECT_CALL(segment.acl_, writePermissionsToFile).Times(0);
        EXPECT_TRUE(segment.addPermissionEntry(uid, Permission::kWrite));
    }

    // Case 4: writePermissionsToFile is not called because the permission cannot be added
    {
        EXPECT_CALL(segment.acl_, addPermissionEntry).WillOnce(Return(ReturnCode::kPermissionDenied));
        EXPECT_CALL(segment.acl_, writePermissionsToFile).Times(0);
        EXPECT_FALSE(segment.addPermissionEntry(uid, Permission::kWrite));
    }

    // Case 5: writePermissionsToFile is not called because adding the permission leads to the permissions array overflow
    {
        EXPECT_CALL(segment.acl_, addPermissionEntry).WillOnce(Return(ReturnCode::kPermissionArrayOverflow));
        EXPECT_CALL(segment.acl_, writePermissionsToFile).Times(0);
        EXPECT_FALSE(segment.addPermissionEntry(uid, Permission::kWrite));
    }
}

// clang-format off
/// @addtogroup UT_Daemon_Segment_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Segment has a value set, close it and unlink it. After these operations, segment shall not have a value set anymore.**
///
/// **Test Steps**
///     #. Mock the value indicator attribute, force the segment to have a value.
///     #. Reset the permissions. Expect that they are reset.
///     #. Close the file and remove it. Expect these operations are successful.
///     #. Test that the value indicator attribute is reset, meaning that the segment has not a value set anymore.
///     #. Repeat the test steps above, but make sure that closing and removing the file is not possible, since it's already closed and removed from the afore steps.
///
/// **Expected Result:**
///     #. After closing the file and removing it, segment has not a value set anymore.
///
/// @endverbatim
// clang-format on
TEST_F(Segment_UT, closeAndUnlink)
{
    segment.hasValue_ = true;
    EXPECT_CALL(segment.acl_, resetPermissions()).Times(1);
    EXPECT_CALL(segment.file_, close()).WillOnce(Return(true));
    EXPECT_CALL(segment.file_, unlink()).WillOnce(Return(true));
    segment.closeAndUnlink();
    EXPECT_FALSE(segment.hasValue_);

    EXPECT_CALL(segment.acl_, resetPermissions()).Times(1);
    EXPECT_CALL(segment.file_, close()).WillOnce(Return(false));
    EXPECT_CALL(segment.file_, unlink()).WillOnce(Return(false));
    segment.closeAndUnlink();
    EXPECT_FALSE(segment.hasValue_);
}

// clang-format off
/// @addtogroup UT_Daemon_Segment_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Segment has a path already set, make sure that the path is properly set.**
///
/// **Test Steps**
///     #. Mock the path of the segment to be the established path.
///     #. Make sure that the path retrieved by the segment's attribute is the established path, mocked earlier.
///
/// **Expected Result:**
///     #. The getter for the segment's path works as intended.
///
/// @endverbatim
// clang-format on
TEST_F(Segment_UT, getPath)
{
    pipc::utils::StringView path{"segment_path"};
    EXPECT_CALL(segment.file_, getPath()).WillOnce(Return(path));
    EXPECT_EQ(segment.getPath(), path);
}

} // namespace daemon_ut
} // namespace test
