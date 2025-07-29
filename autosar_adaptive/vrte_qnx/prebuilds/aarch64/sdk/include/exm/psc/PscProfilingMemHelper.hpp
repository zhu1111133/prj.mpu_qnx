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
/// @file      PscProfilingMemHelper.hpp
/// @brief     Helper class to be used to analyze the use-case specific memory needs for psc memory pool.
///            As it uses heap allocation, it must not be used in production code!
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Laura Strizu
//====================================================================================

#ifndef PSC_PROFILING_MEM_HELPER_HPP
#define PSC_PROFILING_MEM_HELPER_HPP

#include "ara/core/pmr/memory_resource.h"
#include "utils/ExmProfilingMemoryResource.hpp"

namespace exm
{
namespace psc
{

#ifdef __TEST_PROFILING_MEMORY__
/// @brief Singleton helper class to be used to analyze the use-case specific memory needs for memory pools.
class PscProfilingMemHelper
{
    public:

    /// @brief Getter for initializing and return the unique PscProfilingMemHelper instance.
    static PscProfilingMemHelper& get() {
        static PscProfilingMemHelper instance;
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
    PscProfilingMemHelper(const PscProfilingMemHelper&) = delete;
    /// @brief Deleted move constructor.
    PscProfilingMemHelper(PscProfilingMemHelper&&) = delete;

    /// @brief Deleted copy assignment operator.
    PscProfilingMemHelper& operator=(const PscProfilingMemHelper&) = delete;
    /// @brief Deleted move assignment operator.
    PscProfilingMemHelper& operator=(PscProfilingMemHelper&&) = delete;

    private:
    /// @brief Default constructor.
    PscProfilingMemHelper() = default;
    /// @brief Default destructor.
    ~PscProfilingMemHelper() = default;
    exm::utils::ExmProfilingMemoryResource m_mem_res;
};
#endif //#ifdef __TEST_PROFILING_MEMORY__

} // namespace psc
} // namespace exm
#endif
