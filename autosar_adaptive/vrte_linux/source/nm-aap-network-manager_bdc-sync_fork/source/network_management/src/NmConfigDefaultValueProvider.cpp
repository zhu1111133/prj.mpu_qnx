//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <NmConfigDefaultValueProvider.h>

namespace nm
{

CNmConfigDefaultValueProvider::CNmConfigDefaultValueProvider()
    : m_defalutValueInt32Map{
        { CFG_CBV_POSITION, CFG_DEFAULT_CBV_POSITION },
        { CFG_NID_POSITION, CFG_DEFAULT_NID_POSITION },
        { CFG_USER_DATA_LENGTH, CFG_DEFAULT_USER_DATA_LENGTH },
    },
    m_defalutValueUint32Map{
        { CFG_IMMEDIATE_NM_TRANSMISSIONS, CFG_DEFAULT_IMMEDIATE_NM_TRANSMISSIONS },
        { CFG_USER_DATA_OFFSET, CFG_DEFAULT_USER_DATA_OFFSET },
        { CFG_PNC_VECTOR_LENGTH, CFG_DEFAULT_PNC_VECTOR_LENGTH },
        { CFG_PNC_VECTOR_OFFSET, CFG_DEFAULT_PNC_VECTOR_OFFSET }
    },
    m_defalutValueDoubleMap{
        { CFG_PNC_PREPARE_SLEEP_TIMER, CFG_DEFAULT_PNC_PREPARE_SLEEP_TIMER },
        { CFG_PN_RESET_TIMER, CFG_DEFAULT_PN_RESET_TIMER },
        { CFG_IMMEDIATE_NM_CYCLE_TIME, CFG_DEFAULT_IMMEDIATE_NM_CYCLE_TIME },
        { CFG_MSG_CYCLE_TIME, CFG_DEFAULT_MSG_CYCLE_TIME },
        { CFG_NW_TIMEOUT, CFG_DEFAULT_NW_TIMEOUT },
        { CFG_REPEAT_MSG_TIME, CFG_DEFAULT_REPEAT_MSG_TIME },
        { CFG_WAIT_BUS_SLEEP_TIME, CFG_DEFAULT_WAIT_BUS_SLEEP_TIME },
        { CFG_CYCLE_OFFSET, CFG_DEFAULT_CYCLE_OFFSET }
    },
    m_defalutValueBoolMap{
        { CFG_NM_PNC_PARTICIPATION, CFG_DEFAULT_NM_PNC_PARTICIPATION },
        { CFG_ALL_NM_MESSAGES_KEEP_AWAKE, CFG_DEFAULT_ALL_NM_MESSAGES_KEEP_AWAKE },
        { CFG_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS, CFG_DEFAULT_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS }
    },
    m_defalutValueStringMap{
        // none
    }
{
}
CNmConfigDefaultValueProvider::~CNmConfigDefaultValueProvider(){};

bool CNmConfigDefaultValueProvider::getDefaultValue(const ara::core::String& f_configPath, int32_t& f_defaultValue) const
{
    bool ret             = false;
    auto defaultValueItr = m_defalutValueInt32Map.find(f_configPath);
    if (m_defalutValueInt32Map.end() != defaultValueItr)
    {
        f_defaultValue = defaultValueItr->second;
        ret            = true;
    }
    return ret;
}

bool CNmConfigDefaultValueProvider::getDefaultValue(const ara::core::String& f_configPath,
                                                    uint32_t& f_defaultValue) const
{
    bool ret             = false;
    auto defaultValueItr = m_defalutValueUint32Map.find(f_configPath);
    if (m_defalutValueUint32Map.end() != defaultValueItr)
    {
        f_defaultValue = defaultValueItr->second;
        ret            = true;
    }
    return ret;
}

bool CNmConfigDefaultValueProvider::getDefaultValue(const ara::core::String& f_configPath, double& f_defaultValue) const
{
    bool ret             = false;
    auto defaultValueItr = m_defalutValueDoubleMap.find(f_configPath);
    if (m_defalutValueDoubleMap.end() != defaultValueItr)
    {
        f_defaultValue = defaultValueItr->second;
        ret            = true;
    }
    return ret;
}

bool CNmConfigDefaultValueProvider::getDefaultValue(const ara::core::String& f_configPath, bool& f_defaultValue) const
{
    bool ret             = false;
    auto defaultValueItr = m_defalutValueBoolMap.find(f_configPath);
    if (m_defalutValueBoolMap.end() != defaultValueItr)
    {
        f_defaultValue = defaultValueItr->second;
        ret            = true;
    }
    return ret;
}

bool CNmConfigDefaultValueProvider::getDefaultValue(const ara::core::String& f_configPath,
                                                    ara::core::String& f_defaultValue) const
{
    bool ret             = false;
    auto defaultValueItr = m_defalutValueStringMap.find(f_configPath);
    if (m_defalutValueStringMap.end() != defaultValueItr)
    {
        f_defaultValue = defaultValueItr->second;
        ret            = true;
    }
    return ret;
}

} // namespace nm