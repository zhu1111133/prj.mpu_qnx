//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/phm/rb_phmtest_flowsim.hpp"

#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "bosch/vrte/saf/phm/rb_phmtest_flowpartsim.hpp"
#include "bosch/vrte/saf/ted/rb_ted_api.hpp"

namespace bosch
{
namespace vrte
{
namespace saf
{
namespace phm
{

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
CFlowSimulation::CFlowSimulation()
{
    m_inUseCount_u8 = 0U;
    m_actionsExists_b = false;
    m_countLoops_u8 = 0U;
    m_countActivations_u8 = 0U;
    m_countLabels_u8 = 0U;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
CFlowSimulation::~CFlowSimulation()
{
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowSimulation::leave(CFlowState& f_state_r) const
{
    f_state_r.m_position_u16++;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowSimulation::initFlow(CFlowState& f_state_r)
{
    CFlowPartState flowPartState;
    CLoopState loopState;
    std::vector<CFlowPartState>::iterator itrActivation;
    std::vector<CLoopState>::iterator itrLoop;
    bool resetOnly_b;

    /// @todo Re-think about reset functionality

    f_state_r.m_position_u16 = 0U;
    if (true == m_actionsExists_b)
    {
        if ((f_state_r.m_flowPartStates.size() > 0U) || (f_state_r.m_loopStates.size() > 0U))
        {
            // *** Basic initialization already done -> only perform reset to initialize values

            resetOnly_b = true;
            itrActivation = f_state_r.m_flowPartStates.begin();
            itrLoop = f_state_r.m_loopStates.begin();
        }
        else
        {
            resetOnly_b = false;
        }
        for (auto itr = m_sequence.begin(); itr != m_sequence.end(); itr++)
        {
            if (activation == itr->m_type_e)
            {
                // *** Kind of entry is a specification of partial program flow activation

                if (true == resetOnly_b)
                {
                    // *** Perform only reset of the status elements

                    itr->m_entry.m_activation.m_flowPartSimulation_p->initFlow(*itrActivation);
                    itrActivation++;
                }
                else
                {
                    // *** Perform full initialization of the status element

                    itr->m_entry.m_activation.m_flowPartSimulation_p->initFlow(flowPartState);
                    f_state_r.m_flowPartStates.push_back(flowPartState);
                }
            }
            else if (loop == itr->m_type_e)
            {
                // *** Kind of entry is a loop specification

                if (true == resetOnly_b)
                {
                    // *** Perform only reset of the status elements

                    itrLoop->m_countRemain_u16 = itr->m_entry.m_loop.m_numberLoops_u16;
                    itrLoop++;
                }
                else
                {
                    // *** Perform full initialization of the status element

                    loopState.m_countRemain_u16 = itr->m_entry.m_loop.m_numberLoops_u16;
                    f_state_r.m_loopStates.push_back(loopState);
                }
            }
            else
            {
                // Nothing to do
            }
        }
    }
    /// @todo Handle under- and overflow
    m_inUseCount_u8++;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowSimulation::endFlow(CFlowState& f_state_r)
{
    for (auto itr = m_sequence.begin(); itr != m_sequence.end(); itr++)
    {
        if (activation == itr->m_type_e)
        {
            // *** Kind of entry is a specification of partial program flow activation

            itr->m_entry.m_activation.m_flowPartSimulation_p->endFlow();
        }
    }
    f_state_r.m_flowPartStates.clear();
    f_state_r.m_loopStates.clear();
    /// @todo Handle under- and overflow
    m_inUseCount_u8--;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
EActionType CFlowSimulation::getNextOfFlow(CFlowState& f_state_r, uint16_t& f_delay_ru16,
                                           uint32_t& f_checkPointId_ru32) const
{
    const CFlowEntry* entry_p;
    bool loop_b;
    // Type of last action (0=no action, 1=delay, 2=check point).
    // Default is that there is no further action in the flow.
    EActionType typeAction_u8 = EActionType::kNoAction;

    if (true == m_actionsExists_b)
    {
        loop_b = true;
        while ((m_sequence.size() > f_state_r.m_position_u16) && (true == loop_b))
        {
            loop_b = false;
            entry_p = &m_sequence[f_state_r.m_position_u16];
            switch (entry_p->m_type_e)
            {
                case activation:
                {
                    /// @todo Support for duration has to be added
                    typeAction_u8 = entry_p->m_entry.m_activation.m_flowPartSimulation_p->getNextOfFlow(
                        f_state_r.m_flowPartStates[entry_p->m_entry.m_activation.m_id_u8], f_delay_ru16,
                        f_checkPointId_ru32);
                    if (EActionType::kNoAction == typeAction_u8)
                    {
                        f_state_r.m_position_u16++;
                        loop_b = true;
                    }
                    break;
                }
                case pause:
                {
                    f_delay_ru16 = entry_p->m_entry.m_pause.m_duration_u16;
                    f_state_r.m_position_u16++;
                    typeAction_u8 = EActionType::kDelay;
                    break;
                }
                case reset:
                {
                    if (0U == entry_p->m_entry.m_reset.m_type_u8)
                    {
                        // *** A activation shall be reset

                        CFlowPartSimulation::resetFlow(
                            f_state_r.m_flowPartStates[entry_p->m_entry.m_reset.m_resetTargetId_u8]);
                    }
                    else
                    {
                        // *** A loop shall be reset

                        // FIXME: Counter shall be reset to init value (m_loop.m_numberLoops_u16)
                        f_state_r.m_loopStates[entry_p->m_entry.m_reset.m_resetTargetId_u8].m_countRemain_u16 = 0U;
                    }
                    f_state_r.m_position_u16++;
                    loop_b = true;
                    break;
                }
                case label:
                {
                    f_state_r.m_position_u16++;
                    loop_b = true;
                    break;
                }
                case loop:
                default:
                {
                    if (f_state_r.m_loopStates[entry_p->m_entry.m_loop.m_id_u8].m_countRemain_u16 > 0U)
                    {
                        f_state_r.m_loopStates[entry_p->m_entry.m_loop.m_id_u8].m_countRemain_u16--;
                        f_state_r.m_position_u16 = entry_p->m_entry.m_loop.m_startPosition_u16;
                    }
                    else
                    {
                        f_state_r.m_position_u16++;
                    }
                    loop_b = true;
                    break;
                }
            };
        }
    }

    return typeAction_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowSimulation::addActivation(CFlowPartSimulation* f_flowPartSimulation_p, uint16_t f_duration_u16)
{
    int retCode_i;
    CFlowEntry flowEntry;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else if (nullptr == f_flowPartSimulation_p)
    {
        retCode_i = RB_TED_RET_CODE_CMD_ARGS_INVALID;
    }
    else if (255U == m_countActivations_u8)
    {
        retCode_i = RB_TED_RET_CODE_LIMIT_REACHED;
    }
    else
    {
        if (f_duration_u16 > 0U)
        {
            flowEntry.m_type_e = activation;
            flowEntry.m_entry.m_activation.m_flowPartSimulation_p = f_flowPartSimulation_p;
            flowEntry.m_entry.m_activation.m_duration_u16 = f_duration_u16;
            flowEntry.m_entry.m_activation.m_id_u8 = m_countActivations_u8;
            m_countActivations_u8++;
            m_sequence.push_back(flowEntry);
            m_actionsExists_b = true;
        }
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowSimulation::addReset(uint8_t f_type_u8, uint8_t f_id_u8)
{
    int retCode_i;
    CFlowEntry flowEntry;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        if (0U == f_type_u8)
        {
            // *** Activation action is addressed

            if (f_id_u8 >= m_countActivations_u8)
            {
                retCode_i = RB_TED_RET_CODE_CMD_ARGS_INVALID;
            }
            else
            {
                flowEntry.m_type_e = reset;
                flowEntry.m_entry.m_reset.m_type_u8 = f_type_u8;
                flowEntry.m_entry.m_reset.m_resetTargetId_u8 = f_id_u8;
                m_sequence.push_back(flowEntry);
                retCode_i = RB_TED_RET_CODE_OK;
            }
        }
        else if (1U == f_type_u8)
        {
            // *** Loop action is addressed

            if (f_id_u8 >= m_countLoops_u8)
            {
                retCode_i = RB_TED_RET_CODE_CMD_ARGS_INVALID;
            }
            else
            {
                flowEntry.m_type_e = reset;
                flowEntry.m_entry.m_reset.m_type_u8 = f_type_u8;
                flowEntry.m_entry.m_reset.m_resetTargetId_u8 = f_id_u8;
                m_sequence.push_back(flowEntry);
                retCode_i = RB_TED_RET_CODE_OK;
            }
        }
        else
        {
            retCode_i = RB_TED_RET_CODE_CMD_ARGS_INVALID;
        }
    }
    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowSimulation::addPause(uint16_t f_duration_u16)
{
    int retCode_i;
    CFlowEntry flowEntry;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        if (f_duration_u16 > 0U)
        {
            flowEntry.m_type_e = pause;
            flowEntry.m_entry.m_pause.m_duration_u16 = f_duration_u16;
            m_sequence.push_back(flowEntry);
            m_actionsExists_b = true;
        }
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowSimulation::addLoop(uint16_t f_numberLoops_u16, uint8_t f_labelId_u8)
{
    int retCode_i;
    CFlowEntry flowEntry;
    size_t position_u;
    uint8_t countLabel_u8;

    if ((m_inUseCount_u8 > 0U) || (false == m_actionsExists_b) || (f_labelId_u8 >= m_countLabels_u8))
    {
        // *** Program flow simulation already in use, no element in sequence already exist which
        //     lead to an action or label ID is not in valid range

        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else if (255U == m_countLoops_u8)
    {
        retCode_i = RB_TED_RET_CODE_LIMIT_REACHED;
    }
    else
    {
        flowEntry.m_type_e = loop;
        countLabel_u8 = 0U;
        for (position_u = 0U; position_u < m_sequence.size(); position_u++)
        {
            if (label == m_sequence[position_u].m_type_e)
            {
                if (countLabel_u8 == f_labelId_u8)
                {
                    // Leave loop
                    break;
                }
                else
                {
                    countLabel_u8++;
                }
            }
        }
        flowEntry.m_entry.m_loop.m_startPosition_u16 = static_cast<uint16_t>(position_u);
        flowEntry.m_entry.m_loop.m_numberLoops_u16 = f_numberLoops_u16;
        flowEntry.m_entry.m_loop.m_id_u8 = m_countLoops_u8;
        m_countLoops_u8++;
        m_sequence.push_back(flowEntry);
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowSimulation::addLabel(uint8_t& f_id_ru8)
{
    int retCode_i;
    CFlowEntry flowEntry;

    if (m_inUseCount_u8 > 0U)
    {
        // *** Program flow simulation already in use

        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else if (255U == m_countLabels_u8)
    {
        retCode_i = RB_TED_RET_CODE_LIMIT_REACHED;
    }
    else
    {
        flowEntry.m_type_e = label;
        f_id_ru8 = m_countLabels_u8;
        m_countLabels_u8++;
        m_sequence.push_back(flowEntry);
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowSimulation::toString(std::string& f_text_r, bool f_prettyOutput_b) const
{
    std::stringstream stream;
    uint8_t countLabel = 0U;

    f_text_r = "[";
    // Loop over all flow simulation entries
    for (auto itr = m_sequence.begin(); itr != m_sequence.end(); itr++)
    {
        if (true == f_prettyOutput_b)
        {
            f_text_r += "\n ";
        }
        f_text_r += "(" + std::to_string(itr->m_type_e) + ",";
        if (true == f_prettyOutput_b)
        {
            f_text_r += " ";
        }
        switch (itr->m_type_e)
        {
            case activation:
            {
                // *** Entry is a specification of partial program flow activation

                stream << static_cast<void*>(itr->m_entry.m_activation.m_flowPartSimulation_p);
                f_text_r += stream.str() + ",";
                if (true == f_prettyOutput_b)
                {
                    f_text_r += " ";
                }
                f_text_r += std::to_string(itr->m_entry.m_activation.m_duration_u16);
                break;
            }
            case pause:
            {
                // *** Entry is a pause specification

                f_text_r += std::to_string(itr->m_entry.m_pause.m_duration_u16);
                break;
            }
            case reset:
            {
                // *** Entry is a specification of a partial program flow activation or loop reset

                f_text_r += std::to_string(itr->m_entry.m_reset.m_type_u8) + ",";
                if (true == f_prettyOutput_b)
                {
                    f_text_r += " ";
                }
                f_text_r += std::to_string(itr->m_entry.m_reset.m_resetTargetId_u8);
                break;
            }
            case label:
            {
                // *** Entry is a label specification

                f_text_r += std::to_string(countLabel);
                countLabel++;
                break;
            }
            case loop:
            default:
            {
                // *** Entry is a loop specification

                f_text_r += std::to_string(itr->m_entry.m_loop.m_startPosition_u16) + ",";
                if (true == f_prettyOutput_b)
                {
                    f_text_r += " ";
                }
                f_text_r += std::to_string(itr->m_entry.m_loop.m_numberLoops_u16);

                break;
            }
        }
        f_text_r += ")";
    }
    if ((m_sequence.size() > 0) && (true == f_prettyOutput_b))
    {
        f_text_r += "\n";
    }
    f_text_r += "]";
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowSimulation::clear(void)
{
    int retCode_i;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        m_actionsExists_b = false;
        m_countLoops_u8 = 0U;
        m_countActivations_u8 = 0U;
        m_countLabels_u8 = 0U;
        m_sequence.clear();
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch
