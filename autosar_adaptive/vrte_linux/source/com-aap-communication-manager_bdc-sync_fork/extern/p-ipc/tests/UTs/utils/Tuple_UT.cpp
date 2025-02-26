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
class Tuple_UT : public testing::Test
{
public:
};

/**
 * @test Correct calculation of base types.
 */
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

/**
 * @test Correct calculation of structs.
 */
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

/**
 * @test Comparison operator.
 */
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
} // namespace utils_ut
} // namespace test
