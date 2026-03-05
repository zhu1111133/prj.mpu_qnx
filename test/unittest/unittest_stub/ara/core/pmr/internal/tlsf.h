//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2023-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file tlsf.h
/// @brief Provides a C++ implementation of the TLSF algorithm.
/// @note Implemenations is based on
///
/// Masmano, Miguel & Ripoll, Ismael & Real, Jorge & Crespo, Alfons & Wellings, Andy. (2008).
/// Implementation of a constant-time dynamic storage allocator. Software: Practice and Experience.
/// 38. 995 - 1026. 10.1002/spe.858.
///
/// Masmano, M. & Ripoll, I. & Crespo, Alfons & Real, Jorge. (2004).
/// TLSF: A new dynamic memory allocator for real-time systems.
/// Euromicro Conference on Real-Time Systems.
/// 16. 79- 88. 10.1109/EMRTS.2004.1311009.
///
/// The chosen TLSF constants are defined below
// ======================================================================================

#ifndef ARA_CORE_PMR_TLSF_H_
#define ARA_CORE_PMR_TLSF_H_

#include <array>
#include <cstddef>
#include <functional>
#include <iostream>
#include <limits>
#include <mutex>

#include "ara/core/abort.h"

namespace ara {
namespace core {
namespace tlsf {
namespace internal {
// Generic helper functions

/// @brief Find the least significant set bit of a 64 bit number
/// @param x unsigned 64 bit number
/// @return The 0-based index of the least significant set bit, or zero if x is zero
constexpr std::size_t generic_ffs(std::size_t x) {
    std::size_t r{0UL};
    if (x == 0UL) {
        return 0UL;
    }
    if ((x & 0xffffffffUL) == 0UL) {
        x >>= 32UL;
        r += 32UL;
    }
    if ((x & 0xffffUL) == 0UL) {
        x >>= 16UL;
        r += 16UL;
    }
    if ((x & 0xffUL) == 0UL) {
        x >>= 8UL;
        r += 8UL;
    }
    if ((x & 0xfUL) == 0UL) {
        x >>= 4UL;
        r += 4UL;
    }
    if ((x & 3UL) == 0UL) {
        x >>= 2UL;
        r += 2UL;
    }
    if ((x & 1UL) == 0UL) {
        r += 1UL;
    }
    return r;
}

/// @brief Find the most significant set bit of a 64 bit number
/// @param x unsigned 64 bit number
/// @return The 0-based index of the most significant set bit, or zero if x is zero
constexpr std::size_t generic_fls(std::size_t x) {
    std::size_t r{63UL};
    if (x == 0UL) {
        return 0UL;
    }
    if ((x & 0xffffffff00000000UL) == 0UL) {
        x <<= 32UL;
        r -= 32UL;
    }
    if ((x & 0xffff000000000000UL) == 0UL) {
        x <<= 16UL;
        r -= 16UL;
    }
    if ((x & 0xff00000000000000UL) == 0UL) {
        x <<= 8UL;
        r -= 8UL;
    }
    if ((x & 0xf000000000000000UL) == 0UL) {
        x <<= 4UL;
        r -= 4UL;
    }
    if ((x & 0xc000000000000000UL) == 0UL) {
        x <<= 2UL;
        r -= 2UL;
    }
    if ((x & 0x8000000000000000UL) == 0UL) {
        r -= 1UL;
    }
    return r;
}

// In order to be compatible to the standard malloc implementation, blocks should be aligned to
// max_align, but at least to eight bytes since we are on a 64 bit system
constexpr std::size_t BLOCK_ALIGN{alignof(std::max_align_t)};
constexpr std::size_t BLOCK_ALIGN_LOG2{generic_fls(BLOCK_ALIGN)};

/// @brief Rounds up the requested size to a multiple of the block alignment
/// @param size Requested block size
/// @return Block size rounded up to nearest multiple of the alignment
constexpr inline std::size_t round_up_size(std::size_t size) {
    return (size + BLOCK_ALIGN - 1UL) & ~(BLOCK_ALIGN - 1UL);
}

/// @brief Rounds down the requested size to a multiple of the block alignment
/// @param size Requested block size
/// @return Block size rounded down to nearest multiple of the alignment
constexpr inline std::size_t round_down_size(std::size_t size) {
    return size & ~(BLOCK_ALIGN - 1UL);
}

// TLSF constants

// Since block sizes are multiples of 16, we may use the 4 lowest bits of the size to encode information
// However, only the two lowest bits are currently used
// 1 if block is free, 0 if not
constexpr std::size_t FREE_BIT_MASK{0b1UL};
// 1 if previous physical block is free, 0 if not. This bit mask is not mentioned in the paper
constexpr std::size_t PREVIOUS_FREE_BIT_MASK{0b10UL};

// This number has to be < 64. Higher number means more overhead, but also the possibility to allocate larger objects
// The largest allocatable block size is 2^MAX_FLI - 2^(MAX_FLI-1)/MAX_SLI
constexpr std::size_t MAX_FLI{32UL};
// Number of second level sub-divisions. Higher number leads to more overhead, but less fragmentation
// If the value is 5, the worst case internal fragmentation is 3.1%
constexpr std::size_t MAX_SLI_LOG2{5UL};
constexpr std::size_t MAX_SLI{(1UL << MAX_SLI_LOG2)};
// For blocks with sizes < MAX_SLI*ALIGNMENT, no FLI is calculated,
// since this would lead to trying to split ranges into more slots than are available.
// This reduces the actual number of FLIs
constexpr std::size_t FLI_OFFSET{(MAX_SLI_LOG2 + BLOCK_ALIGN_LOG2)};
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] This value is subsequently used, see PWI 49860.
constexpr std::size_t REAL_FLI{(MAX_FLI - FLI_OFFSET + 1UL)};

// The block header of a free block contains a boundary tag, the size of the block, two pointers for the doubly linked list, and a pointer to the beginning of the block
constexpr std::size_t FREE_BLOCK_HEADER_SIZE{2UL * sizeof(std::size_t) + 3UL * sizeof(void*)};
// The block header of a used block contains a boundary tag and a field denoting its size (The pointer to the previous block is stored at the end of that block)
constexpr std::size_t USED_BLOCK_HEADER_SIZE{sizeof(std::size_t) + sizeof(std::size_t)};
// Smallest possible size of a block. Has to be a multiple of BLOCK_ALIGN
constexpr std::size_t SMALLEST_BLOCK_SIZE{((FREE_BLOCK_HEADER_SIZE - USED_BLOCK_HEADER_SIZE) + BLOCK_ALIGN - 1UL) &
                                          ~(BLOCK_ALIGN - 1UL)};
// Size below which no first level index is calculated
constexpr std::size_t SMALL_BLOCK_SIZE{(1UL << FLI_OFFSET)};
// Hexword at the beginning of each block that acts as a boundary tag
// Corresponds to a 101010... pattern + the word tessellate
constexpr std::size_t TAG_HEXWORD{0xAAAAAA7E55E11A7E};

/// @brief Return the first and second level index of the linked list containing the range of sizes in which size lies.
/// This is used when inserting free blocks into the linked list
/// @param size number of requested bytes
/// @param[out] fl pointer to the int which will be set to contain the FLI
/// @param[out] sl pointer to the int which will be set to contain the SLI
void mapping_insert(std::size_t size, std::size_t& fl, std::size_t& sl);

/// @brief Return the first and second level index of the first linked list in which all elements are strictly >= size.
/// This is used in malloc to guarantee that the found block is large enough to hold the requested size
/// @param size number of requested bytes
/// @param[out] fl pointer to the int which will be set to contain the FLI
/// @param[out] sl pointer to the int which will be set to contain the SLI
void mapping_search(std::size_t size, std::size_t& fl, std::size_t& sl);

/// @brief Block is a class that acts as the head of a memory block for the TLSF memory resource.
/// The head of a block which is in use contains the size of the block itself.
/// Free memory blocks are organized in a doubly linked list, so the header of
/// a free block additionally contains pointers to the next and previous elements in the list.
/// Since block sizes are multiples of 8, we use the lowest 3 bits of the size to encode information on whether
/// a block is the last physical block, whether it is free, and whether the previous physical block is free.
/// To save on overhead, the address of each block doubles as a boundary tag at the end of its managed memory area.
class Block final {
   private:
    // Block* previous_physical_block; // TODO Keep address here but do arithmetic so that it technically is in the previous block?
    std::size_t integrity_tag_{0UL};
    std::size_t block_size_{0UL};
    Block* previous_free_block_{nullptr};
    Block* next_free_block_{nullptr};

