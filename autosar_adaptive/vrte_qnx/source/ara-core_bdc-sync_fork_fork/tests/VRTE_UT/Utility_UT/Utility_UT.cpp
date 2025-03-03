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
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "gmock/gmock-matchers.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include <ara/core/internal/MemoryOperations.h>
#include "ara/core/utility.h"
#include "ara/core/span.h"


extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

using ::testing::ElementsAre;

namespace core_utility_ut {
// A random integer is used at some places, so that the compiler does not optimize code away
int RandomInt() {
    return static_cast<int>(std::rand() % INT_MAX);
}

/// @brief Unit/Component/Binary Tests of Utility Header types
///
/// @page UtilityUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Utility_Test
///     :id: TS_UT_TS_CT_TS_BT_UTILITY
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_UTILITY
///     :tests: SWS_CORE_04011, SWS_CORE_04012, SWS_CORE_04013, SWS_CORE_04021, SWS_CORE_04022, SWS_CORE_04023,
///             SWS_CORE_04031, SWS_CORE_04032, SWS_CORE_04033, SWS_CORE_04110, SWS_CORE_04111, SWS_CORE_04112,
///             SWS_CORE_04113, SWS_CORE_04120, SWS_CORE_04121, SWS_CORE_04130, SWS_CORE_04131, SWS_CORE_04132,
///             SC_ARA_CORE_UTILITY, SB_CORETYPES, PUB_CORE_UTILITY_INTERFACE
///     :tags: test_req_based, test_interface, test_boundary
///
///      **Test Goal:**
///
///          Verify the behaviour of the Utility header-file types & their class implementations. All members and methods
///          of the classes are tested.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Test Cases:**
///
///         .. doxygenpage:: UtilityUnitComponentBinaryTestsCases
///            :project: ara-core
///
/// @endverbatim
/// @}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of empty() API for a raw array.
///
/// *Function under Test:*
///
/// :cpp:func:`template\<typename T, std::size_t N> bool ara::core::empty(T const (&array)[N])`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_GetEmptyRawArray_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04131`.
///  
/// *Notes:* As raw arrays cannot have zero elements in C++, this function always returns false. Arrays of different types and sizes will not change the outcome of this test. 
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check if the given raw array is empty.              |  empty() returns true                      |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_GetEmptyRawArray_Success) {
    int a[2]{RandomInt(), RandomInt()};
    EXPECT_EQ(ara::core::empty(a), false);
    constexpr int b[3]{1,2,3};
    static_assert(ara::core::empty(b) == false, "empty returned true for non empty array");
    // The following does not compile
    // int a[0]; ok
    // ara::core::empty(a); this line leads to a compilation error, which is expected 
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of size() API for Array and container arguments.
///
/// *Function under Test:*
///
///    :cpp:func:`template\<typename T, std::size_t N>  std::size_t ara::core::size(T const (&array)[N])`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_GetSizeRawArray_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04121`.
///
/// *Notes:* As raw arrays cannot have zero elements in C++, this function never returns 0. Arrays of different types will not change the outcome of this test. 
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Verify the size of array[N], for N=3 and N=4.       | size() returns N.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(Utility_Test, Utility_GetSizeRawArray_Success) {
    { 
        constexpr int N = 3; 
        int a[N]{1,2,3};
        EXPECT_EQ(ara::core::size(a), N);
    }
    { // compile time evaluated size of array
        constexpr int N = 4; 
        constexpr int a[N]{1,2,3,4};
        static_assert(ara::core::size(a) == N,"size returned the wrong value");
    }
    { 
        // The following does not compile
        // int a[0]; ok
        // ara::core::size(a); this line leads to a compilation error, which is expected 
    }
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of data() method for an instance of Container.
///
/// *Function under Test:*
///
///     ``template<typename Container> constexpr auto data(Container &c) -> decltype(c.data())``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_DataReturnsPointerToContainer_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04110`.
///
/// *Notes:* Containers of different types and sizes will not change the outcome of this test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Verify that the pointer returned by data()          | Pointer points to the block of memory      |
/// |          | points to the block of memory that contains the     | that contains the container elements.      |
/// |          | container elements.                                 | The elements can be set to a new value.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_DataReturnsPointerToContainer_Success) {
    ara::core::Array<int, 3> array{0,1,2};

    ara::core::Span<int> view_array(ara::core::data(array), array.size());

    for(int i{0}; i < static_cast<int>(array.size()); ++i) {
        EXPECT_EQ(array[i], i);
        view_array[i] =i*2;
        EXPECT_EQ(view_array[i], i*2);
        EXPECT_EQ(array[i], i*2);
        EXPECT_EQ(view_array[i], array[i]);
    }
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of data() method for a constant Container instance.
///
/// *Function under Test:*
///
///     ``template<typename Container> constexpr auto data(const Container &c) -> decltype(c.data())``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_DataReturnsConstantPointerToContainer_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04111`.
///
/// *Notes:* Containers of different types and sizes will not change the outcome of this test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Verify that the pointer returned by data()          | Pointer points to the block of memory      |
/// |          | is a const_pointer and points to the block of       | that contains the container elements       |
/// |          | memory that contains the container elements.        | and is const.                              |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_DataReturnsConstantPointerToContainer_Success) {
    const ara::core::Vector<int> vector{RandomInt(), RandomInt(), RandomInt(), RandomInt()};

    bool is_const = std::is_const<std::remove_pointer_t<decltype(ara::core::data(vector))>>::value; // checking that pointed to element is const
    EXPECT_TRUE(is_const);

    ara::core::Span<const int> view_vector(ara::core::data(vector), vector.size());

    for(std::size_t i{0}; i < vector.size(); ++i) {
        EXPECT_EQ(view_vector[i], vector[i]);
    }
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of data() method for a raw array.
///
/// *Function under Test:*
///
///     :cpp:func:`template\<typename T, std::size_t N> T* ara::core::data(T (&array)[N])`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_DataReturnsPointerToRawArray_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04112`.
///
/// *Notes:* Raw arrays of different types and sizes will not change the outcome of this test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Verify that data() returns a pointer to the         | Pointer points to the block of memory that |
/// |          | block of memory that contains the elements of       | contains the elements of the raw array.    |
/// |          | a raw array.                                        | The elements can be set to a new value.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_DataReturnsPointerToRawArray_Success) {
    constexpr int N = 3;
    int array[3]{0,1,2};

    ara::core::Span<int> view_array(ara::core::data(array), N);

    for(int i{0}; i < N; ++i) {
        EXPECT_EQ(array[i], i);
        view_array[i] =i*2;
        EXPECT_EQ(view_array[i], i*2);
        EXPECT_EQ(array[i], i*2);
        EXPECT_EQ(view_array[i], array[i]);
    }
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that data() returns the beginning of the std::initializer_list.
///
/// *Function under Test:*
///
///    ``template<typename E> constexpr const E* data(std::initializer_list<E> il) noexcept``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_DataReturnsPointerToInitializerList_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04113`.
///
/// *Notes:* std::initializer_list of different types and sizes will not change the outcome of this test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check that data returns the beginning of            | The pointer returned by data equals        |
/// |          | the std::initializer_list.                          | the beginning of the std::initializer_list.|
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_DataReturnsPointerToInitializerList_Success) {
    std::initializer_list<int> il{11, 22, 33};
    auto ptr = ara::core::data(il);
    EXPECT_EQ(ptr, il.begin());
    EXPECT_EQ(*ptr,11);
    EXPECT_EQ(*(ptr+1),22);
    EXPECT_EQ(*(ptr+2),33);
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the size of a container using size() method.
///
/// *Function under Test:*
///
///    ``template<typename Container> constexpr auto ara::core::size(Container const& c) -> decltype(c.size())``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_SizeOfContainer_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04120`.
///
/// *Notes:* Container of different types and sizes will not change the outcome of this test.
///
/// +----------+------------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                   |    Expected Result                         |
/// +==========+======================================================+============================================+
/// |  1       | Verify that size() returns the size of a container   | size() returns the size of the container,  |
/// |          | with 0 and 3 elements.                               | which is zero and three respectively.      |
/// +----------+------------------------------------------------------+--------------------------------------------+
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_SizeOfContainer_Success) {
    ara::core::Vector<int> vector;

    EXPECT_TRUE(ara::core::size(vector) == 0 && vector.size() == 0U);

    vector.push_back(1);
    vector.push_back(2);
    vector.push_back(3);

    EXPECT_TRUE(ara::core::size(vector) == 3 && vector.size() == 3U);
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify if a container is empty or not using empty() method.
///
/// *Members under Test:*
///     
///    ``template<typename Container> constexpr auto empty(const Container &c) -> decltype(c.empty())``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_EmptyCheckForContainer_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04130`.
///
/// *Notes:* Containers of different types will not change the outcome of this test.
///
/// +----------+------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                             |    Expected Result                         |
/// +==========+================================================+============================================+
/// |  1       | Verify that empty() returns whether the given  |  empty() returns true for an empty         |
/// |          | container is empty or not.                     |  container, false otherwise.               |
/// +----------+------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_EmptyCheckForContainer_Success) {
    ara::core::Vector<int> vector{5};
    EXPECT_FALSE(ara::core::empty(vector));
    vector.erase(vector.begin(), vector.end());
    EXPECT_TRUE(ara::core::empty(vector));
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of empty() method for a std::initializer_list argument.
///
/// *Members under Test:*
///
///    :cpp:func:`template\<typename E> bool ara::core::empty(std::initializer_list\<E>)`
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, Utility_EmptyCheckForInitializerList_Success)
///   :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04132`.
///
/// *Notes:* std::initializer_list of different types will not change the outcome of this test.
/// 
/// +----------+------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                             |    Expected Result                         |
/// +==========+================================================+============================================+
/// |  1       | Verify that empty() returns whether the given  |  empty() returns true for an empty         |
/// |          | std::initializer_list is empty or not.         |  std::initializer_list, false otherwise.   |
/// +----------+------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, Utility_EmptyCheckForInitializerList_Success) {
    {
        std::initializer_list<int> il;
        EXPECT_TRUE(ara::core::empty(il));
    }
    {
        std::initializer_list<int> il{1,2,3};
        EXPECT_FALSE(ara::core::empty(il));
    }
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that in_place_t is a struct type.
///
/// *Type under Test:*
///
///     ``struct ara::core::in_place_t``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, InPlaceT_Exists)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04011`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place_t is a struct type.          | in_place_t is a struct type.               |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, InPlaceT_Exists) {
    // Arrange & Act
    using T = ara::core::in_place_t;

    // Assert
    static_assert(std::is_class<T>::value, "in_place_t is not a struct type");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that in_place_t is default constructible.
///
/// *Function under Test:*
///
///     ``explicit ara::core::in_place_t::in_place_t()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, InPlaceT_IsDefaultConstructible)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04012`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place_t is default constructible.  | in_place_t is default constructible.       |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, InPlaceT_IsDefaultConstructible) {
    // Arrange & Act
    using T = ara::core::in_place_t;

    // Assert
    static_assert(std::is_default_constructible<T>::value, "in_place_t is not default constructible");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of singleton instance of in_place_t type.
///
/// *Singleton under Test:*
///
///     ``constexpr in_place_t in_place``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, InPlace_IsInstanceOf_InPlaceT)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04013`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place is an instance of in_place_t.| in_place is an instance of in_place_t.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, InPlace_IsInstanceOf_InPlaceT) {
    // Arrange & Act
    using T = const ara::core::in_place_t;
    // Assert
    static_assert(std::is_same<T, decltype(ara::core::in_place)>::value, "in_place is not an instance of in_place_t");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that in_place_type_t is a struct type.
///
/// *Type under Test:*
/// 
///    ``template <typename T> struct in_place_type_t``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, TemplatedInPlaceT_Exists)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04021`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check for different template types whether          | in_place_type_t is a struct type.          |
/// |          | in_place_type_t is a struct type.                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, TemplatedInPlaceT_Exists) {
    // Arrange & Act
    using T1 = ara::core::in_place_type_t<void>;
    using T2 = ara::core::in_place_type_t<int>;
    using T3 = ara::core::in_place_type_t<const int>;

    // Assert
    static_assert(std::is_class<T1>::value, "in_place_type_t is not a struct type");
    static_assert(std::is_class<T2>::value, "in_place_type_t is not a struct type");
    static_assert(std::is_class<T3>::value, "in_place_type_t is not a struct type");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that in_place_type_t is default constructible.
///
/// *Function under Test:*
///
///     ``explicit ara::core::in_place_type_t<T>::in_place_type_t()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, TemplatedInPlaceT_IsDefaultConstructible)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04022`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place_type_t is default            | in_place_type_t is default constructible.  |
/// |          | constructible for different template types.         |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, TemplatedInPlaceT_IsDefaultConstructible) {
    // Arrange & Act
    using T1 = ara::core::in_place_type_t<void>;
    using T2 = ara::core::in_place_type_t<int>;
    using T3 = ara::core::in_place_type_t<const int>;

    // Assert
    static_assert(std::is_constructible<T1>::value, "in_place_type_t is not default constructible");
    static_assert(std::is_constructible<T2>::value, "in_place_type_t is not default constructible");
    static_assert(std::is_constructible<T3>::value, "in_place_type_t is not default constructible");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of singleton instance of in_place_type_t type.
///
/// *Singelton under Test:*
///
///    ``template<typename T> constexpr in_place_type_t<T> in_place_type``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, TemplatedInPlace_IsInstanceOf_TemplateInPlaceT)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04023`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place_type is an instance of       | in_place_type is an instance of in_place_t.|
/// |          | in_place_type_t for different template types.       |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, TemplatedInPlace_IsInstanceOf_TemplateInPlaceT) {
    // Arrange & Act
    using T1 = const ara::core::in_place_type_t<void>;
    using T2 = const ara::core::in_place_type_t<int>;
    using T3 = const ara::core::in_place_type_t<const int>;

    // Assert
    static_assert(std::is_same<T1, decltype(ara::core::in_place_type<void>)>::value,
                  "in_place_type is not an instance of in_place_type_t");
    static_assert(std::is_same<T2, decltype(ara::core::in_place_type<int>)>::value,
                  "in_place_type is not an instance of in_place_type_t");
    static_assert(std::is_same<T3, decltype(ara::core::in_place_type<const int>)>::value,
                  "in_place_type is not an instance of in_place_type_t");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that in_place_index_t is a struct type.
///
/// *Type under Test:*
///
///     ``template<std::size_t I> struct in_place_index_t``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, InPlaceIndexT_Exists)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04031`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check for different integer constants whether       | in_place_index_t is a struct type.         |
/// |          | in_place_index_t is a struct type.                  |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, InPlaceIndexT_Exists) {
    // Arrange & Act
    using T1 = ara::core::in_place_index_t<0>;
    using T2 = ara::core::in_place_index_t<1>;
    using T3 = ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    // Assert
    static_assert(std::is_class<T1>::value, "in_place_index_t is not a struct type");
    static_assert(std::is_class<T2>::value, "in_place_index_t is not a struct type");
    static_assert(std::is_class<T3>::value, "in_place_index_t is not a struct type");
}

