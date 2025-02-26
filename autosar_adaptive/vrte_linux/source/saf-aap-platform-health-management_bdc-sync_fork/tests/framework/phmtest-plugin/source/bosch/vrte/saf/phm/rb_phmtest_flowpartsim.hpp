//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef RB_PHMTEST_FLOWPARTSIM_HPP_INCLUDED
#define RB_PHMTEST_FLOWPARTSIM_HPP_INCLUDED

#include <cstdint>
#include <string>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

enum EFlowPartEntryType : uint8_t
{
    delay = 0U,
    delayDefault,
    checkPoint,
    checkPointStart,
    checkPointEnd
};

enum EActionType : std::uint8_t
{
    kNoAction = 0U,
    kDelay = 1U,
    kCheckPoint = 2U
};

// State of initialized partial program flow
typedef struct
{
    // Current position in sequence
    size_t m_position_u;
    // ID of current check point in check point range
    uint32_t m_checkPointId_u32;
    // Default delay [ms]
    uint16_t m_delayDefault_u16;
    // Type of last action
    EActionType m_typeAction_u8;
} CFlowPartState;

typedef struct
{
    union
    {
        // ID of a check point
        uint32_t m_checkPointId_u32;
        // Delay [ms]
        uint16_t m_delay_u16;
    } m_entry;
    // Entry type
    EFlowPartEntryType m_type_e;
} CFlowPartEntry;

// Simulation of a partial program flow
class CFlowPartSimulation
{
public:
    // *************************************************************************************************
    // \brief Constructor.
    // *************************************************************************************************
    CFlowPartSimulation();

    // *************************************************************************************************
    // \brief Destructor.
    // *************************************************************************************************
    ~CFlowPartSimulation();

    // *************************************************************************************************
    // \brief Initialize the given flow simulation state object. Shall be called only once
    //        methode endFlow.
    // \param[out] f_state_r Reference to the flow simulation state object.
    // *************************************************************************************************
    void initFlow(CFlowPartState& f_state_r);

    // *************************************************************************************************
    // \brief Reset the given flow simulation state object.
    // \param[out] f_state_r Reference to the flow simulation state object.
    // *************************************************************************************************
    static void resetFlow(CFlowPartState& f_state_r);

    // *************************************************************************************************
    // \brief
    // *************************************************************************************************
    void endFlow(void);

    // *************************************************************************************************
    // \brief
    // \param[in,out] f_state_r
    // \param[out] f_delay_ru16
    // \param[out] f_checkPointId_ru32
    // \return
    // *************************************************************************************************
    EActionType getNextOfFlow(CFlowPartState& f_state_r, uint16_t& f_delay_ru16, uint32_t& f_checkPointId_ru32) const;

    // *************************************************************************************************
    // \brief Add a delay at the end of the flow sequence.
    // \param[in] f_delay_u16 Delay duration [ms]
    // \param[in] f_delayDefault_b Flag which indicates the type of the delay. True if the delay is
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addDelay(uint16_t f_delay_u16, bool f_delayDefault_b);

    // *************************************************************************************************
    // \brief
    // \param[in] f_checkPointId_u32
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addCheckPoint(uint32_t f_checkPointId_u32);

    // *************************************************************************************************
    // \brief
    // \param[in] f_checkPointIdStart_u32
    // \param[in] f_checkPointIdEnd_u32
    // \return Return code of the function. For details refer to macros RB_TED_RET_CODE_<x>.
    // *************************************************************************************************
    int addCheckPointRange(uint32_t f_checkPointIdStart_u32, uint32_t f_checkPointIdEnd_u32);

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
    std::vector<CFlowPartEntry> m_sequence;
    // Position in vector m_sequence of last occured check point definition in the sequence
    size_t m_lastCheckPointPosition_u;
    // Counter for how often the simulation is in use
    uint8_t m_inUseCount_u8;
    // Flag which indicates if there is at least one element in the sequence which leads to an action
    bool m_actionsExists_b;
};

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch

#endif  // RB_PHMTEST_FLOWPARTSIM_HPP_INCLUDED