   public:
    Block() = default;
    Block(const Block&) = delete;
    Block(Block&&) = default;
    Block& operator=(const Block&) = delete;
    Block& operator=(Block&&) = default;
    ~Block() = default;
    /// @brief Calculate address at an offset of a certain number of bytes
    /// @param offset offset in bytes for which address should be calculated
    /// @return Pointer to block at given offset
    Block* block_at_offset(std::size_t offset) {
        // coverity[autosar_cpp14_m5_0_15_violation] Array indexing is not possible in this case
        std::uint8_t* offset_ptr{static_cast<std::uint8_t*>(static_cast<void*>(this)) + offset};
        return static_cast<Block*>(static_cast<void*>(offset_ptr));
    }

    /// @brief Calculate address at an offset of a certain number of bytes
    /// @param offset offset in bytes for which address should be calculated
    /// @return Pointer to block at given offset
    Block* block_at_offset(std::int32_t offset) {
        // coverity[autosar_cpp14_m5_0_15_violation] Array indexing is not possible in this case
        std::uint8_t* offset_ptr{static_cast<std::uint8_t*>(static_cast<void*>(this)) + offset};
        return static_cast<Block*>(static_cast<void*>(offset_ptr));
    }

    /// @brief Calculate the size of the block by masking out the control bits
    /// @return Size of block
    std::size_t get_size() const noexcept {
        return this->block_size_ & ~(FREE_BIT_MASK | PREVIOUS_FREE_BIT_MASK);
    }

