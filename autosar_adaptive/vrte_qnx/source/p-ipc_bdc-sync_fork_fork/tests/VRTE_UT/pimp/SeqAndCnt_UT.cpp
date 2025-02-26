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

/// @defgroup SeqAndCnt_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SeqAndCnt_UT
///     :id: TS_UT_SeqAndCnt_UT
///     :status: accepted
///     :tests: SC_PIPC_PIMP
///     :tags: test_equi_class, test_interface
///
///     - uint16_t pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kNone\>::seq() const
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *seq* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     - uint16_t pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kInverse\>::seq() const
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *seq* is a public function of SeqAndCnt<e2e::E2EProtection::kInverse> and it is tested
///
///     - uint16_t pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kNone\>::cnt() const
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *cnt* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     - uint16_t pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kInverse\>::cnt() const 
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *cnt* is a public function of SeqAndCnt<e2e::E2EProtection::kInverse> and it is tested
///
///     - SeqAndCnt pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kNone\>::next_head() const 
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *next_head* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     - SeqAndCnt pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kInverse\>::next_head() const 
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *next_head* is a public function of SeqAndCnt<e2e::E2EProtection::kInverse> and it is tested
///
///     - SeqAndCnt pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kNone\>::next_tail() const 
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *next_tail* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     - SeqAndCnt pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kInverse\>::next_tail() const 
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *next_tail* is a public function of SeqAndCnt<e2e::E2EProtection::kInverse> and it is tested
///
///     - SeqAndCnt pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kNone\>::inc_free_cnt(uint16_t n) const
///         - equivalence classes testing: applicable, *valid* values are in scope of this BT
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *inc_free_cnt* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     - SeqAndCnt pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kInverse\>::inc_free_cnt(uint16_t n) const
///         - equivalence classes testing: applicable, *valid* values are in scope of this BT
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *int_free_cnt* is a public function of SeqAndCnt<e2e::E2EProtection::kInverse> and it is tested
///
///     - static constexpr bool pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kNone\>::check() 
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *check* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     - bool pipc::pimp::SeqAndCnt\<e2e::E2EProtection::kInverse\>check() const
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: not applicable, boundary testing is not in scope of this function
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *check* is a public function of SeqAndCnt<e2e::E2EProtection::kNone> and it is tested
///
///     .. doxygengroup:: SeqAndCnt_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SeqAndCnt_UT : public testing::Test
{
public:
    SeqAndCnt_UT() : SeqAndCnt_Unprotected(0U, 16U), SeqAndCnt_InverseProtected(0U, 16U)
    {
    }

    SeqAndCnt<e2e::E2EProtection::kNone> SeqAndCnt_Unprotected;
    SeqAndCnt<e2e::E2EProtection::kInverse> SeqAndCnt_InverseProtected;
};

/// @addtogroup SeqAndCnt_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check constructor of unprotected and protected SeqAndCnt**
///
/// **Test Steps**
///     #. Constructors of SeqAndCnt_Unprotected and SeqAndCnt_InverseProtected are called in constructor of the test
///        with values 0 for index and 16 for counter
///     #. Check storage for unprotected SeqAndCnt is 0x00000010
///     #. Check storage for inverse protected SeqAndCnt is 0x00000010
///     #. Check inverse storage for inverse protected SeqAndCnt is 0xFFFFFFEF (0xFFFFFFFF \- 0x00000010)
///
/// **Expected Result**
///     #. Both unprotected and inverse protected SeqAndCnt were initialized correctly
///
/// @endverbatim
TEST_F(SeqAndCnt_UT, checkConstructor)
{
    // unprotected
    ASSERT_EQ(SeqAndCnt_Unprotected.storage_, 0x00000010);

    // inverse protected
    ASSERT_EQ(SeqAndCnt_InverseProtected.storage_, 0x00000010);
    ASSERT_EQ(SeqAndCnt_InverseProtected.inverse_, 0xFFFFFFEF);
}

