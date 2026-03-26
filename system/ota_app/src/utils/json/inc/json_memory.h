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
// PRQA S 3044 EOF # Pointer-to-integer cast required for memory alignment in pool allocator
// PRQA S 2323, 3030, 3103, 3120, 3705, 4211 EOF # 2323 overriding virtual function; 3030 side-effect expression; 3103 expression result unused; 3120 implicit integer conversion; 3705 pointer arithmetic; 4211 inline function definition in header

namespace bosch
{
namespace bsw
{
namespace swupdate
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
    static constexpr const uintptr_t ALIGNMENT = 8;
    /**
     * @brief calculate an aligned address value from the given address
     * @param[in] mem : pointer of the memory
     * @return aligned pointer value
     */
    static inline uintptr_t get_aligned_mem(void* mem) noexcept
    {
        uintptr_t memory_ptr_value = reinterpret_cast<uintptr_t>(mem);
        memory_ptr_value += (ALIGNMENT - 1);
        memory_ptr_value &= ~(ALIGNMENT - 1);
        return memory_ptr_value;
    }
    /**
     * @brief constructor
     * @param[in] size : size of the memory that should be handled
     * @param[in] memory : pointer of the memory
     */

    JsonMemory(size_t size, void* memory)
        : m_start_of_memory(reinterpret_cast<uint8_t*>(memory))
        , m_end_of_memory(reinterpret_cast<uint8_t*>(memory) + size)
        , m_current_memory(reinterpret_cast<uint8_t*>(memory))
    {
        const uintptr_t memory_ptr_value = get_aligned_mem(m_current_memory);
        if (memory_ptr_value <= reinterpret_cast<uintptr_t>(m_end_of_memory)) {
            m_current_memory = reinterpret_cast<uint8_t*>(memory_ptr_value);
        }
        else {
            // make memory unusable
            m_current_memory = m_end_of_memory;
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
        if (old_memory >= m_current_memory || old_memory < m_start_of_memory) {
            return false;
        }
        m_current_memory = reinterpret_cast<uint8_t*>(old_memory);
        return true;
    }
    /**
     * @brief increment the pointer of free memory by one
     * @return "true" -> success
     */
    inline bool increment() noexcept
    {
        if (m_current_memory < m_end_of_memory) {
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
        T* memory = nullptr;
        const uintptr_t memory_ptr_value = get_aligned_mem(m_current_memory);
        if (memory_ptr_value + sizeof(T) <= reinterpret_cast<uintptr_t>(m_end_of_memory)) {
            m_current_memory = reinterpret_cast<uint8_t*>(memory_ptr_value);
            memory = reinterpret_cast<T*>(m_current_memory);
            m_current_memory += sizeof(T);
        }
        return memory;
    }
    /**
     * @brief get current free memory
     * @return current free memory
     */
    inline void* current_memory() noexcept { return reinterpret_cast<void*>(m_current_memory); }

private:
    uint8_t* m_start_of_memory; /**< start of handled memory */
    uint8_t* m_end_of_memory;   /**< end of handled memory */
    uint8_t* m_current_memory;  /**< current pointer to free area */
};

}  // namespace json
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