    /// @brief Set block size, keeping the current value of the control bits
    /// @param new_size New size of the block
    void set_size(std::size_t new_size) noexcept {
        this->block_size_ = new_size | (this->block_size_ & (FREE_BIT_MASK | PREVIOUS_FREE_BIT_MASK));
    }

    /// @brief Get the size of the block and the current values of the control bits
    /// @return Size of block with control bits intact
    std::size_t get_unmasked_size() const noexcept {
        return this->block_size_;
    }

    /// @brief Set block size, changing the value of the control bits
    /// @param new_size New size of the block
    void set_unmasked_size(std::size_t new_size) noexcept {
        this->block_size_ = new_size;
    }

    /// @brief Returns the boundary tag at the beginning of the header
    /// @return value of the boundary tag
    std::size_t get_tag() const noexcept {
        return this->integrity_tag_;
    }
    /// @brief Sets the boundary tag to a pre-defined hex word
    void set_tag() noexcept {
        this->integrity_tag_ = TAG_HEXWORD;
    }

    /// @brief Get pointer to the next free block in the linked list
    /// @return Pointer to next free block
    Block* get_next_free_ptr() const noexcept {
        return this->next_free_block_;
    }
    /// @brief Set the pointer to the next free block
    /// @param new_ptr New pointer to the next free block
    void set_next_free_ptr(Block* new_ptr) noexcept {
        this->next_free_block_ = new_ptr;
    }

    /// @brief Get pointer to the previous free block in the linked list
    /// @return Pointer to previous free block
    Block* get_previous_free_ptr() const noexcept {
        return this->previous_free_block_;
    }
    /// @brief Set the pointer to the previous free block
    /// @param new_ptr New pointer to the previous free block
    void set_previous_free_ptr(Block* new_ptr) noexcept {
        this->previous_free_block_ = new_ptr;
    }

