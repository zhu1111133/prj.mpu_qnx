//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2024] ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================


#include <cstring>
#include <string>
#include <sstream>
#include <thread>
#include <chrono>

#include "ara/core/string.h"
#include "ara/core/initialization.h"
#include "pre_allocate.h"

using ara::core::heap::PoolAllocator;
using ara::core::heap::PoolTag;
using namespace std::chrono_literals;

void TestStringClass() {

    using CharT = char;
    using Alloc = PoolAllocator<CharT, PoolTag>;
    using CoreString = ara::core::internal::basic_string<CharT, std::char_traits<CharT>, Alloc>;
    using StlString = std::basic_string<CharT, std::char_traits<CharT>, Alloc>;
    using StlIstringstream = std::basic_istringstream<CharT, std::char_traits<CharT>, Alloc>;
// Constructors

    // test for default constructor
    {
        CoreString empty;
    }
    // explicit basic_string(Allocator const& a)
    {
        const CoreString test(Alloc{});
    }
    // basic_string(internal_type const& other)
    {
        const StlString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        const CoreString strdst(strsrc);
    }
    // basic_string(internal_type&& other) noexcept
    {
        StlString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        CoreString strdst(std::move(strsrc));
    }
    // basic_string(basic_string const& other)
    {
        const CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        const CoreString strdst(strsrc);
    }
    // basic_string(basic_string const& other, Allocator const& a)
    {
        const CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        const CoreString strdst(strsrc, Alloc{});
    }
    // basic_string(basic_string&& other) noexcept
    {
        CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        CoreString strdst(std::move(strsrc));
    }
    // basic_string(basic_string&& other, Allocator const& a)
    {
        CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        CoreString strdst(std::move(strsrc),Alloc{});
    }
    // basic_string(T const& t, size_type pos, size_type n, Allocator const& a = Allocator())
    {
        char cstr [] = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString strdst(cstr, 4, 5, Alloc{});
    }
    // basic_string(size_type count, CharT ch)
    {
        CoreString test(5, '=');
    }
    // basic_string(basic_string const& other, size_type pos, size_type count = npos, Allocator const& a = Allocator())
    {
        const CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        const CoreString strdst(strsrc, 5, 8, Alloc{});
    }
    // basic_string(CharT const* s, size_type count, Allocator const& a = Allocator())
    {
        const char* test = "The roots of the galaxy have grown deep under our careful tending.";
        const CoreString testoutput(test, 9, Alloc{});
    }
    // basic_string(CharT const* s, Allocator const& a = Allocator())
    {
        const char* test = "The roots of the galaxy have grown deep under our careful tending.";
        const CoreString testoutput(test, Alloc{});
    }
    // basic_string(InputIt first, InputIt last, Allocator const& a = Allocator())
    {
        CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        CoreString strdst(strsrc.begin(), strsrc.end(), Alloc{});
    }
    // basic_string(std::initializer_list<CharT> ilist, Allocator const& a = Allocator())
    {
        char testchar = 't';
        const std::initializer_list<char> ilist{testchar};
        CoreString test(ilist, Alloc{});
    }
    // explicit basic_string(basic_string_view<CharT, Traits> sv, Allocator const& a = Allocator())
    {
        ara::core::StringView testStrView;
        CoreString testStr(testStrView, Alloc{});
    }

// Operator=

    // basic_string& operator=(basic_string const& other)
    {
        const CoreString str1;
        CoreString str2;
        str2 = str1;
    }
    //basic_string& operator=(basic_string&& other) noexcept
    {
        CoreString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        CoreString strdst;
        strdst = std::move(strsrc);
    }
    // basic_string& operator=(internal_type const& other)
    {
        const StlString str1("The roots of the galaxy have grown deep under our careful tending.");
        CoreString str2;
        str2 = str1;
    }
    // basic_string& operator=(internal_type&& other)
    {
        StlString strsrc("The roots of the galaxy have grown deep under our careful tending.");
        CoreString strdst;
        strdst = std::move(strsrc);
    }
    // basic_string& operator=(CharT const* s)
    {
        const char* testString = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString test;
        test = testString;
    }
    // basic_string& operator=(CharT c)
    {
        char testchar = 't';
        CoreString test;
        test = testchar;
    }
    // basic_string& operator=(std::initializer_list<CharT> ilist)
    {
        char testchar = 't';
        const std::initializer_list<char> ilist{testchar};
        CoreString test;
        test = ilist;
    }
    // basic_string& operator=(basic_string_view<CharT, Traits> sv)
    {
        ara::core::StringView testStrView = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString testStr;
        testStr = testStrView;
    }

// Operator+

    //basic_string& operator+=(basic_string const& other)
    {
        const CoreString appendStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString testStr("We are forerunners, guardians of all that exists.");
        testStr += appendStr;
    }
    // basic_string& operator+=(internal_type const& other)
    {
        const StlString appendStr = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString testStr("We are forerunners, guardians of all that exists.");
        testStr += appendStr;
    }
    // basic_string& operator+=(CharT c)
    {
        char appendChar = '!';
        CoreString testStr("We are forerunners, guardians of all that exist.");
        testStr += appendChar;
    }
    // basic_string& operator+=(CharT const* s)
    {
        const char* appendStr = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString testStr("We are forerunners, guardians of all that exists.");
        testStr += appendStr;
    }
    // basic_string& operator+=(std::initializer_list<CharT> ilist)
    {
        char appendchar = '!';
        std::initializer_list<char> ilist{appendchar};
        CoreString testStr("We are forerunners, guardians of all that exists.");
        testStr += ilist;
    }
    // basic_string& operator+=(basic_string_view<CharT, Traits> sv)
    {
        ara::core::StringView testStrView = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString testStr("We are forerunners, guardians of all that exists.");
        testStr += testStrView;
    }

// Append

    // basic_string& append(size_type count, CharT c)
    {
        CoreString testStr;
        const size_t count{50};
        testStr.append(count,'*');
    }
    // basic_string& append(basic_string const& other)
    {
        const CoreString appendStr("We are forerunners, guardians of all that exists.");
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr);
    }
    // basic_string& append(basic_string const& other, size_type pos, size_type count)
    {
        const CoreString appendStr("We are forerunners, guardians of all that exists.");
        const size_t count{50};
        const size_t pos{0};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr, pos, count);
    }
    // basic_string& append(internal_type const& other)
    {
        const StlString appendStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr);
    }
    // basic_string& append(internal_type const& other, size_type pos, size_type count)
    {
        const StlString appendStr = "We are forerunners, guardians of all that exists.";
        const size_t count{50};
        const size_t pos{0};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr, pos, count);
    }
    // basic_string& append(CharT const* s, size_type pos, size_type count)
    {
        const char* appendStr = "We are forerunners, guardians of all that exists.";
        const size_t count{50};
        const size_t pos{0};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr, pos, count);
    }
    // basic_string& append(CharT const* s, size_type count)
    {
        const char* appendStr = "We are forerunners, guardians of all that exists.";
        const size_t count{50};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr, count);
    }
    // basic_string& append(CharT const* s)
    {
        const char* appendStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr);
    }
    // basic_string& append(CharT c)
    {
        char appendChar = '!';
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.append(appendChar);
    }
    // basic_string& append(InputIt first, InputIt last)
    {
        CoreString appendStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(appendStr.begin(), appendStr.end());
    }
    // basic_string& append(std::initializer_list<CharT> ilist)
    {
        char appendchar = '!';
        const std::initializer_list<char> ilist{appendchar};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        testStr.append(ilist);
    }
    // basic_string& append(basic_string_view<CharT, Traits> sv)
    {
        ara::core::StringView testStrView = "The roots of the galaxy have grown deep under our careful tending.";
        CoreString testStr("We are forerunners, guardians of all that exists.");
        testStr.append(testStrView);
    }
    // basic_string& append(T const& t, size_type pos, size_type n = npos)
    {
        ara::core::StringView testStrView = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending.");
        const size_t n{50};
        const size_t pos{0};
        testStr.append(testStrView, pos, n);
    }

