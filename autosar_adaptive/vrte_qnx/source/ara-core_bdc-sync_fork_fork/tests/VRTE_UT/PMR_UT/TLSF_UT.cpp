//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <sys/mman.h>

#include <algorithm>
#include <array>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <cstring>

#include "ara/core/array.h"
#include "ara/core/map.h"

EXCLUDE_COVERAGE_END

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

#define private public
#include "ara/core/pmr/internal/tlsf.h"
#undef private
#include "ara/core/internal/MemoryOperations.h"

using namespace ara::core::tlsf::internal;
using namespace ara::core::tlsf;

namespace core_ut_tlsf {

/// @brief Unit-Tests of the TLSF algorithm
///
/// @page TLSF_Unit_Test
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MpFixture
///     :id: TS_UT_MPFIXTURE
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_TLSF
///     :tests: SWS_AUTOSAR_CORETYPES_EXT_222623 , SWS_AUTOSAR_CORETYPES_EXT_222023, SWS_AUTOSAR_CORETYPES_EXT_222623
///     :tags: test_req_based, test_interface, test_boundary, test_equi_class
///
///      **Test Goal:**
///
///          Verify the behaviour of the TLSF algorithm.
///
///      .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///         :project: ara-core
///
///      **Tested boundary values and equivalence classes:**
///
///          The following boundary values and equivalence classes are tested:
///
///          - All public functions which take a pointer as an argument are tested with a nullptr and a valid pointer.
///          - All public functions which take a size as an argument are tested with 0 and a SIZE_MAX.
///          - All public functions which take a size up to a certain value are tested with a value within the allowed range,
///            at the limit of the allowed range and above the allowed range.
///
///      **Test Cases:**
///
///         .. doxygenpage:: MpFixture_UT_Test_Cases
///            :project: ara-core
///
/// @endverbatim
/// @}

class MpFixture : public ::testing::Test {
   protected:
    void SetUp() override {
        dyn_mp_ = reinterpret_cast<std::uint8_t*>(std::malloc(dyn_len_));
        InitTLSF(dyn_len_);

        std::memset(mp_, 0, len_ * sizeof(std::uint8_t));
        blk0_ = reinterpret_cast<Block*>(&mp_[0]);

        blk0_->set_size(initial_size_);
        Block* stopblock_ = blk0_->next_physical_block();
        stopblock_->set_size(0);
        stopblock_->unset_free_bit();
        stopblock_->set_tag();
        blk0_->set_free_bit();
        blk0_->set_end_tag();
        blk0_->set_tag();
        blk0_->unset_previous_free_bit();

        // initializing the control structure
        std::size_t fl, sl;
        mapping_insert(initial_size_, fl, sl);

        ctrl_.insert_block(*blk0_, fl, sl);
        ctrl_.first_physical_block_ = blk0_;
        ctrl_.stopblock_ = stopblock_;
        ctrl_.usable_size_ = initial_size_;
    }

    void TearDown() override {
        std::memset(mp_, 0, len_ * sizeof(std::uint8_t));
        std::free(dyn_mp_);
    }

    void InitTLSF(std::size_t len) {
        // the first block
        std::memset(dyn_mp_, 0, len);
        Block* blk = reinterpret_cast<Block*>(&dyn_mp_[0]);
        dyn_initial_size_ = len - 2 * USED_BLOCK_HEADER_SIZE;
        blk->set_size(dyn_initial_size_);
        Block* stopblock = blk->next_physical_block();
        stopblock->set_size(0);
        stopblock->unset_free_bit();
        stopblock->set_tag();
        blk->set_free_bit();
        blk->set_end_tag();
        blk->set_tag();
        blk->unset_previous_free_bit();

        mapping_insert(dyn_initial_size_, dyn_init_fl_, dyn_init_sl_);

        dyn_ctrl_.insert_block(*blk, dyn_init_fl_, dyn_init_sl_);
        dyn_ctrl_.first_physical_block_ = blk;
        dyn_ctrl_.stopblock_ = stopblock;
        dyn_ctrl_.usable_size_ = dyn_initial_size_;
    }

   public:
    static constexpr std::size_t no_blk_ = 3;
    static constexpr std::size_t len_ =
        no_blk_ * SMALLEST_BLOCK_SIZE + no_blk_ * USED_BLOCK_HEADER_SIZE + USED_BLOCK_HEADER_SIZE;
    const std::size_t initial_size_ = len_ - 2 * USED_BLOCK_HEADER_SIZE;
    alignas(ara::core::tlsf::internal::BLOCK_ALIGN) std::uint8_t mp_[len_];
    Block* blk0_ = nullptr;
    Control ctrl_{};

