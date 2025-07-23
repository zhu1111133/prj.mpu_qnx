// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
// © 2023, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#include "ara/core/internal/array_holder.h"

using ::testing::Test;

namespace core_arrayholder_ut {

/// @brief Unit/Component/Binary Tests of ArrayHolder class
///
/// @page ArrayHolderUnitComponentBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ArrayHolderTest
///     :id: TS_UT_TS_CT_TS_BT_ARRAYHOLDER
///     :status: accepted
///     :satisfied_by: UT_CT_BT_TESTFILE_ARRAYHOLDER
///     :tests: SC_ARA_CORE_CONTAINERS, SB_CORETYPES, PUB_CORE_ARRAY_INTERFACE
///     :tags: test_interface, test_boundary
///
///     **Test Goal:**
///
///         Verify the behaviour of the Array data-type implementation. All members and methods of the class are tested.
///         As the current class under test serves as a helper class, it is exempt from testing SW requirements, focusing exclusively on its designated supporting role.
///
///     .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///     **Test Cases:**
///
///     .. doxygenpage:: ArrayHolderUnitComponentBinaryTestsCases
///         :project: ara-core
///
/// @endverbatim
/// @}

/// @page ArrayHolderUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Ensure that the ArrayHolder class returns a constant pointer when accessing non-zero elements.
///
/// *Member functions under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ArrayHolder::ptr(Type const& data, std::size_t i) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_arrayholder_ut::TEST(ArrayHolderTest, AccessNonZeroElements_ConstPtrIsReturned)
///   :project: ara-core
///
/// *Test Strategy:* This is an interface based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Define a constant variable named size with a value  |                                            |
/// |          | of 5. This variable is of type std::size_t and is   |                                            |
/// |          | marked as constexpr.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a type alias AH for the template class       |                                            |
/// |          | ara::core::internal::ArrayHolder. The template      |                                            |
/// |          | parameters are std::size_t (type of the elements in |                                            |
/// |          | the array) and the previously defined constant size |                                            |
/// |          | (the size of the array).                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Declare a constant variable named data of the type  |                                            |
/// |          | typename AH::Type, this type represents the type of |                                            |
/// |          | the array stored in the ArrayHolder. Initialize the |                                            |
/// |          | array with different values.                        |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Iterate over the elements of the data array and     | True.                                      |
/// |          | for each element retrieve a pointer to that element |                                            |
/// |          | using the AH::ptr access helper function. Check if  |                                            |
/// |          | the value pointed by the obtained pointer matches   |                                            |
/// |          | the expect value.                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ArrayHolderTest, AccessNonZeroElements_ConstPtrIsReturned) {
    // arrange
    constexpr std::size_t size = 5;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    const typename AH::Type data = {1, 2, 3, 4, 5};

    // act & assert
    for (std::size_t i = 0; i < size; ++i) {
        const std::size_t *p = AH::ptr(data, i);
        ASSERT_TRUE(*p == i + 1);
    }
}

/// @page ArrayHolderUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Ensure that the ArrayHolder class returns a pointer when accessing non-zero elements.
///
/// *Member functions under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ArrayHolder::ptr(Type& data, std::size_t i) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_arrayholder_ut::TEST(ArrayHolderTest, AccessNonZeroElements_ConstPtrIsReturned)
///   :project: ara-core
///
/// *Test Strategy:* This is an interface based test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Define a constant variable named size with a value  |                                            |
/// |          | of 5. This variable is of type std::size_t and is   |                                            |
/// |          | marked as constexpr.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a type alias AH for the template class       |                                            |
/// |          | ara::core::internal::ArrayHolder. The template      |                                            |
/// |          | parameters are std::size_t (type of the elements in |                                            |
/// |          | the array) and the previously defined constant size |                                            |
/// |          | (the size of the array).                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Declare a variable named data of the type typename  |                                            |
/// |          | AH::Type, this type represents the type of the array|                                            |
/// |          | stored in the ArrayHolder. Initialize the array with|                                            |
/// |          | different values.                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Iterate over the elements of the data array and     | True.                                      |
/// |          | for each element retrieve a pointer to that element |                                            |
/// |          | using the AH::ptr access helper function. Check if  |                                            |
/// |          | the value pointed by the obtained pointer matches   |                                            |
/// |          | the expect value.                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ArrayHolderTest, AccessNonZeroElements_PtrIsReturned) {
    // arrange
    constexpr std::size_t size = 5;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    typename AH::Type data = {1, 2, 3, 4, 5};

    // act & assert
    for (std::size_t i = 0; i < size; ++i) {
        std::size_t *p = AH::ptr(data, i);
        ASSERT_TRUE(*p == i + 1);
    }
}