// Assign

    // basic_string& assign(size_type count, CharT c)
    {
        char testChar = '!';
        const size_t count{50};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(count,testChar);
    }
    // basic_string& assign(basic_string const& other)
    {
        const CoreString assignStr("We are forerunners, guardians of all that exists.");
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(assignStr);
    }
    // basic_string& assign(basic_string const& other, size_type pos, size_type count)
    {
        const CoreString assignStr("We are forerunners, guardians of all that exists.");
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        size_t count{50};
        testStr.assign(assignStr, pos, count);
    }
    // basic_string& assign(basic_string&& other) noexcept
    {
        CoreString assignStr("We are forerunners, guardians of all that exists.");
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(std::move(assignStr));
    }
    // basic_string& assign(internal_type const& other)
    {
        const StlString assignStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(assignStr);
    }
    // basic_string& assign(internal_type const& other, size_type pos, size_type count)
    {
        const StlString assignStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        size_t count{50};
        testStr.assign(assignStr, pos, count);
    }
    // basic_string& assign(internal_type&& other)
    {
        StlString assignStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(std::move(assignStr));
    }
    // basic_string& assign(CharT const* s, size_type pos, size_type count)
    {
        const char* assignStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        size_t count{50};
        testStr.assign(assignStr, pos, count);
    }
    // basic_string& assign(CharT const* s, size_type count)
    {
        const char* assignStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t count{50};
        testStr.assign(assignStr, count);
    }
    // basic_string& assign(CharT const* s)
    {
        const char* assignStr = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(assignStr);
    }
    // basic_string& assign(InputIt first, InputIt last)
    {
        CoreString assignStr("We are forerunners, guardians of all that exists.");
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(assignStr.begin(), assignStr.end());
    }
    // basic_string& assign(std::initializer_list<CharT> ilist)
    {
        char assignChar = '!';
        const std::initializer_list<char> ilist{assignChar};
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(ilist);
    }
    // basic_string& assign(basic_string_view<CharT, Traits> sv)
    {
        ara::core::StringView testStrView = "We are forerunners, guardians of all that exists.";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.assign(testStrView);
    }
    // basic_string& assign(T const& t, size_type pos, size_type n = npos)
    {
        ara::core::StringView testStrView("We are forerunners, guardians of all that exists.");
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const size_t n{50};
        const size_t pos{0};
        testStr.assign(testStrView, pos, n);
    }