/// @addtogroup SeqAndCnt_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check cnt() and seq() function calls**
///
/// **Test Steps**
///     #. Call seq() on the unprotected SeqAndCnt, expect the returned values is 0 for index
///     #. Call cnt() on the unprotected SeqAndCnt, expect that the return value is 16 for the counter
///     #. Call seq() on the inverse unprotected SeqAndCnt, expect the returned values is 0 for index
///     #. Call cnt() on the inverse unprotected SeqAndCnt, expect that the return value is 16 for the counter
///
/// **Expected Result**
///     #. Values are the expected ones, 0 for index, 16 for counter in both cases
///
/// @endverbatim
TEST_F(SeqAndCnt_UT, checkSeqAndCnt)
{
    // unprotected
    ASSERT_EQ(SeqAndCnt_Unprotected.seq(), 0x0000);
    ASSERT_EQ(SeqAndCnt_Unprotected.cnt(), 0x0010);

    // inverse protected
    ASSERT_EQ(SeqAndCnt_InverseProtected.seq(), 0x0000);
    ASSERT_EQ(SeqAndCnt_InverseProtected.cnt(), 0x0010);
}

/// @addtogroup SeqAndCnt_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check next_head() function call**
///
/// **Test Steps**
///     #. Call next_head() on the unprotected SeqAndCnt; this function increases the index by 1 and
///        subtracts 1 from the counter
///     #. Check that the index value is 1
///     #. Check that the counter value is 15
///     #. Call next_head() on the inverse protected SeqAndCnt; this function increases the index by 1
///        and subtracts 1 from the counter then saves the result in inverse form
///     #. Check that the index value is 1
///     #. Check that the counter value is 15
///     #. Check that the saved inverse storage value is equal to the actual inverse of the storage
///
/// **Expected Result**
///     #. The next_head() call was successful and the values of the index and the counter are the expected
///        ones in both cases (1 and 15).
///     #. For inverse protected SeqAndCnt, the saved inverse value is equal to the actual inverse of the storage
///
/// @endverbatim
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

/// @addtogroup SeqAndCnt_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check next_tail() function call**
///
/// **Test Steps**
///     #. Call next_tail() on the unprotected SeqAndCnt; this function increases the index by 1 and
///        and does not modify the counter
///     #. Check that the index value is 1
///     #. Check that the counter value is 16
///     #. Call next_tail() on the inverse protected SeqAndCnt; this function increases the index by 1
///        and does not modify the counter then saves the result in inverse form
///     #. Check that the index value is 1
///     #. Check that the counter value is 16
///     #. Check that the saved inverse storage value is equal to the actual inverse of the storage
///
/// **Expected Result**
///     #. The next_head() call was successful and the values of the index and the counter are the expected
///        ones in both cases (1 and 16).
///     #. For inverse protected SeqAndCnt, the saved inverse value is equal to the actual inverse of the storage
///
/// @endverbatim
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

/// @addtogroup SeqAndCnt_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check inc_free_cnt() function call**
///
/// **Test Steps**
///     #. Call inc_free_cnt(16U) on the unprotected SeqAndCnt; this function increases the counter by 16
///     #. Check that the index value is 0
///     #. Check that the counter value is 32
///     #. Call inc_free_cnt(16U) on the inverse protected SeqAndCnt; this function increases the counter by 16
///        then saves the result in inverse form
///     #. Check that the index value is 0
///     #. Check that the counter value is 32
///     #. Check that the saved inverse storage value is equal to the actual inverse of the storage
///
/// **Expected Result**
///     #. The next_head() call was successful and the values of the index and the counter are the expected
///        ones in both cases (0 and 32).
///     #. For inverse protected SeqAndCnt, the saved inverse value is equal to the actual inverse of the storage
///
/// @endverbatim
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

/// @addtogroup SeqAndCnt_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check inc_free_cnt() function call**
///
/// **Test Steps**
///     #. Call check() on the unprotected SeqAndCnt which checks that the maximum size is 8 bytes, expect true
///     #. Call check() on the inverse protected SeqAndCnt which checks that the inverse stored value
///        is equal to the actual inverse of the storage value, expect true
///     #. Corrupt the storage of the inverse protected SeqAndCnt
///     #. Call check() on the inverse protected SeqAndCnt, expect false
///
/// **Expected Result**
///     #. The return of check() is as expected
///     #. True for the unprotected SeqAndCnt
///     #. True before corrupting the inverse protected SeqAndCnt
///     #. False after corrupting the inverse protected SeqAndCnt
///
/// @endverbatim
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
