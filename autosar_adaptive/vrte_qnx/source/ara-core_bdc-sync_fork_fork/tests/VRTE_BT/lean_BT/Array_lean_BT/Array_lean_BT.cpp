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

#include "ara/core/array.h"
#include "ara/core/initialization.h"

// Create an instance of ara::core::internal::ArrayHolder<int> and call all of its public methods
void TestArrayHolder() {
    // Set test type-aliases
    constexpr std::size_t kSizeFinite = 5;
    constexpr std::size_t kSizeZero = 0;
    using ArrHolderFinite = ara::core::internal::ArrayHolder<std::size_t, kSizeFinite>;
    using ArrHolderZero = ara::core::internal::ArrayHolder<std::size_t, kSizeZero>;

    // Instantiate finite test ArrayHolder instances
    const typename ArrHolderFinite::Type kTestFiniteArrHolder = {1, 2, 3, 4, 5};
    typename ArrHolderFinite::Type test_finite_arr_holder = {6, 7, 8, 9, 10};

    // test for T const* ptr() and T* ptr()
    for (std::size_t i = 0; i < kSizeFinite; ++i) {
        const std::size_t *kPtr = ArrHolderFinite::ptr(kTestFiniteArrHolder, i);
        std::size_t *ptr = ArrHolderFinite::ptr(test_finite_arr_holder, i);
    }

    // Instantiate zero test ArrayHolder instances
    const typename ArrHolderZero::Type kTestZeroArrHolder = {};
    typename ArrHolderZero::Type test_zero_arr_holder = {};

    // test for T const* ptr() and T* ptr()
    // Use kSizeFinite as the loop variable, each call to ptr() should still return nullptr
    for (std::size_t i = 0; i < kSizeFinite; ++i) {
        const std::size_t *kPtr = ArrHolderZero::ptr(kTestZeroArrHolder, i);
        std::size_t *ptr = ArrHolderZero::ptr(test_zero_arr_holder, i);
    }
}

// Create a custom ArrayTestStruct
struct ArrayTestStruct {
    int test_int;
    char test_char;
    bool test_bool;
};

// Define op-overloads for the custom ArrayTestStruct
bool operator==(const ArrayTestStruct &lhs, const ArrayTestStruct &rhs) {
    return lhs.test_int == rhs.test_int;
}

bool operator!=(const ArrayTestStruct &lhs, const ArrayTestStruct &rhs) {
    return !(lhs == rhs);
}

bool operator<(const ArrayTestStruct &lhs, const ArrayTestStruct &rhs) {
    return lhs.test_int < rhs.test_int;
}

bool operator<=(const ArrayTestStruct &lhs, const ArrayTestStruct &rhs) {
    return lhs.test_int <= rhs.test_int;
}

bool operator>(const ArrayTestStruct &lhs, const ArrayTestStruct &rhs) {
    return lhs.test_int > rhs.test_int;
}

bool operator>=(const ArrayTestStruct &lhs, const ArrayTestStruct &rhs) {
    return lhs.test_int >= rhs.test_int;
}

