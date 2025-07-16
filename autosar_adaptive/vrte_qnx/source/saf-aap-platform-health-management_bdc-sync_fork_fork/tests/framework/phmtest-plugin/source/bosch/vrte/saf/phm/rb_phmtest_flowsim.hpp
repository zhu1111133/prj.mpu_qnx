//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_PHMTEST_FLOWSIM_HPP_INCLUDED
#define RB_PHMTEST_FLOWSIM_HPP_INCLUDED

#include <cstdint>
#include <string>
#include <vector>

#include "bosch/vrte/saf/phm/rb_phmtest_flowpartsim.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

enum EFlowEntryType : uint8_t
{
    activation = 0U,
    pause,
    loop,
    reset,
    label
};

/// @todo Realize representation of flow simulation more memory efficient!
typedef struct
{
    union
    {
        struct
        {
            // Pointer to partial program flow simulation
            CFlowPartSimulation* m_flowPartSimulation_p;
            // Duration [ms]
            uint16_t m_duration_u16;
            // Number/index of the activation action
            uint8_t m_id_u8;
        } m_activation;
        struct
        {
            // Position of the entry from which the simulation will be continued
            uint16_t m_startPosition_u16;
            // How often the loop will be done
            uint16_t m_numberLoops_u16;
            // Number/index of the loop action
            uint8_t m_id_u8;
        } m_loop;
        struct
        {
            // Duration of pause [ms]
            uint16_t m_duration_u16;
        } m_pause;
        struct
        {
            // Action type (0 = activation, 1 = loop)
            uint8_t m_type_u8;
            // ID of activation/loop which shall be reset
            uint8_t m_resetTargetId_u8;
        } m_reset;
    } m_entry;
    // Entry type
    EFlowEntryType m_type_e;
} CFlowEntry;

typedef struct
{
    // Counter for remaining loops
    uint16_t m_countRemain_u16;
} CLoopState;

typedef struct
{
    // State of activation (partial program flow simulation) actions
    std::vector<CFlowPartState> m_flowPartStates;
    // State of loop actions
    std::vector<CLoopState> m_loopStates;
    // Current position in sequence
    uint16_t m_position_u16;
} CFlowState;

// Simulation of a program flow
class CFlowSimulation
{
public:
    // *************************************************************************************************
    // \brief Constructor.
    // *************************************************************************************************
    CFlowSimulation();

    // *************************************************************************************************
    // \brief Destructor.
    // *************************************************************************************************
    ~CFlowSimulation();

    void leave(CFlowState& f_state_r) const;

    // *************************************************************************************************
    // \brief Initialize the given flow simulation state object. Shall be called only once before
    //        methode endFlow.
    // \param[out] f_state_r Reference to the flow simulation state object.
    // *************************************************************************************************
    void initFlow(CFlowState& f_state_r);

    // *************************************************************************************************
    // \brief
    // \param[out] f_state_r Reference to the flow simulation state object.
    // *************************************************************************************************
    void endFlow(CFlowState& f_state_r);

    // *************************************************************************************************
    // \brief
    // \param[in,out] f_state_r
    // \param[out] f_delay_ru16
    // \param[out] f_checkPointId_ru32
    // \return
    // *************************************************************************************************
    EActionType getNextOfFlow(CFlowState& f_state_r, uint16_t& f_delay_ru16, uint32_t& f_checkPointId_ru32) const;

    // *************************************************************************************************
    // \brief
    // \param[in] f_flowPartSimulation_p
    // \param[in] f_duration_u16
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addActivation(CFlowPartSimulation* f_flowPartSimulation_p, uint16_t f_duration_u16);

    // *************************************************************************************************
    // \brief
    // \param[in] f_type_u8
    // \param[in] f_id_u8
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addReset(uint8_t f_type_u8, uint8_t f_id_u8);

    // *************************************************************************************************
    // \brief
    // \param[in] f_duration_u16 Duration [ms]
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addPause(uint16_t f_duration_u16);

    // *************************************************************************************************
    // \brief
    // \param[in] f_numberLoops_u16
    // \param[in] f_labelId_u8
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addLoop(uint16_t f_numberLoops_u16, uint8_t f_labelId_u8);

    // *************************************************************************************************
    // \brief
    // \param[out] f_id_ru8
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addLabel(uint8_t& f_id_ru8);

    // *************************************************************************************************
    // \brief
    // \param[out] f_text_r
    // \param[in] f_prettyOutput_b
    // *************************************************************************************************
    void toString(std::string& f_text_r, bool f_prettyOutput_b) const;

    // *************************************************************************************************
    // \brief
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int clear(void);

private:
    // Sequence which specifies the simulation steps
    std::vector<CFlowEntry> m_sequence;
    // Number of activation actions
    uint8_t m_countActivations_u8;
    // Number of loop actions
    uint8_t m_countLoops_u8;
    // Number of label actions
    uint8_t m_countLabels_u8;
    // Counter for how often the simulation is in use
    uint8_t m_inUseCount_u8;
    // Flag which indicates if there is at least one element in the sequence which leads to an action
    bool m_actionsExists_b;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif  // RB_PHMTEST_FLOWSIM_HPP_INCLUDED