// Insert

    // basic_string& insert(size_type index, size_type count, CharT ch)
    {
        char insertChar = ',';
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const size_t index{9};
        const size_t count{50};
        testStr.insert(index, count, insertChar);
    }
    // basic_string& insert(size_type index, CharT const* s)
    {
        const char* insertString = "Alpha";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const size_t index{9};
        testStr.insert(index, insertString);
    }
    // basic_string& insert(size_type index, CharT const* s, size_type count)
    {
        const char* insertString = "Alpha";
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const size_t index{9};
        const size_t count{50};
        testStr.insert(index, insertString, count);
    }
    // basic_string& insert(size_type index, basic_string const& other)
    {
        CoreString insertString("The roots of the galaxy have grown deep under our careful tending");
        CoreString testStr;
        const size_t index{0};
        testStr.insert(index, insertString);
    }
    // basic_string& insert(size_type index, basic_string const& other, size_type index_str, size_type count)
    {
        CoreString insertString("The roots of the galaxy have grown deep under our careful tending");
        CoreString testStr;
        const size_t index{0};
        const size_t index_str{0};
        const size_t count{50};
        testStr.insert(index, insertString, index_str, count);
    }
    // iterator insert(const_iterator pos, CharT ch)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char insertChar = 'R';
        auto const pos = testStr.begin() + 5;
        testStr.insert(pos, insertChar);
    }
    // iterator insert(const_iterator pos, size_type count, CharT ch)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char insertChar = 'R';
        size_t count{50};
        auto const pos = testStr.begin() + 5;
        testStr.insert(pos, count, insertChar);
    }
    // iterator insert(const_iterator pos, InputIt first, InputIt last)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString insertString("Gamma");
        auto const pos = testStr.begin() + 5;
        testStr.insert(pos, insertString.begin(), insertString.end());
    }
    // iterator insert(const_iterator pos, std::initializer_list<CharT> ilist)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto const pos = testStr.begin() + 5;
        char assignChar = '!';
        const std::initializer_list<char> ilist{assignChar};
        testStr.insert(pos, ilist);
    }
    // basic_string& insert(size_type pos, basic_string_view<CharT, Traits> sv)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "Finish the fight";
        testStr.insert(5, testStrView);
    }
    // basic_string& insert(size_type pos1, T const& t, size_type pos2, size_type n = npos)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView insertStrView(
            "universeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeeee");
        size_t pos1{20};
        size_t pos2{0};
        size_t n{50};
        testStr.insert(pos1, insertStrView, pos2, n);
    }

// Erase

    // basic_string& erase(size_type index = 0, size_type count = npos)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t index{0};
        size_t count{4};
        testStr.erase(index, count);
    }
    // iterator erase(const_iterator position)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto const pos = testStr.begin() + 5;
        testStr.erase(pos);
    }
    // iterator erase(const_iterator first, const_iterator last)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 5;
        testStr.erase(first, last);
    }

