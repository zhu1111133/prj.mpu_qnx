/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 *its contents to others without explicit authorization is prohibited. Offenders will be held liable
 *for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 *model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"
#include "gmock/gmock-matchers.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"
EXCLUDE_COVERAGE_END

#define constexpr
#define static
#include "ara/core/utility.h"
#undef static
#undef constexpr

using ::testing::ElementsAre;

// UTs are built with -O1, wherever RandomInt is written, it is that the compiler does not optimize the code
// "out"
int RandomInt() {
    return static_cast<int>(std::rand() % INT_MAX);
}

/// @brief Unit Test of Utility Header methods
///
/// @defgroup Utility_Unit_Test Utility Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Utility_Test
///     :id: TS_UNIT_UTILITY
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_UTILITY, UT_TESTFILE_UTILITYCOMPILETIMECHECKS
///     :tests: SWS_CORE_10102, SWS_CORE_10104, SWS_CORE_04131, SWS_CORE_04120, SWS_CORE_04121, SWS_CORE_04110, SWS_CORE_04111, SWS_CORE_04112,
///             SWS_CORE_04113, SWS_CORE_04120, SWS_CORE_04130, SWS_CORE_04132, SWS_CORE_10102, SWS_CORE_04011, SWS_CORE_04012, SWS_CORE_04021,
///             SWS_CORE_04022, SWS_CORE_04031, SWS_CORE_04032, SWS_CORE_04013, SWS_CORE_04023, SWS_CORE_04033, SC_ARA_CORE_Utility
///
///     **Test Scope**
///
///     | Verify the behaviour of Utility Header elements and methods.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Expected Test Result**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: Utility_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the packed struct property is enabled with a sizeof() check.
///
/// @endverbatim

