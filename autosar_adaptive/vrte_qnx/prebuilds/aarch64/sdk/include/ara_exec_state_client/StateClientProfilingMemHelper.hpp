//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      StateClientProfilingMemHelper.hpp
/// @brief     Helper class to be used to analyze the use-case specific memory needs for StateClient memory pool.
///            As it uses heap allocation, it must not be used in production code!
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef STATE_CLIENT_PROFILING_MEM_HELPER_HPP
#define STATE_CLIENT_PROFILING_MEM_HELPER_HPP

#include "ara/core/pmr/memory_resource.h"
#include "utils/ExmProfilingMemoryResource.hpp"

namespace ara
{
namespace exec
{

#ifdef __TEST_PROFILING_MEMORY__
/// @brief Singleton helper class to be used to analyze the use-case specific memory needs for memory pools.
class StateClientProfilingMemHelper
{
    public:

    /// @brief Getter for initializing and return the unique StateClientProfilingMemHelper instance.
    static StateClientProfilingMemHelper& get() {
        static StateClientProfilingMemHelper instance;
        return instance;
    }

    /// @brief Getter for accesing the actual profiling_memory_resource member instance.
    ara::core::pmr::memory_resource* get_memory_resource() {
        return &m_mem_res;
    }

    /// @brief Method to print the memory statistics
    void PrintMemoryStatistics()
    {
        m_mem_res.print_profiling_statistic();
    }

    /// @brief Deleted copy constructor.
    StateClientProfilingMemHelper(const StateClientProfilingMemHelper&) = delete;
    /// @brief Deleted move constructor.
    StateClientProfilingMemHelper(StateClientProfilingMemHelper&&) = delete;

    /// @brief Deleted copy assignment operator.
    StateClientProfilingMemHelper& operator=(const StateClientProfilingMemHelper&) = delete;
    /// @brief Deleted move assignment operator.
    StateClientProfilingMemHelper& operator=(StateClientProfilingMemHelper&&) = delete;

    private:
    /// @brief Default constructor.
    StateClientProfilingMemHelper() = default;
    /// @brief Default destructor.
    ~StateClientProfilingMemHelper() = default;
    exm::utils::ExmProfilingMemoryResource m_mem_res;
};
#endif //#ifdef __TEST_PROFILING_MEMORY__

} // namespace exec
} // namespace ara
#endif