// Replace

    // basic_string& replace(size_type pos, size_type count, basic_string const& other)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString replaceStr("CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore");
        size_t pos{0};
        size_t count{50};
        testStr.replace(pos, count, replaceStr);
    }
    // basic_string& replace(const_iterator first, const_iterator last, basic_string const& other)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString replaceStr("CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore");
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 3;
        testStr.replace(first, last, replaceStr);
    }
    // basic_string& replace(size_type pos, size_type count, basic_string const& other, size_type pos2, size_type count2)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString replaceStr("CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore");
        size_t pos{0};
        size_t count{50};
        size_t pos2{0};
        size_t count2{50};
        testStr.replace(pos, count, replaceStr, pos2, count2);
    }
    // basic_string& replace(const_iterator first, const_iterator last, InputIt first2, InputIt last2)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString replaceStr("CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore");
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 3;
        auto const first2 = replaceStr.begin();
        auto const last2 = replaceStr.begin() + 3;
        testStr.replace(first, last, first2, last2);
    }
    // basic_string& replace(size_type pos, size_type count, CharT const* cstr, size_type count2)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* replaceStr = "CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore";
        size_t pos{0};
        size_t count{50};
        size_t count2{50};
        testStr.replace(pos, count, replaceStr, count2);
    }
    // basic_string& replace(const_iterator first, const_iterator last, CharT const* cstr, size_type count2)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* replaceStr = "CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore";
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 3;
        size_t count2{50};
        testStr.replace(first, last, replaceStr, count2);
    }
    // basic_string& replace(size_type pos, size_type count, CharT const* cstr)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* replaceStr = "CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore";
        size_t pos{0};
        size_t count{50};
        testStr.replace(pos, count, replaceStr);
    }
    // basic_string& replace(const_iterator first, const_iterator last, CharT const* cstr)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* replaceStr = "CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore";
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 3;
        testStr.replace(first, last, replaceStr);
    }
    // basic_string& replace(size_type pos, size_type count, size_type count2, CharT ch)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char replaceChar = '$';
        size_t pos{0};
        size_t count{50};
        size_t count2{50};
        testStr.replace(pos, count, count2, replaceChar);
    }
    // basic_string& replace(const_iterator first, const_iterator last, size_type count2, CharT ch)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char replaceChar = '$';
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 3;
        size_t count2{50};
        testStr.replace(first, last, count2, replaceChar);
    }
    // basic_string& replace(const_iterator first, const_iterator last, std::initializer_list<CharT> ilist)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char replaceChar = '$';
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 3;
        const std::initializer_list<char> ilist{replaceChar};
        testStr.replace(first, last, ilist);
    }
    // basic_string& replace(size_type pos1, size_type n1, basic_string_view<CharT, Traits> sv)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore";
        size_t pos1{0};
        size_t n1{16};
        testStr.replace(pos1, n1, testStrView.data(), testStrView.size());
    }
    // basic_string& replace(size_type pos1, size_type n1, T const& t, size_type pos2, size_type n2 = npos)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView replaceStrView("CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore");
        size_t pos1{0};
        size_t n1{50};
        size_t pos2{0};
        size_t n2{50};
        testStr.replace(pos1, n1, replaceStrView, pos2, n2);
    }
    // basic_string& replace(const_iterator i1, const_iterator i2, basic_string_view<CharT, Traits> sv)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "CoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCoreCore.";
        auto const first = testStr.begin();
        auto const last = testStr.begin() + 17;
        testStr.replace(first, last, testStrView);
    }

// Basic String View

    // operator basic_string_view<CharT, Traits>() const noexcept
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = testStr;
    }

// At

    // char& at(size_type pos)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        char outputChar = testStr.at(pos);
    }
    // const char& at(size_type pos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        const char outputChar = testStr.at(pos);
    }

// Copy

    // size_type copy(CharT* s, size_type len, size_type pos = 0) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char copyStr[50];
        size_t len{sizeof(copyStr)};
        size_t pos{0};
        testStr.copy(copyStr, len, pos);
    }

// Find

    // size_type find(basic_string const& str, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString findStr("roots of the galaxy have grown deep under our");
        size_t pos{0};
        auto output = testStr.find(findStr,pos);
    }
    // size_type find(CharT const* s, size_type pos, size_type count) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        size_t count{std::strlen(findStr)};
        auto output = testStr.find(findStr, pos, count);
    }
    // size_type find(CharT const* s, size_type pos = 0) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find(findStr, pos);
    }
    // size_type find(CharT ch, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char findChar = 'r';
        size_t pos{0};
        auto output = testStr.find(findChar, pos);
    }
    // size_type find(basic_string_view<CharT, Traits> sv, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find(testStrView, pos);
    }

// Rfind

    // size_type rfind(basic_string const& str, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString findStr("roots of the galaxy have grown deep under our");
        size_t pos{0};
        auto output = testStr.rfind(findStr, pos);
    }
    // size_type rfind(CharT const* s, size_type pos, size_type count) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        size_t count{std::strlen(findStr)};
        auto output = testStr.rfind(findStr, pos, count);
    }
    // size_type rfind(CharT const* s, size_type pos = npos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.rfind(findStr, pos);
    }
    // size_type rfind(CharT ch, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char findChar = 'r';
        size_t pos{0};
        auto output = testStr.rfind(findChar, pos);
    }
    // size_type rfind(basic_string_view<CharT, Traits> sv, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.rfind(testStrView, pos);
    }

// Find First Of

    // size_type find_first_of(CharT const* s, size_type pos, size_type count) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        size_t count{std::strlen(findStr)};
        auto output = testStr.find_first_of(findStr, pos, count);
    }
    // size_type find_first_of(CharT const* s, size_type pos = 0) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_first_of(findStr, pos);
    }
    // size_type find_first_of(CharT ch, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char findChar = 'r';
        size_t pos{0};
        auto output = testStr.find_first_of(findChar, pos);
    }
    // size_type find_first_of(basic_string const& other, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString findStr("roots of the galaxy have grown deep under our");
        size_t pos{0};
        auto output = testStr.find_first_of(findStr, pos);
    }
    // size_type find_first_of(basic_string_view<CharT, Traits> sv, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_first_of(testStrView, pos);
    }

// Find Last Of

    // size_type find_last_of(CharT const* s, size_type pos, size_type count) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        size_t count{std::strlen(findStr)};
        auto output = testStr.find_last_of(findStr, pos, count);
    }
    // size_type find_last_of(CharT const* s, size_type pos = npos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_last_of(findStr, pos);
    }
    // size_type find_last_of(CharT ch, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char findChar = 'r';
        size_t pos{0};
        auto output = testStr.find_last_of(findChar, pos);
    }
    // size_type find_last_of(basic_string const& other, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString findStr("roots of the galaxy have grown deep under our");
        size_t pos{0};
        auto output = testStr.find_last_of(findStr, pos);
    }
    // size_type find_last_of(basic_string_view<CharT, Traits> sv, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_last_of(testStrView, pos);
    }

