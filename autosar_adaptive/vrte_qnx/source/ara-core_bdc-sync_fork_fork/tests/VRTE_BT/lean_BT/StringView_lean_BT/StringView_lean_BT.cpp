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

#include <array>
#include <cstring>
#include <sstream>

#include "ara/core/string_view.h"
#include "ban_heap.h"
#include "ara/core/initialization.h"


// Create an instance of ara::core::internal::basic_string_view and call all of its public methods
void BasicStringViewTestWithOverloadedOperators() {

    using LeanBtStringView = ara::core::StringView;
    const LeanBtStringView StringView_Costobj = "The Quick Brown Quick decided to jump into the well";
    LeanBtStringView StringView_NonCostobj_Copy = "The Quick Brown Quick decided to jump out of the well by itself";
    LeanBtStringView StringView_NonCostobj = "The Quick Brown Quick decided to jump out of the well by itself";
    const char test[] = "Blue";

    //constexpr bool operator==(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs)
    auto comparedatastringview = (StringView_NonCostobj == StringView_NonCostobj_Copy);

    //constexpr bool operator==(basic_string_view<CharT, Traits> lhs,Identity<basic_string_view<CharT, Traits>> rhs)
    comparedatastringview = (StringView_NonCostobj == test);

    //constexpr bool operator==(Identity<basic_string_view<CharT, Traits>> lhs,basic_string_view<CharT, Traits> rhs) noexcept
    comparedatastringview = (test == StringView_NonCostobj);

    //bool operator!=(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (StringView_NonCostobj != StringView_NonCostobj_Copy);

    //constexpr bool operator!=(basic_string_view<CharT, Traits> lhs,Identity<basic_string_view<CharT, Traits>> rhs)
    comparedatastringview = (StringView_NonCostobj != test);

    //bool operator!=(Identity<basic_string_view<CharT, Traits>> lhs,basic_string_view<CharT, Traits> rhs) noexcept
    comparedatastringview = (test != StringView_NonCostobj);

    //bool operator<(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (StringView_NonCostobj < StringView_NonCostobj_Copy);

    //bool operator<(basic_string_view<CharT, Traits> lhs, Identity<basic_string_view<CharT, Traits>> rhs)
    comparedatastringview = (StringView_NonCostobj < test);

    //bool operator<(Identity<basic_string_view<CharT, Traits>> lhs, basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (test < StringView_NonCostobj);

    //bool operator>(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (StringView_NonCostobj > StringView_NonCostobj_Copy);

    //bool operator>(basic_string_view<CharT, Traits> lhs, Identity<basic_string_view<CharT, Traits>> rhs)
    comparedatastringview = (StringView_NonCostobj > test);

    //bool operator>(Identity<basic_string_view<CharT, Traits>> lhs,basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (test > StringView_NonCostobj);

    //bool operator<=(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (StringView_NonCostobj <= StringView_NonCostobj_Copy);

    //bool operator<=(basic_string_view<CharT, Traits> lhs, Identity<basic_string_view<CharT, Traits>> rhs)
    comparedatastringview = (StringView_NonCostobj <= test);

    //bool operator<=(Identity<basic_string_view<CharT, Traits>> lhs,basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (test <= StringView_NonCostobj);

    //bool operator>=(basic_string_view<CharT, Traits> lhs, basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (StringView_NonCostobj >= StringView_NonCostobj_Copy);

    //bool operator>=(basic_string_view<CharT, Traits> lhs,Identity<basic_string_view<CharT, Traits>> rhs)
    comparedatastringview = (StringView_NonCostobj >= test);

    //bool operator>=(Identity<basic_string_view<CharT, Traits>> lhs,basic_string_view<CharT, Traits> rhs)
    comparedatastringview = (test >= StringView_NonCostobj);

    // inline std::basic_ostream<CharT, Traits>& operator<<(std::basic_ostream<CharT, Traits>& os,
    //                                                      basic_string_view<CharT, Traits> const& v)
    std::cout << StringView_NonCostobj;
}