    /// @brief Check whether this is the last physical block
    /// @return true if this is the last physical block, else false
    bool is_last() const noexcept {
        return this->get_size() == 0UL;
    }

    /// @brief Check whether this block is currently in use
    /// @return true if this block is free, else false
    bool is_free() const noexcept {
        return static_cast<bool>(this->block_size_ & FREE_BIT_MASK);
    }

    /// @brief Check whether the previous physical block is currently in use
    /// @return true if the previous block is free, else false
    bool is_previous_free() const noexcept {
        return static_cast<bool>(this->block_size_ & PREVIOUS_FREE_BIT_MASK);
    }

    /// @brief Set the bit to indicate that this block is free
    void set_free_bit() noexcept {
        this->block_size_ |= FREE_BIT_MASK;
    }

    /// @brief Set the bit to indicate that this block is in use
    void unset_free_bit() noexcept {
        this->block_size_ &= ~FREE_BIT_MASK;
    }

    /// @brief Set the bit to indicate that the previous block is free
    void set_previous_free_bit() noexcept {
        this->block_size_ |= PREVIOUS_FREE_BIT_MASK;
    }

    /// @brief Set the bit to indicate that the previous block is in use
    void unset_previous_free_bit() noexcept {
        this->block_size_ &= ~PREVIOUS_FREE_BIT_MASK;
    }

    /// @brief Find the address of the previous physical block by reading it from the memory directly preceding this block
    /// @return Address of the preceding physical block
    Block* previous_physical_block() noexcept {
        ara::core::tlsf::internal::Block* offset_ptr{block_at_offset(-static_cast<std::int32_t>(sizeof(Block*)))};

        return *static_cast<Block**>(static_cast<void*>(offset_ptr));
    }

    /// @brief Calculate the address of the next physical block
    /// @return Address of the next physical block
    Block* next_physical_block() noexcept {
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        return this->block_at_offset(USED_BLOCK_HEADER_SIZE + this->get_size());
    }

    /// @brief Checks whether the tag at the beginning of the block header is equal to a pre-defined value
    /// @return true if the tag is unchanged, false if not
    bool block_is_intact() const noexcept {
        return this->integrity_tag_ == TAG_HEXWORD;
    }

    /// @brief Check whether the next physical block is currently in use
    /// @return true if the next block is free, else false
    bool is_next_free() noexcept {
        return static_cast<bool>(this->next_physical_block()->get_unmasked_size() & FREE_BIT_MASK);
    }

    /// @brief Write address of this block at the end of the managed memory area
    void set_end_tag() noexcept {
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        std::size_t offset{USED_BLOCK_HEADER_SIZE + this->get_size() - sizeof(this)};
        ara::core::tlsf::internal::Block* offset_ptr{block_at_offset(offset)};
        *(static_cast<Block**>(static_cast<void*>(offset_ptr))) = this;
    }

    /// @brief Mark in this and the next physical block that this block is free
    void mark_as_free() noexcept {
        this->set_free_bit();
        this->set_end_tag();
        Block* next_block{this->next_physical_block()};
        next_block->set_previous_free_bit();
    }

    /// @brief Mark in this and the next physical block that this block is in use
    void mark_as_used() noexcept {
        this->unset_free_bit();
        Block* next_block{this->next_physical_block()};
        next_block->unset_previous_free_bit();
    }

    /// @brief Merge the next physical block into this
    void merge() noexcept {
        Block* next_block{this->next_physical_block()};
        next_block->integrity_tag_ = 0UL;
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        this->block_size_ += USED_BLOCK_HEADER_SIZE + next_block->get_size();
        this->set_end_tag();
    }

