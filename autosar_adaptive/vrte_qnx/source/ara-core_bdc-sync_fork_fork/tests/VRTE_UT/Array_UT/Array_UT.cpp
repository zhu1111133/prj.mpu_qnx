//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <algorithm>
#include <string>
#include <utility>
#include <cstring>
#include <array>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/array.h"

using ::testing::ContainerEq;
using ::testing::Each;
using ::testing::ElementsAre;
using ::testing::Eq;
using ::testing::Ne;

using ara::core::Array;

namespace core_array_ut {

/// @brief Unit/Component/Binary Tests of Array class
///
/// @page ArrayUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ArrayTest
///     :id: TS_UT_TS_CT_TS_BT_ARRAY
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_ARRAY
///     :tests: SWS_CORE_01201, SWS_CORE_01285, SWS_CORE_01262, SWS_CORE_01263, SWS_CORE_01264, SWS_CORE_01290, SWS_CORE_01291, SWS_CORE_01292, SWS_CORE_01293,
///             SWS_CORE_01294, SWS_CORE_01295, SWS_CORE_01296, SWS_CORE_01242, SWS_CORE_01241, SWS_CORE_01280, SWS_CORE_01281, SWS_CORE_01210, SWS_CORE_01272,
///             SWS_CORE_01211, SWS_CORE_01212, SWS_CORE_01213, SWS_CORE_01217, SWS_CORE_01218, SWS_CORE_01214, SWS_CORE_01215, SWS_CORE_01216, SWS_CORE_01219,
///             SWS_CORE_01220, SWS_CORE_01250, SWS_CORE_01251, SWS_CORE_01252, SWS_CORE_01253, SWS_CORE_01254, SWS_CORE_01255, SWS_CORE_01256, SWS_CORE_01257,
///             SWS_CORE_01258, SWS_CORE_01259, SWS_CORE_01260, SWS_CORE_01261, SWS_CORE_01282, SWS_CORE_01283, SWS_CORE_01284, SWS_CORE_01242, SWS_CORE_01265,
///             SWS_CORE_01266, SWS_CORE_01267, SWS_CORE_01268, SWS_CORE_01269, SWS_CORE_01270, SWS_CORE_01271, SWS_AUTOSAR_CORETYPES_EXT_223331,
///             SC_ARA_CORE_CONTAINERS, PUB_CORE_ARRAY_INTERFACE, SB_CORETYPES
///     :tags: test_equi_class, test_boundary, test_req_based, test_interface
///
///     **Test Goal:**
///
///         Verify the behaviour of the :cpp:class:`ara::core::Array` data-type implementation. All members and methods
///         of the class, together with the global overloads for the class within the ``ara::core`` namespace are tested.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
/// 
///     **Equivalence Partitioning:**
///      
///         - The valid zone for the number of elements is ``N`` in ``{0, std::numeric_limits<std::size_t>::max()}``
///         - The upper limit is restricted by the maximum object size in reality
///         - To evaluate the behavior of the program, it is sufficient to test for ``N=0`` and one or more values for ``N>0``
///         - The Array type behaves the same for all ``N>0``, by virtue of its design
///
///     **Fault injection**
///     
///         - The Array implementation does not take measures to prevent faults
///         - Users **must** reference the detailed design of the APIs being used, which documents if special care has to
///           be taken especially in safety-relevant contexts
///
///     **Test Cases:**
///
///     .. doxygenpage:: ArrayUnitComponentBinaryTestsCases
///         :project: ara-core
///
/// @endverbatim
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``Array<T,N>`` is a POD type if ``T`` is a POD type.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01201`
/// 
/// This test case ensures that ``Array<T,N>`` is a plain old data type depending on ``T``.                    
/// @endverbatim
///
/// @code
    TEST(ArrayTest, IsPOD_If_T_IsPOD) {
        // Array<POD,_> is a POD type
        {
            struct POD {
                int i_;
            };

            bool is_pod = std::is_pod<POD>::value; 
            EXPECT_TRUE(is_pod);
            is_pod = std::is_pod<Array<POD,0>>::value;
            EXPECT_TRUE(is_pod);
            is_pod = std::is_pod<Array<POD,1>>::value;
            EXPECT_TRUE(is_pod);
        }
        {   // Array<NonPOD,_> is not a POD type
            struct NonPOD {
                int i_;
                constexpr explicit NonPOD(int i) : i_{i} {}
            };

            bool is_pod = std::is_pod<NonPOD>::value; 
            EXPECT_FALSE(is_pod);
            is_pod = std::is_pod<Array<NonPOD,0>>::value;
            EXPECT_TRUE(is_pod); // This is ok for N=0, std::array behaves the same 
            is_pod = std::is_pod<Array<NonPOD,1>>::value;
            EXPECT_FALSE(is_pod);
        }
        {   // std::memcpy is guaranteed to work for pod types
            // Checking this here because so far only static 
            // properties are checked.
            constexpr size_t size = 3;
            struct OtherPOD {
                int i_;
            };

            Array<OtherPOD,size> a = {321,231,123};
            Array<OtherPOD,size> b;
            EXPECT_TRUE(a[0].i_ == 321);
            EXPECT_TRUE(a[1].i_ == 231);
            EXPECT_TRUE(a[2].i_ == 123);

            unsigned char * buff[sizeof(OtherPOD) * size];

            std::memcpy(buff, &a, sizeof(OtherPOD) * size);
            std::memcpy(&b, buff, sizeof(OtherPOD) * size);

            EXPECT_TRUE(a[0].i_ == 321);
            EXPECT_TRUE(a[1].i_ == 231);
            EXPECT_TRUE(a[2].i_ == 123);

            EXPECT_TRUE(b[0].i_ == 321);
            EXPECT_TRUE(b[1].i_ == 231);
            EXPECT_TRUE(b[2].i_ == 123);
        }
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``Array<T,N>`` member types are defined. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01210`, :need:`SWS_CORE_01211`, :need:`SWS_CORE_01212`, :need:`SWS_CORE_01213`, :need:`SWS_CORE_01214`, :need:`SWS_CORE_01215`, :need:`SWS_CORE_01216`, :need:`SWS_CORE_01217`, :need:`SWS_CORE_01218`, :need:`SWS_CORE_01219` and :need:`SWS_CORE_01220`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, member_types_are_defined)  {
        // T can be any type without changing the result of the test case
        using T = int;

        // SWS_CORE_01210
        ASSERT_EQ(true, (std::is_same<Array<T,1>::reference, int&>::value));

        // SWS_CORE_01211
        ASSERT_EQ(true, (std::is_same<Array<T,1>::const_reference, const T&>::value));

        // SWS_CORE_01212
        ASSERT_EQ(true, (std::is_same<Array<T,1>::iterator, T*>::value));

        // SWS_CORE_01213
        ASSERT_EQ(true, (std::is_same<Array<T,1>::const_iterator, const T*>::value));

        // SWS_CORE_01214
        ASSERT_EQ(true, (std::is_same<Array<T,1>::size_type, std::size_t>::value));

        // SWS_CORE_01215
        ASSERT_EQ(true, (std::is_same<Array<T,1>::difference_type, std::ptrdiff_t>::value));

        // SWS_CORE_01216
        ASSERT_EQ(true, (std::is_same<Array<T,1>::value_type, T>::value));

        // SWS_CORE_01217
        ASSERT_EQ(true, (std::is_same<Array<T,1>::pointer, T*>::value));

        // SWS_CORE_01218
        ASSERT_EQ(true, (std::is_same<Array<T,1>::const_pointer, const T*>::value));

        // SWS_CORE_01219
        ASSERT_EQ(true, (std::is_same<Array<T,1>::reverse_iterator, std::reverse_iterator<Array<T,1>::iterator>>::value));

        // SWS_CORE_01220
        ASSERT_EQ(true, (std::is_same<Array<T,1>::const_reverse_iterator, std::reverse_iterator<Array<T,1>::const_iterator>>::value));
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``void fill (const T &u)`` assigns a value to all elements of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01241`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, fill) {
        // Boundary value: Array of size zero (edge-case)
        {
            Array<int, 0> a;
            a.fill(42); // compiles and runs but does nothing
        }
        // Boundary value: Array of size = 1
        {
            constexpr int value = 42;
            Array<int, 1> a;
            a.fill(value);
            EXPECT_EQ(a[0], value);
        }
        // Boundary value: Array of size > 1
        {
            // Checking all values up to the maximum object size would not change
            // the result of this test case. Array of size 2 is chosen. 
            constexpr int value = 42;
            Array<int, 2> a;
            a.fill(value);
            EXPECT_EQ(a[0], value);
            EXPECT_EQ(a[1], value);
        }   
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``void swap(Array<T, N> &other)`` exchanges the content of an ``Array`` with the contents of another.
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01242`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, Swap_ClassMember_Success) {
        // Boundary value: size 0
        Array<std::uint8_t, 0> as0;
        Array<std::uint8_t, 0> copy_of_as0{as0};
        Array<std::uint8_t, 0> bs0;
        Array<std::uint8_t, 0> copy_of_bs0{bs0};

        // swap with self    
        as0.swap(as0);
        EXPECT_EQ(as0, copy_of_as0);

        // swap with other
        as0.swap(bs0);
        
        EXPECT_EQ(as0, copy_of_bs0);
        EXPECT_EQ(bs0, copy_of_as0);
        EXPECT_EQ(as0, copy_of_as0);
        EXPECT_EQ(bs0, copy_of_bs0); 

        // Boundary value: size > 0
        Array<std::uint8_t, 3> a{13u, 20u, 103u};
        Array<std::uint8_t, 3> copy_of_a{a};
        Array<std::uint8_t, 3> b{37u, 55u, 255u};
        Array<std::uint8_t, 3> copy_of_b{b};

        // swap with self    
        a.swap(a);
        EXPECT_EQ(a, copy_of_a);

        // swap with other
        a.swap(b);
        
        EXPECT_EQ(a, copy_of_b);
        EXPECT_EQ(b, copy_of_a);
        EXPECT_NE(a, copy_of_a);
        EXPECT_NE(b, copy_of_b); 
    }
