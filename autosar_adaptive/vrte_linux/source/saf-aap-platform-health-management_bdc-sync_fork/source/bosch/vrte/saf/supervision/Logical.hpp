//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
#ifndef LOGICAL_HPP_INCLUDED
#define LOGICAL_HPP_INCLUDED

#include <cstdint>

#include "ara/core/vector.h"
#include "bosch/vrte/saf/common/Observer.hpp"
#include "bosch/vrte/saf/common/TimeSortingBuffer.hpp"
#include "bosch/vrte/saf/ifappl/IfAppl_CheckpointObserver.hpp"
#include "bosch/vrte/saf/logging/PhmLogger.hpp"
#include "bosch/vrte/saf/supervision/ICheckpointSupervision.hpp"
#include "bosch/vrte/saf/supervision/SupervisionCfg.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace supervision
{

/// @brief Logical Supervision
/// @details Logical Supervision contains the logic for health monitoring - Logical supervision
/* RULECHECKER_comment(0, 84, check_source_character_set, "Special character in comment is mandatory\
    due to sphinx-need syntax.", false) */
/// @verbatim embed:rst:leading-slashes
/// The Logical Supervision class contains a sub class GraphElement to create a Checkpoint Graph.
///
/// .. uml::
///
///    class GraphElement {
///        - ifappl::CheckpointObserver& trackedCheckpoint_r
///        - ara::core::Vector<GraphElement*> validNextElements
///        - bool k_isFinalCheckpoint
///        + void addValidNextGraphElement(GraphElement &f_element_r)
///        + CheckpointObserver* getTrackedCheckpoint(void)
///        + bool isFinal(void)
///        + EResult getNextElement(GraphElement*& f_returnElement_pr, const CheckpointObserver& f_checkpoint_r)
///    }
///    GraphElement -> GraphElement
///
/// This way a Checkpoint Graph can be created in two steps:
///     1. Create all GraphElements (each GraphElement represents one Checkpoint)
///     2. Connect GraphElements via addValidNextGraphElement() method
///
/// Example for a configured Graph:
///
/// .. uml::
///
///    object GraphElement_0 {
///        trackedCheckpoint_r: Initial_0
///        validNextElements: [GraphElement_2]
///    }
///    object GraphElement_1 {
///        trackedCheckpoint_r: Initial_1
///        validNextElements: [GraphElement_2]
///    }
///    object GraphElement_2 {
///        trackedCheckpoint_r: Checkpoint_2
///        validNextElements: [GraphElement_3]
///    }
///    object GraphElement_3 {
///        trackedCheckpoint_r: Checkpoint_3
///        validNextElements: [GraphElement_4, GraphElement_5]
///    }
///    object GraphElement_4 {
///        trackedCheckpoint_r: Checkpoint_4
///        validNextElements: [GraphElement_6]
///    }
///    object GraphElement_5 {
///        trackedCheckpoint_r: Checkpoint_5
///        validNextElements: [GraphElement_2]
///    }
///    object GraphElement_6 {
///        trackedCheckpoint_r: Checkpoint_6
///        validNextElements: [GraphElement_7, GraphElement_8]
///    }
///    object GraphElement_7 {
///        trackedCheckpoint_r: Final_7
///        validNextElements: []
///        k_isFinalCheckpoint: True
///    }
///    object GraphElement_8 {
///        trackedCheckpoint_r: Final_8
///        validNextElements: []
///        k_isFinalCheckpoint: True
///    }
///    GraphElement_0 --> GraphElement_2
///    GraphElement_1 --> GraphElement_2
///    GraphElement_2 --> GraphElement_3
///    GraphElement_3 --> GraphElement_5
///    GraphElement_5 -> GraphElement_2
///    GraphElement_3 --> GraphElement_4
///    GraphElement_4 --> GraphElement_6
///    GraphElement_6 --> GraphElement_7
///    GraphElement_6 --> GraphElement_8
///
/// Once a Graph is set up the transitions can then be checked via getNextGraphElement(),
/// which tries to get the next Graph position via a Checkpoint. Either the next position can be found
/// or an error occured.
///
/// The Logical Supervision state machine implementation is a combination of Adaptive Autosar
/// Logical Supervision (correct, incorrect) and Local Supervision requirements (de/activation).
/// The resulting state machine is documented here:
///
///     - :ref:`Logical Supervision - State Machine<supervision-state-machine-overview>`
///
/// @endverbatim
/* RULECHECKER_comment(0, 3, check_multiple_non_interface_bases, "Observable and Observer are tolerated\
    exceptions of this rule.", false) */
class Logical : public ICheckpointSupervision, public saf::common::Observable<Logical>
{
public:
    /// @brief Graph Element
    class GraphElement
    {
    public:
        /// @brief No Default Constructor
        GraphElement() = delete;

        /// @brief Constructor
        /// @param [in] f_checkpoint_r   Tracked Checkpoint
        /// @param [in] f_isFinal        Is Final Checkpoint
        GraphElement(ifappl::CheckpointObserver& f_checkpoint_r, const bool f_isFinal) noexcept;

        /// @brief Default Move Constructor
        /* RULECHECKER_comment(0, 3, check_incomplete_data_member_construction, "Default move constructor is\
        moving all members", false) */
        GraphElement(GraphElement&&) noexcept = default;

        /// @brief No Move Assignment
        GraphElement& operator=(GraphElement&&) = delete;
        /// @brief No Copy Constructor
        GraphElement(const GraphElement&) = delete;
        /// @brief No Copy Assignment
        GraphElement& operator=(const GraphElement&) = delete;

        /// @brief Default Destructor
        virtual ~GraphElement() = default;

        /// @brief Add a valid "next" Graph Element which represents a valid transition.
        /// @param [in] f_element_r      Graph Element to be considered as valid next Graph Element
        void addValidNextGraphElement(GraphElement& f_element_r) noexcept(false);

        ///@brief Get tracked Checkpoint
        ///@return Pointer to tracked CheckpointObserver
        ifappl::CheckpointObserver* getTrackedCheckpoint(void) const noexcept;

        /// @brief Is Final Checkpoint
        /// @return  True    Is Final Checkpoint
        ///         False   Not Final Checkpoint
        bool isFinal(void) const noexcept;

        /// @brief Result possibilities for check graph transition
        enum class EResult : uint8_t
        {
            valid = 0,       // Valid
            validFinal = 1,  // Valid and Final Checkpoint reached (end of Graph)
            error = 2,       // Error
        };

        /// @brief Get next Graph Element
        /// @param [inout] f_returnElement_pr    Pointer of next Graph Element
        /// @param [in] f_checkpoint_r           Checkpoint for Graph transition
        /// @return error                        No valid Graph transition found f_returnElement_pr not modified
        ///         valid                        Valid Graph transition found f_returnElement_pr contains next Element
        ///         validFinal                   Valid Graph transition to Final Checkpoint found f_returnElement_pr
        ///                                      contains Element which represents a Final Checkpoint
        EResult getNextElement(GraphElement*& f_returnElement_pr,
                               const ifappl::CheckpointObserver& f_checkpoint_r) const noexcept;

    private:
        /// @brief Is Final Checkpoint
        const bool k_isFinalCheckpoint{false};

        /// @brief Tracked Checkpoint
        ifappl::CheckpointObserver& trackedCheckpoint_r;

        /// @brief Valid next Graph Elements
        ara::core::Vector<GraphElement*> validNextElements{};
    };

    /// @brief Logical Supervision Graph
    class Graph
    {
    public:
        /// @brief No Default Constructor
        Graph() = delete;

        /// @brief Constructor
        /// @details Both the f_entries_r and f_graphElements_r vector will be moved into the Graph class.
        /// @param [in] f_entries_r          Graph entry points (which reference to Initial Checkpoints)
        /// @param [in] f_graphElements_r    Full Graph
        Graph(ara::core::Vector<GraphElement*>& f_entries_r,
              ara::core::Vector<GraphElement>& f_graphElements_r) noexcept;

        /// @brief Default Move Constructor
        Graph(Graph&&) noexcept = default;

        /// @brief No Move Assignment
        Graph& operator=(Graph&&) = delete;
        /// @brief No Copy Constructor
        Graph(const Graph&) = delete;
        /// @brief No Copy Assignment
        Graph& operator=(const Graph&) = delete;

        /// @brief Default Destructor
        virtual ~Graph() = default;

        /// @brief Check if transition to given checkpoint is valid
        /// @param [in] f_checkpoint_r   Checkpoint for Graph transition
        /// @return                      True: valid transition otherwise False
        bool isValidTransition(const ifappl::CheckpointObserver& f_checkpoint_r) noexcept;

        /// @brief Get latest valid reported checkpoint
        /// @note May be nullptr if graph is not active, check with isActive()
        /// @return Pointer to current graph element
        const GraphElement* getCurrentGraphPosition() const noexcept;

        /// @brief Check if the graph is active, i.e. a valid entrypoint was reported before
        /// @return True if graph is active, false otherwise
        bool isActive() const noexcept;

    private:
        /// @brief Check if given checkpoint is a valid graph entry
        /// @param f_checkpoint_r   Checkpoint for graph entry
        /// @return                 True: valid entry of graph otherwise False
        bool isValidEntry(const ifappl::CheckpointObserver& f_checkpoint_r) noexcept;

        /// @brief Vector of Graph elements
        ara::core::Vector<GraphElement> elements{};

        /// @brief Vector of valid Graph entries
        ara::core::Vector<GraphElement*> entries{};

        /// @brief Graph active status
        bool isGraphActive{false};

        /// @brief Current Graph position
        GraphElement* currentGraphPosition_p{nullptr};
    };

    /// @brief Constructor
    /// @param [in] f_logicalCfg_r  Logical Supervision Configuration
    explicit Logical(const LogicalSupervisionCfg& f_logicalCfg_r) noexcept(false);

    /// @brief Default Move Constructor
    /* RULECHECKER_comment(0, 6, check_copy_in_move_constructor, "There are some const members in the subclasses\
    which leads to invocation of their appropriate copy constructors when move-construct a Logical instance",\
    true_no_defect) */
    /* RULECHECKER_comment(0, 3, check_incomplete_data_member_construction, "Default move constructor is\
    moving all members", false) */
    Logical(Logical&&) = default;

    /// @brief No Move Assignment
    Logical& operator=(Logical&&) = delete;
    /// @brief No Copy Constructor
    Logical(const Logical&) = delete;
    /// @brief No Copy Assignment
    Logical& operator=(const Logical&) = delete;

    /// @brief Destructor
    ~Logical() override = default;

    /// @brief Add Checkpoint Graph
    /// @details Both the f_graphEntries_r and f_graphElements_r vector will be moved into the Logical Supervision.
    /// @param [in] f_graphEntries_r    Graph entry points (which reference to Initial Checkpoints)
    /// @param [in] f_graphElements_r   Full Graph
    void addGraph(ara::core::Vector<GraphElement*>& f_graphEntries_r,
                  ara::core::Vector<GraphElement>& f_graphElements_r) noexcept(false);

    /// @copydoc ICheckpointSupervision::updateData(const ifappl::CheckpointObserver&)
    void updateData(const ifappl::CheckpointObserver& f_observable_r) noexcept (true) override;

    /// @copydoc ICheckpointSupervision::updateData(const ifexm::ProcessState&)
    void updateData(const ifexm::ProcessState& f_observable_r) noexcept (true) override;

    /// @copydoc ISupervision::evaluate()
    void evaluate(const timers::NanoSecondType f_syncTimestamp) override;

    /// @copydoc ICheckpointSupervision::getStatus()
    EStatus getStatus(void) const override;

    /// @copydoc ICheckpointSupervision::getTimestamp()
    timers::NanoSecondType getTimestamp(void) const noexcept override;

private:
    /// @brief Check and trigger transition out of state Deactivated
    /// @param [in] f_sortedCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsOutOfDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Check and trigger common transitions to state Deactivated
    /// @param [in] f_sortedCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsToDeactivated(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Check and trigger transition out of state Ok
    /// @param [in] f_sortedCheckpoint      Sorted checkpoint or Event (e.g. Activate) from Buffer
    void checkTransitionsOutOfOk(const TimeSortedCheckpointElement f_sortedCheckpoint) noexcept;

    /// @brief Switch to state Deactivate
    void switchToDeactivated(void) noexcept;

    /// @brief Switch to state Ok
    void switchToOk(void) noexcept;

    /// @brief Reason for switching internal state
    enum class EReason : std::uint8_t
    {
        kDataLoss,          ///< Checkpoint data was lost due to buffer overrun
        kDataCorruption,    ///< Data corruption occured
        kInvalidTransition  ///< No valid transition to next checkpoint
    };

    /// @brief Store failure information for better error messages when going to EXPIRED state
    struct ExpiredFailureInfo
    {
        /// @brief The currently last valid reported checkpoint
        std::uint32_t currentCheckpointId{0U};
        /// @brief The newly reported invalid checkpoint
        std::uint32_t reportedCheckpointId{0U};
    };

    /// @brief Storing failure information when transitioning to EXPIRED
    ExpiredFailureInfo failureInfo;

    /// @brief Switch to state Expired
    /// @param [in] reason    Reason for switch to Expired
    void switchToExpired(EReason reason) noexcept;

    /// @brief Is valid Graph Transition
    /// @details Check if a given Checkpoint is a valid transition from the current
    /// @param [in] f_checkpoint_r  Checkpoint used for checking a valid Graph Transition
    /// @return True                Valid Graph Transition was found
    ///         False               Invalid Graph Transition
    bool isValidGraphTransition(const ifappl::CheckpointObserver& f_checkpoint_r) const noexcept;

    /// @brief Store state referenced Process State
    /// @details Updates isProcessActive vector depending on the process and function group state.
    /// Deactivation event is inserted into buffer if process state and function group state changed to inactive.
    /// @param [in] f_refProcessIndex    Index of isProcessActive to be updated
    /// @param [in] f_processState_r     Process State object which is sending an update
    void storeProcessState(size_t f_refProcessIndex, const ifexm::ProcessState& f_processState_r) noexcept;

    /// @brief Check if given Function Group State belongs to the active Function Group States
    /// @param f_stateId    Reported Function Group State
    /// @return             True: Reported Function Group State belongs to active Function Group States
    bool isActiveFunctionGroup(const int16_t f_stateId) const noexcept;

    /// @brief Function Group State IDs for active Supervision
    const ara::core::Vector<int16_t> k_activeFunctionGroupStates{};

    /// @brief Referenced Process state objects
    ara::core::Vector<ifexm::ProcessState*> k_refProcesses{};

    /// @brief Checkpoint for representing an activation event
    /// @details This checkpoint is representing a activation event in checkpoint buffer. This is not from
    /// configuration.
    ifappl::CheckpointObserver activationEvent{"ActivationEvent", UINT32_MAX};

    /// @brief Checkpoint for representing a deactivation event
    /// @details This checkpoint is representing a deactivation event in checkpoint buffer. This is not from
    /// configuration.
    ifappl::CheckpointObserver deactivationEvent{"DeactivationEvent", UINT32_MAX};

    /// @brief Monitored Checkpoint Graph
    std::unique_ptr<Graph> graph_p{};

    /// @brief State of the referenced Processes
    ara::core::Vector<bool> isProcessActive{};

    /// @brief Current Activation request
    bool isActivateRequest{false};

    /// @brief Activation request of last cycle
    bool isLastActivateRequest{false};

    /// @brief Was Activated during cycle (Deactivate -> Activate -> Deactivate)
    bool wasActivatedInCycle{false};

    /// @brief Data loss event marker
    bool isDataLossEvent{false};

    /// @brief Logical Supervision status
    EStatus logicalStatus{EStatus::deactivated};

    /// @brief Logger
    logging::PhmLogger& logger_r;

    /// @brief Timestamp in which state change is detected in [nano seconds]
    /// @details This timestamp is updated whenever assessment is done or data loss has occurred.
    saf::timers::NanoSecondType eventTimestamp{0U};

    /// @brief Sync timestamp from current evaluation [nano seconds]
    /// @details This is required for eventTimestamp in case of data loss
    saf::timers::NanoSecondType lastSyncTimestamp{0U};

    /// @brief Time sorting checkpoint buffer
    /// @details The buffer enables the logical supervision that checkpoint can be received
    /// from different supervised entity interfaces in a given time frame e.g. two PHM Daemon cycles
    bosch::vrte::saf::common::TimeSortingBuffer<TimeSortedCheckpointElement> timeSortingCheckpointBuffer;
};

}  // namespace supervision
}  // namespace saf
}  // namespace vrte
}  // namespace bosch

#endif