    /// @brief Split the memory block into two
    /// @param size Resulting size of the first block
    /// @return Pointer to a block containing the rest of the memory
    Block* split(const std::size_t size) noexcept {
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        Block* new_block{this->block_at_offset(USED_BLOCK_HEADER_SIZE + size)};
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        std::size_t new_block_size{this->get_size() - size - USED_BLOCK_HEADER_SIZE};

        this->set_size(size);
        new_block->set_unmasked_size(new_block_size);
        new_block->set_tag();
        new_block->set_end_tag();

        new_block->set_free_bit();

        return new_block;
    }

    /// @brief Return pointer to the managed memory area
    /// @return Pointer to beginning of managed memory area
    void* memory_ptr() noexcept {
        // coverity[autosar_cpp14_m5_0_15_violation] Array indexing is not possible in this case
        return static_cast<void*>(static_cast<std::uint8_t*>(static_cast<void*>(this)) + USED_BLOCK_HEADER_SIZE);
    }
};

/// @brief Like ``std::array<T,N>::at``, but aborts if ``pos`` is not within the range of the container.
/// @tparam T element type
/// @tparam N the number of elements in the array
/// @param array std::array container
/// @param pos position of the element to return 
/// @return Reference to the requested element.
template <typename T, std::size_t N>
auto At(const std::array<T,N> & array, typename std::array<T,N>::size_type pos) -> typename std::array<T,N>::const_reference {
    static_assert(N>0U,"[core-types][internal::TLSF::At][FATAL] Array of size zero are not supported.");
    if(pos >= array.size()) {
         ara::core::Abort("[core-types][internal::TLSF::At][FATAL] Array access out of range.");
    } else {
        return array[pos];
    }
}

/// @brief Like ``std::array<T,N>::at``, but aborts if ``pos`` is not within the range of the container.
/// @tparam T element type
/// @tparam N the number of elements in the array
/// @param array std::array container
/// @param pos position of the element to return 
/// @return Reference to the requested element.
template <typename T, std::size_t N>
auto At(std::array<T,N> & array, typename std::array<T,N>::size_type pos) -> typename std::array<T,N>::reference {
    static_assert(N>0U,"[core-types][internal::TLSF::At][FATAL] Array of size zero are not supported.");
    if(pos >= array.size()) {
         ara::core::Abort("[core-types][internal::TLSF::At][FATAL] Array access out of range.");
    } else {
        return array[pos];
    }
}

}  // namespace internal

/// @brief TLSF control structure. This class is responsible for all the TLSF bookkeeping
/// keeping track of which blocks are free, handing out requested memory and correctly
/// inserting freed blocks into the pool again
/// @warning Do not use the public functions. This API is not intended for direct use by the user. 
// TODO: Redesign so that the user cannot use the API. The Control API should only be used by malloc and free.
class Control final {
   public:
    Control() = default;
    Control(Control&&) = default;
    Control(const Control&) = delete;
    Control& operator=(Control&&) = default;
    Control& operator=(const Control&) = delete;
    ~Control() = default;

    /// @brief Returns a free block which has at least the provided FLI and SLI
    /// @param[out] fl Minimum value of FLI of the free block
    /// @param[out] sl Minimum value of SLI of the free block
    /// @return Pointer to the first block in the corresponding linked list
    internal::Block* find_suitable_block(std::size_t& fl, std::size_t& sl) const {
        // Mask out all bits of the second level bitmap which are lower than sl
        std::size_t bitmap_tmp{internal::At(this->second_level_bitmap_, fl) & (~0UL << sl)};
        if (bitmap_tmp != 0UL) {
            // If any bits are still 1, the least significant of those is the second level index
            sl = internal::generic_ffs(bitmap_tmp);
        } else {
            // This means that for the given FLI, there are no free blocks large enough to accommodate the requested size
            // Thus find the lowest FLI > fl for which there are free blocks
            // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
            bitmap_tmp = this->first_level_bitmap_ & (~0UL << (fl + 1UL));
            if (bitmap_tmp == 0UL) {
                // There are no free blocks large enough to accommodate the request
                return nullptr;
            }
            // coverity[assignment] Function returns nullptr before accessing the array, in case of fl > REAL_FLI - 1. This is covered by tests.
            fl = internal::generic_ffs(bitmap_tmp);
            // coverity[overrun] Function returns nullptr before accessing the array, in case of fl > REAL_FLI - 1. This is covered by tests.
            sl = internal::generic_ffs(internal::At(this->second_level_bitmap_, fl));
        }
        // coverity[overrun] Function returns nullptr before accessing the array, in case of fl > REAL_FLI - 1. This is covered by tests.
        return internal::At(internal::At(this->free_blocks_, fl), sl);
    }

