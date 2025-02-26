/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/string_helper.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using utils::directoryExists;
using utils::getDirName;
using utils::getFileName;
using utils::rem_File;
using utils::removedir;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::Return;

static int remove_dir_return;

extern "C" int
remove(const char*)
{
    return remove_dir_return;
}

extern "C" void
perror(const char*)
{ }

extern "C" int
nftw(const char*, int (*)(const char*, const struct stat*, int, struct FTW*), int, int)
{
    return 0;
}

//======= BASENAME TEST =====================================================
class TestgetFileName : public ::testing::Test
{
public:
    TestgetFileName()
        : usrLib("/usr/lib")
        , usrSlash("/usr/")
        , usr("usr")
        , tripleslash("///")
        , slash("/")
        , dot(".")
        , dotDot("..")
        , empty("")
        , expUsrSlash("/usr")
        , expLib("lib")
        , expUsr("usr")
        , expSlash("/")
        , expDot(".")
        , expDotdot("..")
    { }

protected:
    ara::core::StringView usrLib;
    ara::core::StringView usrSlash;
    ara::core::StringView usr;
    ara::core::StringView tripleslash;
    ara::core::StringView slash;
    ara::core::StringView dot;
    ara::core::StringView dotDot;
    ara::core::StringView empty;

    utils::pmr::String expUsrSlash;
    utils::pmr::String expLib;
    utils::pmr::String expUsr;
    utils::pmr::String expSlash;
    utils::pmr::String expDot;
    utils::pmr::String expDotdot;
};

namespace get_fname_ut
{

/// @brief Unit Tests of the Get File Name class implementation
///
/// @page GetFNameUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: GetFName_UT
///      :id: TS_UT_GETFNAME
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Get File Name Framework implementation together with its Functions are
///  tested.
///
/// @endverbatim
/// @}

/// @brief getFileName empty string test
/// @param ""
/// @result "."
TEST_F(TestgetFileName, empty)
{
    auto result = getFileName(empty);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expDot, result);
}

/// @brief getfilename trailing slashes test
/// @param "///"
/// @result "/"
TEST_F(TestgetFileName, trailSlashes)
{
    auto result = getFileName(tripleslash);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expSlash, result);
}

/// @brief getFileName full path test
/// @param "/usr/lib"
/// @result "lib"
TEST_F(TestgetFileName, usrLib)
{
    auto result = getFileName(usrLib);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expLib, result);
}

/// @brief getFileName full path test
/// @param "/usr/"
/// @result "usr"
TEST_F(TestgetFileName, usrSlash)
{
    auto result = getFileName(usrSlash);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expUsr, result);
}

/// @brief getFileName full path test
/// @param "usr"
/// @result "usr"
TEST_F(TestgetFileName, usr)
{
    auto result = getFileName(usr);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expUsr, result);
}

/// @brief getFileName dotdot
/// @param ".."
/// @result ".."
TEST_F(TestgetFileName, dotdot)
{
    auto result = getFileName(dotDot);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expDotdot, result);
}
}  //namespace get_fname_ut

//======= DIRNAME TEST =====================================================
class TestgetDirName : public ::testing::Test
{
public:
    TestgetDirName()
        : usrLib("/usr/lib")
        , usrSlash("/usr/")
        , usr("usr")
        , tripleslash("///")
        , slash("/")
        , dot(".")
        , dotDot("..")
        , empty("")
        , expUsrSlash("/usr")
        , expLib("lib")
        , expUsr("usr")
        , expSlash("/")
        , expDot(".")
        , expDotdot("..")
    { }

protected:
    ara::core::StringView usrLib;
    ara::core::StringView usrSlash;
    ara::core::StringView usr;
    ara::core::StringView tripleslash;
    ara::core::StringView slash;
    ara::core::StringView dot;
    ara::core::StringView dotDot;
    ara::core::StringView empty;

    utils::pmr::String expUsrSlash;
    utils::pmr::String expLib;
    utils::pmr::String expUsr;
    utils::pmr::String expSlash;
    utils::pmr::String expDot;
    utils::pmr::String expDotdot;
};

namespace get_dir_ut
{

/// @brief Unit Tests of the Get Directory class implementation
///
/// @page GetDirUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: GetDir_UT
///      :id: TS_UT_TS_CT_GETDIR
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Get Directory Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief getDirName empty
/// @param ""
/// @result ""
TEST_F(TestgetDirName, empty)
{
    auto result = getDirName(empty);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expDot, result);
}

/// @brief getDirName dot
/// @param "."
/// @result "."
TEST_F(TestgetDirName, dot)
{
    auto result = getDirName(dot);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expDot, result);
}

/// @brief getDirName dotdot
/// @param ".."
/// @result "."
TEST_F(TestgetDirName, dotdot)
{
    auto result = getDirName(dotDot);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expDot, result);
}

