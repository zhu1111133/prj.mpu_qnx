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
#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/string_view.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cerrno>
#include <cmath>  // for roundf
#include <scoped_allocator>
EXCLUDE_COVERAGE_END

#define private public
#include <ara/core/string.h>
#undef private

using ::testing::Eq;
using ::testing::HasSubstr;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;
using ::testing::StrEq;

using PmrString = ara::core::BasicString<ara::core::pmr::polymorphic_allocator<char>>;

extern "C" void abort_handler(int signo);

namespace core_string_ut {
class String_Test : public testing::Test {
   public:
    String_Test();

    using FunStr = std::function<void(ara::core::String&)>;
    using FunStrPositional = std::function<void(ara::core::String&, size_t, size_t)>;
    using FunStrPositional3 = std::function<void(ara::core::String&, size_t, size_t, size_t)>;
    using FunStrPositional4 = std::function<void(ara::core::String&, size_t, size_t, size_t, size_t)>;

    void TestFillTwice() const;
    void TestStringCopiedOnceLoopValid(FunStrPositional funFillStringPositional) const;
    void TestStringCopiedOnce(FunStr funFillString) const;
    void TestStringCopiedTwice(FunStr funFillString) const;
    void TestStringCopiedOncePositional(FunStrPositional funFillStringPositional) const;
    void TestStringCopiedTwicePositional(FunStrPositional funFillStringPositional) const;
    void TestStringOutsideBoundsPos(FunStrPositional funFillStringPositional) const;
    void TestStringOutsideBoundsPosThrows(FunStrPositional funFillStringPositional) const;
    void TestStringOutsideBoundsSize(FunStrPositional funFillStringPositional) const;

    void IsStringEqual(const ara::core::String& strDest, const std::string& exemplary) const;
    void IsStringCopiedOK(const ara::core::String& strDest) const;
    void IsStringViewCopiedOK(const ara::core::StringView& strDest) const;
    void IsStringCopiedOKTwice(const ara::core::String& strDest) const;
    void IsStringEmpty(const ara::core::String& str) const;

   protected:
    static const char testChar;
    static const char testDelim;
    static const char* testStr;
    static const char* testStr2;
    static const size_t testStrLen;
    static const std::string testStrStr;

    std::string std_str;
    ara::core::String core_str;
    const std::string const_std_str;
    const ara::core::String const_core_str;
    std::string empty_std_str;
    ara::core::String empty_core_str;

    const std::string inputStrStd;
    const std::string inputCharStd;
    const ara::core::String inputStrAra;
    const ara::core::String inputCharAra;

    FunStr funConstructor;
    FunStrPositional funConstructorPositional;
    FunStr funAppendOperator;
    FunStr funAppendMethod;
    FunStrPositional funAppendMethodPositional;
    FunStrPositional funAssignMethodPositional;
    FunStrPositional funInsertMethodPositional;
    FunStrPositional3 funInsertMethodPositional3;
    FunStr funAssignOperatorBasicView;
    FunStr funAssignOperatorStringView;
    FunStr funAssignOperatorString;
    FunStr funAssignMethodStringView;
    FunStr funInsertMethodShortened;
    FunStr funReplaceMethodShortened3;
    FunStr funReplaceMethodShortened5;
    FunStr funReplaceMethodIterators;

   private:
};
class CustomAllocator : public std::allocator<char> {};

}  // namespace core_string_ut
