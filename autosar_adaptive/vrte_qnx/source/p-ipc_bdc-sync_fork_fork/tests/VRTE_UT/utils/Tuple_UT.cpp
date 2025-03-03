//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <tuple>
#include "pipc/utils/Tuple.hpp"

#include "gtest/gtest.h"
#include <atomic>
#include <iostream>
#include <time.h>
#include <variant>

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup UT_Tuple_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Tuple_UT
///     :id: TS_UT_TUPLE
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_equi_class
///
///      **Test Scope**
///
///          These tests check the correct implementation of the Tuple class.
///
///      **Test Design**
///
///          Create various tuples and call the member functions.
///
///     .. doxygengroup:: UT_Tuple_Test_Cases
///         :project: PIPC
/// @endverbatim
class Tuple_UT : public testing::Test
{
public:
};

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Correct calculation of base types**
///
/// **Test Steps**
///
///  1. Create a tuple with a uint32_t, uint16_t and a size_t.
///  2. Create a tuple with a uint16_t, uint8_t and a uint16_t.
///  3. Create a tuple with a uint16_t, uint16_t and a uint8_t.
///  4. Create a tuple with a uint8_t, uint16_t and a uint8_t.
///  5. Create a tuple with a uint8_t, uint8_t and a uint16_t.
///
/// **Expected Result**
///
///  1. The tuples have the same size, alignment and field offsets as structs
///     with the same fields.
///
/// @endverbatim
TEST_F(Tuple_UT, BaseTypes)
{
    {
        struct TestStruct
        {
            uint32_t a;
            uint16_t b;
            size_t c;
        };
        using TestTuple = Tuple<uint32_t, uint16_t, size_t>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<2>()) - base, offsetof(TestStruct, c));
    }

    {
        struct TestStruct
        {
            uint16_t a;
            uint8_t b;
            uint16_t c;
        };
        using TestTuple = Tuple<uint16_t, uint8_t, uint16_t>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<2>()) - base, offsetof(TestStruct, c));
    }

    {
        struct TestStruct
        {
            uint16_t a;
            uint16_t b;
            uint8_t c;
        };
        using TestTuple = Tuple<uint16_t, uint16_t, uint8_t>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<2>()) - base, offsetof(TestStruct, c));
    }

    {
        struct TestStruct
        {
            uint8_t a;
            uint16_t b;
            uint8_t c;
        };
        using TestTuple = Tuple<uint8_t, uint16_t, uint8_t>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<2>()) - base, offsetof(TestStruct, c));
    }

    {
        struct TestStruct
        {
            uint8_t a;
            uint8_t b;
            uint16_t c;
        };
        using TestTuple = Tuple<uint8_t, uint8_t, uint16_t>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<2>()) - base, offsetof(TestStruct, c));
    }
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Correct calculation of structs**
///
/// **Test Steps**
///
///  1. Create a tuple with an empty struct and a non-empty struct.
///  2. Create a tuple with a non-empty struct and an empty struct.
///  3. Create a tuple with two fields with 1 byte padding between them.
///  4. Create a tuple with two fields with over-aligned nested fields.
///
/// **Expected Result**
///
///  1. The tuples have the same size, alignment and field offsets as structs
///     with the same structs as fields.
///
/// @endverbatim
TEST_F(Tuple_UT, Structs)
{
    // First struct is empty
    {
        struct TestStruct0
        {
        };
        struct TestStruct1
        {
            uint32_t a;
            uint16_t b;
            uint8_t c;
        };
        struct TestStruct
        {
            TestStruct0 a;
            TestStruct1 b;
        };
        using TestTuple = Tuple<TestStruct0, TestStruct1>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct1));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct1));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, 0);
    }
    // Second struct is empty
    {
        struct TestStruct0
        {
            uint32_t a;
            uint16_t b;
            uint8_t c;
        };
        struct TestStruct1
        {
        };
        struct TestStruct
        {
            TestStruct0 a;
            TestStruct1 b;
        };
        using TestTuple = Tuple<TestStruct0, TestStruct1>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct0));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct0));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
    }

    // 2 structs with only base types and 1 byte of padding between them
    {
        struct TestStruct0
        {
            uint32_t a;
            uint16_t b;
            uint8_t c;
        };
        struct TestStruct1
        {
            uint8_t a;
            uint16_t b;
        };
        struct TestStruct
        {
            TestStruct0 a;
            TestStruct1 b;
        };
        using TestTuple = Tuple<TestStruct0, TestStruct1>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
    }

    // 1 struct having increased alignment requirements
    {
        struct TestStruct0
        {
            alignas(32) uint32_t a;
            uint16_t b;
            uint8_t c;
        };
        struct TestStruct1
        {
            uint8_t a;
        };
        struct TestStruct
        {
            TestStruct0 a;
            TestStruct1 b;
        };
        using TestTuple = Tuple<TestStruct0, TestStruct1>;
        ASSERT_EQ(sizeof(TestTuple), sizeof(TestStruct));
        ASSERT_EQ(alignof(TestTuple), alignof(TestStruct));
        TestTuple tuple;
        size_t base = reinterpret_cast<size_t>(&tuple);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<0>()) - base, 0);
        ASSERT_EQ(reinterpret_cast<size_t>(&tuple.get<1>()) - base, offsetof(TestStruct, b));
    }
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Comparison operator**
///
/// **Test Steps**
///
///  1. Create two tuples with the same values.
///  2. Set the 4th field in one tuple to another value.
///
/// **Expected Result**
///
///  1. Before the modification the == operator returns true when applied to the
///     tuples.
///  2. After the modification the != operator returns true when applied to the
///     tuples.
///
/// @endverbatim
TEST_F(Tuple_UT, Comparison)
{
    using TestTuple = Tuple<uint16_t, uint8_t, uint32_t, uint64_t, uint8_t>;

    TestTuple tuple0;
    tuple0.get<0>() = 0;
    tuple0.get<1>() = 1;
    tuple0.get<2>() = 2;
    tuple0.get<3>() = 3;
    tuple0.get<4>() = 4;

    TestTuple tuple1;
    tuple1.get<0>() = 0;
    tuple1.get<1>() = 1;
    tuple1.get<2>() = 2;
    tuple1.get<3>() = 3;
    tuple1.get<4>() = 4;

    ASSERT_EQ(tuple0, tuple1);
    tuple1.get<4>() = 5;
    ASSERT_NE(tuple0, tuple1);
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Triviality is inherited from fields**
///
/// **Test Steps**
///
///  1. Create a tuple type containing a trivial struct type.
///
/// **Expected Result**
///
///  1. The created tuple type inherits from the internal TrivialTuple type.
///  2. The created tuple type does not inherit from the internal
///     TriviallyCopyableTuple type.
///  3. The created tuple type is trivial.
///
/// @endverbatim
TEST_F(Tuple_UT, Trivial)
{
    struct Trivial
    {
        int a;
        bool b;
    };

    static_assert(std::is_trivial<Trivial>::value, "Trivial must be trivial");

    using TestTuple = Tuple<Trivial>;

    EXPECT_TRUE((std::is_base_of<internal::TrivialTuple<Trivial>, TestTuple>::value));
    EXPECT_FALSE((std::is_base_of<internal::TriviallyCopyableTuple<Trivial>, TestTuple>::value));
    EXPECT_TRUE(std::is_trivial<TestTuple>::value);
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Tuple is trivially copyable if fields are**
///
/// **Test Steps**
///
///  1. Create a tuple type containing a struct type with trivial fields and an
///     explicit constructor.
///
/// **Expected Result**
///
///  1. The created tuple type inherits from the internal TriviallyCopyableTuple
///     type.
///  2. The created tuple type does not inherit from the internal ComplexTuple
///     type.
///  3. The created tuple type is not trivial but trivially copyable.
///
/// @endverbatim
TEST_F(Tuple_UT, TriviallyCopyable)
{
    struct TriviallyCopyable
    {
        int a;
        bool b;

        TriviallyCopyable() : a(0), b(false)
        {
        }
    };

    static_assert(!std::is_trivial<TriviallyCopyable>::value, "TriviallyCopyable must not be trivial");
    static_assert(std::is_trivially_copyable<TriviallyCopyable>::value, "TriviallyCopyable must be trivially copyable");

    using TestTuple = Tuple<TriviallyCopyable>;

    EXPECT_TRUE((std::is_base_of<internal::TriviallyCopyableTuple<TriviallyCopyable>, TestTuple>::value));
    EXPECT_FALSE((std::is_base_of<internal::ComplexTuple<TriviallyCopyable>, TestTuple>::value));
    EXPECT_FALSE(std::is_trivial<TestTuple>::value);
    EXPECT_TRUE(std::is_trivially_copyable<TestTuple>::value);
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Tuple with non trivial types call constructors and
/// destructors**
///
/// **Test Steps**
///
///  1. Create a tuple type containing a shared_ptr and a string.
///  2. Create an empty instance.
///  3. Create an instance by passing the a shared pointer.
///  4. Check the shared pointer reference counter.
///  5. Create an instance using the copy constructor.
///  6. Create an instance using the move constructor.
///  7. Check the fields of the instances and the shared pointer reference
///     counter.
///  8. Assign an instance to another via copy.
///  9. Check the fields of the target instance and the shared pointer reference
///     counter.
///  10. Assign an instance to another via move.
///  11. Check the fields of the source and target instance and the shared
///      pointer reference counter.
///  12. Check the shared pointer reference counter after construction of all
///      instances.
///
/// **Expected Result**
///
///  1. The created tuple type inherits from the internal ComplexTuple type.
///  2. The first shared pointer reference counter check returned 2.
///  3. The second shared pointer reference counter check returned 3.
///  4. The third shared pointer reference counter check returned 4.
///  5. The forth shared pointer reference counter check returned 4.
///  6. The fifth shared pointer reference counter check returned 1.
///
/// @endverbatim
TEST_F(Tuple_UT, ComplexFields)
{
    using TestTuple = Tuple<std::shared_ptr<int>, std::string>;

    EXPECT_TRUE((std::is_base_of<internal::ComplexTuple<std::shared_ptr<int>, std::string>, TestTuple>::value));

    auto sharedPtr  = std::make_shared<int>(0);
    std::string str = "abc";

    {
        // Test construction
        TestTuple tuple0;
        TestTuple tuple1{std::shared_ptr<int>(sharedPtr), std::string(str)};
        EXPECT_EQ(sharedPtr.use_count(), 2);
        TestTuple tuple2{tuple1};
        TestTuple tuple3{std::move(tuple2)};

        EXPECT_EQ(tuple0.get<0>().get(), nullptr);
        EXPECT_EQ(tuple0.get<1>(), "");
        EXPECT_EQ(tuple1.get<0>().get(), sharedPtr.get());
        EXPECT_EQ(tuple1.get<1>(), str);
        EXPECT_EQ(tuple2.get<0>().get(), nullptr);
        EXPECT_EQ(tuple2.get<1>(), "");
        EXPECT_EQ(tuple3.get<0>().get(), sharedPtr.get());
        EXPECT_EQ(tuple3.get<1>(), str);
        EXPECT_EQ(sharedPtr.use_count(), 3);

        // Test copy assignment
        tuple0 = tuple1;
        EXPECT_EQ(tuple0.get<0>().get(), sharedPtr.get());
        EXPECT_EQ(tuple0.get<1>(), str);
        EXPECT_EQ(sharedPtr.use_count(), 4);

        // Test move assignment
        tuple2 = std::move(tuple1);
        EXPECT_EQ(tuple1.get<0>().get(), nullptr);
        EXPECT_EQ(tuple1.get<1>(), "");
        EXPECT_EQ(tuple2.get<0>().get(), sharedPtr.get());
        EXPECT_EQ(tuple2.get<1>(), str);
        EXPECT_EQ(sharedPtr.use_count(), 4);
    }

    // Test destruction
    EXPECT_EQ(sharedPtr.use_count(), 1);
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get tuple structs**
///
/// **Test Steps**
///
///  1. Create a tuple with two fields with 1 byte of padding in between.
///  2. Get the tuple of the first field.
///  3. Get the tuple of the second field.
///
/// **Expected Result**
///
///  1. The tuple is created successfully.
///  2. The resulting tuple must be the same size as the first field.
///     The resulting tuple must be a different size than the second field.
///     The resulting tuple must be aligned as a uint32_t.
///  3. The resulting tuple must be a different size than the first field.
///     The resulting tuple must be the same size as the second field.
///     The resulting tuple must be aligned as uint16_t.
///
/// @endverbatim
TEST_F(Tuple_UT, GetTuple)
{
    struct TestStruct0
    {
        uint32_t a;
        uint16_t b;
        uint8_t c;
    };
    struct TestStruct1
    {
        uint8_t a;
        uint16_t b;
    };

    // Create Tuple(structs)
    using TestTuple = Tuple<TestStruct0, TestStruct1>;
    TestTuple tupleSt;

    // Get tuple(TestStruct0) and Check size/align
    auto& GetTuple0 = Get<0, TestStruct0, TestStruct1>(tupleSt);
    EXPECT_EQ(sizeof(GetTuple0), sizeof(TestStruct0));
    EXPECT_NE(sizeof(GetTuple0), sizeof(TestStruct1));
    EXPECT_EQ(alignof(decltype(GetTuple0)), alignof(uint32_t));

    // Get tuple(TestStruct1) and Check size/align
    auto& GetTuple1 = Get<1, TestStruct0, TestStruct1>(tupleSt);
    EXPECT_NE(sizeof(GetTuple1), sizeof(TestStruct0));
    EXPECT_EQ(sizeof(GetTuple1), sizeof(TestStruct1));
    EXPECT_EQ(alignof(decltype(GetTuple1)), alignof(uint16_t));
}

/// @addtogroup UT_Tuple_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Get std::tuple structs and types**
///
/// **Test Steps**
///
///  1. Create a std::tuple with two fields with 1 byte of padding in between.
///  2. Get the std::tuple of the first field.
///  3. Get the std::tuple of the second field.
///  4. Create a std::tuple with three types with value.
///  5. Get the std::tuple of the first type.
///  6. Get the std::tuple of the second type.
///  7. Get the std::tuple of the third type.
///
/// **Expected Result**
///
///  1. The std::tuple(structs) is created successfully.
///  2. The resulting tuple must be the same size as the first field.
///     The resulting tuple must be a different size than the second field.
///     The resulting tuple must be aligned as a uint32_t.
///  3. The resulting tuple must be a different size than the first field.
///     The resulting tuple must be the same size as the second field.
///     The resulting tuple must be aligned as uint16_t.
///  4. std::tuple(types) is created successfully.
///  5. The value of the resulting tuple must be the same as the value set in the first type.
///  6. The value of the retrieved tuple must be the same as the value set in the second type.
///  7. The value of the retrieved tuple must be the same as the value set in the third type.
///
/// @endverbatim
TEST_F(Tuple_UT, GetTupleStd)
{
    struct TestStruct0
    {
        uint32_t a;
        uint16_t b;
        uint8_t c;
    };
    struct TestStruct1
    {
        uint8_t a;
        uint16_t b;
    };

    // Create std::tuple(structs)
    using TestTupleStdStrct = std::tuple<TestStruct0, TestStruct1>;
    TestTupleStdStrct tupleStdStct;

    // Get std::tuple(TestStruct0) and Check size/align
    auto& GetTupleStd0 = Get<0, TestStruct0, TestStruct1>(tupleStdStct);
    EXPECT_EQ(sizeof(GetTupleStd0), sizeof(TestStruct0));
    EXPECT_NE(sizeof(GetTupleStd0), sizeof(TestStruct1));
    EXPECT_EQ(alignof(decltype(GetTupleStd0)), alignof(uint32_t));

    // Get std::tuple(TestStruct1) and Check size/align
    auto& GetTupleStd1 = Get<1, TestStruct0, TestStruct1>(tupleStdStct);
    EXPECT_NE(sizeof(GetTupleStd1), sizeof(TestStruct0));
    EXPECT_EQ(sizeof(GetTupleStd1), sizeof(TestStruct1));
    EXPECT_EQ(alignof(decltype(GetTupleStd1)), alignof(uint16_t));

    // Create std::tuple(types)
    std::tuple<uint16_t, uint8_t, uint32_t> tupleStdType{0x55aa, 0x55, 0x12345678};

    // Get std::tuple(uint16_t) and Check value
    auto& GetTupleStdType0 = Get<0, uint16_t, uint8_t, uint32_t>(tupleStdType);
    EXPECT_EQ(GetTupleStdType0, 0x55aa);

    // Get std::tuple(uint8_t) and Check value
    auto& GetTupleStdType1 = Get<1, uint16_t, uint8_t, uint32_t>(tupleStdType);
    EXPECT_EQ(GetTupleStdType1, 0x55);

    // Get std::tuple(uint32_t) and Check value
    auto& GetTupleStdType2 = Get<2, uint16_t, uint8_t, uint32_t>(tupleStdType);
    EXPECT_EQ(GetTupleStdType2, 0x12345678);
}

} // namespace utils_ut
} // namespace test
