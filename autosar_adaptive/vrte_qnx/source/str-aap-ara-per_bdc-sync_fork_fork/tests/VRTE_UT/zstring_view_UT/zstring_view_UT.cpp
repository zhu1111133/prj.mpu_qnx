/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/zstring_view.h"

#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <gmock/gmock-matchers.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <type_traits>

using ara::core::String;
using ara::core::ZStringView;

namespace test_zstring_view_ut
{
/// @page ZStringViewUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ZStringUnit
///      :id: TS_UT_ZSTRING
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal**
///
///  The implementation of the ZStringView type is tested.
///
///  **Test Details**
///
///  All test cases have no additional environment setup.
///
/// @endverbatim
/// @}



/// @brief Initializing ZStringView with with no parameters.
///
/// **Test Result**: default constructed ZStringView compares equal to empty
/// string
TEST(ZStringView_UT, ConstructFromEmpty)
{
    EXPECT_EQ(ZStringView {}, "");
}

/// @brief Initializing ZStringView with with no parameters.
///
/// **Test Result**: default constructed ZStringView is null terminated.
TEST(ZStringView_UT, ConstructFromEmptyNullTerminated)
{
    ZStringView result {};
    EXPECT_EQ(result.back(), '\0');
}

/// @brief Initialize ZStringView from ara::core::String.
///
/// **Test Result**: ZStringView constructed from String compares equal to 
/// String.
TEST(ZStringView_UT, ConstructFromString)
{
    String example_string { "random_text" };
    ZStringView example_zstring { example_string };
    EXPECT_EQ(example_string, "random_text");

}
/// @brief Initialize ZStringView from a temporary
/// i.e calling ZStringView("text").
///
/// **Test Result**: Constructor from String&& is deleted.
TEST(ZStringView_UT, ConstructFromTempString)
{
    EXPECT_FALSE((std::is_constructible<ZStringView, String&&> {}));
}

/// @brief Initialize from ara::core::StringView.
///
/// **Test Result**: Constructor from StringView is deleted.
TEST(ZStringView_UT, ConstructFromStringView)
{
    EXPECT_FALSE((std::is_constructible<ZStringView, ara::core::StringView> {}));
}

/// @brief Initialize from const char*
///
/// **Test Result**: Constructor from const char* is deleted.
TEST(ZStringView_UT, ConstructFromConstChar)
{
    EXPECT_FALSE((std::is_constructible<ZStringView, const char*> {}));
}

/// @brief Initialize from const char* + size_t.
///
/// **Test Result**: Constructor from char* + size_t is deleted.
TEST(ZStringView_UT, ConstructFromConstCharPointerSize)
{
    EXPECT_FALSE((std::is_constructible<ZStringView, const char*, size_t> {}));
}

/// @brief Check the move operator.
///
/// **Test Result**: Can be trivially move assignable.
TEST(ZStringView_UT, TriviallyMoveAssignable)
{
    EXPECT_TRUE((std::is_trivially_move_assignable<ZStringView> {}));
}

/// @brief Check the move operator.
///
/// **Test Result**: Can be trivially move constructable.
TEST(ZStringView_UT, TriviallyMoveConstuctable)
{
    EXPECT_TRUE((std::is_trivially_move_constructible<ZStringView> {}));
}

/// @brief Check the copy operator.
///
/// **Test Result**: Can be trivially copy assignable.
TEST(ZStringView_UT, TriviallyCopyAssignable)
{
    EXPECT_TRUE((std::is_trivially_copy_assignable<ZStringView> {}));
}

/// @brief Check the copy operator.
///
/// **Test Result**: Can be trivially copy constructable.
TEST(ZStringView_UT, TriviallyCopyConstructable)
{
    EXPECT_TRUE((std::is_trivially_copy_constructible<ZStringView> {}));
}

/// @brief Checks the `FromNullTerminated` method using char.
///
/// **Test Result**: ara::core::Abort called, as a null terminator is in the
/// middle of the string.
TEST(ZStringView_UT, FromNullTerminated_CharNullInside)
{
    const char null_inside[] { "a\0b" };
    auto& actual_no_null = reinterpret_cast<const char(&)[3]>(null_inside);
    EXPECT_DEATH(ZStringView::FromNullTerminated(actual_no_null), "Input cannot contain non-terminating null character.");
}

/// @brief Checks the `FromNullTerminated` method using char.
///
/// **Test Result**: ara::core::Abort called, as there is no null terminator.
TEST(ZStringView_UT, FromNullTerminated_CharNoNull)
{
    // using a 3 long array first to make sure that the next address is not
    // null randomly.
    const char no_null[] { "cdx" };
    auto& actual_no_null = reinterpret_cast<const char(&)[2]>(no_null);
    EXPECT_DEATH(ZStringView::FromNullTerminated(actual_no_null), "First character past the end of input is not a null character.");
}

/// @brief Checks the `FromNullTerminated` method using char.
///
/// **Test Result**: ZStringView created that has the value "ef\0".
TEST(ZStringView_UT, FromNullTerminated_CharSucc)
{
    const char char_array[] { "ef" };
    auto& actual_no_null = reinterpret_cast<const char(&)[2]>(char_array);
    EXPECT_EQ(ZStringView::FromNullTerminated(actual_no_null), "ef");
}

/// @brief Checks the `FromNullTerminated` method using ara::core::String.
///
/// **Test Result**: ZStringView created that has the value "random_text".
TEST(ZStringView_UT, FromNullTerminated_StringSucc)
{
    // String is by default null terminated
    String example_string { "random_text" };
    ZStringView result = ZStringView::FromNullTerminated(example_string);
    EXPECT_EQ(example_string, "random_text");
}

/// @brief Checks the `FromNullTerminated` method using ara::core::StringView.
///
/// **Test Result**: ZStringView created that has the value "ef".
TEST(ZStringView_UT, FromNullTerminated_StringViewSucc)
{
    ara::core::StringView correct { "ef\0" };
    EXPECT_EQ(ZStringView::FromNullTerminated(correct), "ef");
}

/// @brief Checks the `FromNullTerminated` method using char + size.
///
/// **Test Result**: ara::core::Abort called, as a null terminator is in the
/// middle of the string.
TEST(ZStringView_UT, FromNullTerminated_CharSizeNullInside)
{
    const char null_inside[] { "a\0b" };
    EXPECT_DEATH(ZStringView::FromNullTerminated(null_inside, 3), "Input cannot contain non-terminating null character.");
}

/// @brief Checks the `FromNullTerminated` method using char + size.
///
/// **Test Result**: ara::core::Abort called, as there is no null terminator.
TEST(ZStringView_UT, FromNullTerminated_CharSizeNoNull)
{
    const char no_null[] { "cdx" };
    auto& actual_no_null = reinterpret_cast<const char(&)[2]>(no_null);
    EXPECT_DEATH(ZStringView::FromNullTerminated(actual_no_null, 2), "First character past the end of input is not a null character.");
}

/// @brief Checks the `FromNullTerminated` method using ara::core::StringView.
///
/// **Test Result**: ZStringView compares equal to "ef".
TEST(ZStringView_UT, FromNullTerminated_CharSizeSucc)
{
    const char char_array[] { "ef" };
    EXPECT_EQ(ZStringView::FromNullTerminated(char_array, 2), "ef");
}

}  // namespace test_zstring_view_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
