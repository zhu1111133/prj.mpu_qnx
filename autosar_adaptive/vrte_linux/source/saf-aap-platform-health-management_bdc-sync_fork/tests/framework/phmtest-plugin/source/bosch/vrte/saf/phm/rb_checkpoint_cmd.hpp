//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_CHECKPOINT_CMD_HPP_INCLUDED
#define RB_CHECKPOINT_CMD_HPP_INCLUDED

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
    }

    /// @brief Create SupervisedEntity (if not already created) and report checkpoint
    void execute() override
    {
        auto se = m_getSupervisedEntity(m_instanceSpecifier);
        se->ReportCheckpoint(static_cast<T>(m_checkpointId));
    }

    /// @copydoc ICommand::getName()
    const char* getName() const override
    {
        return m_name.c_str();
    }

private:
    SupEntityCreator m_getSupervisedEntity;
    uint32_t m_checkpointId;
    const ara::core::String m_instanceSpecifier;
    ara::core::String m_name;
};

}  // namespace phm
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