    /// @brief Initializes a new block in the given memory area and adds it to the pool
    /// @note The memory pool size has to be a multiple of max_align. Be also aware that (on a 64 bit system) 32
    /// bytes are needed for initialization of the initial data structures. In general, each allocation can
    /// lead to the creation of a new memory block, which needs to use USED_BLOCK_HEADER_SIZE bytes to store meta information,
    /// so the size given is not the actual usable size of the memory pool.
    /// The amount of memory needed for overhead is difficult to predict, since it depends on actual usage.
    /// As a VERY rough starting point on how large the pool should be, use the formula
    /// Pool size in bytes = 1.03 * maximum number of allocated objects / 10 * sizeof(largest allocated object)
    /// If this is not sufficient, tests are necessary to find out how much memory is actually needed
    /// @warning The size of the memory area cannot exceed 4227858432 bytes. If it does, the function will abort.
    /// @param mem_area Pointer to the memory area to be used
    /// @param size Size of the memory area
    void initialize_memory(void* mem_area, std::size_t size) {
        if (mem_area == nullptr) {
            // coverity[autosar_cpp14_a15_5_2_violation] expected behavior
            Abort("[core-types][internal::TLSF::Control][FATAL] initialize_memory() - pointer to memory region is nullptr");
        }
        // RULECHECKER_comment(1, 1, check_reinterpret_cast_extended, "Casting void* to uintptr_t is well-defined", true)
        if (reinterpret_cast<std::uintptr_t>(mem_area) % internal::BLOCK_ALIGN != 0UL) {
            Abort("[core-types][internal::TLSF::Control][FATAL] initialize_memory() - passed memory region is improperly aligned");
        }
        if (size % internal::BLOCK_ALIGN != 0UL) {
            Abort(
                "[core-types][internal::TLSF::Control][FATAL] initialize_memory() - requested block size should be a multiple of alignment");
        }
        if (size < internal::round_up_size(internal::FREE_BLOCK_HEADER_SIZE) + internal::USED_BLOCK_HEADER_SIZE) {
            Abort(
                "[core-types][internal::TLSF::Control][FATAL] initialize_memory() - The memory area must have sufficient capacity to hold the required control structures");
        }
        // Subtract size of both initial headers
        usable_size_ = size - 2UL * internal::USED_BLOCK_HEADER_SIZE;

        // Size of largest block that can be allocated using TLSF
        constexpr std::size_t max_block_size =
            (1UL << (ara::core::tlsf::internal::MAX_FLI)) -
            (1UL << (ara::core::tlsf::internal::MAX_FLI - 1UL)) / ara::core::tlsf::internal::MAX_SLI;
        if (usable_size_ > max_block_size) {
            ara::core::Abort(
                "[core-types][internal::TLSF::Control][FATAL] initialize_memory() - The memory area is too large for the TLSF allocator");
        }

        internal::Block* blk{static_cast<internal::Block*>(mem_area)};
        first_physical_block_ = blk;
        blk->set_unmasked_size(usable_size_);

        stopblock_ = blk->next_physical_block();
        stopblock_->set_unmasked_size(0UL);
        stopblock_->unset_free_bit();
        stopblock_->set_tag();

        blk->mark_as_free();
        blk->unset_previous_free_bit();
        blk->set_tag();

        std::size_t fl;
        std::size_t sl;
        internal::mapping_insert(usable_size_, fl, sl);
        this->insert_block(*blk, fl, sl);
    }

    /// @brief  Gets the size in bytes available for memory operations
    /// @return the size in bytes available for memory operations
    std::size_t get_usable_size() const {
        return usable_size_;
    }