// Find First Not Of

    // size_type find_first_not_of(CharT const* s, size_type pos, size_type count) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        size_t count{std::strlen(findStr)};
        auto output = testStr.find_first_not_of(findStr, pos, count);
    }
    // size_type find_first_not_of(CharT const* s, size_type pos = 0) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_first_not_of(findStr, pos);
    }
    // size_type find_first_not_of(CharT ch, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char findChar = 'r';
        size_t pos{0};
        auto output = testStr.find_first_not_of(findChar, pos);
    }
    // size_type find_first_not_of(basic_string const& other, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString findStr("roots of the galaxy have grown deep under our");
        size_t pos{0};
        auto output = testStr.find_first_not_of(findStr, pos);
    }
    // size_type find_first_not_of(basic_string_view<CharT, Traits> sv, size_type pos = 0) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_first_not_of(testStrView, pos);
    }

// Find Last Not Of

    // size_type find_last_not_of(CharT const* s, size_type pos, size_type count) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        size_t count{std::strlen(findStr)};
        auto output = testStr.find_last_not_of(findStr, pos, count);
    }
    // size_type find_last_not_of(CharT const* s, size_type pos = npos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* findStr = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_last_not_of(findStr, pos);
    }
    // size_type find_last_not_of(CharT ch, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char findChar = 'r';
        size_t pos{0};
        auto output = testStr.find_last_not_of(findChar, pos);
    }
    // size_type find_last_not_of(basic_string const& other, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString findStr("roots of the galaxy have grown deep under our");
        size_t pos{0};
        auto output = testStr.find_last_not_of(findStr, pos);
    }
    // size_type find_last_not_of(basic_string_view<CharT, Traits> sv, size_type pos = npos) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView testStrView = "roots of the galaxy have grown deep under our";
        size_t pos{0};
        auto output = testStr.find_last_not_of(testStrView, pos);
    }

// Compare

    // int compare(basic_string const& other) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString compareStr("The roots of the galaxy have grown deep under our careful tending");
        int output = testStr.compare(compareStr);
    }
    // int compare(size_type pos, size_type count, basic_string const& other) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString compareStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        size_t count{compareStr.size()};
        int output = testStr.compare(pos, count, compareStr);
    }
    // int compare(size_type pos1, size_type count1, basic_string const& other, size_type pos2, size_type count2) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const CoreString compareStr("roots of the galaxy");
        size_t pos1{4};
        size_t count1{5};
        size_t pos2{0};
        size_t count2{5};
        int output = testStr.compare(pos1, count1, compareStr, pos2, count2);
    }
    // int compare(internal_type const& other) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const StlString compareStr("The roots of the galaxy have grown deep under our careful tending");
        int output = testStr.compare(compareStr);
    }
    // int compare(size_type pos, size_type count, internal_type const& other) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const StlString compareStr = "The roots of the galaxy have grown deep under our careful tending";
        size_t pos{0};
        size_t count{compareStr.size()};
        int output = testStr.compare(pos, count, compareStr);
    }
    // int compare(size_type pos1, size_type count1, internal_type const& other, size_type pos2, size_type count2) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const StlString compareStr = "roots of the galaxy";
        size_t pos1{4};
        size_t count1{30};
        size_t pos2{0};
        size_t count2{30};
        int output = testStr.compare(pos1, count1, compareStr, pos2, count2);
    }
    // int compare(CharT const* s) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* compareStr = "The roots of the galaxy have grown deep under our careful tending";
        int output = testStr.compare(compareStr);
    }
    // int compare(size_type pos1, size_type count1, CharT const* s) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* compareStr = "The roots of the galaxy have grown deep under our careful tending";
        size_t pos1{0};
        size_t count1{std::strlen(compareStr)};
        int output = testStr.compare(pos1, count1, compareStr);
    }
    // int compare(size_type pos1, size_type count1, CharT const* s, size_type pos2, size_type count2) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* compareStr = "roots of the galaxy";
        size_t pos1{4};
        size_t count1{30};
        size_t pos2{0};
        size_t count2{30};
        int output = testStr.compare(pos1, count1, compareStr, pos2, count2);
    }
    // int compare(size_type pos1, size_type count1, CharT const* s, size_type count2) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const char* compareStr = "roots of the galaxy have grown deep under our";
        size_t pos1{4};
        size_t count1{30};
        size_t count2{std::strlen(compareStr)};
        int output = testStr.compare(pos1, count1, compareStr, count2);
    }
    // int compare(basic_string_view<CharT, Traits> sv) const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView compareStrView = "roots of the galaxy have grown deep under our";
        int output= testStr.compare(compareStrView);
        output = testStr.compare(ara::core::StringView(testStr));
    }
    // int compare(size_type pos1, size_type n1, basic_string_view<CharT, Traits> sv) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        ara::core::StringView compareStrView = "roots of the galaxy have grown deep under our";
        size_t pos1{4};
        size_t n1{compareStrView.size()};
        int output = testStr.compare(pos1, n1, compareStrView);
    }
    // int compare(size_type pos1, size_type n1, T const& t, size_type pos2, size_type n2 = npos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const ara::core::StringView compareStrView("The roots of the galaxy have grown deep under our careful tending");
        size_t pos1{0};
        size_t n1{30};
        size_t pos2{0};
        size_t n2{30};
        int output = testStr.compare(pos1, n1, compareStrView, pos2, n2);
    }