    const size_t dyn_len_ = 10 * getpagesize();
    std::uint8_t* dyn_mp_ = nullptr;
    std::size_t dyn_init_fl_, dyn_init_sl_, dyn_initial_size_;
    Control dyn_ctrl_{};
};

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that generic_ffs() returns the correct index
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call generic_ffs for multiple numbers                                                       | The correct indices are returned                                                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, ffs_sizet_correctIndex) {
    ara::core::Map<std::size_t, std::size_t> numbers_ffs_indices = {
        {0b0, 0},
        {0b1111111111111111111111111111111111111111111111111111111111111111, 0},
        {0b10010, 1},
        {0b10011, 0},
        {0b1100, 2},
        {0b1000000000001000, 3},
        {0b0111111111111111111111111111111111111111111111110111011101010100, 2}};
    for (const auto& p : numbers_ffs_indices) {
        EXPECT_EQ(generic_ffs(p.first), p.second);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that generic_fls() returns the correct index
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call generic_fls for multiple numbers                                                       | The correct indices are returned                                                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, fls_sizet_correctIndex) {
    ara::core::Map<std::size_t, std::size_t> numbers_ffs_indices = {
        {0b0, 0},
        {0b1111111111111111111111111111111111111111111111111111111111111111, 63},
        {0b1000000000001000, 15},
        {0b101011010, 8},
        {0b0111111111111111111111111111111111111111111111110111011101010100, 62},
        {0b111001100, 8},
        {0b1011011111111, 12}};
    for (const auto& p : numbers_ffs_indices) {
        EXPECT_EQ(generic_fls(p.first), p.second);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that round_up_size() returns the correct number
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call round_up_size for multiple numbers                                                     | The correct rounded numbers are returned                                        |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, RoundUpSize_sizet_correctSize) {
    ara::core::Map<std::size_t, std::size_t> numbers_rounded = {{0, 0},
                                                                {1, BLOCK_ALIGN},
                                                                {BLOCK_ALIGN - 1, BLOCK_ALIGN},
                                                                {BLOCK_ALIGN, BLOCK_ALIGN},
                                                                {BLOCK_ALIGN + 1, 2 * BLOCK_ALIGN}};
    for (const auto& p : numbers_rounded) {
        EXPECT_EQ(round_up_size(p.first), p.second);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that round_down_size() returns the correct number
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call round_down_size for multiple numbers                                                   | The correct rounded numbers are returned                                        |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, RoundDownSize_sizet_correctSize) {
    ara::core::Map<std::size_t, std::size_t> numbers_rounded = {
        {0, 0}, {1, 0}, {BLOCK_ALIGN - 1, 0}, {BLOCK_ALIGN, BLOCK_ALIGN}, {BLOCK_ALIGN + 1, BLOCK_ALIGN}};
    for (const auto& p : numbers_rounded) {
        EXPECT_EQ(round_down_size(p.first), p.second);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that block_at_offset() returns the correct block
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Define two blocks as pointers to an array                                                   |                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call block_at_offset on the first pointer with the correct offset                           | The second pointer is returned                                                  |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, BlockAtOffset_CharArray_CorrectAddress) {
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[0]);
    Block* second = reinterpret_cast<Block*>(&memory[999]);
    EXPECT_EQ(first->block_at_offset(999), second);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that block_at_offset() returns a wrong pointer if called with a wrong value
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Define two blocks as pointers to an array                                                   |                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call block_at_offset on the first pointer with a wrong offset                               | The second pointer is not returned                                              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, BlockAtOffset_CharArray_WrongAddress) {
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[0]);
    Block* second = reinterpret_cast<Block*>(&memory[999]);
    EXPECT_NE(first->block_at_offset(1000), second);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that getting and setting the integrity tag works
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Set the integrity tag for a new block                                                       | Setting the tag is successful                                                   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call get_tag() on the block                                                                 | The correct tag is returned                                                     |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, GetTag_Set_Works) {
    Block* blk = new Block;
    blk->set_tag();

    EXPECT_EQ(blk->get_tag(), TAG_HEXWORD);
    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that set_next_free_ptr() and get_next_free_ptr() set and retrieve the next free pointer correctly
///
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                  |    Expected Result                                                                         |
/// +==========+=====================================================================================================================+============================================================================================+
/// |    1     | Create a pointer 'first' to represent the block starting at the beginning of the 'memory' array.                    | The 'first' block is created and its size is successfully set to 32.                       |
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'next' based on the size of 'first'.                              | The 'next' block is successfully calculated based on the 'first' block's size.             |
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    3     | Check if the next free pointer for the 'first' block is equal to the 'next' block.                                  | The next free pointer for the 'first' block should be equal to the 'next' block.           |
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, GetSetNextFreePtr_IsSet_ReturnCorrectly) {
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_size(32);
    Block* next = first->next_physical_block();
    first->set_next_free_ptr(next);

    EXPECT_EQ(next, first->get_next_free_ptr());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that set_previous_free_ptr() and get_previous_free_ptr() set and retrieve the previous free pointer correctly
///
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                  |    Expected Result                                                                         |
/// +==========+=====================================================================================================================+============================================================================================+
/// |    1     | Create a pointer 'first' to represent the block starting at the beginning of the 'memory' array.                    | The 'first' block is created and its size is successfully set to 32.                       |
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'next' based on the size of 'first'.                              | The 'next' block is successfully calculated based on the 'first' block's size.             |
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    3     | Check if the previous free pointer for the 'next' block is equal to the 'first' block.                              | The previous free pointer for the 'next' block should be equal to the 'first' block.       |
/// +----------+---------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, GetSetPreviousFreePtr_IsSet_ReturnCorrectly) {
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_size(32);
    Block* next = first->next_physical_block();
    next->set_previous_free_ptr(first);

    EXPECT_EQ(first, next->get_previous_free_ptr());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that previous_physical_block() returns null pointer for the first block
///
/// +----------+---------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                  |    Expected Result                                                                                  |
/// +==========+=====================================================================================================================+=====================================================================================================+
/// |    1     | Create a pointer 'first' to represent the block starting 8 bytes into the 'memory' array.                           | The 'first' block pointer is successfully created pointing to the memory address offset by 8 bytes. |
/// +----------+---------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Check if the previous physical block for the 'first' block is a null pointer.                                       | The previous physical block for the 'first' block should be a null pointer.                         |
/// +----------+---------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}

TEST_F(MpFixture, PreviousPhysicalBlock_FirstBlock_ReturnsNullPtr) {
    char memory[1000];
    std::memset(&memory[0], 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[8]);

    EXPECT_EQ(nullptr, first->previous_physical_block());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that block_is_intact() detects writing over the end boundary
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a pointer 'first' to represent the block starting at the beginning of the 'memory' array.                              | The 'first' block is created and its size is successfully set to 32.                                |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'next' based on the size of 'first'.                                        | The 'next' block is successfully calculated based on the 'first' block's size.                      |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | Set the start tag for the 'next' block.                                                                                       | The end tag for the 'first' block is successfully set.                                              |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Check if the start tag for the 'next' block is intact.                                                                        | The start tag for the 'next' block should be intact .                                               |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    5     | Zero out more memory than the 'first' block holds.                                                                            | The beginning of the 'next' block is partially zeroed out.                                          |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    6     | Check if the start tag for the 'next' block is now corrupted.                                                                 | The start tag for the 'next' block should not be intact after zeroing out the memory.               |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, BlockIsIntact_OverwriteNextBlock_StartTagCorrupted) {
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_size(32);
    Block* second = first->next_physical_block();
    second->set_tag();

    EXPECT_TRUE(second->block_is_intact());

    std::memset(first->memory_ptr(), 0, 32);

    EXPECT_TRUE(second->block_is_intact());

    std::memset(first->memory_ptr(), 0, 33);

    EXPECT_FALSE(second->block_is_intact());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_size() does not return if control bits are set
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 24.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Set the is_free control bit                                                                                                   | Control bit is set                                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | Call get_size()                                                                                                               | The returned size is still 24                                                                       |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Set the is_previous_free control bit                                                                                          | Control bit is set.                                                                                 |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    5     | Call get_size().                                                                                                              | The returned size is still 24.                                                                      |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, GetSize_AllBitCombinations_SizeIsMultipleOfEight) {
    Block* blk = new Block;
    blk->set_size(24);
    EXPECT_EQ(blk->get_size(), 24);

    blk->set_unmasked_size(blk->get_unmasked_size() | FREE_BIT_MASK);
    EXPECT_EQ(blk->get_size(), 24);
    EXPECT_NE(blk->get_unmasked_size(), 24);

    blk->set_unmasked_size(blk->get_unmasked_size() | PREVIOUS_FREE_BIT_MASK);
    EXPECT_EQ(blk->get_size(), 24);
    EXPECT_NE(blk->get_unmasked_size(), 24 | FREE_BIT_MASK);

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that get_size() does not return if control bits are set
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 19 (both control bits are set).                                                                      | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call set_size() to set the size to 32                                                                                         | The size is set without changing the control bits                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, SetSize_AllBitCombinations_ControlBitsUnchanged) {
    Block* blk = new Block;
    blk->set_unmasked_size(16 | FREE_BIT_MASK | PREVIOUS_FREE_BIT_MASK);  // three least significant bits are set

    blk->set_size(32);

    EXPECT_EQ(blk->get_unmasked_size(),
              32 | FREE_BIT_MASK | PREVIOUS_FREE_BIT_MASK);  // three least significant bits are still set

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that is_free() returns correctly whether the ``is_free`` bit is set
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call is_free()                                                                                                                | False is returned                                                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | Set the is_free control bit                                                                                                   | Control bit is set                                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call is_free()                                                                                                                | True is returned                                                                                    |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, IsFree_BothCases_ReadsCorrectBit) {
    Block* blk = new Block;
    blk->set_unmasked_size(32);

    EXPECT_FALSE(blk->is_free());

    blk->set_unmasked_size(blk->get_unmasked_size() | FREE_BIT_MASK);

    EXPECT_TRUE(blk->is_free());

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that is_previous_free() returns correctly whether the ``is_free`` bit is set
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call is_previous_free()                                                                                                       | False is returned                                                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | Set the is_previous_free control bit                                                                                          | Control bit is set                                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call is_previous_free()                                                                                                       | True is returned                                                                                    |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, IsPreviousFree_BothCases_ReadsCorrectBit) {
    Block* blk = new Block;
    blk->set_unmasked_size(32);

    EXPECT_FALSE(blk->is_previous_free());

    blk->set_unmasked_size(blk->get_unmasked_size() | PREVIOUS_FREE_BIT_MASK);

    EXPECT_TRUE(blk->is_previous_free());

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that is_previous_free() returns correctly whether the ``is_free`` bit is set
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call next_physical_block()                                                                                                    | Returns correct address for next physical block                                                     |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, NextPhysicalBlock_NotLast_AccountsForHeaderSize) {
    Block* blk = new Block;
    blk->set_unmasked_size(32);

    EXPECT_EQ(blk->next_physical_block(), blk->block_at_offset(USED_BLOCK_HEADER_SIZE + blk->get_size()));

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``is_next_free()`` function detects the correct free block status for the next block
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                         |
/// +==========+===============================================================================================================================+============================================================================================+
/// |    1     | Create a pointer 'first' to a block at the beginning of the memory array.                                                     | The 'first' block is created and its unmasked size is set to 32.                           |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'second' based on the size of 'first'.                                      | The 'second' block is successfully calculated and its unmasked size is set to 32.          |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    3     | Call is_next_free on the first block                                                                                          | The method should return false                                                             |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    4     | Set the is_free bit of the second block                                                                                       | The unmasked size of 'second' block is successfully set with the `FREE_BIT_MASK`.          |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    5     | Call is_next_free on the first block                                                                                          | The method should now return true                                                          |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, IsNextFree_NotLast_CorrectBlock) {
    char memory[1000];
    std::memset(&memory, 0, 1000);

    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_unmasked_size(32);
    Block* second = first->next_physical_block();
    second->set_unmasked_size(32);

    EXPECT_FALSE(first->is_next_free());

    second->set_unmasked_size(32 | FREE_BIT_MASK);

    EXPECT_TRUE(first->is_next_free());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``set_free_bit()`` function sets the correct bit
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call is_free()                                                                                                                | False is returned                                                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | call set_free_bit()                                                                                                           | Control bit is set                                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call is_free()                                                                                                                | True is returned                                                                                    |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, SetFreeBit_Block_SetsCorrectBit) {
    Block* blk = new Block;
    blk->set_unmasked_size(32);
    EXPECT_FALSE(blk->is_free());

    blk->set_free_bit();

    EXPECT_TRUE(blk->is_free());

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``unset_free_bit()`` function clears the correct bit
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32 and the is_free bit set.                                                                          | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call is_free()                                                                                                                | True is returned                                                                                    |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | call unset_free_bit()                                                                                                         | Control bit is unset                                                                                |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call is_free()                                                                                                                | False is returned                                                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, UnsetFreeBit_Block_SetsCorrectBit) {
    Block* blk = new Block;
    blk->set_unmasked_size(32 | FREE_BIT_MASK);
    EXPECT_TRUE(blk->is_free());

    blk->unset_free_bit();

    EXPECT_FALSE(blk->is_free());

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``set_previous_free_bit()`` function sets the correct bit
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call is_previous_free()                                                                                                       | False is returned                                                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | call set_previous_free_bit()                                                                                                  | Control bit is set                                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call is_previous_free()                                                                                                       | True is returned                                                                                    |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, SetPreviousFreeBit_Block_SetsCorrectBit) {
    Block* blk = new Block;
    blk->set_unmasked_size(32);
    EXPECT_FALSE(blk->is_previous_free());

    blk->set_previous_free_bit();

    EXPECT_TRUE(blk->is_previous_free());

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``unset_previous_free_bit()`` function clears the correct bit
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32 and the is_previous_free bit set.                                                                 | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Call is_previous_free()                                                                                                       | True is returned                                                                                    |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | call unset_previous_free_bit()                                                                                                | Control bit is unset                                                                                |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call is_previous_free()                                                                                                       | False is returned                                                                                   |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, UnsetPreviousFreeBit_Block_SetsCorrectBit) {
    Block* blk = new Block;
    blk->set_unmasked_size(32 | PREVIOUS_FREE_BIT_MASK);
    EXPECT_TRUE(blk->is_previous_free());

    blk->unset_previous_free_bit();

    EXPECT_FALSE(blk->is_previous_free());

    delete blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``set_end_tag()`` writes the pointer to the start of the block at the end of the memory area
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                                  |
/// +==========+===============================================================================================================================+=====================================================================================================+
/// |    1     | Create a block with size 32.                                                                                                  | The block is created successfully.                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'next' based on the size of 'first'.                                        | The 'next' block is successfully calculated                                                         |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    3     | Call set_end_tag()                                                                                                            | The end tag is set                                                                                  |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
/// |    4     | Call previous_physical_block on 'next'                                                                                        | 'next' uses the end tag to find the header of 'first'                                               |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, SetEndTag_Block_SetsValue) {
    char memory[1000];
    std::memset(&memory, 0, 1000);

    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_unmasked_size(32);
    auto next = first->next_physical_block();

    first->set_end_tag();

    EXPECT_EQ(first, next->previous_physical_block());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``mark_as_used()`` correctly unsets the free bit in the current and the next block
///
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                                                   |    Expected Result                                                                         |
/// +==========+======================================================================================================================================================+============================================================================================+
/// |    1     | Create a pointer 'first' to represent a block and set the is_free_bit.                                                                               | The 'first' block is created                                                               |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'second'. Set the is_previous_free bit.                                                            | The 'second' block is successfully calculated.                                             |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    3     | Check the 'first' block's `is_free` and the 'second' block's `is_previous_free` method.                                                              | Both methods should return true.                                                           |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    4     | Call mark_as_used method on the 'first' block.                                                                                                       | The 'first' block is marked as used.                                                       |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    5     | Check the 'first' block's `is_free` and the 'second' block's `is_previous_free` method.                                                              | Both methods should now return false.                                                      |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MarkAsUsed_Block_UnsetFreeBitInThisAndNextBlock) {
    char memory[1000];
    std::memset(&memory, 0, 1000);

    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_unmasked_size(32 | FREE_BIT_MASK);
    Block* second = first->next_physical_block();
    second->set_unmasked_size(32 | PREVIOUS_FREE_BIT_MASK);
    EXPECT_TRUE(first->is_free());
    EXPECT_TRUE(second->is_previous_free());

    first->mark_as_used();

    EXPECT_FALSE(first->is_free());
    EXPECT_FALSE(second->is_previous_free());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``mark_as_free()`` correctly sets the free bit in the current and the next block
///
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                                                   |    Expected Result                                                                         |
/// +==========+======================================================================================================================================================+============================================================================================+
/// |    1     | Create a pointer 'first' to represent a block and unset the is_free_bit.                                                                             | The 'first' block is created                                                               |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'second'. Unset the is_previous_free bit.                                                          | The 'second' block is successfully calculated.                                             |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    3     | Check the 'first' block's `is_free` and the 'second' block's `is_previous_free` method.                                                              | Both methods should return false.                                                          |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    4     | Call mark_as_used method on the 'first' block.                                                                                                       | The 'first' block is marked as used.                                                       |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    5     | Check the 'first' block's `is_free` and the 'second' block's `is_previous_free` method.                                                              | Both methods should now return true.                                                       |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MarkAsFree_Block_SetFreeBitInThisAndNextBlock) {
    char memory[1000];
    std::memset(&memory, 0, 1000);

    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_unmasked_size(32);
    Block* second = first->next_physical_block();
    second->set_unmasked_size(32);
    EXPECT_FALSE(first->is_free());
    EXPECT_FALSE(second->is_previous_free());

    first->mark_as_free();

    EXPECT_TRUE(first->is_free());
    EXPECT_TRUE(second->is_previous_free());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``merge()`` function correctly merges free blocks
///
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                                                   |    Expected Result                                                                                                          |
/// +==========+======================================================================================================================================================+=============================================================================================================================+
/// |    1     | Create a pointer 'first' to represent a block                                                                                                        | The 'first' block is created and its size is set to 32.                                                                     |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'second'. Set the end tag for 'first' and the size of 'second' to 32.                              | The 'second' block is successfully calculated and its size is set to 32.                                                    |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |    3     | Calculate the pointer for the next physical block 'third' after 'second'.                                                                            | The 'third' block is successfully calculated.                                                                               |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |    4     | Call merge on the 'first' block.                                                                                                                     | The 'first' block is merged with the next block.                                                                            |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |    5     | Check the size of the merged 'first' block.                                                                                                          | 'first' should have the correct size. 'third's previous block should be 'first', and 'first's next block should be 'third'. |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, Merge_Block_MergesBlocksAndReturnsPtrToFirst) {
    char memory[1000];
    std::memset(&memory, 0, 1000);

    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_unmasked_size(32);
    Block* second = first->next_physical_block();
    first->set_end_tag();
    second->set_unmasked_size(32);
    Block* third = second->next_physical_block();

    first->merge();

    EXPECT_EQ(first->get_size(), 64 + USED_BLOCK_HEADER_SIZE);
    EXPECT_EQ(first, third->previous_physical_block());
    EXPECT_EQ(third, first->next_physical_block());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``split()`` function correctly splits a block according to the requested size
///
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                                                   |    Expected Result                                                                                                          |
/// +==========+======================================================================================================================================================+=============================================================================================================================+
/// |    1     | Create a pointer 'first' to represent a block                                                                                                        | The 'first' block is created and its size is set to 160.                                                                    |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |    2     | Calculate the pointer for the next physical block 'second'.                                                                                          | The 'second' block is successfully calculated                                                                               |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
/// |    3     | Call split on the 'first' block and store the result in the 'next' pointer.                                                                          | The 'next' block is between 'first' and 'second' and has the correct size.                                                  |
/// +----------+------------------------------------------------------------------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, Split_FreeBlock_NewBlockHasCorrectSizeAndPointers) {
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* first = reinterpret_cast<Block*>(&memory[0]);
    first->set_unmasked_size(160);
    auto second = first->next_physical_block();
    auto next = first->split(80);
    ASSERT_EQ(first->get_size(), 80);
    ASSERT_EQ(next->get_size(), 80 - USED_BLOCK_HEADER_SIZE);
    ASSERT_EQ(next, second->previous_physical_block());
    ASSERT_TRUE(next->is_free());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``mapping_insert()`` function returns the correct indices
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call mapping_insert() for multiple sizes                                                    | The correct indices are returned                                                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MappingInsert_DifferentSizes_ReturnscorrectIndices) {
    ara::core::Map<std::size_t, std::pair<std::size_t, std::size_t>> values = {
        {SMALL_BLOCK_SIZE / 2, {0, SMALL_BLOCK_SIZE / (2 * BLOCK_ALIGN)}},
        {SMALL_BLOCK_SIZE - 1, {0, MAX_SLI - 1}},
        {SMALL_BLOCK_SIZE, {1, 0}},
        {SMALL_BLOCK_SIZE + 1, {1, 0}},
        {SMALL_BLOCK_SIZE + BLOCK_ALIGN, {1, 1}},
        {(1UL << (FLI_OFFSET + 1)), {2, 0}},
        {(1UL << (FLI_OFFSET + 1)) + BLOCK_ALIGN, {2, 0}},
        {(1UL << (FLI_OFFSET + 1)) + 3 * BLOCK_ALIGN, {2, 1}},
        {(1UL << MAX_FLI) - (1UL << (MAX_FLI - 1)) / MAX_SLI,
         {REAL_FLI - 1, MAX_SLI - 1}},  // Largest possible allocatable block size
        {(1UL << MAX_FLI) - (1UL << (MAX_FLI - 1)) / MAX_SLI + BLOCK_ALIGN,
         {REAL_FLI - 1, MAX_SLI - 1}},  // Larger than largest allocatable block
        {SMALLEST_BLOCK_SIZE, {0, 2}},
        {SMALLEST_BLOCK_SIZE + BLOCK_ALIGN, {0, 3}},
        {2 * SMALLEST_BLOCK_SIZE, {0, 4}},
    };
    std::size_t fl, sl;
    for (const auto& p : values) {
        mapping_insert(p.first, fl, sl);
        EXPECT_EQ(fl, p.second.first);
        EXPECT_EQ(sl, p.second.second);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the ``mapping_search()`` function returns the correct indices
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Call mapping_search() for multiple sizes                                                    | The correct indices are returned                                                |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MappingSearch_DifferentSizes_ReturnscorrectIndices) {
    ara::core::Map<std::size_t, std::pair<std::size_t, std::size_t>> values = {
        {SMALL_BLOCK_SIZE / 2, {0, SMALL_BLOCK_SIZE / (2 * BLOCK_ALIGN)}},
        {SMALL_BLOCK_SIZE - 1, {0, MAX_SLI - 1}},
        {SMALL_BLOCK_SIZE, {1, 0}},
        {SMALL_BLOCK_SIZE + 1, {1, 1}},
        {SMALL_BLOCK_SIZE + BLOCK_ALIGN, {1, 1}},
        {(1UL << (FLI_OFFSET + 1)), {2, 0}},
        {(1UL << (FLI_OFFSET + 1)) - BLOCK_ALIGN, {1, MAX_SLI - 1}},
        {(1UL << (FLI_OFFSET + 1)) + BLOCK_ALIGN, {2, 1}},
        {(1UL << (FLI_OFFSET + 1)) + 3 * BLOCK_ALIGN, {2, 2}},
        {(1UL << MAX_FLI) - (1UL << (MAX_FLI - 1)) / MAX_SLI,
         {REAL_FLI - 1, MAX_SLI - 1}},  // Largest possible allocatable block size
        {(1UL << MAX_FLI) - (1UL << (MAX_FLI - 1)) / MAX_SLI + BLOCK_ALIGN,
         {REAL_FLI, 0}},  // Larger than largest allocatable block
        {SMALLEST_BLOCK_SIZE, {0, (SMALLEST_BLOCK_SIZE / BLOCK_ALIGN)}},
    };
    std::size_t fl, sl;
    for (const auto& p : values) {
        mapping_search(p.first, fl, sl);
        EXPECT_EQ(fl, p.second.first);
        EXPECT_EQ(sl, p.second.second);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``find_suitable_block()`` returns the correct indices for a small block
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a small block and add it to the Control structure                                    | All relevant bookkeeping fields of the Control structure are updated            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call find_suitable_block using the indices of the previously returned block                 | The returned pointer and indices are identical to those of the inserted block   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FindSuitableBlock_SmallBlockIsPresent_ReturnsCorrectBlock) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    std::size_t fl, sl;
    mapping_insert(32, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    auto old_fl = fl;
    auto old_sl = sl;

    auto free_block = c.find_suitable_block(fl, sl);

    EXPECT_EQ(free_block, blk);
    EXPECT_EQ(old_fl, fl);
    EXPECT_EQ(old_sl, sl);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``find_suitable_block()`` returns the correct indices for a large block
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | All relevant bookkeeping fields of the Control structure are updated            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call find_suitable_block using the indices of the previously returned block                 | The returned pointer and indices are identical to those of the inserted block   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FindSuitableBlock_LargeBlockIsPresent_ReturnsCorrectBlock) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(2 * SMALL_BLOCK_SIZE);
    std::size_t fl, sl;
    mapping_insert(2 * SMALL_BLOCK_SIZE, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    auto old_fl = fl;
    auto old_sl = sl;

    auto free_block = c.find_suitable_block(fl, sl);

    EXPECT_EQ(free_block, blk);
    EXPECT_EQ(old_fl, fl);
    EXPECT_EQ(old_sl, sl);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that find_suitable_block() returns the correct indices if only larger blocks are present
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | All relevant bookkeeping fields of the Control structure are updated            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call find_suitable_block using the indices for a small block                                | The returned pointer and indices are identical to those of the inserted block   |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FindSuitableBlock_OnlyLargerBlockIsPresent_ReturnsCorrectBlock) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(2 * SMALL_BLOCK_SIZE);
    std::size_t fl, sl;
    mapping_insert(2 * SMALL_BLOCK_SIZE, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    mapping_insert(SMALL_BLOCK_SIZE, fl, sl);
    auto old_fl = fl;
    auto old_sl = sl;

    auto free_block = c.find_suitable_block(fl, sl);

    EXPECT_EQ(free_block, blk);
    EXPECT_TRUE(fl > old_fl || sl > old_sl);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that find_suitable_block() returns ``nullptr`` if no large enough block is present
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a small block and add it to the Control structure                                    | All relevant bookkeeping fields of the Control structure are updated            |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call find_suitable_block using the indices for a larger block                               | A nullptr is returned since no suitable block can be found                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FindSuitableBlock_OnlySmallerBlockIsPresent_ReturnsNullptr) {
    signal(SIGABRT, &abort_handler);
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(SMALL_BLOCK_SIZE);
    std::size_t fl, sl;
    mapping_insert(SMALL_BLOCK_SIZE, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    mapping_insert(2 * SMALL_BLOCK_SIZE, fl, sl);
    EXPECT_EQ(c.find_suitable_block(fl, sl), nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that find_suitable_block() returns ``nullptr`` if no block is present
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                              |
/// +==========+=============================================================================================+=================================================================================+
/// |    1     | Create a Control structure without any blocks                                               | All relevant bookkeeping fields of the Control structure are empty              |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
/// |    2     | Call find_suitable_block using the indices for a small block                                | A nullptr is returned since no suitable block can be found                      |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FindSuitableBlock_NoBlockPresent_ReturnsNullptr) {
    signal(SIGABRT, &abort_handler);
    Control c{};
    std::size_t fl, sl;
    mapping_insert(SMALL_BLOCK_SIZE, fl, sl);

    EXPECT_EQ(c.find_suitable_block(fl, sl), nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that remove_head() correctly removes the only block from a Control structure
///
/// +----------+---------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                 |
/// +==========+=============================================================================================+====================================================================================+
/// |    1     | Create a small block and add it to the Control structure                                    | All relevant bookkeeping fields of the Control structure are updated               |
/// +----------+---------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------+
/// |    2     | Call remove_head using the indices for the block                                            | The block is removed and all bookkeeping fields of the Control structure are empty |
/// +----------+---------------------------------------------------------------------------------------------+------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, RemoveHead_OnlyBlock_FlAndSlAreZero) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    blk->set_next_free_ptr(nullptr);
    std::size_t fl, sl;
    mapping_insert(32, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    c.remove_head(fl, sl);

    EXPECT_EQ(c.second_level_bitmap_[fl], 0);
    EXPECT_EQ(c.first_level_bitmap_, 0);
    EXPECT_EQ(c.free_blocks_[fl][sl], nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that remove_head() correctly removes the first block when multiple blocks of same size are present
///
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                            |
/// +==========+=============================================================================================+===============================================================================================================+
/// |    1     | Create two small blocks of the same size and add them to the Control structure              | All relevant bookkeeping fields of the Control structure are updated                                          |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
/// |    2     | Call remove_head using the indices for the first block                                      | The first block is removed and the bookkeeping fields of the Control structure only refer to the second block |
/// +----------+---------------------------------------------------------------------------------------------+---------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, RemoveHead_MultipleBlocksSameSize_FlAndSlNotZero) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    auto snd = blk->next_physical_block();
    snd->set_size(32);
    snd->set_next_free_ptr(nullptr);
    blk->set_next_free_ptr(snd);
    std::size_t fl, sl;
    mapping_insert(32, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    c.remove_head(fl, sl);

    EXPECT_EQ(c.second_level_bitmap_[fl], 1UL << sl);
    EXPECT_EQ(c.first_level_bitmap_, 1UL << fl);
    EXPECT_EQ(c.free_blocks_[fl][sl], snd);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that remove_head() correctly removes the first block when multiple blocks of different sizes are present
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create two small blocks of different sizes and add them to the Control structure            | All relevant bookkeeping fields of the Control structure are updated                                            |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call remove_head using the indices for the smaller block                                    | The smaller block is removed and the bookkeeping fields of the Control structure only refer to the larger block |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, RemoveHead_MultipleBlocksSameFLDifferentSL_FlAndSlNotZero) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(SMALLEST_BLOCK_SIZE);
    auto snd = blk->next_physical_block();
    snd->set_size(2 * SMALLEST_BLOCK_SIZE);
    std::size_t fl, sl;
    mapping_insert(SMALLEST_BLOCK_SIZE, fl, sl);
    auto old_fl = fl;
    auto old_sl = sl;
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;
    mapping_insert(2 * SMALLEST_BLOCK_SIZE, fl, sl);
    ASSERT_EQ(c.free_blocks_[fl][sl], nullptr);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = snd;

    c.remove_head(old_fl, old_sl);

    EXPECT_EQ(c.second_level_bitmap_[fl], 1UL << sl);
    EXPECT_EQ(c.first_level_bitmap_, 1UL << fl);
    EXPECT_EQ(c.free_blocks_[fl][sl], snd);
    EXPECT_EQ(c.free_blocks_[old_fl][old_sl], nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that remove_head() correctly removes the first block when multiple blocks of vastly different sizes are present
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a small and a large block and add them to the Control structure                      | All relevant bookkeeping fields of the Control structure are updated                                            |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call remove_head using the indices for the smaller block                                    | The smaller block is removed and the bookkeeping fields of the Control structure only refer to the larger block |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, RemoveHead_MultipleBlocksDifferentSizes_CorrectBitmaps) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    auto snd = blk->next_physical_block();
    snd->set_size(1024);
    snd->set_next_free_ptr(nullptr);
    blk->set_next_free_ptr(nullptr);
    std::size_t fl, sl;

    mapping_insert(32, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = blk;

    auto old_fl = fl;
    auto old_sl = sl;

    mapping_insert(1024, fl, sl);
    c.first_level_bitmap_ |= (1UL << fl);
    c.second_level_bitmap_[fl] |= (1UL << sl);
    c.free_blocks_[fl][sl] = snd;

    EXPECT_NE(c.first_level_bitmap_, 1UL << fl);

    c.remove_head(old_fl, old_sl);

    EXPECT_EQ(c.second_level_bitmap_[old_fl], 0);
    EXPECT_EQ(c.second_level_bitmap_[fl], 1UL << sl);
    EXPECT_EQ(c.first_level_bitmap_, 1UL << fl);
    EXPECT_EQ(c.free_blocks_[old_fl][old_sl], nullptr);
    EXPECT_EQ(c.free_blocks_[fl][sl], snd);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that insert_block() correctly inserts a block into an empty Control structure
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a small block                                                                        | The block is created with size 32                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call insert_block to add the block to the Control structure                                 | The bookkeeping fields of the Control structure are updated to keep track of the new block                      |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InsertBlock_NoBlocks_CorrectIndex) {
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    std::size_t fl, sl;
    mapping_insert(32, fl, sl);

    c.insert_block(*blk, fl, sl);

    EXPECT_EQ(c.first_level_bitmap_, (1UL << fl));
    EXPECT_EQ(c.second_level_bitmap_[fl], 1UL << sl);
    EXPECT_EQ(c.free_blocks_[fl][sl], blk);
    EXPECT_EQ(blk->previous_free_block_, nullptr);
    EXPECT_EQ(blk->next_free_block_, nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that insert_block() correctly inserts a block into a Control structure keeping track of one block of the same size
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a small block and add it to the Control structure                                    | The block is created with size 32 and the bookkeeping fields account for the block                              |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Create a new small block                                                                    | The block is created with size 32                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call insert_block to add the new block to the Control structure                             | The bookkeeping fields of the Control structure are updated to keep track of the new block                      |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InsertBlock_OneBlockSameSize_CorrectIndex) {
    std::size_t fl, sl;
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    mapping_insert(32, fl, sl);
    c.insert_block(*blk, fl, sl);
    auto snd = blk->next_physical_block();
    snd->set_size(32);

    c.insert_block(*snd, fl, sl);

    EXPECT_EQ(c.first_level_bitmap_, (1UL << fl));
    EXPECT_EQ(c.second_level_bitmap_[fl], 1UL << sl);
    EXPECT_EQ(c.free_blocks_[fl][sl], snd);
    EXPECT_EQ(blk->previous_free_block_, snd);
    EXPECT_EQ(blk->next_free_block_, nullptr);
    EXPECT_EQ(snd->next_free_block_, blk);
    EXPECT_EQ(snd->previous_free_block_, nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that insert_block() correctly inserts a block into a Control structure keeping track of one block of a different size
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a small block and add it to the Control structure                                    | The block is created with size 32 and the bookkeeping fields account for the block                              |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Create a new, larger block                                                                  | The block is created with size 512                                                                              |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call insert_block to add the new block to the Control structure                             | The bookkeeping fields of the Control structure are updated to keep track of the new block                      |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InsertBlock_OneBlockDifferentSize_CorrectIndex) {
    std::size_t fl, sl;
    Control c{};
    char memory[1000];
    std::memset(&memory, 0, 1000);
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(32);
    mapping_insert(32, fl, sl);
    c.insert_block(*blk, fl, sl);
    auto snd = blk->next_physical_block();
    snd->set_size(SMALL_BLOCK_SIZE);
    auto old_fl = fl;
    auto old_sl = sl;
    mapping_insert(SMALL_BLOCK_SIZE, fl, sl);

    c.insert_block(*snd, fl, sl);

    EXPECT_EQ(c.first_level_bitmap_, (1UL << fl) | (1UL << old_fl));
    EXPECT_EQ(c.second_level_bitmap_[fl], 1UL << sl);
    EXPECT_EQ(c.second_level_bitmap_[old_fl], 1UL << old_sl);
    EXPECT_EQ(c.free_blocks_[fl][sl], snd);
    EXPECT_EQ(c.free_blocks_[old_fl][old_sl], blk);
    EXPECT_EQ(blk->previous_free_block_, nullptr);
    EXPECT_EQ(blk->next_free_block_, nullptr);
    EXPECT_EQ(snd->next_free_block_, nullptr);
    EXPECT_EQ(snd->previous_free_block_, nullptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that no new block is created if not enough memory is left after malloc() is called
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | The block is created, the bookkeeping fields account for the block, a stop block signifies the end of  memory   |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate all but 32 bytes of the memory                                      | The memory block is allocated. Since there is not enough memory left to create a new block, the block is        |
/// |          |                                                                                             | larger than requested and no new block was split off                                                            |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_LargeBlock_DoesntSplit) {
    constexpr std::size_t bytes = 1024;
    char memory[bytes];
    std::memset(&memory, 0, bytes);
    auto memsize = bytes - 2 * USED_BLOCK_HEADER_SIZE;
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(memsize);
    blk->set_free_bit();
    blk->set_tag();
    Block* stopblock = blk->next_physical_block();
    stopblock->set_size(0);
    stopblock->unset_free_bit();
    stopblock->set_tag();

    std::size_t fl, sl;
    mapping_insert(memsize, fl, sl);
    Control c;
    c.usable_size_ = memsize;
    c.insert_block(*blk, fl, sl);

    (void)malloc(memsize - 32, c);

    EXPECT_EQ(c.first_level_bitmap_, 0);
    EXPECT_EQ(c.second_level_bitmap_[fl], 0);
    EXPECT_EQ(blk->get_size(), memsize);
    EXPECT_FALSE(blk->is_free());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that malloc() rounds up small request sizes to ``SMALLEST_BLOCK_SIZE``
///
/// *Test Strategy:* This is a Requirements and Equivalence class test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | The block is created, the bookkeeping fields account for the block, a stop block signifies the end of memory    |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate 4 bytes of the memory                                               | The request size is rounded up to SMALLEST_BLOCK_SIZE and a correspondingly sized block is returned. A new      |
/// |          |                                                                                             | block is created and inserted correctly into the Control structure.                                             |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_TooSmallBlock_RoundsUpSize) {
    constexpr std::size_t bytes = 1000;
    char memory[bytes];
    std::memset(&memory, 0, bytes);
    auto memsize = bytes - 2 * USED_BLOCK_HEADER_SIZE;
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(memsize);
    blk->set_tag();
    Block* stopblock = blk->next_physical_block();
    stopblock->set_size(0);
    stopblock->unset_free_bit();
    stopblock->set_tag();
    blk->set_free_bit();
    std::size_t fl, sl;
    mapping_insert(memsize, fl, sl);
    Control c;
    c.usable_size_ = memsize;
    c.insert_block(*blk, fl, sl);

    (void)malloc(4, c);

    EXPECT_EQ(blk->get_size(), SMALLEST_BLOCK_SIZE);
    EXPECT_FALSE(blk->is_free());
    EXPECT_FALSE(blk->is_last());

    mapping_insert(memsize - USED_BLOCK_HEADER_SIZE - SMALLEST_BLOCK_SIZE, fl, sl);
    EXPECT_EQ(c.first_level_bitmap_, (1 << fl));
    EXPECT_EQ(c.second_level_bitmap_[fl], (1 << sl));
    auto next_block = blk->next_physical_block();
    EXPECT_EQ(next_block->get_size(), memsize - USED_BLOCK_HEADER_SIZE - SMALLEST_BLOCK_SIZE);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that malloc() correctly allocates memory for a larger block
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | The block is created, the bookkeeping fields account for the block, a stop block signifies the end of memory    |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate 512 bytes of the memory                                             |  A block of size 512 is marked as occupied. A new block is created and inserted correctly into the Control.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_AllEmpty_ReturnBlock) {
    constexpr std::size_t bytes = 1000;
    char memory[bytes];
    std::memset(&memory, 0, bytes);
    auto memsize = bytes - 2 * USED_BLOCK_HEADER_SIZE;
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(memsize);
    blk->set_free_bit();
    blk->set_tag();
    Block* stopblock = blk->next_physical_block();
    stopblock->set_size(0);
    stopblock->unset_free_bit();
    stopblock->set_tag();
    std::size_t fl, sl;
    mapping_insert(memsize, fl, sl);
    Control c;
    c.usable_size_ = memsize;
    c.insert_block(*blk, fl, sl);
    auto old_fl = fl;

    (void)malloc(512, c);

    auto new_block_size = memsize - 512 - USED_BLOCK_HEADER_SIZE;
    mapping_insert(new_block_size, fl, sl);
    auto new_block = c.find_suitable_block(fl, sl);
    EXPECT_NE(new_block, nullptr);
    EXPECT_EQ(new_block->get_size(), new_block_size);
    EXPECT_TRUE(new_block->is_free());
    EXPECT_FALSE(new_block->is_previous_free());
    EXPECT_EQ(blk->next_physical_block(), new_block);
    EXPECT_EQ(blk->get_size(), 512);
    EXPECT_FALSE(blk->is_free());
    EXPECT_FALSE(blk->is_last());

    EXPECT_EQ(0UL, c.second_level_bitmap_[old_fl]);
    EXPECT_EQ((1UL << fl), c.first_level_bitmap_);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that malloc() correctly updated the Control structure upon multiple allocations
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | The block is created, the bookkeeping fields account for the block, a stop block signifies the end of memory    |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate 512 bytes of the memory                                             |  A block of size 512 is marked as occupied. A new block is created and inserted correctly into the Control.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call malloc to allocate 64 bytes of the memory                                              |  A block of size 64 is marked as occupied. A new block is created and inserted correctly into the Control.      |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+

///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_TwoBlocks_ReturnBlock) {
    constexpr std::size_t bytes = 1000;
    char memory[bytes];
    std::memset(&memory, 0, bytes);
    auto memsize = 1000 - 2 * USED_BLOCK_HEADER_SIZE;
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(memsize);
    blk->set_free_bit();
    blk->set_tag();
    Block* stopblock = blk->next_physical_block();
    stopblock->set_size(0);
    stopblock->unset_free_bit();
    stopblock->set_tag();
    std::size_t fl, sl;
    mapping_insert(memsize, fl, sl);
    Control c;
    c.usable_size_ = memsize;
    c.insert_block(*blk, fl, sl);

    (void)malloc(512, c);
    (void)malloc(64, c);
    std::size_t newest_fl, newest_sl, rest_fl, rest_sl;
    mapping_insert(512, fl, sl);
    mapping_insert(64, newest_fl, newest_sl);

    auto rest_size = memsize - 512 - 64 - 2 * USED_BLOCK_HEADER_SIZE;
    mapping_insert(rest_size, rest_fl, rest_sl);
    auto rest_block = c.find_suitable_block(rest_fl, rest_sl);
    EXPECT_NE(rest_block, nullptr);
    EXPECT_EQ(rest_block->get_size(), rest_size);
    EXPECT_TRUE(rest_block->is_free());
    EXPECT_FALSE(rest_block->is_previous_free());
    EXPECT_EQ(blk->next_physical_block()->next_physical_block(), rest_block);
    std::size_t tmp_fl = 0;
    std::size_t tmp_sl = 0;
    EXPECT_EQ(c.find_suitable_block(tmp_fl, tmp_sl), rest_block);
    EXPECT_EQ(tmp_fl, rest_fl);
    EXPECT_EQ(tmp_sl, rest_sl);

    auto snd_block = blk->next_physical_block();
    EXPECT_FALSE(snd_block->is_previous_free());
    EXPECT_FALSE(snd_block->is_free());
    EXPECT_FALSE(snd_block->is_last());
    EXPECT_EQ(snd_block->get_size(), 64);

    EXPECT_FALSE(blk->is_previous_free());
    EXPECT_FALSE(blk->is_free());
    EXPECT_FALSE(blk->is_last());
    EXPECT_EQ(blk->get_size(), 512);

    EXPECT_EQ((1 << rest_sl), c.second_level_bitmap_[rest_fl]);
    EXPECT_EQ((1UL << rest_fl), c.first_level_bitmap_);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that malloc aborts() when a memory request cannot be fulfilled
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222023`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a large block and add it to the Control structure                                    | The block is created, the bookkeeping fields account for the block, a stop block signifies the end of memory    |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate more memory than the previously inserted block owns                 |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call malloc with  SIZE_MAX                                                                  |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_TooLargeBlock_Aborts) {
    constexpr std::size_t bytes = 1000;
    char memory[bytes];
    std::memset(&memory, 0, bytes);
    auto memsize = bytes - 2 * USED_BLOCK_HEADER_SIZE;
    Block* blk = reinterpret_cast<Block*>(&memory[0]);
    blk->set_size(memsize);
    blk->set_free_bit();
    blk->set_tag();
    Block* stopblock = blk->next_physical_block();
    stopblock->set_size(0);
    stopblock->unset_free_bit();
    stopblock->set_tag();
    std::size_t fl, sl;
    mapping_insert(memsize, fl, sl);
    Control c{};
    c.insert_block(*blk, fl, sl);

    EXPECT_DEATH(malloc(1000, c), "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - The request exceeds memory managed by the control structure");

    EXPECT_DEATH(malloc(SIZE_MAX, c), "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - Requested size is too large");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``initialize_memory()`` properly sets up the stop block at the end
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222023`.
///
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                                                            |    Expected Result                                                                         |
/// +==========+===============================================================================================================================+============================================================================================+
/// |    1     | Initialize a TLSF control structure using initialize_memory()                                                                 | The Control struct is correctly initialized                                                |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    2     | Call is_free on the stop block                                                                                                | false is returned                                                                          |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
/// |    3     | Call size on the stop block                                                                                                   | 0 is returned                                                                              |
/// +----------+-------------------------------------------------------------------------------------------------------------------------------+--------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InitializeMemory_LastBlock_IsCorrectlyInitialized) {
    constexpr std::size_t sz = 1600;
    char memory[sz];
    std::memset(&memory, 1, sz);
    Control c{};
    c.initialize_memory(memory, sz);

    auto stop_block = reinterpret_cast<Block*>(&memory[sz - USED_BLOCK_HEADER_SIZE]);

    EXPECT_FALSE(stop_block->is_free());
    EXPECT_EQ(stop_block->get_size(), 0);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that initialize_memory() aborts when ``nullptr`` is passed to function
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222023`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a Control structure                                                                  | The Control is properly initialized                                                                             |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Pass nullptr to initialize_memory                                                           |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InitializeMemory_PassNullptr_Aborts) {
    Control c{};
    EXPECT_DEATH(c.initialize_memory(nullptr, 0),
        "\\[core-types\\]\\[internal::TLSF::Control\\]\\[FATAL\\] initialize_memory\\(\\) - pointer to memory region is nullptr");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that initialize_memory() aborts when the memory area is not aligned correctly
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222023`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a Control structure                                                                  | The Control is properly initialized                                                                             |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call initialize_memory with a pointer that is not aligned to max_align                      |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InitializeMemory_ImproperlyAligned_Aborts) {
    Control c{};
    void* improper_ptr = reinterpret_cast<void*>(13);
    EXPECT_DEATH(c.initialize_memory(improper_ptr, 100),
                 "\\[core-types\\]\\[internal::TLSF::Control\\]\\[FATAL\\] initialize_memory\\(\\) - passed memory region is improperly aligned");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that initialize_memory() aborts when the size of the memory area is not a multiple of max_align
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222023`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a Control structure                                                                  | The Control is properly initialized                                                                             |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call initialize_memory with a memory area the size of which is not a multiple of max_align  |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InitializeMemory_WrongSize_Aborts) {
    Control c{};
    void* tmp_ptr = std::malloc(128);
    EXPECT_DEATH(c.initialize_memory(tmp_ptr, 333),
                 "\\[core-types\\]\\[internal::TLSF::Control\\]\\[FATAL\\] initialize_memory\\(\\) - requested block size should be a multiple of alignment");
    std::free(tmp_ptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that initialize_memory() aborts when the given memory area is too small
///
/// *Test Strategy:* This is a Requirements and Equivalence class test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222023`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Create a Control structure                                                                  | The Control is properly initialized                                                                             |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call initialize_memory with a too small memory pool                                         |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, InitializeMemory_TooSmallPool_Aborts) {
    Control c{};
    std::size_t pool_size =
        internal::round_up_size(FREE_BLOCK_HEADER_SIZE) + internal::USED_BLOCK_HEADER_SIZE - internal::BLOCK_ALIGN;
    void* tmp_ptr = std::malloc(pool_size);
    EXPECT_DEATH(
        c.initialize_memory(tmp_ptr, pool_size),
        "\\[core-types\\]\\[internal::TLSF::Control\\]\\[FATAL\\] initialize_memory\\(\\) - The memory area must have sufficient capacity to hold the required control structures");
    std::free(tmp_ptr);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that create_from_memory_pool() aborts when ``nullptr`` is passed
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call create_from_memory_pool using nullptr                                                  |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, CreateFromMemoryPool_PassNullptr_Aborts) {
    EXPECT_DEATH(
        create_from_memory_pool(nullptr, 0),
        "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] create_from_memory_pool\\(\\) - passed pointer to memory region is a nullptr");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that create_from_memory_pool() aborts when the memory area is too small
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call create_from_memory_pool using a small memory area                                      |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, CreateFromMemoryPool_TooSmallPool_Aborts) {
    constexpr std::size_t memsize = sizeof(Control);
    char memory[memsize];
    std::memset(&memory, 0, memsize);

    EXPECT_DEATH(
        create_from_memory_pool(reinterpret_cast<void*>(&memory), memsize),
        "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] create_from_memory_pool\\(\\) - Requires a large enough memory pool to hold the control structure and memory blocks");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that create_from_memory_pool() does not abort when the memory area is just large enough
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call create_from_memory_pool using a just large enough memory area                          |  The function call succeeds and a Control is returned with properly setup bookkeeping.                          |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate the smallest possible size                                          |  The function call succeeds and a memory pointer is returned.                                                   |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call malloc to allocate the smallest possible size                                          |  The memory pool is exhausted and abort is called.                                                              |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, CreateFromMemoryPool_JustLargeEnough_InitializesPool) {
    std::size_t memsize = round_up_size(sizeof(Control)) + SMALLEST_BLOCK_SIZE + 2 * USED_BLOCK_HEADER_SIZE;
    char* memory = new char[memsize];
    std::memset(memory, 0, memsize);
    Control& c = create_from_memory_pool(static_cast<void*>(memory), memsize);
    std::size_t fl, sl;
    mapping_search(SMALLEST_BLOCK_SIZE, fl, sl);

    EXPECT_EQ(c.first_level_bitmap_, (1UL << fl));
    EXPECT_EQ(c.second_level_bitmap_[fl], (1UL << sl));

    (void)malloc(SMALLEST_BLOCK_SIZE, c);

    EXPECT_EQ(c.first_level_bitmap_, 0);
    EXPECT_EQ(c.second_level_bitmap_[fl], 0);
    EXPECT_DEATH(malloc(SMALLEST_BLOCK_SIZE, c), "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - No large enough memory block available to satisfy request");

    delete[] memory;
}

struct S {
    S(int y) : x(y) {
    }
    int get() {
        return x;
    }
    void set(int y) {
        x = y;
    }
    int x;
};

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that placement new() can be used to construct objects in malloc'ed memory
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call create_from_memory_pool using a large enough memory area                               |  The function call succeeds and a Control is returned with properly setup bookkeeping.                          |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate memory                                                              |  The function call succeeds and a memory pointer is returned.                                                   |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Construct an object in the allocated memory and perform operations on it                    |  The object is created and all operations succeed                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_PlaceObjectsInMemory_Intact) {
    std::size_t memsize = round_up_size(sizeof(Control)) + 100 + USED_BLOCK_HEADER_SIZE;
    char* memory = new char[memsize];
    std::memset(memory, 0, memsize);

    Control& c = create_from_memory_pool(static_cast<void*>(memory), memsize);
    void* mem = malloc(sizeof(S), c);
    S* new_struct = new (mem) S(5);
    EXPECT_EQ(new_struct->get(), 5);
    EXPECT_EQ(*reinterpret_cast<int*>(mem), 5);

    new_struct->set(8);
    EXPECT_EQ(new_struct->get(), 8);
    EXPECT_EQ(*reinterpret_cast<int*>(mem), 8);

    delete[] memory;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that placement new() can be used to construct arrays in malloc'ed memory
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call create_from_memory_pool using a large enough memory area                               |  The function call succeeds and a Control is returned with properly setup bookkeeping.                          |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate memory                                                              |  The function call succeeds and a memory pointer is returned.                                                   |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Construct a std::array in the allocated memory and perform operations on it                 |  The array is created and all operations succeed                                                                |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_PlaceArrayInMemory_Intact) {
    std::size_t memsize = round_up_size(sizeof(Control)) + 80;
    char* memory = new char[memsize];
    std::memset(memory, 0, memsize);

    Control& c = create_from_memory_pool(static_cast<void*>(memory), memsize);
    void* mem = malloc(sizeof(std::array<std::size_t, 4>), c);
    std::array<std::size_t, 4>* arr = new (mem) std::array<std::size_t, 4>({4, 42, 72, 45});
    EXPECT_EQ(*static_cast<std::size_t*>(mem), 4);
    EXPECT_EQ(*reinterpret_cast<std::size_t*>(ptrdiff_t(mem) + sizeof(std::size_t)), 42);
    EXPECT_EQ(*reinterpret_cast<std::size_t*>(ptrdiff_t(mem) + 2 * sizeof(std::size_t)), 72);
    EXPECT_EQ(*reinterpret_cast<std::size_t*>(ptrdiff_t(mem) + 3 * sizeof(std::size_t)), 45);

    arr->fill(17);
    EXPECT_EQ(*static_cast<std::size_t*>(mem), 17);
    EXPECT_EQ(*reinterpret_cast<std::size_t*>(ptrdiff_t(mem) + sizeof(std::size_t)), 17);
    EXPECT_EQ(*reinterpret_cast<std::size_t*>(ptrdiff_t(mem) + 2 * sizeof(std::size_t)), 17);
    EXPECT_EQ(*reinterpret_cast<std::size_t*>(ptrdiff_t(mem) + 3 * sizeof(std::size_t)), 17);

    delete[] memory;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that placement new() can be used to construct multiple arrays in malloc'ed memory
///
/// *Test Strategy:* This is a Requirements and Interface based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call create_from_memory_pool using a large enough memory area                               |  The function call succeeds and a Control is returned with properly setup bookkeeping.                          |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc to allocate memory                                                              |  The function call succeeds and a memory pointer is returned.                                                   |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Construct a std::array in the allocated memory                                              |  The array is created                                                                                           |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    4     | Call malloc to allocate more memory                                                         |  The function call succeeds and a memory pointer is returned.                                                   |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    5     | Construct a std::array in the allocated memory and fill it                                  |  The array is created and correctly filled. The arrays are laid out directly behind each other in memory        |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, MallocEx_MultipleAllocs_CorrectLayout) {
    std::size_t memsize = round_up_size(sizeof(Control)) + 100 + USED_BLOCK_HEADER_SIZE;
    char* memory = new char[memsize];
    std::memset(memory, 0, memsize);

    Control& c = create_from_memory_pool(static_cast<void*>(memory), memsize);
    std::size_t fl = 0, sl = 0;
    auto first_block = c.find_suitable_block(fl, sl);

    void* mem = malloc(sizeof(std::array<std::size_t, 4>), c);
    std::array<std::size_t, 4>* fst_arr = new (mem) std::array<std::size_t, 4>({4, 42, 72, 45});
    void* other_mem = malloc(sizeof(std::array<int, 3>), c);
    std::array<int, 3>* snd_arr = new (other_mem) std::array<int, 3>({6, 44, 74});
    (void)snd_arr;
    fst_arr->fill(1);

    auto second_block = first_block->next_physical_block();
    EXPECT_TRUE(second_block->block_is_intact());
    EXPECT_EQ(other_mem, second_block->memory_ptr());
    EXPECT_EQ(second_block->get_size(), SMALLEST_BLOCK_SIZE);
    EXPECT_EQ(*reinterpret_cast<int*>(other_mem), 6);
    EXPECT_EQ(*reinterpret_cast<int*>(ptrdiff_t(other_mem) + sizeof(int)), 44);
    EXPECT_EQ(*reinterpret_cast<int*>(ptrdiff_t(other_mem) + 2 * sizeof(int)), 74);

    delete[] memory;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::internal::At`` returns a const reference to the element at specified location ``pos``.
///
/// *Test Strategy:* Interface-Based and Boundary-Value test.
///
/// ``ara::core::internal::At`` shall behave as the same as ``std::array<T,N>::at`` if ``pos`` is within the bounds ``[0,N)``.
///
/// @endverbatim
/// @}
TEST_F(MpFixture, AccessElementsOfConstArray_Success) {
    // 1D array
    constexpr std::size_t I = 5U;
    const std::array<int, I> arr_1D{0, 1, 2, 3, 4};
    for (std::size_t i = 0U; i < I; ++i) {
        EXPECT_EQ(arr_1D.at(i), At(arr_1D, i));
    }
    // 2D array
    constexpr std::size_t J = 2U;
    constexpr std::size_t K = 2U;
    const std::array<std::array<int, J>, K> arr_2D{std::array<int, J>{1, 2}, std::array<int, J>{3, 4}};
    for (std::size_t k = 0U; k < K; ++k) {
        for (std::size_t j = 0U; j < J; ++j) {
            EXPECT_EQ(arr_2D.at(k).at(j), At(At(arr_2D, k), j));
        }
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::internal::At -> const reference`` aborts if pos is out of bounds.
///
/// *Test Strategy:* Interface-Based and Fault-injection test.
///
/// ``ara::core::internal::At`` shall abort if ``pos`` is not in ``[0,N)``.
///
/// @endverbatim
/// @}
TEST_F(MpFixture, OutOfBoundsElementAccessOfConstArray_Abort) {
    constexpr std::size_t I = 5U;
    const std::array<int, I> arr_1D{0, 1, 2, 3, 4};
    // pos I
    EXPECT_DEATH(At(arr_1D, I), ".*Array access out of range.");
    // pos I+1
    EXPECT_DEATH(At(arr_1D, I + 1), ".*Array access out of range.");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::internal::At`` returns a reference to the element at specified location ``pos``.
///
/// *Test Strategy:* Interface-Based and Boundary-Value test.
///
/// ``ara::core::internal::At`` shall behave as the same as ``std::array<T,N>::at`` if pos is within the bounds ``[0,N)``.
///
/// @endverbatim
/// @}
TEST_F(MpFixture, AccessElementsOfArray_Success) {
    // 1D array
    constexpr std::size_t I = 5U;
    std::array<int, I> arr_1D{0, 1, 2, 3, 4};
    for (std::size_t i = 0U; i < I; ++i) {
        EXPECT_EQ(arr_1D.at(i), At(arr_1D, i));
    }
    // 2D array
    constexpr std::size_t J = 2U;
    constexpr std::size_t K = 2U;
    std::array<std::array<int, J>, K> arr_2D{std::array<int, J>{1, 2}, std::array<int, J>{3, 4}};
    for (std::size_t k = 0U; k < K; ++k) {
        for (std::size_t j = 0U; j < J; ++j) {
            EXPECT_EQ(arr_2D.at(k).at(j), At(At(arr_2D, k), j));
        }
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that ``ara::core::internal::At ->  reference`` aborts if ``pos`` is out of bounds.
///
/// *Test Strategy:* Interface-Based and Fault-injection test.
///
/// ``ara::core::internal::At`` shall abort if ``pos`` is not in ``[0,N)``.
///
/// @endverbatim
/// @}
TEST_F(MpFixture, OutOfBoundsElementAccessOfArray_Abort) {
    constexpr std::size_t I = 5U;
    std::array<int, I> arr_1D{0, 1, 2, 3, 4};
    // pos I
    EXPECT_DEATH(At(arr_1D, I), ".*Array access out of range.");
    // pos I+1
    EXPECT_DEATH(At(arr_1D, I + 1), ".*Array access out of range.");
}

Block* to_block(void* ptr) {
    Block* blk = reinterpret_cast<Block*>(reinterpret_cast<std::uint8_t*>(ptr) - USED_BLOCK_HEADER_SIZE);
    return blk;
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that calling free() on a ``nullptr`` does nothing
///
/// *Test Strategy:* This is a Requirements and Equivalence class test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call free on a nullptr                                                                      |  Nothing happens. Abort is NOT called.                                                                          |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, Free_NullptrIsPassed_DoseNothing) {
    free(nullptr, ctrl_);
    SUCCEED();
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the test-fixture is correctly set up
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Check bookkeeping structures of the fixture                                                 |  There is one memory block with correct tags and correctly inserted into the bookkeeping structures.            |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, Free_InitialStateOfMemoryPool_IsValid) {
    ASSERT_TRUE(blk0_->is_free());
    ASSERT_FALSE(blk0_->is_last());
    ASSERT_FALSE(blk0_->is_previous_free());

    ASSERT_EQ(blk0_->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk0_->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk0_->get_size(), initial_size_);
    ASSERT_EQ(blk0_->get_tag(), TAG_HEXWORD);

    ASSERT_EQ(ctrl_.first_level_bitmap_, 1UL);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that after calling malloc() and free(), the test-fixture is in the initial state
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+-------------------------------------+-------------------------------------------------------------------------------------+
/// |Test Step |        Description                  |    Expected Result                                                                  |
/// +==========+=====================================+=====================================================================================+
/// |    1     | Call malloc()                       |  Memory is allocated. Bookkeeping in the Control structure is correctly updated.    |
/// +----------+---------------------------------------------------------------------------------------------------------------------------+
/// |    2     | Call free()                         |  Memory is returned to the pool.                                                    |
/// +----------+-------------------------------------+-------------------------------------------------------------------------------------+
/// |    3     | Query the state of the test fixture |  The Control structure is in the same initial state as before malloc() was called.  |
/// +----------+-------------------------------------+-------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, Free_MallocAndFreeOneBlock_MemoryPoolIsInInitialState) {
    auto p1 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk1 = to_block(p1);

    // check blk1;
    ASSERT_FALSE(blk1->is_free());
    ASSERT_FALSE(blk1->is_last());
    ASSERT_TRUE(blk1->is_next_free());
    ASSERT_FALSE(blk1->is_previous_free());

    ASSERT_EQ(blk1->get_size(), SMALLEST_BLOCK_SIZE);
    ASSERT_EQ(blk1->get_tag(), TAG_HEXWORD);

    free(p1, ctrl_);

    ASSERT_TRUE(blk0_->is_free());
    ASSERT_FALSE(blk0_->is_last());
    ASSERT_FALSE(blk0_->is_previous_free());

    ASSERT_EQ(blk0_->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk0_->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk0_->get_size(), initial_size_);
    ASSERT_EQ(blk0_->get_tag(), TAG_HEXWORD);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that a block remains in the occupied state if its neighbors are freed
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc 3 times                                                                         |  Three neighboring memory blocks are marked as occupied.                                                        |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Free the first and the last malloc'ed blocks                                                |  The second block is still marked as occupied. All bookkeeping structures are updated correctly.                |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, Free_NeighborsAreFreed_BlockStaysOccupied) {
    // blk1
    auto p1 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk1 = to_block(p1);

    // blk2
    auto p2 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk2 = to_block(p2);

    // blk3
    auto p3 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk3 = to_block(p3);

    // free blk1
    free(p1, ctrl_);

    // check blk1
    ASSERT_TRUE(blk1->is_free());
    ASSERT_FALSE(blk1->is_last());
    ASSERT_EQ(blk1->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk1->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_size(), SMALLEST_BLOCK_SIZE);

    // free blk1
    free(p3, ctrl_);
    ASSERT_TRUE(blk3->is_free());
    ASSERT_FALSE(blk3->is_last());
    ASSERT_EQ(blk3->get_tag(), TAG_HEXWORD);

    ASSERT_EQ(blk1->get_previous_free_ptr(), blk3);
    ASSERT_EQ(blk1->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk3->get_previous_free_ptr(), nullptr);

    ASSERT_EQ(blk3->get_next_free_ptr(), blk1);
    ASSERT_EQ(blk3->get_size(), SMALLEST_BLOCK_SIZE);

    // blk2 is still occupied
    ASSERT_TRUE(blk2->is_previous_free());
    ASSERT_TRUE(blk2->is_next_free());
    ASSERT_EQ(blk2->get_tag(), TAG_HEXWORD);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that freeing blocks in the order in which they were malloc'ed works as expected
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc 3 times                                                                         |  Three neighboring memory blocks are marked as occupied.                                                        |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Free all three blocks sequentially                                                          |  After each call to free, bookkeeping is correctly updated. Neighboring free blocks are immediately merged.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FreeMergePrev_AllBlocksAreFreed_InitialPoolSizeIsReached) {
    // blk1
    auto p1 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto p2 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto p3 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);

    auto blk1 = to_block(p1);

    free(p1, ctrl_);
    ASSERT_TRUE(blk1->is_free());
    ASSERT_FALSE(blk1->is_last());
    ASSERT_EQ(blk1->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk1->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_size(), SMALLEST_BLOCK_SIZE);

    free(p2, ctrl_);
    ASSERT_TRUE(blk1->is_free());
    ASSERT_FALSE(blk1->is_last());
    ASSERT_EQ(blk1->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk1->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_size(), 2 * SMALLEST_BLOCK_SIZE + 1 * USED_BLOCK_HEADER_SIZE);

    free(p3, ctrl_);
    ASSERT_TRUE(blk1->is_free());
    ASSERT_FALSE(blk1->is_last());
    ASSERT_EQ(blk1->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk1->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_size(), initial_size_);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that freeing blocks in the opposite order in which they were malloc'ed works as expected
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc 3 times                                                                         |  Three neighboring memory blocks are marked as occupied.                                                        |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Free all three blocks in the reverse order                                                  |  After each call to free, bookkeeping is correctly updated. Neighboring free blocks are immediately merged.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, FreeMergeNext_AllBlocksAreFreed_InitialPoolSizeIsReached) {
    // blk1
    auto p1 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk1 = to_block(p1);

    // blk2
    auto p2 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk2 = to_block(p2);

    // blk3
    auto p3 = malloc(SMALLEST_BLOCK_SIZE, ctrl_);
    auto blk3 = to_block(p3);

    ASSERT_FALSE(blk3->is_free());
    ASSERT_FALSE(blk3->is_last());
    ASSERT_FALSE(blk3->is_previous_free());

    ASSERT_EQ(blk3->get_size(), SMALLEST_BLOCK_SIZE);
    ASSERT_EQ(blk3->get_tag(), TAG_HEXWORD);

    free(p3, ctrl_);
    ASSERT_TRUE(blk3->is_free());
    ASSERT_FALSE(blk3->is_last());
    ASSERT_EQ(blk3->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk3->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk3->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk3->get_size(), SMALLEST_BLOCK_SIZE);

    free(p2, ctrl_);
    ASSERT_TRUE(blk2->is_free());
    ASSERT_FALSE(blk2->is_last());
    ASSERT_EQ(blk3->get_tag(), 0);
    ASSERT_EQ(blk2->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk2->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk2->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk2->get_size(), 2 * SMALLEST_BLOCK_SIZE + 1 * USED_BLOCK_HEADER_SIZE);

    free(p1, ctrl_);
    ASSERT_TRUE(blk1->is_free());
    ASSERT_FALSE(blk1->is_last());
    ASSERT_EQ(blk2->get_tag(), 0);
    ASSERT_EQ(blk1->get_tag(), TAG_HEXWORD);
    ASSERT_EQ(blk1->get_next_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_previous_free_ptr(), nullptr);
    ASSERT_EQ(blk1->get_size(), initial_size_);
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that after allocating as much memory as possible and freeing everything, the Control is again in the initial state
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Allocate as much memory as possible                                                         |  Each call to malloc creates a new block. The bookkeeping structures are updated correctly.                     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Free all blocks sequentially                                                                |  After each call to free, bookkeeping is correctly updated. Neighboring free blocks are immediately merged.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, free_ControlState_IsInitialAfterFreeAll) {
    constexpr std::size_t MAX = 263;  // depends on len_
    std::array<void*, MAX> mem_ptrs;

    // store initial state
    auto initial_flbm = dyn_ctrl_.first_level_bitmap_;
    std::size_t initial_slbm[REAL_FLI];
    for (std::size_t i{0}; i < REAL_FLI; ++i) {
        initial_slbm[i] = dyn_ctrl_.second_level_bitmap_[i];
    }

    // check initial state
    auto blk0 = dyn_ctrl_.free_blocks_[dyn_init_fl_][dyn_init_sl_];
    ASSERT_EQ(blk0->get_size(), dyn_initial_size_);
    ASSERT_EQ(dyn_ctrl_.get_usable_size(), dyn_initial_size_);
    ASSERT_EQ(initial_flbm, 128);  // depends on len_

    //  act, malloc and free
    for (std::size_t i = 0UL; i < MAX; ++i) {
        mem_ptrs[i] = malloc(i, dyn_ctrl_);
    }

    for (std::size_t i = 0UL; i < MAX; ++i) {
        free(mem_ptrs[i], dyn_ctrl_);
    }

    // check that the initial state is reached after everything has been released
    ASSERT_EQ(blk0->get_size(), dyn_initial_size_);
    ASSERT_EQ(initial_flbm, dyn_ctrl_.first_level_bitmap_);

    for (std::size_t i{0}; i < REAL_FLI; ++i) {
        ASSERT_EQ(initial_slbm[i], dyn_ctrl_.second_level_bitmap_[i]);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that after allocating as much memory as possible and freeing everything in the reverse order, the Control is again in the initial state
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Allocate as much memory as possible                                                         |  Each call to malloc creates a new block. The bookkeeping structures are updated correctly.                     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Free all blocks in the reverse order                                                        |  After each call to free, bookkeeping is correctly updated. Neighboring free blocks are immediately merged.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, free_ControlState_IsInitialAfterReverseFreeAll) {
    constexpr std::size_t MAX = 263;  // depends on len_
    std::array<void*, MAX> mem_ptrs;

    // store initial state
    auto initial_flbm = dyn_ctrl_.first_level_bitmap_;
    std::size_t initial_slbm[REAL_FLI];
    for (std::size_t i{0}; i < REAL_FLI; ++i) {
        initial_slbm[i] = dyn_ctrl_.second_level_bitmap_[i];
    }

    // check initial state
    auto blk0 = dyn_ctrl_.free_blocks_[dyn_init_fl_][dyn_init_sl_];
    ASSERT_EQ(blk0->get_size(), dyn_initial_size_);
    ASSERT_EQ(initial_flbm, 128);  // depends on len_

    for (std::size_t i = 0UL; i < MAX; ++i) {
        mem_ptrs[i] = malloc(i, dyn_ctrl_);
    }

    for (std::size_t i = MAX; i > 0UL; --i) {
        free(mem_ptrs[i - 1], dyn_ctrl_);
    }

    // check that the initial state is reached after everything has been released
    ASSERT_EQ(blk0->get_size(), dyn_initial_size_);
    ASSERT_EQ(initial_flbm, dyn_ctrl_.first_level_bitmap_);

    for (std::size_t i{0}; i < REAL_FLI; ++i) {
        ASSERT_EQ(initial_slbm[i], dyn_ctrl_.second_level_bitmap_[i]);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that after allocating as much memory as possible and freeing everything in random order, the Control is again in the initial state
///
/// *Test Strategy:* This is a Requirements and Boundary value test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Allocate as much memory as possible                                                         |  Each call to malloc creates a new block. The bookkeeping structures are updated correctly.                     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Free all blocks in random order                                                             |  After each call to free, bookkeeping is correctly updated. Neighboring free blocks are immediately merged.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, free_ControlState_IsInitialAfterShuffledFreeAll) {
    constexpr std::size_t MAX = 263;  // depends on len_
    std::array<void*, MAX> mem_ptrs;

    // store initial state
    auto initial_flbm = dyn_ctrl_.first_level_bitmap_;
    std::size_t initial_slbm[REAL_FLI];
    for (std::size_t i{0}; i < REAL_FLI; ++i) {
        initial_slbm[i] = dyn_ctrl_.second_level_bitmap_[i];
    }

    // check initial state
    auto blk0 = dyn_ctrl_.free_blocks_[dyn_init_fl_][dyn_init_sl_];
    ASSERT_EQ(blk0->get_size(), dyn_initial_size_);
    ASSERT_EQ(initial_flbm, 128);  // depends on len_

    for (std::size_t i = 0UL; i < MAX; ++i) {
        mem_ptrs[i] = malloc(i, dyn_ctrl_);
    }

    for (std::size_t i = 0UL; i < MAX; ++i) {
        if (i % 2 == 0) {
            free(mem_ptrs[i], dyn_ctrl_);
        } else {
        }
    }

    for (std::size_t i = 0UL; i < MAX; ++i) {
        if (i % 2 == 0) {
        } else {
            free(mem_ptrs[i], dyn_ctrl_);
        }
    }

    // check that the initial state is reached after everything has been released
    ASSERT_EQ(blk0->get_size(), dyn_initial_size_);
    ASSERT_EQ(initial_flbm, dyn_ctrl_.first_level_bitmap_);

    for (std::size_t i{0}; i < REAL_FLI; ++i) {
        ASSERT_EQ(initial_slbm[i], dyn_ctrl_.second_level_bitmap_[i]);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that after allocating multiple blocks, all tags are intact
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc 3 times                                                                         |  Each call to malloc creates a new block. The bookkeeping structures are updated correctly.                     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call all_memory_blocks_intact()                                                             |  Returns true.                                                                                                  |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Free all blocks sequentially                                                                |  After each call to free, bookkeeping is correctly updated. Neighboring free blocks are immediately merged.     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, AllMemoryBlocksIntact_AllOk_ReturnsTrue) {
    std::array<void*, 3> mem_ptrs;
    for (int i = 0; i < 3; i++) {
        mem_ptrs[i] = malloc(i, dyn_ctrl_);
    }
    EXPECT_TRUE(dyn_ctrl_.all_memory_blocks_intact());
    for (int i = 0; i < 3; i++) {
        free(mem_ptrs[i], dyn_ctrl_);
    }
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that after allocating multiple blocks and manipulating the tag of one block, the check for tags fails
///
/// *Test Strategy:* This is a Requirements based test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc 3 times                                                                         |  Each call to malloc creates a new block. The bookkeeping structures are updated correctly.                     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Set the boundary tag of the first block to 0                                                |                                                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call all_memory_blocks_intact()                                                             |  Returns false.                                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, AllMemoryBlocksIntact_TagCorrupted_ReturnsFalse) {
    std::array<void*, 3> mem_ptrs;
    auto blk0 = dyn_ctrl_.free_blocks_[dyn_init_fl_][dyn_init_sl_];
    for (int i = 0; i < 3; i++) {
        mem_ptrs[i] = malloc(i, dyn_ctrl_);
    }
    blk0->integrity_tag_ = 0UL;
    EXPECT_FALSE(dyn_ctrl_.all_memory_blocks_intact());
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that the TLSF Control structure can be move constructed
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Move construct a Control structure                                                          |  The Control is correctly initialized.                                                                          |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Call malloc and free using the new Control structure                                        | Both operations are successful, Abort is not called                                                             |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, ControlMoveConstructor_Allocation_IsSuccessful) {
    Control new_ctrl(std::move(dyn_ctrl_));
    EXPECT_NO_FATAL_FAILURE({
        auto p = malloc(32, new_ctrl);
        free(p, new_ctrl);
    });
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that free() aborts when the integrity tag is corrupted
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc 3 times                                                                         |  Each call to malloc creates a new block. The bookkeeping structures are updated correctly.                     |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Set the boundary tag of the first block to 0                                                |                                                                                                                 |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call free()                                                                                 |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, free_TagCorrupted_ProgramAborts) {
    std::array<void*, 3> mem_ptrs;
    auto blk0 = dyn_ctrl_.free_blocks_[dyn_init_fl_][dyn_init_sl_];
    for (int i = 0; i < 3; i++) {
        mem_ptrs[i] = malloc(i, dyn_ctrl_);
    }
    blk0->integrity_tag_ = 0UL;

    EXPECT_DEATH(free(mem_ptrs[0], dyn_ctrl_),
                 "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] free\\(\\) - Memory corruption detected");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify that malloc() aborts when the integrity tag is corrupted
///
/// *Test Strategy:* This is a Requirements and Fault injection test for :need:`SWS_AUTOSAR_CORETYPES_EXT_222623` and :need:`SWS_AUTOSAR_CORETYPES_EXT_222823`.
///
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |Test Step |        Description                                                                          |    Expected Result                                                                                              |
/// +==========+=============================================================================================+=================================================================================================================+
/// |    1     | Call malloc                                                                                 |  A new block is created and a pointer to the first block is returned.                                           |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    2     | Overwrite the allocated memory area by one byte                                             | The boundary tag of the following block is corrupted                                                            |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
/// |    3     | Call malloc()                                                                               |  Abort is called.                                                                                               |
/// +----------+---------------------------------------------------------------------------------------------+-----------------------------------------------------------------------------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(MpFixture, malloc_TagCorrupted_ProgramAborts) {
    auto mem_ptr = malloc(SMALLEST_BLOCK_SIZE, dyn_ctrl_);
    std::memset(mem_ptr, 0, SMALLEST_BLOCK_SIZE + 1);

    EXPECT_DEATH(malloc(SMALLEST_BLOCK_SIZE, dyn_ctrl_),
                 "\\[core-types\\]\\[pmr::TLSF\\]\\[FATAL\\] malloc\\(\\) - Memory corruption detected");
}

/// @page MpFixture_UT_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case:** Verify the behavior of MemoryAllocate() and MemoryDeallocate() APIs.
///
/// *Functions under Test:*
///
///  ``void* ara::core::internal::MemoryAllocate(std::size_t count)``
///
///  ``void ara::core::internal::MemoryDeallocate(void* ptr)``
///
/// *Test Method:*
///
/// .. doxygenfunction:: core_ut_tlsf::TEST(SysCallsTest, Utility_MemoryAllocateDeallocateAPIs_Success)
///   :project: ara-core
///
/// *Test Strategy:* This is an Interface, boundary-value and equivalence-class test.
///
/// *Equivalence Partition/Boundary values:*
///
/// ===================== =========================================== ===============
/// Equivalence Partition Size Value                                  Boundary Value?
/// ===================== =========================================== ===============
///     Lower Limit       - Zero                                       Yes
///                       - One
///                       - 512 (Half of 1 kB)
///  Intermediate Limit   - 1 kB
///                       - getpagesize() (Usually 4kB)
///     Upper Limit       - 2*getpagesize() + 123 bytes
///                       - std::numeric_limits<std::size_t>::max()    Yes
/// ===================== =========================================== ===============
///
/// *Test Steps:*
///
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |Test Step |        Description                                  |    Expected Result                         |
/// +==========+=====================================================+============================================+
/// |  1       | Allocate memory regions of different sizes using    | The Memory is allocated successfully except|
/// |          | MemoryAllocate() API.                               | in the maximum boundary-value case when the|
/// |          |                                                     | OS cannot physically serve the request.    |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  2       | Check that storage has been written to.             | 'F' is equidistantly located in memory due |
/// |          |                                                     | to the implemented "page-in" solution.     |
/// +----------+-----------------------------------------------------+--------------------------------------------+
/// |  3       | Deallocate the memory using MemoryDeallocate() API. | All the allocated test memory is now       |
/// |          |                                                     | deallocated successfully.                  |
/// +----------+-----------------------------------------------------+--------------------------------------------+
///
/// @endverbatim
/// @}
TEST(SysCallsTest, Utility_MemoryAllocateDeallocateAPIs_Success) {

    EXPECT_NO_FATAL_FAILURE({
        std::size_t count = 0;
        void* mem = ara::core::internal::MemoryAllocate(count);
        if(mem == nullptr) {
            FAIL();
        }
        ara::core::internal::MemoryDeallocate(mem);      
    });

    EXPECT_NO_FATAL_FAILURE({
        std::size_t count = 1;
        void* mem = ara::core::internal::MemoryAllocate(count);
        EXPECT_EQ(*static_cast<char*>(mem), 'F');
        ara::core::internal::MemoryDeallocate(mem);      
    });

    EXPECT_NO_FATAL_FAILURE({
        std::size_t count = 512;
        void* mem = ara::core::internal::MemoryAllocate(count);
        EXPECT_EQ(*static_cast<char*>(mem), 'F');
        EXPECT_EQ(*(static_cast<char*>(mem)+count-1), 'F');
        ara::core::internal::MemoryDeallocate(mem);
    });

    EXPECT_NO_FATAL_FAILURE({
        std::size_t count = 1024;
        void* mem = ara::core::internal::MemoryAllocate(count);
        EXPECT_EQ(*static_cast<char*>(mem), 'F');
        EXPECT_EQ(*(static_cast<char*>(mem)+count-1), 'F');
        ara::core::internal::MemoryDeallocate(mem);
    });

    EXPECT_NO_FATAL_FAILURE({
        std::size_t count = getpagesize();
        void* mem = ara::core::internal::MemoryAllocate(count);
        EXPECT_EQ(*static_cast<char*>(mem), 'F');
        EXPECT_EQ(*(static_cast<char*>(mem)+count-1), 'F');
        ara::core::internal::MemoryDeallocate(mem);      
    });
    
    EXPECT_NO_FATAL_FAILURE({
        std::size_t count = 2*getpagesize()+123;
        void* mem = ara::core::internal::MemoryAllocate(count);
        EXPECT_EQ(*static_cast<char*>(mem), 'F');
        EXPECT_EQ(*(static_cast<char*>(mem)+getpagesize()), 'F');
        EXPECT_EQ(*(static_cast<char*>(mem)+2*getpagesize()), 'F');
        EXPECT_EQ(*(static_cast<char*>(mem)+count-1), 'F');
        ara::core::internal::MemoryDeallocate(mem);      
    });
    
    signal(SIGABRT, &abort_handler);

    EXPECT_DEATH({
        std::size_t count = std::numeric_limits<std::size_t>::max();
        void* mem = ara::core::internal::MemoryAllocate(count);
        ara::core::internal::MemoryDeallocate(mem);      
    }, "\\[core-types\\]\\[internal\\]\\[FATAL\\] std::malloc\\(\\) - Requested size is too large");
}

}  // namespace core_ut_tlsf
