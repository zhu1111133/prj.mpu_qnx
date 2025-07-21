//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/semaphore.hpp
/// @brief     stm semaphore header
/// @copyright Robert Bosch GmbH 2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SEMAPHORE_HPP_INCLUDED
#define BOSCH_VRTE_STM_SEMAPHORE_HPP_INCLUDED

#include "bosch/vrte/stm/utilitymacros.hpp"
#include <condition_variable>
#include <cstdint>
#include <mutex>

namespace bosch
{
namespace vrte
{
namespace stm
{

class Semaphore
{
public:
    /// @brief Constructor
    /// @param f_count        initial value of semaphore
    Semaphore(int32_t f_count = 0);
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(Semaphore);
    /// @brief release semaphore
    void release();
    /// @brief acquire semaphore
    void acquire();
    /// @brief acquire semaphore
    /// @param f_timeout       timeout until acquire should be done.
    /// @return true -> acquire succeeded, false -> timeout reached
    bool acquire(const std::chrono::milliseconds& f_timeout);

private:
    /// @brief mutex for sync
    std::mutex m_mutex;
    /// @brief conditional variable for sync
    std::condition_variable m_condition;
    /// @brief counter
    int32_t m_count;
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SEMAPHORE_HPP_INCLUDED
