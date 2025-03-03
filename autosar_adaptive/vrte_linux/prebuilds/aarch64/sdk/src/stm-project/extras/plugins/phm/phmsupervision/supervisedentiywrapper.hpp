//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/phm/phmsupervision/supervisedentiywrapper.hpp
/// @brief     Header and implementation of CSupervisedEntityWrapper class
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef SUPERVISEDENTIYWRAPPER_HPP_INCLUDED
#define SUPERVISEDENTIYWRAPPER_HPP_INCLUDED

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/logging.hpp"

#include "isupervisedentiywrapper.hpp"

#include "ara/core/instance_specifier.h"
#include "ara/phm/supervised_entity.h"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <map>
#include <memory>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/// @brief: This class implements the CISupervisedEntityWrapper interface. It creates object of
/// ara::phm::SupervisedEntity class and implements reportCheckpoint() function.
template <typename _TCheckpoint> class CSupervisedEntityWrapper : public CISupervisedEntityWrapper
{

public:
    /// @brief: Constructor
    /// @param[in] f_instanceSpecifier: Instance specifier used to create an instance of ara::phm::SupervisedEntity
    /// class
    /// @param[in] f_eventToCheckpointMap: Map of internal events to defined checkpoints
    CSupervisedEntityWrapper(ara::core::InstanceSpecifier       f_instanceSpecifier,
                             std::map<uint64_t, _TCheckpoint>&& f_eventToCheckpointMap)
    {
        m_supervisedEntity     = std::make_shared<ara::phm::SupervisedEntity<_TCheckpoint>>(f_instanceSpecifier);
        m_eventToCheckpointMap = std::move(f_eventToCheckpointMap);
    }

    // Deleted copy and move constructors and assignment operators
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CSupervisedEntityWrapper);

    /// @brief: Implementation of reportCheckpoint function. This function invokes ReportCheckpoint on the
    /// supervisedEntity object based on the event to checkpoint mapping
    /// @param[in] f_event: Event on which checkpoint to be reported
    void reportCheckpoint(uint64_t f_event) override
    {
        auto iter = m_eventToCheckpointMap.find(f_event);
        if (m_eventToCheckpointMap.end() != iter)
        {
            m_supervisedEntity->ReportCheckpoint(iter->second);
        }
    }

    /// @brief: This methods extracts all the keys from the config map (all events). This info is required to configure
    /// the reporter plugin
    /// @returns vector of configured events
    std::vector<uint64_t> getKeysFromConfigMap() const
    {
        std::vector<uint64_t> keys;
        for (const auto& iterPair : m_eventToCheckpointMap)
        {
            keys.push_back(iterPair.first);
        }
        return keys;
    }

protected:
    //! Object of ara::phm::SupervisedEntity class
    std::shared_ptr<ara::phm::SupervisedEntity<_TCheckpoint>> m_supervisedEntity;

private:
    //! Map of internal events to checkpoints
    std::map<uint64_t, _TCheckpoint> m_eventToCheckpointMap;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // SUPERVISEDENTIYWRAPPER_HPP_INCLUDED
