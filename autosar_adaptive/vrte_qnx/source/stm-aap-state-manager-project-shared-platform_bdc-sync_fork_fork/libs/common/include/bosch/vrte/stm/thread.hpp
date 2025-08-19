//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/thread.hpp
/// @brief     CThread class as facade for exm::Thread/std::thread
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_THREAD_HPP_INCLUDED
#define BOSCH_VRTE_STM_THREAD_HPP_INCLUDED

#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <functional>
#include <memory>

namespace bosch
{
namespace vrte
{
namespace stm
{

class CThread
{
public:
    /// @brief Constructor
    /// @param f_ref       Reference for thread configuration.
    /// @param f_name      Thread name.
    /// @param f_doLogging Flag to control to print DLT logs at the start, abort or expiration of the timer.
    CThread(const String& f_ref, const String& f_name, bool f_doLogging = true);

    /// @brief Destructor
    /// Will join a running thread.
    virtual ~CThread();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CThread);

    /// @brief Start thread.
    /// @param f_fnc    Thread function.
    /// @return         true if thread started successfully.
    bool start(std::function<void()> f_fnc);

    /// @brief Check if thread is running.
    /// @return         true if thread is running.
    bool isRunning() const;

    /// @brief Join thread.
    void join();

private:
    String m_ref;
    String m_name;
    bool   m_doLogging = false;

    struct ThreadData;
    std::shared_ptr<ThreadData> m_pimpl{};
};

}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // #ifndef BOSCH_VRTE_STM_THREAD_HPP_INCLUDED