// Empty

    // bool empty() const noexcept
    {
        const CoreString testStr;
        bool output = testStr.empty();
    }

// Size

    // size_type size() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.size();
    }

// Length

    // size_type length() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.length();
    }

// Max Size

    // size_type max_size() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.max_size();
    }

// Capacity

    // size_type capacity() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.capacity();
    }

// Reserve

    // void reserve(size_type newCap = 0)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t newCap = 60;
        testStr.reserve(newCap);
    }

// Resize

    // void resize(size_type count)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t count = 10;
        testStr.resize(count);
    }
    // void resize(size_type count, CharT ch)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t count = 60;
        char replaceChar = ' ';
        testStr.resize(count, replaceChar);
    }

// Shrink To Fit

    // void shrink_to_fit()
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.shrink_to_fit();
    }

// Clear

    // void clear() noexcept
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.clear();
    }

// C Str

    // CharT const* c_str() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.c_str();
    }

// Data

    // CharT const* data() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.data();
    }

// Operator[]

    // CharT& operator[](size_type pos)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        auto output = testStr[pos];
    }
    // CharT const& operator[](size_type pos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        const auto output = testStr[pos];
    }

// Front

    // CharT& front()
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.front();
    }
    // CharT const& front() const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.front();
    }

// Back

    // CharT& back()
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.back();
    }
    // CharT const& back() const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.back();
    }

// Push Back

    // void push_back(CharT ch)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        char pushChar = '!';
        testStr.push_back(pushChar);
    }

// Pop Back

    // void pop_back()
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        testStr.pop_back();
    }

// Substr

    // basic_string substr(size_type pos = 0, size_type count = npos) const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        size_t pos{0};
        size_t count{50};
        auto output = testStr.substr(pos, count);
    }

// Swap

    // void swap(basic_string& other)
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        CoreString swapStr("We are forerunners, guardians of all that exists.");
        testStr.swap(swapStr);
    }

// Begin

    // iterator begin() noexcept
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.begin();
    }
    // const_iterator begin() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.begin();
    }

// Cbegin

    // const_iterator cbegin() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.cbegin();
    }

// End

    // iterator end() noexcept
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.end();
    }
    // const_iterator end() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.end();
    }

// Cend

    // const_iterator cend() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.cend();
    }

// Rbegin

    // reverse_iterator rbegin() noexcept
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.rbegin();
    }
    // const_reverse_iterator rbegin() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.rbegin();
    }

// Crbegin

    // const_reverse_iterator crbegin() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.crbegin();
    }

// Rend

    // reverse_iterator rend() noexcept
    {
        CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        auto output = testStr.rend();
    }
    // const_reverse_iterator rend() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.rend();
    }

// Crend

    // const_reverse_iterator crend() const noexcept
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.crend();
    }

// Get Allocator

    // allocator_type get_allocator() const
    {
        const CoreString testStr("The roots of the galaxy have grown deep under our careful tending");
        const auto output = testStr.get_allocator();
    }

// Non-member APIs

// Operator+

    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs,
    //                                                  basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs,
    //                                                  basic_string<CharT, Traits, Allocator> const& rhs)
    {
        CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs,
    //                                                  basic_string<CharT, Traits, Allocator>&& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + std::move(rhs);
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs,
    //                                                  basic_string<CharT, Traits, Allocator>&& rhs)
    {
        CoreString lhs("We are forerunners, guardians of all that exists.");
        CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = std::move(lhs) + std::move(rhs);
    }
    // basic_string<CharT, Traits, Allocator> operator+(CharT const* lhs, basic_string<CharT, Traits, Allocator>&& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + std::move(rhs);
    }
    // basic_string<CharT, Traits, Allocator> operator+(CharT lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        CharT lhs = 'T';
        const CoreString rhs("he roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(CharT lhs, basic_string<CharT, Traits, Allocator>&& rhs)
    {
        CharT lhs = 'T';
        CoreString rhs("he roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + std::move(rhs);
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs, CharT const* rhs)
    {
        CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        CoreString output = std::move(lhs) + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator>&& lhs, CharT rhs)
    {
        CoreString lhs("We are forerunners, guardians of all that exists");
        CharT rhs = '.';
        CoreString output = std::move(lhs) + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                                                       basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs,
    //                                                  std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        CoreString output = lhs + rhs;
    }
    // basic_string<CharT, Traits, Allocator> operator+(basic_string<CharT, Traits, Allocator> const& lhs, CharT rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists");
        CharT rhs = '.';
        CoreString output = lhs + rhs;
    }

// Operator==

    // bool operator==(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs == rhs);
    }
    // bool operator==(basic_string<CharT, Traits, Allocator> const& lhs,
    //            std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs == rhs);
    }
    // bool operator==(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                      basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs == rhs);
    }
    // bool operator==(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs == rhs);
    }
    // bool operator==(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        bool output = (lhs == rhs);
    }