// Create an instance of ara::core::StringView and call all of its public methods
void TestBasicStringViewClass() {

    using LeanBtStringView = ara::core::StringView;
    constexpr std::size_t kTestPosition = 3;
    LeanBtStringView stringview_empty;
    LeanBtStringView stringview_singular = "Q";
    LeanBtStringView StringView_NonCostobj = "The Quick Brown Quick decided to jump into the well";
    LeanBtStringView StringView_NonCostobj_Swap = "The Quick Brown Quick decided to jump out of the well";
    LeanBtStringView StringView_NonCostobj_Copy = "The Quick Brown Quick decided to jump out of the well by itself";
    std::array<char, 20> destinationpointer;
    size_t const totaRequiredLength = 64;
    size_t pos{3};

    //Default constructor
    LeanBtStringView().data();

    //Default copy constructor
    const LeanBtStringView StringView_obj = "The Quick Brown Quick decided to jump into the well";
    LeanBtStringView StringViewCopyConstructor(StringView_obj);

    //Constructs a view of the first count characters of the character array
    char const text[] = "The Quick Brown Quick decided to jump into the well";
    char const test_example_1[] = "Brown";
    char const test_example_2[] = "X";
    size_t const totalLen = strlen(text);
    const char *pointer = text;
    const char *example_pointer_1 = test_example_1;
    const char *example_pointer_2 = test_example_2;
    const char *example_pointer_empty = nullptr;
    LeanBtStringView const StringViewPointertoCharArrayWithTotalLength(pointer, totalLen);

    //Constructs a view of the null-terminated character string pointed to by p
    LeanBtStringView StringViewPointertoCharArray(pointer);

    //Constructs a view over the entirety of the passed in string
    std::string const const_string = "The Quick"; // using SSO
    LeanBtStringView StringViewWithConstString(const_string);

    //const_iterator begin()
    auto begindata = StringView_obj.begin();

    //const_iterator cbegin()
    auto cbegindata = StringView_obj.cbegin();

    //const_iterator end()
    auto enddata = StringView_obj.end();

    //const_iterator cend()
    auto cenddata = StringView_obj.cend();

    //const_reverse_iterator rbegin()
    auto reversebegindata = StringView_obj.rbegin();

    //const_reverse_iterator crbegin()
    auto constantreversebegindata = StringView_obj.crbegin();

    //const_reverse_iterator rend()
    auto reverseenddata = StringView_obj.rend();

    //const_reverse_iterator crend()
    auto constantreverseenddata = StringView_obj.crend();

    //size()
    auto sizeofstringview = StringView_obj.size();

    //length()
    auto lengthofstringview = StringView_obj.length();

    //max_size()
    StringView_obj.max_size();

    //empty()
    bool isemptystringview = StringView_obj.empty();

    // constexpr const_reference operator[](size_type pos) const
    const auto& output = StringView_obj[pos];

    //const_reference at(size_type pos)
    auto stringviewatoperator = StringViewPointertoCharArrayWithTotalLength.at(2);

    //const_reference front()
    auto stringviewfrontoperator = StringView_obj.front();

    //const_reference back()
    auto stringviewbackoperator = StringView_obj.back();

    //const_pointer data()
    auto stringviewdata = StringView_obj.data();

    //remove_prefix(size_type n)
    StringView_NonCostobj.remove_prefix(kTestPosition);

    //remove_suffix(size_type n)
    StringView_NonCostobj.remove_suffix(kTestPosition);

    //swap(basic_string_view& other)
    StringView_NonCostobj.swap(StringView_NonCostobj_Swap);

    //copy(pointer dest, size_type count, size_type pos = 0ULL)
    auto copieddatawithposition = StringView_NonCostobj_Copy.copy(destinationpointer.data(),10,4);

    //basic_string_view substr(size_type pos = 0ULL, size_type count = npos)
    auto substrdata = StringView_NonCostobj_Copy.substr(2);

    //int compare(basic_string_view v)
    auto comparedata = StringView_NonCostobj.compare(StringView_obj);

    //int compare(size_type pos1, size_type count1, basic_string_view v)
    auto comparepositiondata = StringView_NonCostobj.compare(4, 2, StringView_obj);

    //int compare(size_type pos1, size_type count1, basic_string_view v, size_type pos2, size_type count2)
    auto comparepositionstringviewdata = StringView_NonCostobj.compare(4, 2, StringView_obj, 0, 2);

    //int compare(const_pointer s)
    auto compareconstantpointerstringviewdata = StringView_NonCostobj.compare(pointer);

    //int compare(size_type pos1, size_type count1, const_pointer s)
    auto compareconstantpointerwithpositionsizedata = StringView_NonCostobj.compare(4,2,pointer);

    //int compare(size_type pos1, size_type count1, const_pointer s, size_type count2)
    auto compareconstantpointerwithpositionsizestringdata = StringView_NonCostobj.compare(4,2,pointer,0);

    //size_type find(basic_string_view v, size_type pos = 0ULL)
    auto findinstringview = StringView_NonCostobj.find(StringView_NonCostobj_Copy , 2);

    //size_type find(value_type ch, size_type pos = 0ULL)
    auto findcharinstringview = StringView_NonCostobj.find('B', 2);
    findcharinstringview = StringView_NonCostobj.find('B', 300);
    findcharinstringview = StringView_NonCostobj.find('X', 2);

    //size_type find(const_pointer s, size_type pos, size_type sub_string_length)
    auto findpointerinstringviewdata = StringView_NonCostobj.find(pointer, 4, 2);
    findpointerinstringviewdata = StringView_NonCostobj.find(pointer, 300, 2);
    findpointerinstringviewdata = StringView_NonCostobj.find(pointer, 30, 0);
    findpointerinstringviewdata = StringView_NonCostobj.find(example_pointer_1, 0, 4);

    //size_type find(const_pointer s, size_type pos = 0ULL)
    auto findpointerinstringview = StringView_NonCostobj.find(pointer,4);

    //size_type rfind(basic_string_view v, size_type pos = npos) const noexcept
    auto reversefindinstringview = StringView_NonCostobj.rfind(StringView_NonCostobj_Copy , 2);

    //size_type rfind(value_type c, size_type pos = npos)
    auto reversefindcharinstringview = StringView_NonCostobj.rfind('B' , 2);
    reversefindcharinstringview = StringView_NonCostobj.rfind('B' , 200);
    reversefindcharinstringview = StringView_NonCostobj.rfind('X' , 2);
    reversefindcharinstringview = stringview_empty.rfind('M' , 2);

    //size_type rfind(const_pointer s, size_type pos, size_type sub_string_length)
    auto reversefindpointerinstringviewdata = StringView_NonCostobj.rfind(pointer,4,2);
    reversefindpointerinstringviewdata = StringView_NonCostobj.rfind(pointer,200,50);
    reversefindpointerinstringviewdata = stringview_empty.rfind(pointer,4,2);

    //size_type rfind(const_pointer s, size_type pos = npos)
    auto reversefindpointerinstringview = StringView_NonCostobj.rfind(pointer,4);

    //size_type find_first_of(basic_string_view v, size_type pos = 0ULL)
    auto findfirstinstringview = StringView_NonCostobj.find_first_of(StringView_NonCostobj_Copy , 2);

    //size_type find_first_of(value_type c, size_type pos = 0ULL)
    auto findfirstcharinstringview = StringView_NonCostobj.find_first_of('B' , 2);

    //size_type find_first_of(const_pointer s, size_type pos, size_type sub_string_length)
    auto findfirstofpointerinstringviewdata = StringView_NonCostobj.find_first_of(pointer,4,2);
    findfirstofpointerinstringviewdata = stringview_empty.find_first_of(pointer,4,0);
    findfirstofpointerinstringviewdata = StringView_NonCostobj.find_first_of(example_pointer_2,4,2);

    //size_type find_first_of(const_pointer s, size_type pos = 0ULL)
    auto findfirstofpointerwithpositiondata = StringView_NonCostobj.find_first_of(pointer,2);

    //size_type find_last_of(basic_string_view v, size_type pos = npos)
    auto findlastofpointerwithpositiondata = StringView_NonCostobj.find_last_of(StringView_NonCostobj_Copy , 2);

    //size_type find_last_of(value_type c, size_type pos = npos)
    auto lastofpointerwithpositiondata = StringView_NonCostobj.find_last_of('B' , 2);

    //size_type find_last_of(const_pointer s, size_type pos, size_type sub_string_length)
    auto lastofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_of(pointer,4, 2);
    lastofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_of(pointer,200,2);
    lastofpointerwithpositionandsizedata = stringview_empty.find_last_of(pointer,4,0);
    lastofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_of(example_pointer_2,4,2);

    //size_type find_last_of(const_pointer s, size_type pos = npos)
    auto lastofpointerwithpositionstringviewdata = StringView_NonCostobj.find_last_of(pointer, 2);

    //size_type find_first_not_of(basic_string_view v, size_type pos = 0ULL)
    auto firstnotofwithpositionstringviewdata = StringView_NonCostobj.find_first_not_of(StringView_NonCostobj_Copy, 2);

    //size_type find_first_not_of(value_type c, size_type pos = npos)
    auto firstnotofpointerwithpositiondata = StringView_NonCostobj.find_first_not_of('B', 2);
    firstnotofpointerwithpositiondata = StringView_NonCostobj.find_first_not_of('B', 200);

    //size_type find_first_not_of(const_pointer s, size_type pos, size_type sub_string_length)
    auto firstnotofpointerwithpositionandsizedata = StringView_NonCostobj.find_first_not_of(pointer,4, 2);
    firstnotofpointerwithpositionandsizedata = stringview_empty.find_first_not_of(pointer,4, 2);
    firstnotofpointerwithpositionandsizedata = StringView_NonCostobj.find_first_not_of(pointer,4, 0);

    //size_type find_first_not_of(const_pointer s, size_type pos = 0ULL)
    auto firstnotofpointerwithpositionstringviewdata = StringView_NonCostobj.find_first_not_of(pointer, 2);

    //size_type find_last_not_of(basic_string_view v, size_type pos = npos)
    auto lastnotwithpositionstringviewdata = StringView_NonCostobj.find_last_not_of(StringView_NonCostobj_Copy, 2);

    //size_type find_last_not_of(value_type c, size_type pos = npos)
    auto lastnotofwithpositionstringviewdata = StringView_NonCostobj.find_last_not_of('B' , 2);
    lastnotofwithpositionstringviewdata = stringview_empty.find_last_not_of('B', 2);
    lastnotofwithpositionstringviewdata = StringView_NonCostobj.find_last_not_of('B', 200);
    lastnotofwithpositionstringviewdata = stringview_singular.find_last_not_of('Q', 0);

    //size_type find_last_not_of(const_pointer s, size_type pos, size_type sub_string_length)
    auto findlastnotofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_not_of(pointer,4, 2);
    findlastnotofpointerwithpositionandsizedata = stringview_empty.find_last_not_of(pointer,4, 2);
    findlastnotofpointerwithpositionandsizedata = stringview_empty.find_last_not_of(pointer,40, 2);
    findlastnotofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_not_of(pointer, 400, 2);
    findlastnotofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_not_of(example_pointer_empty, 100, 0);
    findlastnotofpointerwithpositionandsizedata = StringView_NonCostobj.find_last_not_of(example_pointer_empty, 0, 0);

    //size_type find_last_not_of(const_pointer s, size_type pos = npos)
    auto findlastnotofpointerwithpositiondata = StringView_NonCostobj.find_last_not_of(pointer, 2);
}


int main() {
    std::cout << "Initialization of cout resources" << std::endl;
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }
    
    TestBasicStringViewClass();
    BasicStringViewTestWithOverloadedOperators();

    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