    /// @brief Checks whether the boundary tag of all memory blocks is intact
    /// @return true if all tags are intact, false if not
    bool all_memory_blocks_intact() const {
        internal::Block* block{first_physical_block_};
        while (!block->is_last()) {
            if (!block->block_is_intact()) {
                return false;
            }
            block = block->next_physical_block();
        }
        // If the boundary tag of the stop block at the end was not overwritten, all is well
        return block->block_is_intact();
    }

    /// @brief Remove the first block from the corresponding linked list of free blocks
    /// @param fl FLI of the linked list
    /// @param sl SLI of the linked list
    void remove_head(const std::size_t fl, const std::size_t sl) noexcept {
        auto& arr_elem_of_interest = internal::At(internal::At(this->free_blocks_, fl), sl);

        arr_elem_of_interest = arr_elem_of_interest->get_next_free_ptr();

        if (arr_elem_of_interest != nullptr) {
            arr_elem_of_interest->set_previous_free_ptr(nullptr);
        } else {
            auto& bitmap_elem_of_interest = internal::At(this->second_level_bitmap_, fl);
            bitmap_elem_of_interest &= ~(1UL << sl);
            if (bitmap_elem_of_interest == 0UL) {
                this->first_level_bitmap_ &= ~(1UL << fl);
            }
        }
    }

    /// @brief Inserts a newly freed block at the head of the correct linked list
    /// @param block pointer to the newly freed block
    /// @param fl FLI of the correct linked list
    /// @param sl SLI of the correct linked list
    void insert_block(internal::Block& block, const std::size_t fl, const std::size_t sl) noexcept {
        block.set_previous_free_ptr(nullptr);
        block.set_next_free_ptr(internal::At(internal::At(this->free_blocks_, fl), sl));
        if (block.get_next_free_ptr() != nullptr) {
            block.get_next_free_ptr()->set_previous_free_ptr(&block);
        }
        this->free_blocks_[fl][sl] = &block;
        this->first_level_bitmap_ |= (1UL << fl);
        internal::At(this->second_level_bitmap_, fl) |= (1UL << sl);
    }

    /// @brief Merges the previous physical block to block if free
    /// @param block  pointer to block
    /// @return pointer to the block passed to the function, or pointer to the previous physical block if it was merged
    internal::Block* merge_prev(internal::Block& block) {
        internal::Block* prev_block{&block};
        // check if previous physical block is free
        if (block.is_previous_free()) {
            std::size_t fl{0UL};
            std::size_t sl{0UL};
            // get pointer to previous physical block
            prev_block = block.previous_physical_block();
            // calculate which list it belongs to
            internal::mapping_insert(prev_block->get_size(), fl, sl);
            // remove block from it's list
            remove_block(*prev_block, fl, sl);
            // merge blocks
            prev_block->merge();
        }

        return prev_block;
    }

    /// @brief Merges the next physical block to block if free
    /// @param block pointer to block
    /// @return pointer to the block passed to the function
    internal::Block* merge_next(internal::Block& block) {
        internal::Block* next_block{&block};
        // check if the next physical block is free
        if (block.is_next_free()) {
            std::size_t fl{0UL};
            std::size_t sl{0UL};
            // get pointer to next physical block
            next_block = block.next_physical_block();
            // calculate which list it belongs to
            internal::mapping_insert(next_block->get_size(), fl, sl);
            // remove block from it's list
            remove_block(*next_block, fl, sl);
            // merge blocks
            block.merge();
        }
        return &block;
    }

    /// @brief Checks whether a given block is managed by this Control instance
    /// @param block pointer to a block
    /// @return true if this Control manages the block, false if not
    bool is_managed_block(internal::Block* block) {
        return std::greater_equal<void*>{}(static_cast<void*>(block), static_cast<void*>(first_physical_block_)) &&
               std::less<void*>{}(static_cast<void*>(block), static_cast<void*>(stopblock_));
    }

