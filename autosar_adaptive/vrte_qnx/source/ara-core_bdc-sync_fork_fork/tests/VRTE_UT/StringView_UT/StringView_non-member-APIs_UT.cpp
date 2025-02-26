//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock-matchers.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstring>
#include <sstream>

#include "common/gmock_matchers.h"
EXCLUDE_COVERAGE_END

#include "ara/core/string_view.h"

using ::testing::Eq;
using ::testing::Ge;
using ::testing::Gt;
using ::testing::IsEmpty;
using ::testing::IsNull;
using ::testing::Le;
using ::testing::Lt;
using ::testing::Not;
using ::testing::StartsWith;

using ara::core::StringView;

extern "C" void abort_handler(int signo);
template class ara::core::internal::basic_string_view<char>;
namespace core_stringView_ut {

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify indirection operator overload, that returns std::basic_ostream type for chaining arguments.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits> std::basic_ostream\<CharT, Traits>& ara::core::internal::operator\<\<(std::basic_ostream\<CharT, Traits>&, basic_string_view\<CharT, Traits> const&)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, PipeIntoOStream)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222473`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView object vs with text array         | StringView object vs is created and        |
/// |          | "one two three four". Create a stringstream ss.     | populated with "one two three four".       |
/// |          |                                                     | stringstream ss is created.                |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Stream the contents of StringView object vs into    | Contents of vs are streamed to ss.         |
/// |          | stringstream ss.                                    |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Create three std::string first, second and third.   | std::string first, second & third are      |
/// |          | Extract three strings ss based on whitespaces and   | created and populated from ss.             |
/// |          | stream to first, second and third.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Check the contents of std::string first, second     | one, two and three are the expected results|
/// |          | and third.                                          | inside first, second and third respectively|
/// +----------+-----------------------------------------------------+--------------------------------------------+

///
/// @endverbatim

TEST(StringViewTest, PipeIntoOStream) {
    const StringView vs{"one two three four"};
    std::stringstream ss;

    ss << vs;
    std::string first, second, third;
    ss >> first >> second >> third;

    EXPECT_EQ(first, "one");
    EXPECT_EQ(second, "two");
    EXPECT_EQ(third, "three");
}

/// @addtogroup StringView_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of the comparison operator overloads with a StringView and types convertible to a StringView.
///
/// *Methods under Test:*
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator==(basic_string_view\<CharT, Traits> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator==(basic_string_view\<CharT, Traits> lhs, Identity\<basic_string_view\<CharT, Traits>> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator==(Identity\<basic_string_view\<CharT, Traits>> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator!=(basic_string_view\<CharT, Traits> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator!=(basic_string_view\<CharT, Traits> lhs, Identity\<basic_string_view\<CharT, Traits>> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator!=(Identity\<basic_string_view\<CharT, Traits>> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator\<(basic_string_view\<CharT, Traits> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator\<(basic_string_view\<CharT, Traits> lhs, Identity\<basic_string_view\<CharT, Traits>> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator\<(Identity\<basic_string_view\<CharT, Traits>> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator>(basic_string_view\<CharT, Traits> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator>(basic_string_view\<CharT, Traits> lhs, Identity\<basic_string_view\<CharT, Traits>> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator>(Identity\<basic_string_view\<CharT, Traits>> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator\<=(basic_string_view\<CharT, Traits> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator\<=(basic_string_view\<CharT, Traits> lhs, Identity\<basic_string_view\<CharT, Traits>> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator\<=(Identity\<basic_string_view\<CharT, Traits>> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator>=(basic_string_view\<CharT, Traits> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator>=(basic_string_view\<CharT, Traits> lhs, Identity\<basic_string_view\<CharT, Traits>> rhs)`
///
/// :cpp:func:`template\<typename CharT, typename Traits> bool ara::core::internal::operator>=(Identity\<basic_string_view\<CharT, Traits>> lhs, basic_string_view\<CharT, Traits> rhs)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_stringView_ut::TEST(StringViewTest, ComparisonOperators)
///   :project: ara-core
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_CORE_02001` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222473`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Create StringView objects vs1 and vs3 and char      | vs1 and vs2 are created with the text      |
/// |          | arrays v2 and v4                                    | with "one two three four".                 |
/// |          |                                                     | vs3 and vs4 are created                    |
/// |          |                                                     | with "one two three four five"             |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Test all comparison operators for different         | The behavior of all the comparison operator|
/// |          | permutations of vs1, vs2, vs3 and vs4.              | overloads are equivalent to their std::_   |
/// |          |                                                     | counterparts for the StringView type and   |
/// |          |                                                     | types convertible to a StringView.         |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
TEST(StringViewTest, ComparisonOperators) {
    StringView vs1{"one two three four"};
    const char vs2[] = "one two three four";
    StringView vs3{"one two three four five"};
    const char vs4[] = "one two three four five";

    EXPECT_TRUE(vs1 == vs1);
    EXPECT_TRUE(vs1 == vs2);
    EXPECT_TRUE(vs2 == vs1);

    EXPECT_TRUE(vs1 != vs3);
    EXPECT_TRUE(vs1 != vs4);
    EXPECT_TRUE(vs4 != vs1);

    EXPECT_TRUE(vs1 < vs3);
    EXPECT_TRUE(vs1 < vs4);
    EXPECT_TRUE(vs2 < vs3);

    EXPECT_TRUE(vs3 > vs1);
    EXPECT_TRUE(vs4 > vs1);
    EXPECT_TRUE(vs3 > vs2);

    EXPECT_TRUE(vs1 <= vs1);
    EXPECT_TRUE(vs1 <= vs2);
    EXPECT_TRUE(vs2 <= vs1);

    EXPECT_TRUE(vs1 >= vs1);
    EXPECT_TRUE(vs1 >= vs2);
    EXPECT_TRUE(vs2 >= vs1);
}

}  // namespace core_stringView_ut
