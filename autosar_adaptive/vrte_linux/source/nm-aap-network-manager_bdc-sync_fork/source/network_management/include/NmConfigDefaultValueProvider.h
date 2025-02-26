//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMCONFIGDEFAULTVALUEPROVIDER_H_INCLUDED
#define NMCONFIGDEFAULTVALUEPROVIDER_H_INCLUDED

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <config_types.h>

#define CFG_DEFAULT_PNC_PREPARE_SLEEP_TIMER \
    0.0                                ///< Defines the default value of "pncPrepareSleepTimer" config parameter.
#define CFG_DEFAULT_PN_RESET_TIMER 0.0 ///< Defines the default value of "pnResetTimer" config parameter.
#define CFG_DEFAULT_NM_PNC_PARTICIPATION false ///< Defines the default value of "nmPncParticipation" config parameter.
#define CFG_DEFAULT_CBV_POSITION 0             ///< Defines the default value of "nmCbvPosition" config parameter.
#define CFG_DEFAULT_MSG_CYCLE_TIME 1.0         ///< Defines the default value of "nmMsgCycleTime" config parameter.
#define CFG_DEFAULT_NW_TIMEOUT 2.0             ///< Defines the default value of "nmNetworkTimeout" config parameter.
#define CFG_DEFAULT_NID_POSITION 1             ///< Defines the default value of "nmNidPosition" config parameter.
#define CFG_DEFAULT_REPEAT_MSG_TIME 1.0        ///< Defines the default value of "nmRepeatMessageTime" config parameter.
#define CFG_DEFAULT_USER_DATA_LENGTH 0         ///< Defines the default value of "nmUserDataLength" config parameter.
#define CFG_DEFAULT_USER_DATA_OFFSET 0         ///< Defines the default value of "nmUserDataOffset" config parameter.
#define CFG_DEFAULT_WAIT_BUS_SLEEP_TIME 1.0    ///< Defines the default value of "nmWaitBusSleepTime" config parameter.
#define CFG_DEFAULT_IMMEDIATE_NM_CYCLE_TIME \
    0.0 ///< Defines the default value of "nmImmediateNmCycleTime" config parameter.
#define CFG_DEFAULT_IMMEDIATE_NM_TRANSMISSIONS \
    0 ///< Defines the default value of "nmImmediateNmTransmissions" config parameter.
#define CFG_DEFAULT_ALL_NM_MESSAGES_KEEP_AWAKE \
    false                            ///< Defines the default value of "allNmMessagesKeepAwake" config parameter.
#define CFG_DEFAULT_CYCLE_OFFSET 0.0 ///< Defines the default value of "nmMsgCycleOffset" config parameter.
#define CFG_DEFAULT_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS \
    false ///< Defines the default value of "nmPnHandleMultipleNetworkRequests" config parameter.
#define CFG_DEFAULT_PNC_VECTOR_LENGTH 0 ///< Defines the default value of "pncVectorLength" config parameter.
#define CFG_DEFAULT_PNC_VECTOR_OFFSET 0 ///< Defines the default value of "pncVectorOffset" config parameter.

namespace nm
{

///@brief Class providing default value for NM configurations
class CNmConfigDefaultValueProvider
{
public:
    CNmConfigDefaultValueProvider();
    ~CNmConfigDefaultValueProvider();
    // rule of five
    CNmConfigDefaultValueProvider(const CNmConfigDefaultValueProvider&)            = delete;
    CNmConfigDefaultValueProvider(CNmConfigDefaultValueProvider&&)                 = delete;
    CNmConfigDefaultValueProvider& operator=(const CNmConfigDefaultValueProvider&) = delete;
    CNmConfigDefaultValueProvider& operator=(CNmConfigDefaultValueProvider&&)      = delete;

    //=============================================================================================
    /// Get default value of configuration of type int32_t.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[out] f_defaultValue argument that stores the default value
    /// \return returns whether the default value was successfully retrieved. (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool getDefaultValue(const ara::core::String& f_configPath, int32_t& f_defaultValue) const;

    //=============================================================================================
    /// Get default value of configuration of type uint32_t.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[out] f_defaultValue argument that stores the default value
    /// \return returns whether the default value was successfully retrieved. (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool getDefaultValue(const ara::core::String& f_configPath, uint32_t& f_defaultValue) const;

    //=============================================================================================
    /// Get default value of configuration of type double.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[out] f_defaultValue argument that stores the default value
    /// \return returns whether the default value was successfully retrieved. (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool getDefaultValue(const ara::core::String& f_configPath, double& f_defaultValue) const;

    //=============================================================================================
    /// Get default value of configuration of type bool.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[out] f_defaultValue argument that stores the default value
    /// \return returns whether the default value was successfully retrieved. (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool getDefaultValue(const ara::core::String& f_configPath, bool& f_defaultValue) const;

    //=============================================================================================
    /// Get default value of configuration of type String.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[out] f_defaultValue argument that stores the default value
    /// \return returns whether the default value was successfully retrieved. (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool getDefaultValue(const ara::core::String& f_configPath, ara::core::String& f_defaultValue) const;

private:
    ara::core::Map<ara::core::String, int32_t> m_defalutValueInt32Map;
    ara::core::Map<ara::core::String, uint32_t> m_defalutValueUint32Map;
    ara::core::Map<ara::core::String, double> m_defalutValueDoubleMap;
    ara::core::Map<ara::core::String, bool> m_defalutValueBoolMap;
    ara::core::Map<ara::core::String, ara::core::String> m_defalutValueStringMap;
};

} // namespace nm

#endif
