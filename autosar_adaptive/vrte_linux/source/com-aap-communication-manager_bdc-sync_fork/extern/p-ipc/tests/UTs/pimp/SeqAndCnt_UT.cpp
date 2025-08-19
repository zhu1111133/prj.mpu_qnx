/// @copyright : 2023 ETAS GmbH. All rights reserved.

#define private public
#include "pipc/pimp/SeqAndCnt.hpp"
#undef private
#include "gtest/gtest.h"

using namespace pipc;
using namespace pipc::pimp;

namespace test
{
namespace pimp_ut
{
class SeqAndCnt_UT : public testing::Test
{
public:
    SeqAndCnt_UT() : SeqAndCnt_Unprotected(0U, 16U), SeqAndCnt_InverseProtected(0U, 16U)
    {
    }

    SeqAndCnt<e2e::E2EProtection::kNone> SeqAndCnt_Unprotected;
    SeqAndCnt<e2e::E2EProtection::kInverse> SeqAndCnt_InverseProtected;
};

/**
 * @test Check the constructor.
 */
TEST_F(SeqAndCnt_UT, checkConstructor)
{
    // unprotected
    ASSERT_EQ(SeqAndCnt_Unprotected.storage_, 0x00000010);

    // inverse protected
    ASSERT_EQ(SeqAndCnt_InverseProtected.storage_, 0x00000010);
    ASSERT_EQ(SeqAndCnt_InverseProtected.inverse_, 0xFFFFFFEF);
}

/**
 * @test Calls to seq and cnt functions.
 */
TEST_F(SeqAndCnt_UT, checkSeqAndCnt)
{
    // unprotected
    ASSERT_EQ(SeqAndCnt_Unprotected.seq(), 0x0000);
    ASSERT_EQ(SeqAndCnt_Unprotected.cnt(), 0x0010);

    // inverse protected
    ASSERT_EQ(SeqAndCnt_InverseProtected.seq(), 0x0000);
    ASSERT_EQ(SeqAndCnt_InverseProtected.cnt(), 0x0010);
}

/**
 * @test Calls to next_head function.
 */
TEST_F(SeqAndCnt_UT, checkNextHead)
{
    // unprotected
    auto result1 = SeqAndCnt_Unprotected.next_head();
    ASSERT_EQ(result1.seq(), 0x0001);
    ASSERT_EQ(result1.cnt(), 0x000F);

    // inverse protected
    auto result2 = SeqAndCnt_InverseProtected.next_head();
    ASSERT_EQ(result2.seq(), 0x0001);
    ASSERT_EQ(result2.cnt(), 0x000F);
    ASSERT_EQ(result2.inverse_, ~result2.storage_);
}

/**
 * @test Calls to next_tail function.
 */
TEST_F(SeqAndCnt_UT, checkNextTail)
{
    // unprotected
    auto result1 = SeqAndCnt_Unprotected.next_tail();
    ASSERT_EQ(result1.seq(), 0x0001);
    ASSERT_EQ(result1.cnt(), 0x0010);

    // inverse protected
    auto result2 = SeqAndCnt_InverseProtected.next_tail();
    ASSERT_EQ(result2.seq(), 0x0001);
    ASSERT_EQ(result2.cnt(), 0x0010);
    ASSERT_EQ(result2.inverse_, ~result2.storage_);
}

/**
 * @test Calls to inc_free_cnt function.
 */
TEST_F(SeqAndCnt_UT, checkIncFreeCnt)
{
    // unprotected
    auto result1 = SeqAndCnt_Unprotected.inc_free_cnt(16U);
    ASSERT_EQ(result1.seq(), 0x0000);
    ASSERT_EQ(result1.cnt(), 0x0020);

    // inverse protected
    auto result2 = SeqAndCnt_InverseProtected.inc_free_cnt(16U);
    ASSERT_EQ(result2.seq(), 0x0000);
    ASSERT_EQ(result2.cnt(), 0x0020);
    ASSERT_EQ(result2.inverse_, ~result2.storage_);
}

/**
 * @test Calls to check function.
 */
TEST_F(SeqAndCnt_UT, verifyCheck)
{
    // unprotected
    ASSERT_TRUE(SeqAndCnt_Unprotected.check());

    // inverse protected
    ASSERT_TRUE(SeqAndCnt_InverseProtected.check());
    // corrupt the storage
    SeqAndCnt_InverseProtected.storage_++;
    ASSERT_FALSE(SeqAndCnt_InverseProtected.check());
}

} // namespace pimp_ut
} // namespace test
