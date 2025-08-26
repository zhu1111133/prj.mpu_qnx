//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// mockins
#include "mockins/pipc/psx/Psx.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"

// File under test
#define private public
#include "pipc/shmem/File.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace shmem;
using namespace ::testing;

namespace test
{
namespace shmem_ut
{
// clang-format off
/// @defgroup File_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: File_UT
///     :id: TS_UT_File
///     :status: accepted
///     :tests: SC_PIPC_SHMEM
///     :tags: test_interface, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check the Shmem File class public methods.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of shmem File class are tested.
///
///     **Extended test techniques rationale**
///
///         - int pipc::shmem::File::getFd()
///             - equivalence classes testing: applicable, valid and not valid values returned and tested
///             - interface testing: applicable, this is a public function of the File class and it is tested
///
///         - size_t pipc::shmem::File::getSize()
///             - equivalence classes testing: applicable, normal values and maximum value returned and tested
///             - interface testing: applicable, this is a public function of the File class and it is tested
///
///         - bool pipc::shmem::File::create(utils::StringView path, mode_t mode, size_t size, bool exclusive = false)
///             - equivalence classes testing: applicable, true and false values returned and tested, different values for input parameters
///               used and tested
///             - interface testing: applicable, this is a public function of the File class and it is tested
///
///         - bool pipc::shmem::File::close()
///             - equivalence classes testing: applicable, both cases of successful and unsuccessful closing tested
///             - interface testing: applicable, this is a public function of the File class and it is tested
///
///         - bool pipc::shmem::File::unlink()
///             - equivalence classes testing: applicable, both cases of successful and unsuccessful unlinking tested
///             - interface testing: applicable, this is a public function of the File class and it is tested
///
///         - utils::StringView pipc::shmem::File::getPath()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - interface testing: applicable, this is a public function of the File class and it is tested
///
///     .. doxygengroup:: File_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class File_UT : public ::testing::Test
{
public:
    File_UT()
    {
        pipc::psx::mock::MockPsx = &psxMock;
    }

    /**
     * @brief posix Mock
     *
     * Note: the Mock must be declared before the File, because on File destruction the Mock must still be available.
     */
    pipc::psx::mock::Mock_Psx psxMock;

    /** @brief Unit Under Test. */
    File file;
};

/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::close() method call check ok**
///
/// **Test Steps**
///     #. Mock psxMock.close() to return 0 once.
///     #. Call file.close(), expect that the return is true.
///
/// **Expected Result**
///     #. File::close() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(File_UT, closeOk)
{
    EXPECT_CALL(psxMock, close).WillOnce(Return(0));
    EXPECT_TRUE(file.close());
}

/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::close() method call check failure**
///
/// **Test Steps**
///     #. Mock psxMock.close() to return \-1 once.
///     #. Call file.close(), expect that the return is false.
///
/// **Expected Result**
///     #. File::close() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(File_UT, closeNOk)
{
    EXPECT_CALL(psxMock, close).WillOnce(Return(-1));
    EXPECT_FALSE(file.close());
}

/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::unlink() method call check ok**
///
/// **Test Steps**
///     #. Mock psxMock.unlink() to return 0 once.
///     #. Call file.unlink(), expect that the return is true.
///
/// **Expected Result**
///     #. File::unlink() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(File_UT, unlinkOk)
{
    EXPECT_CALL(psxMock, unlink).WillOnce(Return(0));
    EXPECT_TRUE(file.unlink());
}

/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::unlink() method call check failure**
///
/// **Test Steps**
///     #. Mock psxMock.unlink() to return \-1 once.
///     #. Call file.unlink(), expect that the return is false.
///
/// **Expected Result**
///     #. File::unlink() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(File_UT, unlinkNOk)
{
    EXPECT_CALL(psxMock, unlink).WillOnce(Return(-1));
    EXPECT_FALSE(file.unlink());
}

/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::create() method call check failure**
///
/// **Test Steps**
///     #. Mock psxMock.umask to repeatedly return 0, expect 2 calls of this function.
///     #. Mock psxMock.open to return \-1 once.
///     #. Call file.create("file", 066, 1024UL), expect that the return is false.
///     #. Call file.getFd(), expect the return is \-1.
///
/// **Expected Result**
///     #. File::create() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(File_UT, createOpenFail)
{
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, open).WillOnce(Return(-1));
    EXPECT_FALSE(file.create(pipc::utils::StringView{"file"}, 0666, 1024UL));
    EXPECT_EQ(file.getFd(), -1);
}

// clang-format off
/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::create() method call check failure on psx ftruncate**
///
/// **Test Steps**
///     #. Mock psxMock.umask() to repeatedly return 0, expect 2 calls of this function.
///     #. Mock psxMock.close(9) to return 0 once.
///     #. Mock psxMock.unlink() to compare the path argument with \"file\", expect equality, then return 0.
///     #. Mock psxMock.open() to return 9 once.
///     #. Mock psxMock.ftruncate() to return \-1 once.
///     #. Call file.create("file", 0666, 1024UL), expect that the return is false, file was not created.
///
/// **Expected Result**
///     #. File::create() works as intended when encountering an error in psx.ftruncate, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(File_UT, createFtruncateFail)
{
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));
    EXPECT_CALL(psxMock, close(9)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, unlink).WillOnce([&](const char* path) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        return 0;
    });
    EXPECT_CALL(psxMock, open).WillOnce(Return(9));
    EXPECT_CALL(psxMock, ftruncate).WillOnce(Return(-1));
    EXPECT_FALSE(file.create(pipc::utils::StringView{"file"}, 0666, 1024UL));
}