// Create an instance of ara::core::Array<ArrayTestStruct> and call all of its public methods
void TestArrayClass() {
    // Set test type-aliases
    constexpr std::size_t kTestSize = 3;

    using LeanBtArray = ara::core::Array<ArrayTestStruct, kTestSize>;

    // Instantiate test Array instances
    LeanBtArray test_array = {{{1, 'a', true}, {2, 'b', false}, {3, 'c', true}}};
    LeanBtArray control_array = {{{99, 'z', false}, {98, 'y', true}, {97, 'x', false}}};

    // Instantiate const test Array instance
    const LeanBtArray test_array_const = {{{8, 'p', true}, {13, 'q', false}, {21, 'r', false}}};
    const LeanBtArray control_array_const = {{{1, 'a', false}, {11, 'r', true}, {111, 'a', false}}};

    // test for fill()
    test_array.fill({0, 'x', false});

    // test for swap()
    test_array.swap(control_array);

    // test for begin()
    typename LeanBtArray::iterator begin_result = test_array.begin();

    // test for const begin()
    typename LeanBtArray::const_iterator const_begin_result = test_array_const.begin();

    // test for end()
    typename LeanBtArray::iterator end_result = test_array.end();

    // test for const end()
    typename LeanBtArray::const_iterator const_end_result = test_array_const.end();

    // test for rbegin()
    typename LeanBtArray::reverse_iterator rbegin_result = test_array.rbegin();

    // test for const rbegin()
    typename LeanBtArray::const_reverse_iterator const_rbegin_result = test_array_const.rbegin();

    // test for rend()
    typename LeanBtArray::reverse_iterator rend_result = test_array.rend();

    // test for const rend()
    typename LeanBtArray::const_reverse_iterator const_rend_result = test_array_const.rend();

    // test for cbegin()
    typename LeanBtArray::const_iterator cbegin_result = test_array.cbegin();
    typename LeanBtArray::const_iterator cbegin_result_const = test_array_const.cbegin();

    // test for cend()
    typename LeanBtArray::const_iterator cend_result = test_array.cend();
    typename LeanBtArray::const_iterator cend_result_const = test_array_const.cend();

    // test for crbegin()
    typename LeanBtArray::const_reverse_iterator crbegin_result = test_array.crbegin();
    typename LeanBtArray::const_reverse_iterator crbegin_result_const = test_array_const.crbegin();

    // test for crend()
    typename LeanBtArray::const_reverse_iterator crend_result = test_array.crend();
    typename LeanBtArray::const_reverse_iterator crend_result_const = test_array_const.crend();

    // test for size()
    std::size_t size_result = test_array.size();

    // test for max_size()
    std::size_t max_size_result = test_array.max_size();

    // test for empty()
    bool empty_result = test_array.empty();

    // test for operator[]
    for (std::size_t i = 0; i < kTestSize; ++i) {
        ArrayTestStruct &ref = test_array[i];
    }

    // test for operator[] const
    for (std::size_t i = 0; i < kTestSize; ++i) {
        const ArrayTestStruct &const_ref = test_array_const[i];
    }

    // test for front()
    ArrayTestStruct &front_result = test_array.front();

    // test for const front()
    const ArrayTestStruct &kFrontResult = test_array_const.front();

    // test for back()
    ArrayTestStruct &back_result = test_array.back();

    // test for const back()
    const ArrayTestStruct &kBackResult = test_array_const.back();

    // test for data()
    ArrayTestStruct *data_result = test_array.data();

    // test for const data()
    const ArrayTestStruct *kDataResult = test_array_const.data();

    // test for operator==()
    bool operator_eq_result = test_array_const == control_array_const;

    // test for operator!=()
    bool operator_neq_result = test_array_const != control_array_const;

    // test for operator<()
    bool operator_lt_result = test_array_const < control_array_const;

    // test for operator<=()
    bool operator_lte_result = test_array_const <= control_array_const;

    // test for operator>()
    bool operator_gt_result = test_array_const > control_array_const;

    // test for operator>=()
    bool operator_gte_result = test_array_const >= control_array_const;

    // test for ara::core::swap()
    ara::core::swap(test_array, control_array);

    // test for lval ara::core::get<>()
    ArrayTestStruct &get_result = ara::core::get<0>(test_array);

    // test for rval ara::core::get<>()
    ArrayTestStruct &&get_rval_result = ara::core::get<0>(std::move(test_array));

    // test for lval ara::core::get<>() const
    const ArrayTestStruct &kGetResult = ara::core::get<0>(test_array_const);

    // test for std::tuple_size<>
    constexpr std::size_t kTestTupleSize = std::tuple_size<decltype(test_array)>::value;
    constexpr std::size_t kTestTupleSizeFinite = std::tuple_size<decltype(test_array_const)>::value;

    // test for std::tuple_element<>
    using TestTupleElement = std::tuple_element<0, decltype(test_array)>::type;
    using TestTupleElementConst = std::tuple_element<2, decltype(test_array_const)>::type;
}

int main() {
    auto ret = ara::core::Initialize(); // After this call, the program is aborted if heap allocations occur see ban_heap library
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Initialize");
    }

    TestArrayHolder();
    TestArrayClass();
    
    ret = ara::core::Deinitialize();
    if(!ret.HasValue()) {
        ara::core::Abort("Failed to Deinitialize");
    }
    return 0;
}