/// @brief getDirName usrlib
/// @param "/usr/lib"
/// @result "/usr"
TEST_F(TestgetDirName, usrLib)
{
    auto result = getDirName(usrLib);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expUsrSlash, result);
}

/// @brief getDirName usrslash
/// @param "/usr/"
/// @result "/"
TEST_F(TestgetDirName, usrSlash)
{
    auto result = getDirName(usrSlash);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expSlash, result);
}

/// @brief getDirName usr
/// @param "usr"
/// @result "."
TEST_F(TestgetDirName, usr)
{
    auto result = getDirName(usr);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expDot, result);
}

/// @brief getDirName usr
/// @param "/"
/// @result "/"
TEST_F(TestgetDirName, slash)
{
    auto result = getDirName(slash);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expSlash, result);
}

/// @brief getDirName trailing slashes test
/// @param "///"
/// @result "/"
TEST_F(TestgetDirName, trailSlashes)
{
    auto result = getDirName(tripleslash);

    // underlying data pointer has to be accessed
    // - because String and StringView can not be compared directly
    EXPECT_EQ(expSlash, result);
}
}  // namespace get_dir_ut

//======= DIRECTORY EXIST TEST =====================================================
class IsDirectoryExist : public ::testing::Test
{
public:
    IsDirectoryExist()
        : usrLib("/usr/lib")
        , usrSlash("/usr/")
        , usr("usr")
        , tripleslash("///")
        , slash("/")
        , dot(".")
        , dotDot("..")
        , empty("")
        , wrong("/dmdf/er")
    { }

protected:
    ara::core::StringView usrLib;
    ara::core::StringView usrSlash;
    ara::core::StringView usr;
    ara::core::StringView tripleslash;
    ara::core::StringView slash;
    ara::core::StringView dot;
    ara::core::StringView dotDot;
    ara::core::StringView empty;
    ara::core::StringView wrong;
};

namespace dir_exists_ut
{

/// @brief Unit Tests of the Is Directory Exists class implementation
///
/// @page DirExistsUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DirExists_UT
///      :id: TS_UT_DirExists
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Is Directory Exists Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief IsDirectoryExist usrLib
/// @param "/usr/lib"
/// @result true
TEST_F(IsDirectoryExist, usrLib)
{
    auto result = getDirName(usrLib);

    ASSERT_TRUE(directoryExists(result));
}

/// @brief IsDirectoryExist usrSlash
/// @param "/usr/"
/// @result true
TEST_F(IsDirectoryExist, usrSlash)
{
    auto result = getDirName(usrSlash);

    ASSERT_TRUE(directoryExists(result));
}

/// @brief IsDirectoryExist usr
/// @param "usr"
/// @result true
TEST_F(IsDirectoryExist, usr)
{
    auto result = getDirName(usr);

    ASSERT_TRUE(directoryExists(result));
}

/// @brief IsDirectoryExist trippleSlash
/// @param "///"
/// @result true
TEST_F(IsDirectoryExist, tripleslash)
{
    auto result = getDirName(tripleslash);

    ASSERT_TRUE(directoryExists(result));
}

/// @brief IsDirectoryExist dot
/// @param "."
/// @result true
TEST_F(IsDirectoryExist, dot)
{
    auto result = getDirName(dot);

    ASSERT_TRUE(directoryExists(result));
}

/// @brief IsDirectoryExist empty
/// @param " "
/// @result true
TEST_F(IsDirectoryExist, empty)
{
    auto result = getDirName(empty);

    ASSERT_TRUE(directoryExists(result));
}

/// @brief IsDirectoryExist wrong
/// @param "/dmdf/er"
/// @result false
TEST_F(IsDirectoryExist, wrong)
{
    auto result = getDirName(wrong);

    ASSERT_FALSE(directoryExists(result));
}
}  // namespace dir_exists_ut

//======= REMOVE DIRECTORY TEST =====================================================
class Remove : public ::testing::Test
{
public:
    Remove() : test("/etc/folder")
    { }

protected:
    ara::core::String test;
};

namespace remove_ut
{

/// @brief Unit Tests of the Remove class implementation
///
/// @page RemoveUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Remove_UT
///      :id: TS_UT_REMOVE
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Remove Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief rem_File test
/// @result no error
TEST_F(Remove, rem_File_Success)
{
    remove_dir_return = 0;
    EXPECT_EQ(0, rem_File(nullptr, nullptr, 0, nullptr));
}

/// @brief rem_File test
/// @result no error
TEST_F(Remove, rem_File_Failure)
{
    remove_dir_return = -1;
    EXPECT_NE(0, rem_File(nullptr, nullptr, 0, nullptr));
}

/// @brief removedir test
/// @param "/usr/test/folder"
/// @result true
TEST_F(Remove, removedir)
{
    EXPECT_EQ(0, removedir(nullptr));
}

}  //namespace remove_ut

/**
 *  @brief generic main for tests
 *
 *  @param[in] argc number of arguments
 *  @param[in] argv argument list
 *  @result 0 if all tests run successfully
 */

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
