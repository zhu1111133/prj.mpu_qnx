/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "json_memory.h"

using namespace bosch::vrte::json;

class UnittestJsonMemory : public testing::Test {
public:
    static void SetUpTestCase()
    {
    }
    static void TearDownTestCase()
    {
    }
    void SetUp() override
    {
    }
    void TearDown() override
    {
    }
    uint64_t m_memory[1];
};

const uintptr_t bosch::vrte::json::JsonMemory::ALIGNMENT;
///<ts_dt>Description</ts_dt><ts_dd>Verify the units of JsonMemory class</ts_dd><ttd>

///<dt>Description</dt><dd>CreateWithSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, CreateWithSuccess)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    // check if is usable with getting one byte
    EXPECT_TRUE(json_memory.increment());
}
///<dt>Description</dt><dd>CreateWithFailureNullBytes test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, CreateWithFailureNullBytes)
{
    JsonMemory json_memory(0, m_memory);
    // check if is usable with getting one byte
    EXPECT_FALSE(json_memory.increment());
}
///<dt>Description</dt><dd>CreateWithFailureBecauseAlignment test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, CreateWithFailureBecauseAlignment)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    for(uintptr_t offset = 1; offset < json_memory.ALIGNMENT; ++ offset)
    {
        uint8_t *ptr = reinterpret_cast<uint8_t *>(m_memory);
        ptr += offset;
        JsonMemory json_memory_new(1, ptr);
        // check if is usable with getting one byte
        EXPECT_FALSE(json_memory_new.increment());
    }
}
///<dt>Description</dt><dd>getAlignedMemTest test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, getAlignedMemTest)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    EXPECT_EQ(0UL, JsonMemory::get_aligned_mem(nullptr));
    for(uintptr_t memory = 1; memory <= json_memory.ALIGNMENT; ++ memory)
    {
        EXPECT_EQ(json_memory.ALIGNMENT, JsonMemory::get_aligned_mem(reinterpret_cast<void *>(memory)));
    }
    for(uintptr_t memory = json_memory.ALIGNMENT+1; memory <= json_memory.ALIGNMENT*2; ++ memory)
    {
        EXPECT_EQ(json_memory.ALIGNMENT*2, JsonMemory::get_aligned_mem(reinterpret_cast<void *>(memory)));
    }
}
///<dt>Description</dt><dd>SetOldMemorySuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, SetOldMemorySuccess)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    json_memory.increment();
    void *current_memory = json_memory.current_memory();
    EXPECT_TRUE(json_memory.set_old_memory(m_memory));
    EXPECT_TRUE(current_memory > m_memory);
    EXPECT_EQ(m_memory, json_memory.current_memory());
}
///<dt>Description</dt><dd>SetOldMemoreFailureTooHigh test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, SetOldMemoreFailureTooHigh)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    EXPECT_FALSE(json_memory.set_old_memory(m_memory));
}
///<dt>Description</dt><dd>SetOldMemoreFailureTooLow test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, SetOldMemoreFailureTooLow)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    json_memory.increment();
    void *current_memory = json_memory.current_memory();
    EXPECT_FALSE(json_memory.set_old_memory(m_memory-1));
    EXPECT_EQ(current_memory, json_memory.current_memory());
}
///<dt>Description</dt><dd>AllocateSuccess test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, AllocateSuccess)
{
    JsonMemory json_memory(sizeof(m_memory), m_memory);
    void *memory = json_memory.allocate<uint64_t>();
    EXPECT_NE(nullptr, memory);
    EXPECT_EQ(m_memory, memory);
}
///<dt>Description</dt><dd>AllocateFailed test</dd>
///<dt>Expected result</dt><dd>Expected calls set on Mock is satisfied and Test passed </dd>
TEST_F(UnittestJsonMemory, AllocateFailed)
{
    JsonMemory json_memory(sizeof(uint64_t)-1, m_memory);
    void *memory = json_memory.allocate<uint64_t>();
    EXPECT_EQ(nullptr, memory);
}

int main(int argc, char** argv) {
  // The following line must be executed to initialize Google Mock
  // (and Google Test) before running the tests.
  ::testing::InitGoogleMock(&argc, argv);

  return RUN_ALL_TESTS();
}