// Operator!=

    // bool operator!=(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs != rhs);
    }
    // bool operator!=(basic_string<CharT, Traits, Allocator> const& lhs,
    //            std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs != rhs);
    }
    // bool operator!=(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                      basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs != rhs);
    }
    // bool operator!=(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs != rhs);
    }
    // bool operator!=(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        bool output = (lhs != rhs);
    }

// Operator<

    // bool operator<(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs < rhs);
    }
    // bool operator<(basic_string<CharT, Traits, Allocator> const& lhs,
    //           std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs < rhs);
    }
    // bool operator<(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                     basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs < rhs);
    }
    // bool operator<(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs < rhs);
    }
    // bool operator<(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        bool output = (lhs < rhs);
    }

// Operator<=

    // bool operator<=(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs <= rhs);
    }
    // bool operator<=(basic_string<CharT, Traits, Allocator> const& lhs,
    //            std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs <= rhs);
    }
    // bool operator<=(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                      basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs <= rhs);
    }
    // bool operator<=(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs <= rhs);
    }
    // bool operator<=(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        bool output = (lhs <= rhs);
    }

// Operator>

    // bool operator>(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs > rhs);
    }
    // bool operator>(basic_string<CharT, Traits, Allocator> const& lhs,
    //           std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs > rhs);
    }
    // bool operator>(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                     basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs > rhs);
    }
    // bool operator>(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs > rhs);
    }
    // bool operator>(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        bool output = (lhs > rhs);
    }

// Operator >=

    // bool operator>=(basic_string<CharT, Traits, Allocator> const& lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs >= rhs);
    }
    // bool operator>=(basic_string<CharT, Traits, Allocator> const& lhs,
    //            std::basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const StlString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs >= rhs);
    }
    // bool operator>=(std::basic_string<CharT, Traits, Allocator> const& lhs,
    //                      basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const StlString lhs("We are forerunners, guardians of all that exists.");
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs >= rhs);
    }
    // bool operator>=(CharT const* lhs, basic_string<CharT, Traits, Allocator> const& rhs)
    {
        const char* lhs = "We are forerunners, guardians of all that exists.";
        const CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        bool output = (lhs >= rhs);
    }
    // bool operator>=(basic_string<CharT, Traits, Allocator> const& lhs, CharT const* rhs)
    {
        const CoreString lhs("We are forerunners, guardians of all that exists.");
        const char* rhs = "The roots of the galaxy have grown deep under our careful tending";
        bool output = (lhs >= rhs);
    }

// Operator<<

    // std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
    //                                               basic_string<CharT, Traits, Allocator> const& str)
    {
        const CoreString str("We are forerunners, guardians of all that exists.");
        std::cout << str; 
    }
    // std::basic_istream<CharT, Traits>& operator>>(std::basic_istream<CharT, Traits>& is,
    //                                               basic_string<CharT, Traits, Allocator>& str)
    {
        StlString stl_str("We are forerunners, guardians of all that exists.");
        CoreString core_str;
        StlIstringstream is(stl_str.c_str());
        is >> core_str;
    }

// Swap

    // void swap(BasicString<Allocator>& lhs, BasicString<Allocator>& rhs)
    {
        CoreString lhs("We are forerunners, guardians of all that exists.");
        CoreString rhs("The roots of the galaxy have grown deep under our careful tending");
        ara::core::swap(lhs, rhs);
    }

// Getline

    // std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>& input,
    //                                            internal::basic_string<CharT, Traits, Allocator>& s, CharT delim)
    {
        CharT delim = '_';
        const char* testStr = "We are forerunners, guardians of all that exists.";
        CoreString s;
        StlIstringstream input(testStr);
        ara::core::getline(input, s, delim);
    }
    // std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>&& input,
    //                                            internal::basic_string<CharT, Traits, Allocator>& s, CharT delim)
    {
        CharT delim = '_';
        const char* testStr = "We are forerunners, guardians of all that exists.";
        CoreString strExe;
        StlIstringstream iss1(testStr);
        ara::core::getline(std::move(iss1), strExe, delim);
    }
    // std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>& input,
    //                                            internal::basic_string<CharT, Traits, Allocator>& s)
    {
        const char* testStr = "We are forerunners, guardians of all that exists.";
        CoreString strExe;
        StlIstringstream iss1(testStr);
        ara::core::getline(iss1, strExe);
    }
    // std::basic_istream<CharT, Traits>& getline(std::basic_istream<CharT, Traits>&& input,
    //                                            internal::basic_string<CharT, Traits, Allocator>& s)
    {
        const char* testStr = "We are forerunners, guardians of all that exists.";
        CoreString strExe;
        StlIstringstream iss1(testStr);
        ara::core::getline(std::move(iss1), strExe);
    }