TEST(Utility_Test, PackingTest) {
    struct APD_PACKED test_small {
        uint8_t first;
        uint64_t yo;
        uint8_t second;
    };
    struct test_big {
        uint8_t first;
        uint64_t yo;
        uint8_t second;
    };

    EXPECT_EQ(sizeof(test_small), sizeof(uint8_t) * 2 + sizeof(uint64_t));
    EXPECT_GT(sizeof(test_big), sizeof(test_small));
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the default construction behavior of Byte class.
///
/// @endverbatim

TEST(Utility_Test, ByteSetAndGet) {
    ara::core::Byte a{0x41};
    ara::core::Byte b{static_cast<uint8_t>(0x42)};
    ara::core::Byte c1{'C'}, c2{0x43};

    EXPECT_EQ(static_cast<unsigned char>(a), 'A');
    EXPECT_EQ(static_cast<unsigned char>(b), 'B');
    EXPECT_EQ(static_cast<unsigned char>(c1), 'C');

    EXPECT_NE(a, b);
    EXPECT_EQ(c1, c2);
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of empty() API for Array argument.
///
/// @endverbatim

TEST(Utility_Test, GetEmptyRawArray) {
    int a[2]{RandomInt(), RandomInt()};

    EXPECT_EQ(ara::core::empty(a), false);
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of size() API for Array and container arguments.
///
/// @endverbatim

TEST(Utility_Test, GetSizeRawArray) {
    int a[5]{RandomInt(), RandomInt(), RandomInt(), RandomInt(), RandomInt()};
    ara::core::String s[2]{ara::core::to_string(RandomInt()), ara::core::to_string(RandomInt())};
    ara::core::Vector<ara::core::String> v[2]{{ara::core::to_string(RandomInt()), ara::core::to_string(RandomInt())},
                                              {ara::core::to_string(RandomInt()), ara::core::to_string(RandomInt())}};

    EXPECT_EQ(ara::core::size(a), 5);
    EXPECT_EQ(ara::core::size(s), 2);
    EXPECT_EQ(ara::core::size(v), 2);
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of data() method for an instance of Container.
///
/// @endverbatim

TEST(Utility_Test, DataReturnsPointer_To_Container) {
    ara::core::Array<int, 10> arr;

    for (int i = 0; i < 10; ++i) {
        arr[i * i];
    }

    auto ptr = ara::core::data(arr);

    for (size_t i = 0; i < 10; i++) {
        EXPECT_EQ(*(ptr + i), arr[i]);
    }
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of data() method for a constant Container instance.
///
/// @endverbatim

TEST(Utility_Test, DataReturnsConstantPointer_To_Container) {
    const ara::core::Vector<int> vector{RandomInt(), RandomInt(), RandomInt(), RandomInt()};

    auto ptr = ara::core::data(vector);

    for (size_t i = 0; i < vector.size(); i++) {
        EXPECT_EQ(*(ptr + i), vector[i]);
    }
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of data() method for a raw array.
///
/// @endverbatim

TEST(Utility_Test, DataReturnsPointer_To_RawArray) {
    size_t length = 4;
    size_t raw_array[4];

    for (size_t i = 0; i < length; ++i) {
        raw_array[i] = i % 2;
    }

    auto ptr = ara::core::data(raw_array);

    for (size_t i = 0; i < length; i++) {
        EXPECT_EQ(*(ptr + i), raw_array[i]);
    }
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of data() method for a std::initializer_list.
///
/// @endverbatim

TEST(Utility_Test, DataReturnsPointer_To_InitializerList) {
    ara::core::Vector<std::initializer_list<int>> vec;
    vec.push_back({1, 2, 3});
    auto ptr = ara::core::data(*vec.begin());
    for (size_t i = 0; i < (*vec.begin()).size(); i++) {
        auto lhs = *(ptr + i);
        auto ilist = *vec.begin();
        auto rhs = *(ilist.begin() + i);
        EXPECT_EQ(lhs, rhs);
    }
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the size of a container using size() method.
///
/// @endverbatim

TEST(Utility_Test, Size_Of_Container) {
    ara::core::Vector<int> vector;

    for (int i = 0; i < 10; ++i) {
        vector.push_back(i);
    }

    auto container_size = ara::core::size(vector);

    EXPECT_EQ(container_size, vector.size());
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify if a container is empty or not using empty() method.
///
/// @endverbatim

TEST(Utility_Test, EmptyTest_For_Container) {
    ara::core::Vector<int> vector;
    for (int i = 0; i < 10; ++i) {
        vector.push_back(i);
    }
    EXPECT_FALSE(ara::core::empty(vector));
    vector.erase(vector.begin(), vector.end());
    EXPECT_TRUE(ara::core::empty(vector));
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the behavior of empty() method for a std::initializer_list argument.
///
/// @endverbatim

TEST(Utility_Test, EmptyTest_For_InitializerList) {
    std::vector<std::initializer_list<int>> vec;
    vec.push_back({1, 2, 3, 4});
    auto is_empty1 = ara::core::empty(vec[0]);
    EXPECT_FALSE(is_empty1);

    vec.push_back({});
    auto is_empty2 = ara::core::empty(vec[1]);
    EXPECT_TRUE(is_empty2);
}

/// @addtogroup Utility_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify Byte class instantiation using a value exceeding the max size limit of underlying type.
///
/// @endverbatim

TEST(Utility_Test, Value_Exceeding_Bounderies) {
    ara::core::Byte b1{static_cast<unsigned char>(0)};
    EXPECT_EQ(static_cast<unsigned char>(b1), static_cast<unsigned char>(0));

    ara::core::Byte b2{std::numeric_limits<unsigned char>::max()};
    EXPECT_EQ(static_cast<unsigned char>(b2), std::numeric_limits<unsigned char>::max());

    uint64_t max = static_cast<unsigned char>(b2);
    max += 1;
    unsigned char tmp = static_cast<unsigned char>(max);
    ara::core::Byte b3{tmp};
    EXPECT_EQ(static_cast<unsigned char>(b3), static_cast<unsigned char>(0));
}