/// @page ArrayHolderUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Ensure that the ArrayHolder class returns a const null-pointer when accessing unavailable elements.
///
/// *Member functions under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ArrayHolder::ptr(Type const& data, std::size_t i) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_arrayholder_ut::TEST(ArrayHolderTest, ZeroElements_ConstNullptrIsReturned)
///   :project: ara-core
///
/// *Test Strategy:* This is both an interface based and a boundary value test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Define a constant variable named size with a value  |                                            |
/// |          | of 0. This variable is of type std::size_t and is   |                                            |
/// |          | marked as constexpr.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a type alias AH for the template class       |                                            |
/// |          | ara::core::internal::ArrayHolder. The template      |                                            |
/// |          | parameters are std::size_t (type of the elements in |                                            |
/// |          | the array) and the previously defined constant size |                                            |
/// |          | (the size of the array).                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Declare a constant variable named data of the type  |                                            |
/// |          | typename AH::Type, this type represents the type of |                                            |
/// |          | the array stored in the ArrayHolder.                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Attempt to retrieve a const pointer to the element  |                                            |
/// |          | at index 42 within the array data of the ArrayHolder|                                            |
/// |          | type AH.                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// | 5        | Check whether the obtained pointer is equal to      | True.                                      |
/// |          | nullptr, implying that the index 42 is out of bounds|                                            |
/// |          | for the given array.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ArrayHolderTest, ZeroElements_ConstNullptrIsReturned) {
    // arrange
    constexpr std::size_t size = 0;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    const typename AH::Type data;

    // act & assert
    const std::size_t *p = AH::ptr(data, 42);
    ASSERT_TRUE(p == nullptr);
}

/// @page ArrayHolderUnitComponentBinaryTestsCases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Ensure that the ArrayHolder class returns a null-pointer when accessing unavailable elements.
///
/// *Member functions under Test:*
///
/// .. doxygenfunction:: ara::core::internal::ArrayHolder::ptr(Type& data, std::size_t i) noexcept
///   :project: ara-core
///   :outline:
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_arrayholder_ut::TEST(ArrayHolderTest, ZeroElements_NullptrIsReturned)
///   :project: ara-core
///
/// *Test Strategy:* This is both an interface based and a boundary value test.
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Define a constant variable named size with a value  |                                            |
/// |          | of 0. This variable is of type std::size_t and is   |                                            |
/// |          | marked as constexpr.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Create a type alias AH for the template class       |                                            |
/// |          | ara::core::internal::ArrayHolder. The template      |                                            |
/// |          | parameters are std::size_t (type of the elements in |                                            |
/// |          | the array) and the previously defined constant size |                                            |
/// |          | (the size of the array).                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Declare a variable named data of the type typename  |                                            |
/// |          | AH::Type, this type represents the type of the array|                                            |
/// |          | stored in the ArrayHolder. Initialize the array with|                                            |
/// |          | different values.                                   |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  4       | Attempt to retrieve a pointer to the element at     |                                            |
/// |          | index 42 within the array data of the ArrayHolder   |                                            |
/// |          | type AH.                                            |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// | 5        | Check whether the obtained pointer is equal to      | True.                                      |
/// |          | nullptr, implying that the index 42 is out of bounds|                                            |
/// |          | for the given array.                                |                                            |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(ArrayHolderTest, ZeroElements_NullptrIsReturned) {
    // arrange
    constexpr std::size_t size = 0;
    using AH = ara::core::internal::ArrayHolder<std::size_t, size>;
    typename AH::Type data;

    // act & assert
    std::size_t *p = AH::ptr(data, 42);
    ASSERT_TRUE(p == nullptr);
}

} // namespace core_arrayholder_ut