/// @endcode
/// @}

/// @brief SwappableNotNothrow used in below test
struct SwappableNotNothrow {};
/// @brief swap function for SwappableNotNothrow type
/// @note below test requires only declaration of this function
/// @param  lhs
/// @param  rhs
void swap(SwappableNotNothrow&, SwappableNotNothrow&) noexcept(false);

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``void swap(Array<T, N> &other)`` is conditionally ``noexcept``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01242` and :need:`SWS_AUTOSAR_CORETYPES_EXT_223331`
///
/// The noexcept specification is ``noexcept(noexcept(swap(std::declval<T&>(), std::declval<T&>())))``
/// ``Array<T,N>::swap`` is ``noexcept`` if  ``T::swap`` is ``noexcept` [or] the operands are zero-sized Arrays.
/// @endverbatim
///
/// @code
    TEST(ArrayTest, Swap_IsConditionallyNoexcept_Success) {
        // For zero-sized arrays, noexcept specification: noexcept(true)
        {
            Array<SwappableNotNothrow, 0> as0;
            Array<SwappableNotNothrow, 0> bs0;
            EXPECT_TRUE(noexcept(as0.swap(bs0)));
        }
        {
            Array<SwappableNotNothrow,1> as1;
            Array<SwappableNotNothrow,1> bs1;
            EXPECT_FALSE(noexcept(as1.swap(bs1)));
        }
        {
            Array<int,1> as1;
            Array<int,1> bs1;
            EXPECT_TRUE(noexcept(as1.swap(bs1)));
        }
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``iterator begin() noexcept`` returns an ``iterator`` pointing to the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01250`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, begin_returns_iterator) {
        Array<int, 3> a{11, 22, 33};
        EXPECT_EQ(*a.begin(), 11);
        *a.begin() = 42;
        EXPECT_EQ(*a.begin(), 42);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_iterator begin() const noexcept`` returns a ``const_iterator`` pointing to the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01251`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, begin_returns_const_iterator) {
        const Array<int, 3> a{11, 22, 33};
        EXPECT_EQ(*a.begin(), 11);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.begin())>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``iterator end() noexcept`` return an ``iterator`` pointing past the last element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01252`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, end_returns_interator) {
        Array<int, 3> a{11, 22, 33};
        auto it = a.end();
        --it;
        EXPECT_EQ(*it, 33);
        *it = 42;
        EXPECT_EQ(*it, 42);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_iterator end() const noexcept`` returns a ``const_iterator`` pointing past the last element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01253`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, end_returns_const_interator) {
        const Array<int, 3> a{11, 22, 33};
        auto it = a.end();
        --it;
        EXPECT_EQ(*it, 33);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.end())>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``reverse_iterator rbegin() noexcept`` returns a ``reverse_iterator`` pointing to the last element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01254`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, rbegin_returns_reverse_interator) {
        Array<int, 3> a{11, 22, 33};
        EXPECT_EQ(*a.rbegin(), 33);
        *a.rbegin() = 42;
        EXPECT_EQ(*a.rbegin(), 42);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_reverse_iterator rbegin() const noexcept`` returns a ``const_reverse_iterator`` pointing to the last element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01255`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, rbegin_returns_const_reverse_interator) {
        const Array<int, 3> a{11, 22, 33};
        EXPECT_EQ(*a.rbegin(), 33);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.rbegin())::pointer>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``reverse_iterator rend() noexcept`` returns a ``reverse_iterator`` pointing past the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01256`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, rend_returns_reverse_interator) {
        Array<int, 3> a{11, 22, 33};
        auto it = a.rend();
        --it;
        EXPECT_EQ(*it, 11);
        *it = 42;
        EXPECT_EQ(*it, 42);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_reverse_iterator rend() const noexcept`` returns a ``const_reverse_iterator`` pointing past the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01257`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, rend_returns_const_reverse_iterator) {
        const Array<int, 3> a{11, 22, 33};
        auto it = a.rend();
        --it;
        EXPECT_EQ(*it, 11);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.rend())::pointer>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_iterator cbegin() const noexcept`` returns a ``const_iterator`` pointing to the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01258`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, cbegin_returns_const_iterator) {
        Array<int, 3> a{11, 22, 33};
        EXPECT_EQ(*a.cbegin(), 11);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.cbegin())>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_iterator cend() const noexcept`` returns a ``const_iterator`` pointing past the last element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01259`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, cend_returns_const_iterator) {
        Array<int, 3> a{11, 22, 33};
        auto it = a.cend();
        --it;
        EXPECT_EQ(*it, 33);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.cend())>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_reverse_iterator crbegin() const noexcept`` returns a ``const_reverse_iterator`` pointing to the last element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01260`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, crbegin_returns_const_reverse_iterator) {
        Array<int, 3> a{11, 22, 33};
        EXPECT_EQ(*a.crbegin(), 33);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.crbegin())::pointer>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_reverse_iterator crend() const noexcept`` returns a ``const_reverse_iterator``pointing past the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01261`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, crend_returns_const_reverse_iterator) {
        Array<int, 3> a{11, 22, 33};
        auto it = a.crend();
        --it;
        EXPECT_EQ(*it, 11);

        // checking that pointed to element is const
        bool is_const = std::is_const<std::remove_pointer_t<decltype(a.crend())::pointer>>::value;
        EXPECT_TRUE(is_const);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the iterators for the beginning and end of ``Array<_,0>`` returns the same value. 
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01250`, :need:`SWS_CORE_01251`, :need:`SWS_CORE_01252`, :need:`SWS_CORE_01253`, :need:`SWS_CORE_01254`, :need:`SWS_CORE_01255`, :need:`SWS_CORE_01256`, :need:`SWS_CORE_01257`, :need:`SWS_CORE_01258`, :need:`SWS_CORE_01259`, :need:`SWS_CORE_01260`, :need:`SWS_CORE_01261` and :need:`SWS_CORE_01262`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, begin_is_end_for_array_of_size_zero) {
        Array<int, 0> as0;
        EXPECT_EQ(as0.begin(), as0.end());
        EXPECT_EQ(as0.cbegin(), as0.cend());
        EXPECT_EQ(as0.rbegin(), as0.rend());
        EXPECT_EQ(as0.crbegin(), as0.crend());

        const Array<int, 0> cas0;
        EXPECT_EQ(cas0.begin(), cas0.end());   // begin/end returns const_iterator
        EXPECT_EQ(cas0.rbegin(), cas0.rend()); // rbegin/rend returns const_iterator
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr size_type size() const noexcept`` returns the maximum number of elements supported by this ``Array``.
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01262`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, sizeAPI) {
        // Boundary value: Array of size = 0
        {
            constexpr std::size_t size = 0U;
            Array<int, size> a;
            EXPECT_EQ(a.size(), size);
            static_assert(a.size() == 0, "a.size() != 0");
        }
        // Boundary value: Array of size = 1
        {
            constexpr std::size_t size = 1U;
            Array<int, size> a;
            EXPECT_EQ(a.size(), size);
            static_assert(a.size() == 1, "a.size() != 1"); 
        }
        // Boundary value: Array of size > 1
        {
            // Checking all values up to the maximum object size would not change
            // the result of this test case. Array of size 2 is chosen. 
            constexpr std::size_t size = 2U;
            Array<int, size> a;
            EXPECT_EQ(a.size(), size);
            static_assert(a.size() == 2, "a.size() != 2"); 
        }   
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr size_type max_size () const noexcept`` returns the max number of elements supported by this ``Array``.
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01263`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, max_size) {
        {   // Boundary value: Array of size zero
            constexpr std::size_t size = 0U;
            Array<int, size> a;
            EXPECT_EQ(a.max_size(), size);
            static_assert(a.max_size() == 0, "a.max_size() != 0"); 
        }
        {   // Boundary value: Array of size 1
            constexpr std::size_t size = 1U;
            Array<int, size> a;
            EXPECT_EQ(a.max_size(), size);
            static_assert(a.max_size() == 1, "a.max_size() != 1"); 
        }
        // Boundary value: Array of size > 1
        {
            // Checking all values up to the maximum object size would not change
            // the result of this test case. Array of size 2 is chosen. 
            constexpr std::size_t size = 2U;
            Array<int, size> a;
            EXPECT_EQ(a.max_size(), size);
            static_assert(a.max_size() == 2, "a.max_size() != 2"); 
        }   
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr bool empty () const noexcept`` returns ``true`` if the container is empty, ``false`` otherwise. 
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01264`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, empty) {
        {   // Boundary value: Array of size zero
            Array<int, 0U> a;
            EXPECT_EQ(a.empty(), true);
            static_assert(a.empty(), "a is not emtpy"); 
        }
        {   // Boundary value: Array of size 1
            Array<int, 1U> a;
            EXPECT_EQ(a.empty(), false);
            static_assert(not a.empty(), "a is emtpy");
        }
        // Boundary value: Array of size > 1
        {
            // Checking all values up to the maximum object size would not change
            // the result of this test case. Array of size 2 is chosen. 
            Array<int, 2U> a;
            EXPECT_EQ(a.empty(), false);
            static_assert(not a.empty(), "a is emtpy"); 
        }   
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``reference operator[] (size_type n)`` returns a ``reference`` to the n-th element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value test for :need:`SWS_CORE_01265`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, access_operator_returns_reference) {
        // Boundary value: Array of size zero
        {
            // Array<int, 0U> a;
            // EXPECT_EQ(a[0], 0); // Segmentation fault during runtime, this is expected
        }
        {   // Boundary value: Array of size 1
            Array<int, 1U> a{11};
            EXPECT_EQ(a[0], 11);
        }
        // Boundary value: Array of size > 1
        {
            // Checking all values up to the maximum object size would not change
            // the result of this test case. Array of size 2 is chosen. 
            Array<int, 2U> a{11,22};
            EXPECT_EQ(a[0], 11);
            EXPECT_EQ(a[1], 22);
        }   
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr const_reference operator[] (size_type n) const`` returns a ``const_reference`` to the n-th element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements, Interface and Boundary value based test for :need:`SWS_CORE_01266`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, access_operator_returns_const_reference) {
        {   // Boundary value: Array of size zero
            //constexpr Array<int, 0U> a;
            //static_assert(a[0] == 0,"");
        }
        {   // Boundary value: Array of size 1
            constexpr Array<int, 1U> a{11};
            EXPECT_EQ(a[0], 11);
            static_assert(a[0] == 11, "a[0] != 11");
        }
        // Boundary value: Array of size > 1
        {
            // Checking all values up to the maximum object size would not change
            // the result of this test case. Array of size 2 is chosen. 
            constexpr Array<int, 2U> a{11,22};
            EXPECT_EQ(a[0], 11);
            EXPECT_EQ(a[1], 22);
            static_assert(a[0] == 11, "a[0] != 11");
            static_assert(a[1] == 22, "a[1] != 22");
        }   
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``reference front()`` returns a ``reference`` to the first element of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01267`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, front_returns_reference) {
        Array<int, 2> a{1,2};
        EXPECT_EQ(a.front(), 1);
        a.front() = 2;
        EXPECT_EQ(a.front(), 2);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr const_reference front() const`` returns a ``const_reference`` to the first element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01268`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, front_returns_const_reference) {
        constexpr Array<int, 2> a{11,22};
        EXPECT_EQ(a.front(), 11);
        static_assert(a.front()==11,"a.front() != 11");
        static_assert(std::is_const<std::remove_reference_t<decltype(a.front())>>::value == true, "return type is not const");
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``reference back()`` returns a ``reference`` to the last element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01269`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, back_returns_reference) {
        Array<int, 2> a{1,2};
        EXPECT_EQ(a.back(), 2);
        a.back() = 3;
        EXPECT_EQ(a.back(), 3);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr const_reference back() const`` returns a ``const_reference`` to the last element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01270`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, back_returns_const_reference) {
        constexpr Array<int, 2> a{11,22};
        EXPECT_EQ(a.back(), 22);
        static_assert(a.back()==22, "a.back()!=22");
        static_assert(std::is_const<std::remove_reference_t<decltype(a.back())>>::value == true, "return type must be const!");
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``pointer data() noexcept`` returns a ``pointer`` to the first element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01271`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, data_returns_pointer) {
        Array<int, 4> a{0,1,2,3};
        
        { // access the elements
            const int * p = a.data();
            std::size_t size = a.size();
            for(std::size_t i = 0; i < size; ++i) {
                EXPECT_EQ(p[i], i);
            }
        }
        { // modify the array via the pointer 
            int * p = a.data();
            std::size_t size = a.size();
            for(std::size_t i = 0; i < size; ++i) {
                p[i] = static_cast<int>(i*i);
            }
        }
        { // access the modify elements
            int * p = a.data();
            std::size_t size = a.size();
            for(std::size_t i = 0; i < size; ++i) {
                EXPECT_EQ(p[i],i*i);
            }
        }
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``const_pointer data() noexcept`` returns a ``const_pointer`` to the first element of this ``Array``. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01272`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, data_returns_const_pointer) {
        const Array<int, 4> a{0,1,2,3};
        const int * p = a.data();
        std::size_t size = a.size();
        for (std::size_t i = 0; i < size; ++i) {
            EXPECT_EQ(p[i], i);
        }
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the comparison operators compare the contents of Arrays of size zero lexicographically.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01290`, :need:`SWS_CORE_01291`, :need:`SWS_CORE_01292`, :need:`SWS_CORE_01293`, :need:`SWS_CORE_01294` and :need:`SWS_CORE_01295`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, ComparisonOperators_ArrayOfSizeZero) {
        const Array<int, 0>
            a{},
            b{};

        EXPECT_THAT(ara::core::operator==(a, b), true);
        EXPECT_THAT(ara::core::operator!=(a, b), false);
        EXPECT_THAT(ara::core::operator<(a, b), false);
        EXPECT_THAT(ara::core::operator>(a, b), false);
        EXPECT_THAT(ara::core::operator<=(a, b), true);
        EXPECT_THAT(ara::core::operator>=(a, b), true);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the comparison operators compare the contents of two Arrays of size one lexicographically.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01290`, :need:`SWS_CORE_01291`, :need:`SWS_CORE_01292`, :need:`SWS_CORE_01293`, :need:`SWS_CORE_01294` and :need:`SWS_CORE_01295`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, ComparisonOperators_ArrayOfSizeOne) {
        const Array<int, 1>
            a{13u},
            b{13u},
            c{37u};

        EXPECT_THAT(ara::core::operator==(a, b), true);
        EXPECT_THAT(ara::core::operator==(a, c), false);

        EXPECT_THAT(ara::core::operator!=(a, b), false);
        EXPECT_THAT(ara::core::operator!=(a, c), true);

        EXPECT_THAT(ara::core::operator<(a, b), false);
        EXPECT_THAT(ara::core::operator<(a, c), true);
        EXPECT_THAT(ara::core::operator<(c, a), false);

        EXPECT_THAT(ara::core::operator>(a, b), false);
        EXPECT_THAT(ara::core::operator>(a, c), false);
        EXPECT_THAT(ara::core::operator>(c, a), true);

        EXPECT_THAT(ara::core::operator<=(a, b), true);
        EXPECT_THAT(ara::core::operator<=(a, c), true);
        EXPECT_THAT(ara::core::operator<=(b, a), true);
        EXPECT_THAT(ara::core::operator<=(c, a), false);

        EXPECT_THAT(ara::core::operator>=(a, b), true);
        EXPECT_THAT(ara::core::operator>=(a, c), false);
        EXPECT_THAT(ara::core::operator>=(b, a), true);
        EXPECT_THAT(ara::core::operator>=(c, a), true);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the comparison operators compare the content of Arrays of size three lexicographically.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01290`, :need:`SWS_CORE_01291`, :need:`SWS_CORE_01292`, :need:`SWS_CORE_01293`, :need:`SWS_CORE_01294` and :need:`SWS_CORE_01295`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, ComparisonOperators_ArrayOfSizeThree) {
        const Array<int, 3>
            a{10, 15, 20},
            b{10, 15, 20},
            c{10, 15, 21},
            d{11, 15, 20};

        EXPECT_THAT(ara::core::operator==(a, b), true);
        EXPECT_THAT(ara::core::operator==(a, c), false);
        EXPECT_THAT(ara::core::operator==(a, d), false);

        EXPECT_THAT(ara::core::operator!=(a, b), false);
        EXPECT_THAT(ara::core::operator!=(a, c), true);
        EXPECT_THAT(ara::core::operator!=(a, d), true);

        EXPECT_THAT(ara::core::operator<(a, c), true);
        EXPECT_THAT(ara::core::operator<(b, d), true);
        EXPECT_THAT(ara::core::operator<(d, c), false);

        EXPECT_THAT(ara::core::operator<=(a, b), true);
        EXPECT_THAT(ara::core::operator<=(a, c), true);
        EXPECT_THAT(ara::core::operator<=(d, c), false);

        EXPECT_THAT(ara::core::operator>=(a, b), true);
        EXPECT_THAT(ara::core::operator>=(a, c), false);
        EXPECT_THAT(ara::core::operator>=(d, c), true);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that *ara::core::swap* exchanges the content of an Array with the content of another. 
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01296`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, ara_core_swap) {

        // Boundary value: size 0
        Array<std::uint8_t, 0> as0;
        Array<std::uint8_t, 0> copy_of_as0{as0};
        Array<std::uint8_t, 0> bs0;
        Array<std::uint8_t, 0> copy_of_bs0{bs0};

        // swap with self    
        ara::core::swap(as0, as0);
        EXPECT_EQ(as0, copy_of_as0);

        // swap with other
        ara::core::swap(as0, bs0);
        
        EXPECT_EQ(as0, copy_of_bs0);
        EXPECT_EQ(bs0, copy_of_as0);
        EXPECT_EQ(as0, copy_of_as0);
        EXPECT_EQ(bs0, copy_of_bs0); 

        // Boundary value: size > 0
        Array<std::uint8_t, 3> a{13u, 20u, 103u};
        Array<std::uint8_t, 3> copy_of_a{a};
        Array<std::uint8_t, 3> b{37u, 55u, 255u};
        Array<std::uint8_t, 3> copy_of_b{b};

        // swap with self    
        ara::core::swap(a,a);
        EXPECT_EQ(a, copy_of_a);

        // swap with 
        ara::core::swap(a,b);
        
        EXPECT_EQ(a, copy_of_b);
        EXPECT_EQ(b, copy_of_a);
        EXPECT_NE(a, copy_of_a);
        EXPECT_NE(b, copy_of_b);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the specialization of ``std::tuple_size`` for ``Array`` provides access to the number of elements in this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01280`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, std_tuple_size) {
        Array<int, 0> a0;
        constexpr std::size_t s0 = std::tuple_size<decltype(a0)>::value;
        EXPECT_EQ(s0, 0);

        Array<int, 4> a1{5, 6, 7, 8};
        constexpr std::size_t s1 = std::tuple_size<decltype(a1)>::value;
        EXPECT_EQ(s1, 4);

        constexpr Array<int, 0> a0b;
        constexpr std::size_t s0b = std::tuple_size<decltype(a0b)>::value;
        EXPECT_EQ(s0b, 0);

        constexpr Array<int, 4> a1b{5, 6, 7, 8};
        constexpr std::size_t s1b = std::tuple_size<decltype(a1b)>::value;
        EXPECT_EQ(s1b, 4);

        using Arr = Array<int, 5>;
        std::size_t s1c = (std::tuple_size<Arr>::value);
        EXPECT_EQ(s1c, 5);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the specialization of ``std::tuple_element`` for ``Array`` provides compile-time indexed access to the type of the elements of this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01281` and :need:`SWS_CORE_01285`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, std_tuple_element) {
        Array<int, 3> a{0, 1, 2};
        using ElementType = std::tuple_element<0, decltype(a)>::type;
        EXPECT_TRUE(bool(std::is_same<ElementType, int>::value)); // tests SWS_CORE_01285
    
        const Array<int, 3> const_a = a;
        using ConstElementType = std::tuple_element<0, decltype(const_a)>::type;
    
        EXPECT_FALSE(bool(std::is_same<ElementType, ConstElementType>::value));
        EXPECT_TRUE(bool(std::is_same<ConstElementType, const int>::value));
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr T& get(Array<T, N> &a) noexcept`` for an lvalue mutable ``Array`` extracts the I-th element from this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01282`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, ara_core_get_returns_lvalue_reference) {
        Array<int, 3> a{1, 2, 3}; // value mutable array
        static_assert(std::is_same<decltype(ara::core::get<0>(a)), int&>::value, "return value not int&");
        EXPECT_EQ(ara::core::get<0>(a),1);
        EXPECT_EQ(ara::core::get<1>(a),2);
        EXPECT_EQ(ara::core::get<2>(a),3);

        ara::core::get<0>(a) = 2;
        ara::core::get<1>(a) = 3;
        ara::core::get<2>(a) = 4;

        EXPECT_EQ(ara::core::get<0>(a),2);
        EXPECT_EQ(ara::core::get<1>(a),3);
        EXPECT_EQ(ara::core::get<2>(a),4);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr T&& get(Array<T, N> &&a) noexcept`` extracts the I-th element from this ``Array``.
///
/// *Members under Test:*
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01283`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, getAPI_ReturnsRvalue_Reference) {
        static_assert(std::is_same<decltype(ara::core::get<0>(Array<int, 3>{1, 2, 3})), int&&>::value, "return value is not int&&");
        EXPECT_EQ(ara::core::get<0>(Array<int, 3>{1, 2, 3}), 1);
        EXPECT_EQ(ara::core::get<1>(Array<int, 3>{1, 2, 3}), 2);
        EXPECT_EQ(ara::core::get<2>(Array<int, 3>{1, 2, 3}), 3);

        Array<int, 3> a{1, 2, 3};
        static_assert(std::is_same<decltype(ara::core::get<0>(std::move(a))), int&&>::value, "return value is not int&&");
        EXPECT_EQ(ara::core::get<2>(std::move(a)), 3);
    }
/// @endcode
/// @}

/// @page ArrayUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``constexpr T const& get(const Array<T, N> &a) noexcept`` extracts the I-th element from this ``Array``.
///
/// *Test Strategy:* This is a Requirements & Interface based test for :need:`SWS_CORE_01284`
/// @endverbatim
///
/// @code
    TEST(ArrayTest, getAPI_ReturnsLvalue_Reference) {
        constexpr Array<int, 3> a{1, 2, 3};
        static_assert(std::is_same<decltype(ara::core::get<0>(a)), const int&>::value, "return value is not const int&");

        EXPECT_EQ(ara::core::get<0>(a),1);
        EXPECT_EQ(ara::core::get<1>(a),2);
        EXPECT_EQ(ara::core::get<2>(a),3);

        static_assert(ara::core::get<0>(a) == 1, "ara::core::get<0>(a) != 1");
        static_assert(ara::core::get<1>(a) == 2, "ara::core::get<1>(a) != 2");
        static_assert(ara::core::get<2>(a) == 3, "ara::core::get<2>(a) != 3");
    }
/// @endcode
/// @}

}  // namespace core_array_uts
