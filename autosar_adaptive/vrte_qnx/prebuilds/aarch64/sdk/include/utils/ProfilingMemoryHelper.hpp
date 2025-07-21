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
/// @file      ProfilingMemoryHelper.hpp
/// @brief     Helper class to be used to analyze the use-case specific memory needs for memory pools.
///            As it uses heap allocation, it must not be used in production code!
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef INC_UTILS_PROFILING_MEMORY_HELPER_HPP
#define INC_UTILS_PROFILING_MEMORY_HELPER_HPP

#include "ara/core/pmr/memory_resource.h"
#include "utils/ExmProfilingMemoryResource.hpp"

namespace exm
{
namespace utils
{

#ifdef __TEST_PROFILING_MEMORY__
/// @brief Singleton helper class to be used to analyze the use-case specific memory needs for memory pools.
class ProfilingMemoryHelper
{
public:
    /// @brief Getter for initializing and return the unique ProfilingMemoryHelper instance.
    static ProfilingMemoryHelper& get()
    {
        static ProfilingMemoryHelper instance;
        return instance;
    }

    /// @brief Getter for accesing the actual profiling_memory_resource member instance.
    ara::core::pmr::memory_resource* get_memory_resource()
    {
        return &m_mem_res;
    }

    /// @brief Method to print the memory statistics
    void PrintMemoryStatistics()
    {
        m_mem_res.print_profiling_statistic();
    }

    /// @brief Deleted copy constructor.
    ProfilingMemoryHelper(const ProfilingMemoryHelper&) = delete;
    /// @brief Deleted move constructor.
    ProfilingMemoryHelper(ProfilingMemoryHelper&&) = delete;

    /// @brief Deleted copy assignment operator.
    ProfilingMemoryHelper& operator=(const ProfilingMemoryHelper&) = delete;
    /// @brief Deleted move assignment operator.
    ProfilingMemoryHelper& operator=(ProfilingMemoryHelper&&) = delete;

private:
    /// @brief Default constructor.
    ProfilingMemoryHelper() = default;
    /// @brief Default destructor.
    ~ProfilingMemoryHelper() = default;
    exm::utils::ExmProfilingMemoryResource m_mem_res;
};
#endif //#ifdef __TEST_PROFILING_MEMORY__

} // namespace utils
} // namespace exm
#endif