// Stoi

    // inline int stoi(String const& str, size_t* pos = nullptr, int base = 10)
    {
        const ara::core::String str(" 12345");
        const char* str2 = "12345We are forerunners, guardians of all that exists.";
        size_t pos = 2;
        int base = 10;
        int output = ara::core::stoi(str, &pos, base);
        int output2 = ara::core::stoi(str2, &pos, base);
    }

// Stol

    // inline long stol(String const& str, size_type* pos = nullptr, int base = 10)
    {
        const ara::core::String str("12345");
        const char* str2 = "12345We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        int base = 10;
        long output = ara::core::stol(str, pos, base);
        long output2 = ara::core::stol(str2, pos, base);
    }

// Stoll

    // inline long long stoll(String const& str, size_type* pos = nullptr, int base = 10)
    {
        const ara::core::String str("12345");
        const char* str2 = "12345We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        int base = 10;
        long long output = ara::core::stoll(str, pos, base);
        long long output2 = ara::core::stoll(str2, pos, base);
    }

// Stoul

    // inline unsigned long stoul(String const& str, size_type* pos = nullptr, int base = 10)
    {
        const ara::core::String str("12345");
        const char* str2 = "12345We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        int base = 10;
        unsigned long output = ara::core::stoul(str, pos, base);
        unsigned long output2 = ara::core::stoul(str2, pos, base);
    }

// Stoull

    // inline unsigned long long stoull(String const& str, size_type* pos = nullptr, int base = 10)
    {
        const ara::core::String str("12345");
        const char* str2 = "12345We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        int base = 10;
        unsigned long long output = ara::core::stoull(str, pos, base);
        unsigned long long output2 = ara::core::stoull(str2, pos, base);
    }

// Stof

    // inline float stof(String const& str, size_type* pos = nullptr)
    {
        const ara::core::String str("12345.1");
        const char* str2 = "12345.1We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        float output = ara::core::stof(str, pos);
        float output2 = ara::core::stof(str2, pos);
    }

// Stod

    // inline double stod(String const& str, size_type* pos = nullptr)
    {
        const ara::core::String str("12345.1");
        const char* str2 = "12345.1We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        double output = ara::core::stod(str, pos);
        double output2 = ara::core::stod(str2, pos);
    }

// Stold

    // inline long double stold(String const& str, size_type* pos = nullptr)
    {
        const ara::core::String str("12345.1");
        const char* str2 = "12345.1We are forerunners, guardians of all that exists.";
        size_t* pos = nullptr;
        long double output = ara::core::stold(str, pos);
        long double output2 = ara::core::stold(str2, pos);
    }

// To String

    // String to_string(T val)
    {
        int int_val = 8;
        ara::core::String outStr = ara::core::to_string(int_val);

        long long_val = std::numeric_limits<long>::max();
        CoreString outStr1 = ara::core::to_string(long_val, Alloc{});

        long long long_long_val = std::numeric_limits<long long>::min();
        CoreString outStr2 = ara::core::to_string(long_long_val, Alloc{});

        unsigned uval = 8;
        ara::core::String outStr3 = ara::core::to_string(uval);

        unsigned long ulong_val = std::numeric_limits<unsigned long>::max();
        CoreString outStr4 = ara::core::to_string(ulong_val, Alloc{});

        unsigned long long ulong_long_val = std::numeric_limits<unsigned long long>::max();
        CoreString outStr5 = ara::core::to_string(ulong_long_val, Alloc{});

        float float_val = 8.0f;
        ara::core::String outStr6 = ara::core::to_string(float_val);

        // The string representation of this number has 48 digits, so no SSO will occur
        double double_val = 1e40;
        CoreString outStr7 = ara::core::to_string(double_val, Alloc{});

        long double long_double_val = 1e40;
        CoreString outStr8 = ara::core::to_string(long_double_val, Alloc{});
    }

// Operator()

    // result_type operator()(ara::core::String const& s) const noexcept
    {
        const ara::core::String testStr = "12345";
        const auto resHash = std::hash<ara::core::String>{}(testStr);
    }
    // result_type operator()(ara::core::internal::basic_string<CharT, Traits, Allocator> const& s) const noexcept
    {
        const CoreString testStr("We are forerunners, guardians of all that exists");
        const auto resHash = std::hash<CoreString>{}(testStr);
    }
}

int main() {
    std::cout << "Initialization of cout resources" << std::endl;
    ara::core::pmr::GlobalSafeMemoryPool<ara::core::heap::PoolTag>::get().initialize(1000000); // After this call, the program is aborted if heap allocations occur see ban_heap library
    auto ret = ara::core::Initialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestStringClass(); 
    
    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    ara::core::pmr::GlobalSafeMemoryPool<ara::core::heap::PoolTag>::get().deinitialize();
    return 0;
}
