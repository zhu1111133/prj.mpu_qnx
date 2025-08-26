//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/phm/phmsupervision/phmreporter.hpp
/// @brief     Header of CPhmReporter class
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef PHMREPORTER_HPP_INCLUDED
#define PHMREPORTER_HPP_INCLUDED

#include "supervisedentiywrapper.hpp"

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// forward declration
class CIEventHandler;

/// @brief: This class implements the logic to report a checkpoint to PHM. STM internal events are mapped to Checkpoints
/// associated with a SupervisedEntity. On receiving a configured event, the checkpoint is looked up and reported to
/// PHM.
class CPhmReporter : public CIExternalInterface
{
public:
    /// @brief:    Constructor
    /// @param[in] f_eh : Event Handler reference
    explicit CPhmReporter(CIEventHandler& f_eh);

    // Deleted copy and move constructors and assignment operators
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmReporter);

    /// @brief:     Default Destructor
    ~CPhmReporter() override;

    /// @brief:    Accept event from other stm components
    /// @param[in] f_event : Event sent by other component
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override;

    /// @brief:    Function to add config elements. This function receives list of events and their associated
    /// SupervisedEntity instance.
    /// @param[in] f_events: List of events
    /// @param[in] f_supervisedEntity: SupervicedEntity instance
    void addConfigElements(const std::vector<uint64_t>&               f_events,
                           std::shared_ptr<CISupervisedEntityWrapper> f_supervisedEntity);

    /// @brief:    Callback function to handle events from EH. This function dispatches the received event to its
    /// corresponding SupervisedEntity instance
    /// @param[in] f_event : Event to be handled
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const std::string& f_data);

private:
    //! Reference to event handler interface
    CIEventHandler& m_eh;
    //! Eventloop object to receive events from EH
    CEventLoop m_events;
    //! Mapping of internal events to an instance of SupervisedEntity
    std::map<uint64_t, std::shared_ptr<CISupervisedEntityWrapper>> m_mapEventToSupervisedEntity;
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // PHMREPORTER_HPP_INCLUDED