// clang-format off
/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::create() method call check ok**
///
/// **Test Steps**
///     #. Mock psxMock.umask() to repeatedly return 0, expect 2 calls of this function.
///     #. Mock psxMock.open(const char\* path, int flags, mode_t mode) to check that the path is equal to \"file\", flags is equal to O_CREAT | O RDWR,
///        mode is equal to 0764 then return 9 as file descriptor.
///     #. Mock psxMock.ftruncate(int fd, off_t length) to check that the fd is equal to 9, length is equal to 0x1FFFFFFFFUL then return 0.
///     #. Call file.create(\"file\", 0764, 0x1FFFFFFFFUL), expect that the return is true.
///     #. Compare the return of file.getFd() with 9, expect that they are equal.
///     #. Compare the return of file.getSize() with 0x1FFFFFFFFUL, expect that they are equal.
///     #. Mock psxMock.close(9) to return 0.
///     #. Mock psxMock.unlink(const char\* path) to check that the path is equal to \"file\" then return 0.
///
/// **Expected Result**
///     #. File::create() works as intended.
///     #. File::getFd() returns the correct file descriptor.
///     #. File::getSize() returns the correct size.
///
/// @endverbatim
// clang-format on
TEST_F(File_UT, createOk)
{
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));

    EXPECT_CALL(psxMock, open).WillOnce([](const char* path, int flags, mode_t mode) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        EXPECT_EQ(flags, (O_CREAT | O_RDWR));
        EXPECT_EQ(mode, 0764);
        return 9;
    });

    EXPECT_CALL(psxMock, ftruncate).WillOnce([](int fd, off_t length) {
        EXPECT_EQ(fd, 9);
        EXPECT_EQ(length, 0x1FFFFFFFFUL);
        return 0;
    });

    EXPECT_TRUE(file.create(pipc::utils::StringView{"file"}, 0764, 0x1FFFFFFFFUL));
    EXPECT_EQ(file.getFd(), 9);
    EXPECT_EQ(file.getSize(), 0x1FFFFFFFFUL);

    EXPECT_CALL(psxMock, close(9)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, unlink).WillOnce([&](const char* path) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        return 0;
    });
}

// clang-format off
/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::create() method call check with O_EXCL flag**
///
/// **Test Steps**
///     #. Mock psxMock.umask() to repeatedly return 0, expect 2 calls of this function.
///     #. Mock psxMock.open(const char\* path, int flags, mode_t mode) to check that the path is equal to \"file\", flags is equal to O_CREAT | O_RDWR | O_EXCL,
///        mode is equal 0764 then return 9 as file descriptor.
///     #. Mock psx.ftruncate(int fd, off_t length) to check that the fd is equal to 9, length is equal to 10240UL then return 0.
///     #. Call file.create(\"file\", 0764, 10240UL, true), expect the return is true.
///     #. Compare return of file.getFd() with 9, expect that they are equal.
///     #. Compare return of file.getSize() with 1240UL, expect that they are equal.
///     #. Mock psxMock.close(9) to return 0.
///     #. Mock psxMock.unlink(const char\* path) to check that path is equal to \"file\" then return 0.
///
/// **Expected Result**
///     #. File::create() works as intended.
///     #. File::getFd() returns the correct file descriptor.
///     #. File::getSize() returns the correct size.
///
/// @endverbatim
// clang-format on
TEST_F(File_UT, createOkWithExclusiveFlag)
{
    EXPECT_CALL(psxMock, umask).Times(2).WillRepeatedly(Return(0));

    EXPECT_CALL(psxMock, open).WillOnce([](const char* path, int flags, mode_t mode) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        EXPECT_EQ(flags, (O_CREAT | O_RDWR | O_EXCL));
        EXPECT_EQ(mode, 0764);
        return 9;
    });

    EXPECT_CALL(psxMock, ftruncate).WillOnce([](int fd, off_t length) {
        EXPECT_EQ(fd, 9);
        EXPECT_EQ(length, 10240UL);
        return 0;
    });

    EXPECT_TRUE(file.create(pipc::utils::StringView{"file"}, 0764, 10240UL, true));
    EXPECT_EQ(file.getFd(), 9);
    EXPECT_EQ(file.getSize(), 10240UL);

    EXPECT_CALL(psxMock, close(9)).WillOnce(Return(0));
    EXPECT_CALL(psxMock, unlink).WillOnce([&](const char* path) {
        EXPECT_EQ(strcmp(path, "file"), 0);
        return 0;
    });
}

/// @addtogroup File_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: File::getPath() method call check ok**
///
/// **Test Steps**
///     #. Set the file.path to \"test\".
///     #. Call file.getPath() and save the returned value in *result*.
///     #. Compare result with \"test\", expect that they are equal.
///
/// **Expected Result**
///     #. File::getPath() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(File_UT, getOk)
{
    file.path_  = pipc::utils::StringView{"test"};
    auto result = file.getPath();
    EXPECT_EQ(pipc::utils::StringView{"test"}, result);
}
} // namespace shmem_ut
} // namespace test
