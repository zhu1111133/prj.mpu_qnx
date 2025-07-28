//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//******************************************************************************
//* @file        json_memory.h
//* @brief       json parser memory
//*
//* @swcomponent json_parser
//*******************************************************************************/

#ifndef JSON_MEMORY_H_23849784978432
#define JSON_MEMORY_H_23849784978432
#include <memory>
#include <limits>

namespace bosch
{
namespace vrte
{
namespace json
{

/**
 * @brief simple, stack like memory management class
 *
 */

class JsonMemory final
{
public:
    /**
     * @brief alignment definition. this one is needed because a class must be allocated at aligned addresses
     */
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: This value is used subsequently.
    static constexpr const uintptr_t ALIGNMENT { 8U };
    /**
     * @brief calculate an aligned address value from the given address
     * @param[in] mem : pointer of the memory
     * @param[in] mem_size : memory size
     * @return aligned pointer value
     */
    static inline void* get_aligned_mem(void* mem, size_t mem_size) noexcept
    {
        size_t max_rest { ALIGNMENT - 1U };
        if ((std::numeric_limits<uint64_t>::max() - max_rest) < mem_size)
        {
            return nullptr;
        }
        size_t space { mem_size + max_rest };
        return std::align(ALIGNMENT, mem_size, mem, space);
    }
    /**
     * @brief constructor
     * @param[in] size : size of the memory that should be handled
     * @param[in] memory : pointer of the memory
     */

    JsonMemory(size_t size, void* memory)
        : m_start_of_memory(static_cast<uint8_t*>(memory))
        // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic required by current design
        , m_end_of_memory(static_cast<uint8_t*>(memory) + size)
        , m_current_memory(static_cast<uint8_t*>(memory))
    {
        uint8_t* memory_ptr_value { static_cast<uint8_t*>(get_aligned_mem(m_current_memory, size)) };
        if (memory_ptr_value == nullptr)
        {
            // make memory unusable
            m_current_memory = m_end_of_memory;
        }
        else
        {
            if (memory_ptr_value <= m_end_of_memory)
            {
                m_current_memory = memory_ptr_value;
            }
            else
            {
                // make memory unusable
                m_current_memory = m_end_of_memory;
            }
        }
    }
    /**
     * @brief use copy constructor is forbidden
     */
    JsonMemory(const JsonMemory&) = delete;
    /**
     * @brief use of assignment is forbidden
     */
    JsonMemory& operator=(const JsonMemory&) = delete;
    /**
     * @brief set the pointer to free memory area to given pointer
     * @param[in] old_memory : pointer to the memory
     * @return "true" -> success
     */
    inline bool set_old_memory(void* old_memory) noexcept
    {
        if (old_memory >= m_current_memory || old_memory < m_start_of_memory)
        {
            return false;
        }
        m_current_memory = static_cast<uint8_t*>(old_memory);
        return true;
    }
    /**
     * @brief increment the pointer of free memory by one
     * @return "true" -> success
     */
    inline bool increment() noexcept
    {
        if (m_current_memory < m_end_of_memory)
        {
            // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic required by current design
            ++m_current_memory;
            return true;
        }
        return false;
    }
    /**
     * @brief allocate memory for an object
     * @param[in] T : class to reserve memory
     * @return "nullptr" -> failure
     */
    template <class T>
    void* allocate() noexcept
    {
        T* memory { nullptr };
        uint8_t* memory_ptr_value { static_cast<uint8_t*>(get_aligned_mem(m_current_memory, sizeof(T))) };
        if (memory_ptr_value != nullptr)
        {
            // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic required by current design
            if (memory_ptr_value + sizeof(T) <= m_end_of_memory)
            {
                m_current_memory = memory_ptr_value;
                // RULECHECKER_comment(1, 1, check_reinterpret_cast, "It is not possible to change to an implementation that does not use casting.", true)
                memory = reinterpret_cast<T*>(m_current_memory);
                // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic required by current design
                m_current_memory += sizeof(T);
            }
        }
        return memory;
    }
    /**
     * @brief get current free memory
     * @return current free memory
     */
    inline void* current_memory() noexcept { return m_current_memory; }

private:
    uint8_t* m_start_of_memory; /**< start of handled memory */
    uint8_t* m_end_of_memory;   /**< end of handled memory */
    uint8_t* m_current_memory;  /**< current pointer to free area */
};

}
}
}

#endif
