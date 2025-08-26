// =================================================================================================
//  C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// Copyright (c) [2023-2024] by Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =================================================================================================

#include <ara/core/pmr/internal/tlsf.h>

namespace ara {
namespace core {
namespace tlsf {

namespace internal {

void mapping_insert(std::size_t size, std::size_t& fl, std::size_t& sl) {
    if (size < SMALL_BLOCK_SIZE) {
        fl = 0UL;
        sl = size / BLOCK_ALIGN;
    } else {
        // size >= SMALL_BLOCK_SIZE
        fl = generic_fls(size);  // generic_fls(SMALL_BLOCK_SIZE, max(std::size_t)) -> [9,63]
        // This will mask out all bits except the MAX_SLI_LOG2 bits immediately after the
        // most significant set bit (Shift out the less significant bits, then subtract MAX_SLI to remove the highest set bit)
        // (fl - MAX_SLI_LOG2) in [4, MAX_FLI-5] -> operation is a positive number
        // size is grater then (fl - MAX_SLI_LOG2)
        // (size >> (fl - MAX_SLI_LOG2)) [32,63] -> (size >> (fl - MAX_SLI_LOG2)) is grater then or equal MAX_SLI
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        sl = (size >> (fl - MAX_SLI_LOG2)) - MAX_SLI;  // sl in [0,31]
        // We use REAL_FLI (not MAX_FLI) to determine the amount of linked lists and second level bitmaps,
        // so we need to subtract the offset again to get the correct first level index
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        fl -= FLI_OFFSET - 1UL;  // fl in [1,55]
    }
}

void mapping_search(std::size_t size, std::size_t& fl, std::size_t& sl) {
    if (size < SMALL_BLOCK_SIZE) {
        fl = 0UL;
        sl = size / BLOCK_ALIGN;
    } else {
        // generic_fls(SMALL_BLOCK_SIZE, max(std::size_t)) -> [9,63]
        // (generic_fls(size) - MAX_SLI_LOG2) in [4, 59]
        // (1UL << (generic_fls(size) - MAX_SLI_LOG2)) in [15, 576460752303423487]
        size += (1UL << (generic_fls(size) - MAX_SLI_LOG2)) - 1UL;  // size in [527,size+576460752303423487]
        fl = generic_fls(size);                                     // fl in [9, 63]
        // This will mask out all bits except the MAX_SLI_LOG2 bits immediately after the
        // most significant set bit (Shift out the less significant bits, then subtract MAX_SLI to remove the highest set bit)
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        sl = (size >> (fl - MAX_SLI_LOG2)) - MAX_SLI;  // sl in [0,31]
        // We use REAL_FLI (not MAX_FLI) to determine the amount of linked lists and second level bitmaps,
        // so we need to subtract the offset again to get the correct first level index
        // coverity[autosar_cpp14_a4_7_1_violation] algorithmically not possible, guaranteed by caller
        fl -= FLI_OFFSET - 1UL;  // fl in [1,55]
    }
}

}  // namespace internal

Control& create_from_memory_pool(void* mem_ptr, std::size_t size) {
    if (mem_ptr == nullptr) {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior, program is terminated if a non-recoverable error condition occurs.
        Abort("[core-types][pmr::TLSF][FATAL] create_from_memory_pool() - passed pointer to memory region is a nullptr");
    }
    if (size < internal::round_up_size(sizeof(Control)) + sizeof(internal::Block)) {
        // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior, program is terminated if a non-recoverable error condition occurs.
        Abort(
            "[core-types][pmr::TLSF][FATAL] create_from_memory_pool() - Requires a large enough memory pool to hold the control structure and memory blocks");
    }
    // After the end of the control structure, padding bytes might have to be added to ensure proper alignment
    // of the memory area, which decreases the effective usable size
    std::size_t usable_size{internal::round_down_size(size - sizeof(Control))};
    Control* c{new (mem_ptr) Control()};
    // coverity[autosar_cpp14_a15_5_2_violation] Expected behavior, program is terminated if a non-recoverable error condition occurs.
    c->initialize_memory(
        // coverity[autosar_cpp14_m5_0_15_violation] Array indexing is not possible in this case
        static_cast<void*>(static_cast<std::uint8_t*>(mem_ptr) + internal::round_up_size(sizeof(Control))),
        usable_size);
    return *c;
}

void* malloc(std::size_t size, Control& ctrl) {
    if (size >= (std::numeric_limits<std::size_t>::max() - internal::BLOCK_ALIGN)) {
        Abort("[core-types][pmr::TLSF][FATAL] malloc() - Requested size is too large");
    }
    // This line guarantees that no underflows can occur in the called functions
    size = size < internal::SMALLEST_BLOCK_SIZE
               ? internal::SMALLEST_BLOCK_SIZE
               : internal::round_up_size(size);  //size in [32, internal::round_up_size(size)]

    // This check guarantees that no overflows can occur in the called functions
    // The size in bytes available for memory operations will not exceed
    // std::numeric_limits<std::size_t>::max() = 18446744073709551616 bytes (18446744073,709552765GB) in a forseeable future.
    if (size > ctrl.get_usable_size()) {
        Abort("[core-types][pmr::TLSF][FATAL] malloc() - The request exceeds memory managed by the control structure");
    }

    std::size_t fl;
    std::size_t sl;
    internal::mapping_search(size, fl, sl);
    ara::core::tlsf::internal::Block* free_block{ctrl.find_suitable_block(fl, sl)};
    if (free_block == nullptr) {
        Abort("[core-types][pmr::TLSF][FATAL] malloc() - No large enough memory block available to satisfy request");
    }
    if (!free_block->block_is_intact()) {
        // TODO: Add a unique ID to ctrl so that it's clear which
        // control structure gets corrupted? print address?
        // What would be the most helpful be here?
        Abort("[core-types][pmr::TLSF][FATAL] malloc() - Memory corruption detected");
    }

    ctrl.remove_head(fl, sl);

    if (free_block->get_size() - size > sizeof(internal::Block)) {
        ara::core::tlsf::internal::Block* new_free_block{free_block->split(size)};
        internal::mapping_insert(new_free_block->get_size(), fl, sl);
        ctrl.insert_block(*new_free_block, fl, sl);
    }
    free_block->mark_as_used();
    return free_block->memory_ptr();
}

void free(void* ptr, Control& ctrl) {
    if (ptr == nullptr) {
        return;
    }

    internal::Block* blk{static_cast<internal::Block*>(
        // coverity[autosar_cpp14_m5_0_15_violation] Array indexing is not possible in this case
        static_cast<void*>(static_cast<std::uint8_t*>(ptr) - internal::USED_BLOCK_HEADER_SIZE))};

    if (!ctrl.is_managed_block(blk)) {
        Abort("[core-types][pmr::TLSF][FATAL] free() - Pointer to be freed is not managed by this memory pool");
    }

    if (!blk->block_is_intact()) {
        // TODO: Add a unique ID to ctrl so that it's clear which
        // control structure gets corrupted? print address?
        // What would be the most helpful be here?
        Abort("[core-types][pmr::TLSF][FATAL] free() - Memory corruption detected");
    }

    std::size_t fl{0UL};
    std::size_t sl{0UL};

    ara::core::tlsf::internal::Block* merged_block{ctrl.merge_prev(*blk)};
    merged_block = ctrl.merge_next(*merged_block);
    internal::mapping_insert(merged_block->get_size(), fl, sl);
    ctrl.insert_block(*merged_block, fl, sl);

    merged_block->set_end_tag();
    merged_block->set_free_bit();

    merged_block = merged_block->next_physical_block();
    merged_block->set_previous_free_bit();
}

}  // namespace tlsf
}  // namespace core
}  // namespace ara
