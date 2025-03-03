//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "bosch/vrte/saf/phm/rb_phmtest_flowpartsim.hpp"

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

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
CFlowPartSimulation::CFlowPartSimulation()
{
    m_inUseCount_u8 = 0U;
    m_lastCheckPointPosition_u = 0U;
    m_actionsExists_b = false;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
CFlowPartSimulation::~CFlowPartSimulation()
{
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowPartSimulation::initFlow(CFlowPartState& f_state_r)
{
    f_state_r.m_position_u = 0U;
    f_state_r.m_delayDefault_u16 = 0U;
    /// @todo Handle under- and overflow
    m_inUseCount_u8++;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowPartSimulation::resetFlow(CFlowPartState& f_state_r)
{
    f_state_r.m_position_u = 0U;
    f_state_r.m_delayDefault_u16 = 0U;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowPartSimulation::endFlow(void)
{
    /// @todo Handle under- and overflow
    m_inUseCount_u8--;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
EActionType CFlowPartSimulation::getNextOfFlow(CFlowPartState& f_state_r, uint16_t& f_delay_ru16,
                                               uint32_t& f_checkPointId_ru32) const
{
    const CFlowPartEntry* entry_p;
    bool loop_b;
    uint8_t lastTypeAction;

    lastTypeAction = f_state_r.m_typeAction_u8;
    // Default that there is no further action in the flow
    f_state_r.m_typeAction_u8 = EActionType::kNoAction;
    if (true == m_actionsExists_b)
    {
        if ((f_state_r.m_delayDefault_u16 > 0U) && (2U == lastTypeAction) &&
            (f_state_r.m_position_u <= m_lastCheckPointPosition_u))
        {
            f_delay_ru16 = f_state_r.m_delayDefault_u16;
            f_state_r.m_typeAction_u8 = EActionType::kDelay;
        }
        else
        {
            loop_b = true;
            while ((m_sequence.size() > f_state_r.m_position_u) && (true == loop_b))
            {
                loop_b = false;
                entry_p = &m_sequence[f_state_r.m_position_u];
                switch (entry_p->m_type_e)
                {
                    case checkPoint:
                    {
                        f_checkPointId_ru32 = entry_p->m_entry.m_checkPointId_u32;
                        f_state_r.m_position_u++;
                        f_state_r.m_typeAction_u8 = EActionType::kCheckPoint;
                        break;
                    }
                    case checkPointStart:
                    {
                        f_state_r.m_checkPointId_u32 = entry_p->m_entry.m_checkPointId_u32;
                        f_state_r.m_position_u++;
                        f_state_r.m_typeAction_u8 = EActionType::kCheckPoint;
                        f_checkPointId_ru32 = f_state_r.m_checkPointId_u32;
                        break;
                    }
                    case checkPointEnd:
                    {
                        if (f_state_r.m_checkPointId_u32 < entry_p->m_entry.m_checkPointId_u32)
                        {
                            f_state_r.m_checkPointId_u32++;
                        }
                        else
                        {
                            f_state_r.m_checkPointId_u32--;
                        }
                        f_state_r.m_typeAction_u8 = EActionType::kCheckPoint;
                        f_checkPointId_ru32 = f_state_r.m_checkPointId_u32;
                        if (f_state_r.m_checkPointId_u32 == entry_p->m_entry.m_checkPointId_u32)
                        {
                            // *** Last ID of check point range reached

                            f_state_r.m_position_u++;
                        }
                        break;
                    }
                    case delayDefault:
                    {
                        f_state_r.m_delayDefault_u16 = entry_p->m_entry.m_delay_u16;
                        f_state_r.m_position_u++;
                        loop_b = true;
                        break;
                    }
                    default:
                    case delay:
                    {
                        f_delay_ru16 = entry_p->m_entry.m_delay_u16;
                        f_state_r.m_position_u++;
                        f_state_r.m_typeAction_u8 = EActionType::kDelay;
                        break;
                    }
                }
            }
        }
    }

    return f_state_r.m_typeAction_u8;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowPartSimulation::addDelay(uint16_t f_delay_u16, bool f_delayDefault_b)
{
    int retCode_i;
    CFlowPartEntry entry;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        if (true == f_delayDefault_b)
        {
            entry.m_type_e = delayDefault;
            entry.m_entry.m_delay_u16 = f_delay_u16;
            m_sequence.push_back(entry);
        }
        else
        {
            if (0U != f_delay_u16)
            {
                entry.m_type_e = delay;
                entry.m_entry.m_delay_u16 = f_delay_u16;
                m_sequence.push_back(entry);
                m_actionsExists_b = true;
            }
        }
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowPartSimulation::addCheckPoint(uint32_t f_checkPointId_u32)
{
    int retCode_i;
    CFlowPartEntry entry;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        entry.m_type_e = checkPoint;
        entry.m_entry.m_checkPointId_u32 = f_checkPointId_u32;
        m_sequence.push_back(entry);
        m_lastCheckPointPosition_u = m_sequence.size() - 1U;
        m_actionsExists_b = true;
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
int CFlowPartSimulation::addCheckPointRange(uint32_t f_checkPointIdStart_u32, uint32_t f_checkPointIdEnd_u32)
{
    int retCode_i;
    CFlowPartEntry entry;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        if (f_checkPointIdStart_u32 != f_checkPointIdEnd_u32)
        {
            entry.m_type_e = checkPointStart;
            entry.m_entry.m_checkPointId_u32 = f_checkPointIdStart_u32;
            m_sequence.push_back(entry);
            entry.m_type_e = checkPointEnd;
        }
        else
        {
            entry.m_type_e = checkPoint;
        }
        entry.m_entry.m_checkPointId_u32 = f_checkPointIdEnd_u32;
        m_sequence.push_back(entry);
        m_lastCheckPointPosition_u = m_sequence.size() - 1U;
        m_actionsExists_b = true;
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

// *************************************************************************************************
// \note For details refer to description in header file!
// *************************************************************************************************
void CFlowPartSimulation::toString(std::string& f_text_r, bool f_prettyOutput_b) const
{
    f_text_r = "[";
    // Loop over all partial flow simulation entries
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
        if (itr->m_type_e <= delayDefault)
        {
            // *** Kind of entry is a delay specification

            f_text_r += std::to_string(itr->m_entry.m_delay_u16);
        }
        else
        {
            // *** Kind of entry is a check point specification

            f_text_r += std::to_string(itr->m_entry.m_checkPointId_u32);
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
int CFlowPartSimulation::clear(void)
{
    int retCode_i;

    if (m_inUseCount_u8 > 0U)
    {
        retCode_i = RB_TED_RET_CODE_CMD_PRECOND_MISS;
    }
    else
    {
        m_sequence.clear();
        m_lastCheckPointPosition_u = 0U;
        m_actionsExists_b = false;
        retCode_i = RB_TED_RET_CODE_OK;
    }

    return retCode_i;
}

}  // End of namespace phm
}  // End of namespace saf
}  // End of namespace vrte
}  // End of namespace bosch