   private:
    /// @brief Updates the control members
    /// @param block pointer to block to be removed
    /// @param fl FLI of the linked list the block belongs to
    /// @param sl SLI of the linked list the block belongs to
    void update_control(internal::Block& block, const std::size_t fl, const std::size_t sl) {
        // adjust control
        // check if block was the head of a list
        if (internal::At(internal::At(this->free_blocks_, fl), sl) == &block) {
            // insert new list head into matrix
            this->free_blocks_[fl][sl] = block.get_next_free_ptr();
        } else {
            return;
        }

        // check if the new list head is the end of the list
        if (this->free_blocks_[fl][sl] == nullptr) {
            // clear bit at sl in second_level_bitmap
            internal::At(this->second_level_bitmap_, fl) &= ~(1UL << sl);
            // check if all blocks are freed
            if (internal::At(this->second_level_bitmap_, fl) == 0UL) {
                // clear bit at fl in first_level_bitmap
                this->first_level_bitmap_ &= ~(1UL << fl);
            }
        }
    }

    /// @brief Removes a given free block from its doubly linked list
    /// @param block pointer to block to be removed
    /// @param fl FLI of the linked list the block belongs to
    /// @param sl SLI of the linked list the block belongs to
    void remove_block(internal::Block& block, const std::size_t fl, const std::size_t sl) {
        // adjust list
        if (block.get_next_free_ptr() != nullptr) {
            block.get_next_free_ptr()->set_previous_free_ptr(block.get_previous_free_ptr());
        }

        if (block.get_previous_free_ptr() != nullptr) {
            block.get_previous_free_ptr()->set_next_free_ptr(block.get_next_free_ptr());
        }

        update_control(block, fl, sl);

        block.set_next_free_ptr(nullptr);
        block.set_previous_free_ptr(nullptr);
    }

   private:
    std::size_t usable_size_{0UL};
    internal::Block* first_physical_block_{nullptr};
    internal::Block* stopblock_{nullptr};
    std::size_t first_level_bitmap_{0UL};
    std::array<std::size_t, internal::REAL_FLI> second_level_bitmap_{};
    std::array<std::array<internal::Block*, internal::MAX_SLI>, internal::REAL_FLI> free_blocks_{};
};

/// @brief Creates a new TLSF control structure and initializes the memory to be usable by tlsf::malloc/tlsf::free
/// @note The beginning of the memory pool will be used to accommodate the control structure (sizeof(Control) bytes).
/// Apart from that, the memory pool size has to be a multiple of max_align. Be also aware that (on a 64 bit system) 32
/// bytes are needed for initialization of the initial data structures. In general, each allocation can
/// lead to the creation of a new memory block, which needs to use USED_BLOCK_HEADER_SIZE bytes to store meta information,
/// so the size given is not the actual usable size of the memory pool.
/// The amount of memory needed for overhead is difficult to predict, since it depends on actual usage.
/// As a VERY rough starting point on how large the pool should be, use the formula
/// Pool size in bytes = sizeof(Control) + 1.03 * maximum number of allocated objects / 10 * sizeof(largest allocated object)
/// If this is not sufficient, tests are necessary to find out how much memory is actually needed
/// @param mem_ptr pointer to a free memory area
/// @param size size of the memory area to be used
/// @return Reference to the newly created control structure
Control& create_from_memory_pool(void* mem_ptr, std::size_t size);

/// @brief Allocate memory using the given TLSF control structure
/// @param size Number of bytes to allocate
/// @param ctrl TLSF control structure
/// @note Will abort if there is no memory block large enough to fulfill the request
/// @return Pointer to allocated memory
void* malloc(std::size_t size, Control& ctrl);

/// @brief Frees memory using the given TLSF control structure
/// @param ptr Pointer to memory to be freed
/// @note Will abort if memory corruption is detected
/// @param ctrl TLSF control structure
void free(void* ptr, Control& ctrl);

}  // namespace tlsf
}  // namespace core
}  // namespace ara

#endif
