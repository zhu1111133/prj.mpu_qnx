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

#include <iostream>
#include <string>
#include <cstring>
#include <sstream>

#include "ara/core/initialization.h"
#include "ara/core/utility.h"
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "ban_heap.h"

using namespace ara::core::internal;

int RandomInt() {
        return static_cast<int>(std::rand() % INT_MAX);
}

// Create an instance of ara::core::internal::byte and call all of its public methods
void TestUtilityClass() {

    unsigned char val = 'A';

    // Default constructor
    ara::core::internal::Byte byte_obj{};

    ara::core::Byte b1{static_cast<unsigned char>(0)};

    // Converting constructor from 'unsigned char'
    Byte char_byte(val);

    // Conversion operator to 'unsigned char'
    Byte byte_for_conversion(65);
    unsigned char unsigned_char = static_cast<unsigned char>(byte_for_conversion);

    // constexpr bool operator==(Byte b1, Byte b2) noexcept
    ara::core::Byte c1{'C'}, c2{0x43};
    auto is_equal_operator = (c1 == c2);

    // constexpr bool operator!=(Byte b1, Byte b2) noexcept
    auto is_notequal_operator = (c1 != c2);

    // constexpr auto data(Container& c) -> decltype(c.data())
    ara::core::Array<int, 2> arr;
    for (int i = 0; i < 2; ++i) {
        arr[i] = i*i;
    }
    auto pointer_data = ara::core::data(arr);

    // auto data(Container const& c) -> decltype(c.data())
    const ara::core::String const_Str{"Hola"};  // We rely on SSO to prevent heap allocation here
    auto constant_ptr_data = ara::core::data(const_Str);

    // constexpr T* data(T (&array)[N]) noexcept
    size_t raw_array[4];

    for (size_t i = 0; i < 4; ++i) {
        raw_array[i] = i % 2;
    }
    auto pointer_of_array = ara::core::data(raw_array);

    // constexpr E const* data(std::initializer_list<E> il) noexcept
    std::initializer_list<int> il{11, 22, 33};
    auto ptr_initializer_list = ara::core::data(il);

    // constexpr auto size(Container const& c) -> decltype(c.size())
    ara::core::String str_size{"Hello"};  // We rely on SSO to prevent heap allocation here
    auto container_str_size = ara::core::size(str_size);

    const ara::core::String str_const{ara::core::to_string(RandomInt())};
    auto string_size_constant = ara::core::size(str_const);

    // constexpr std::size_t size(T const (&array)[N])
    // gcov shows this as uncovered since compiler optimizes this call out due to array being known at compile-time
    int int_arr[5]{RandomInt(), RandomInt(), RandomInt(), RandomInt(), RandomInt()};
    auto array_size_var = ara::core::size(int_arr);

    const int const_int_arr[3]{RandomInt(), RandomInt(), RandomInt()};
    auto array_size_const = ara::core::size(const_int_arr);

    // auto empty(Container const& c) -> decltype(c.empty())
    const ara::core::String strforempty{"World!"};  // We rely on SSO to prevent heap allocation here
    const auto isempty_container = ara::core::empty(strforempty);

    // constexpr bool empty(T const (&array)[N])
    // gcov shows this as uncovered since compiler optimizes this call out due to array being known at compile-time
    int isemptyarray[2]{RandomInt(), RandomInt()};
    auto isempty_array = ara::core::empty(isemptyarray);

    const int isemptyarray_temp[3]{RandomInt(), RandomInt(), RandomInt()};
    auto isempty_array_temp = ara::core::empty(isemptyarray_temp);

    // constexpr bool empty(std::initializer_list<E> il)
    std::initializer_list<int> initializerlist{11, 22, 33};
    auto isempty_initializerlist = ara::core::empty(initializerlist);

    // explicit in_place_t() = default;
    using Temp = ara::core::in_place_t;
    ara::core::in_place_t in_place_index_default;
    auto inplacevalue = std::is_class<Temp>::value;

    // in_place_type_t
    using Temp1 = ara::core::in_place_type_t<void>;
    using Temp2 = ara::core::in_place_type_t<int>;
    using Temp3 = ara::core::in_place_type_t<const int>;
    auto inplacevalue_type1 = std::is_class<Temp1>::value;
    auto inplacevalue_type2 = std::is_class<Temp2>::value;
    auto inplacevalue_type3 = std::is_class<Temp3>::value;

    // ara::core::in_place_index_t
    using Temp4 = ara::core::in_place_index_t<0>;
    using Temp5 = ara::core::in_place_index_t<1>;
    using Temp6 = ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    auto inplace_indexvalue_type4 = std::is_class<Temp4>::value;
    auto inplace_indexvalue_type5 = std::is_class<Temp5>::value;
    auto inplace_indexvalue_type6 = std::is_class<Temp6>::value;
    ara::core::in_place_index_t<1> in_place_index;

    // Create an object of the conjunction class template
    typedef std::integral_constant<bool, true> true_type;
    typedef std::integral_constant<bool, true> true_type1;
    typedef std::integral_constant<bool, false> false_type;
}


int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestUtilityClass();
    
    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