/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that in_place_index_t is default constructible.
///
/// *Function under Test:*
///
///     ``explicit ara::core::in_place_index_t<I>::in_place_index_t()``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, InPlaceIndexT_IsConstructible)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04032`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place_index_t is default           | in_place_index_t is default constructible. |
/// |          | constructible for different integer constants.      |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, InPlaceIndexT_IsConstructible) {
    // Arrange & Act
    using T1 = ara::core::in_place_index_t<0>;
    using T2 = ara::core::in_place_index_t<1>;
    using T3 = ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    // Assert
    static_assert(std::is_constructible<T1>::value, "in_place_index_t is not default constructible");
    static_assert(std::is_constructible<T2>::value, "in_place_index_t is not default constructible");
    static_assert(std::is_constructible<T3>::value, "in_place_index_t is not default constructible");
}


/// @page UtilityUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of singleton instance of in_place_index_t type.
///
/// *Singleton under Test:*
///
///     ``template<std::size_t I> constexpr in_place_index_t<I> in_place_index``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_utility_ut::TEST(Utility_Test, TemplatedInPlaceIndex_IsInstanceOf_TemplateInPlaceIndexT)
///    :project: ara-core
///
/// *Test Strategy*: This is a Requirements-based test for :need:`SWS_CORE_04033`.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Check whether in_place_index is an instance of      | in_place_index is an instance of           |
/// |          | in_place_index_t for different template types.      | in_place_index_t.                          |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}

TEST(Utility_Test, TemplatedInPlaceIndex_IsInstanceOf_TemplateInPlaceIndexT) {
    // Arrange & Act
    using T1 = const ara::core::in_place_index_t<0>;
    using T2 = const ara::core::in_place_index_t<1>;
    using T3 = const ara::core::in_place_index_t<static_cast<size_t>(-1)>;

    // Assert
    static_assert(std::is_same<T1, decltype(ara::core::in_place_index<0>)>::value,
                  "in_place_index is not an instance of in_place_index_t");
    static_assert(std::is_same<T2, decltype(ara::core::in_place_index<1>)>::value,
                  "in_place_index is not an instance of in_place_index_t");
    static_assert(std::is_same<T3, decltype(ara::core::in_place_index<static_cast<size_t>(-1)>)>::value,
                  "in_place_index is not an instance of in_place_index_t");
}

}  //namespace core_utility_ut
