//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_CHECKPOINT_CMD_HPP_INCLUDED
#define RB_CHECKPOINT_CMD_HPP_INCLUDED

#include <cmath>
#include <cstdlib>
#include <memory>
#include <sstream>

#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/saf/ted/rb_ted_command.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

/// @brief Implements a Checkpoint Report for TED command queue
/// @tparam T The template type of ara::phm::SupervisedEntity
template <typename T>
class CheckpointCmd : public ted::ICommand
{
public:
    /// @brief Use this indirection to delay SupervisedEntity instantiation due to cyclic dependency to ExM
    /// This function creates a SupervisedEntity, given an instance specifier
    using SupEntityCreator = std::function<std::shared_ptr<ara::phm::SupervisedEntity<T>>(const ara::core::String&)>;

    /// @brief Constructor
    /// @param [in] se The SupervisedEntity creator function
    /// @param [in] checkpointId The id of the checkpoint to report
    /// @param [in] instanceSpecifier The instance specifier of the SupervisedEntity
    CheckpointCmd(SupEntityCreator se, uint32_t checkpointId, const ara::core::String& instanceSpecifier) :
        m_getSupervisedEntity(std::move(se)), m_checkpointId(checkpointId), m_instanceSpecifier(instanceSpecifier)
    {
        std::stringstream name;
        name << "Checkpoint (Instance: ";
        name << m_instanceSpecifier;
        name << ")";
        m_name = name.str();
        supervisedEntity_p = m_getSupervisedEntity(m_instanceSpecifier);
    }

    /// @brief Create SupervisedEntity (if not already created) and report checkpoint
    void execute() override
    {
        supervisedEntity_p->ReportCheckpoint(static_cast<T>(m_checkpointId));
    }

    /// @copydoc ICommand::getName()
    const char* getName() const override
    {
        return m_name.c_str();
    }

private:
    SupEntityCreator m_getSupervisedEntity;
    std::shared_ptr<ara::phm::SupervisedEntity<T>> supervisedEntity_p;
    uint32_t m_checkpointId;
    const ara::core::String m_instanceSpecifier;
    ara::core::String m_name;
};

/// @brief Stress the cpu for given amount of time
/// @details This is used to avoid giving up the CPU voluntarily and force preemption of the thread for testing
class BusyWaitCmd : public ted::ICommand
{

public:
    /// @brief Constructor
    /// @param[in] delayInMs The delay in ms to spin on the CPU
    explicit BusyWaitCmd(uint32_t delayInMs) : m_delayInMs(delayInMs)
    {
        std::stringstream name;
        name << "BusyWait ";
        name << delayInMs;
        name << "ms";
        m_name = name.str();
    }

    /// @brief Stress the CPU for the configured amount of time
    void execute() override
    {
        const auto start = std::chrono::steady_clock::now();
        auto end = std::chrono::steady_clock::now();
        do
        {
            // waste some cpu time
            for (int i = 0; i < 10000; i++)
            {
                (void)std::sqrt(std::rand());
            }
            end = std::chrono::steady_clock::now();
        } while (std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() < m_delayInMs);
        std::cout << "Busy waiting done for "
                  << std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count() << "ms" << std::endl;
    }

    /// @copydoc ICommand::getName()
    const char* getName() const override
    {
        return m_name.c_str();
    }

private:
    uint32_t m_delayInMs;
    ara::core::String m_name;
};

}  // namespace phm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
