//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/sota_CT/smm_configuration.hpp
/// @brief     SMM Test Configuration for SOTA CT
/// @copyright Robert Bosch GmbH 2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"

#include <ara/core/vector.h>

struct SMMConfiguration
{
    bosch::vrte::stm::Vector<bosch::vrte::stm::ecucfg::StateMachineInfo>           stateMachines;
    bosch::vrte::stm::Vector<bosch::vrte::stm::ecucfg::StateMachineActionItemList> actionItemLists;

    /// @brief Create a default configuration
    /// @return
    static SMMConfiguration Default()
    {
        SMMConfiguration ret;

        ret.stateMachines.push_back({
            "Controller",                                            // Name
            "/RB/VRTE/ServiceInstances/FlexibleSafety_MD_SMS_PSSI",  // Service Instance Reference
            {                                                        // LookupTable
             {"100", "S_Startup", "S_Calibrate"},
             {"101", "S_Startup", "S_Full"},
             {"100", "S_Full", "S_Calibrate"},
             {"102", "S_Startup", "S_AgentNoParameter"},
             {"103", "S_AgentNoParameter", "S_AgentRunningNoParameter"},
             {"104", "S_Startup", "S_AgentHasParameter"},
             {"105", "S_AgentHasParameter", "S_AgentRunningHasParameterCalibrate"},
             {"106", "S_Startup", "S_RequestCanceled"}},
            {// State Definitions
             "S_Startup", "S_Full", "S_Calibrate", "S_AgentHasParameter", "S_AgentRunningHasParameterCalibrate",
             "S_AgentNoParameter", "S_AgentRunningNoParameter", "S_RequestCanceled"},
            "S_Startup",          // Initial Mode
            "S_Calibrate",        // Final Mode
            "Controller",         // Functionality Type
            "S_PrepareUpdate",    // PrepareUpdate state
            "S_PrepareRollback",  // PrepareRollback state
            "S_Full",             // VerifyUpdate state
            "S_Restart",          // RestartState state
            "S_ContinueUpdate",   // ContinueUpdate state
            "S_Full"              // AfterUpdate state
        });

        ret.stateMachines.push_back({
            "Agent_01",                                               // Name
            "/RB/VRTE/ServiceInstances/FlexibleSafety_MD_SMS_PSSI1",  // Service Instance Reference
            {                                                         // LookupTable
             {"1000", "S_Off", "S_On"},
             {"1000", "S_On", "S_Off"},
             {"1001", "S_On", "S_Calibrate"}},
            {// State Definitions
             "S_On", "S_Off", "S_Calibrate"},
            "S_On",   // Initial Mode
            "S_Off",  // Final Mode
            "Agent",  // Functionality Type
            "S_Off",  // PrepareUpdate state
            "S_Off",  // PrepareRollback state
            "S_On",   // VerifyUpdate state
            ""        // AfterUpdate state
        });

        ret.stateMachines.push_back({
            "Agent_02",                                               // Name
            "/RB/VRTE/ServiceInstances/FlexibleSafety_MD_SMS_PSSI2",  // Service Instance Reference
            {                                                         // LookupTable
             {"2000", "S_Off", "S_On"},
             {"2001", "S_Off", "S_On"},
             {"2002", "S_On", "S_Calibrate"}},
            {// State Definitions
             "S_On", "S_Off", "S_Calibrate"},
            "S_On",   // Initial Mode
            "S_Off",  // Final Mode
            "Agent",  // Functionality Type
            "S_Off",  // PrepareUpdate state
            "S_Off",  // PrepareRollback state
            "S_On",   // VerifyUpdate state
            ""        // AfterUpdate state
        });

        ret.addActionItemList("actionItemList_1", "Agent_01/S_Off", {"DefaultFG/Off", "PlatformFG/Off"});
        ret.addActionItemList("actionItemList_2", "Agent_01/S_On", {"DefaultFG/On", "PlatformFG/On"});
        ret.addActionItemList("actionItemList_3", "Agent_01/S_Calibrate",
                              {"DefaultFG/Calibrate", "SYNC", "PlatformFG/Calibrate"});
        ret.addActionItemList("actionItemList_4", "Agent_02/S_Off", {"FG1/Off", "FG2/Off", "FG3/Off"});
        ret.addActionItemList("actionItemList_5", "Agent_02/S_On", {"FG1/On", "FG2/On", "FG3/On"});
        ret.addActionItemList("actionItemList_6", "Agent_02/S_Calibrate",
                              {"FG1/Calibrate", "FG2/Calibrate", "FG3/Calibrate"});
        ret.addActionItemList("actionItemList_7", "Controller/S_Off",
                              {"MachineFG/Off", "Agent_01/stop", "Agent_02/stop"});
        ret.addActionItemList("actionItemList_8", "Controller/S_Startup",
                              {"MachineFG/Startup", "SYNC", "Agent_01/start", "Agent_02/start"});
        ret.addActionItemList("actionItemList_9", "Controller/S_Full", {"Agent_01/start", "SYNC", "Agent_02/start"});
        ret.addActionItemList("actionItemList_10", "Controller/S_Calibrate",
                              {"Agent_01/stop", "SYNC", "Agent_02/stop"});
        ret.addActionItemList("actionItemList_11", "Controller/S_AgentHasParameter", {"Agent_02/start/S_On"});
        ret.addActionItemList("actionItemList_12", "Controller/S_AgentRunningHasParameterCalibrate",
                              {"Agent_02/start/S_Calibrate"});
        ret.addActionItemList("actionItemList_13", "Controller/S_AgentNoParameter", {"Agent_02/start"});
        ret.addActionItemList("actionItemList_14", "Controller/S_AgentRunningNoParameter", {"Agent_02/start"});
        ret.addActionItemList("actionItemList_15", "Controller/S_RequestCanceled",
                              {"FG1/Calibrate", "SYNC", "FG2/Calibrate", "SYNC", "FG3/Calibrate", "SYNC", "FG1/On",
                               "SYNC", "FG2/On", "SYNC", "FG3/On"});

        return ret;
    }

    /// @brief A configuration in which Agent02 is in Off initially.
    /// @return
    static SMMConfiguration Agent02Off()
    {
        SMMConfiguration ret;

        ret.stateMachines.push_back({
            "Controller",                                            // Name
            "/RB/VRTE/ServiceInstances/FlexibleSafety_MD_SMS_PSSI",  // Service Instance Reference
            {                                                        // LookupTable
             {"100", "S_Startup", "S_Calibrate"},
             {"101", "S_Startup", "S_Full"},
             {"100", "S_Full", "S_Calibrate"},
             {"102", "S_Startup", "S_AgentNoParameter"},
             {"103", "S_AgentNoParameter", "S_AgentRunningNoParameter"},
             {"104", "S_Startup", "S_AgentHasParameter"},
             {"105", "S_AgentHasParameter", "S_AgentRunningHasParameterCalibrate"},
             {"106", "S_Startup", "S_RequestCanceled"}},
            {// State Definitions
             "S_Startup", "S_Full", "S_Calibrate", "S_AgentHasParameter", "S_AgentRunningHasParameterCalibrate",
             "S_AgentNoParameter", "S_AgentRunningNoParameter", "S_RequestCanceled"},
            "S_Startup",          // Initial Mode
            "S_Calibrate",        // Final Mode
            "Controller",         // Functionality Type
            "S_PrepareUpdate",    // PrepareUpdate state
            "S_PrepareRollback",  // PrepareRollback state
            "S_Full"              // VerifyUpdate state
        });

        ret.stateMachines.push_back({
            "Agent_01",                                               // Name
            "/RB/VRTE/ServiceInstances/FlexibleSafety_MD_SMS_PSSI1",  // Service Instance Reference
            {                                                         // LookupTable
             {"1000", "S_Off", "S_On"},
             {"1000", "S_On", "S_Off"},
             {"1001", "S_On", "S_Calibrate"}},
            {// State Definitions
             "S_On", "S_Off", "S_Calibrate"},
            "S_On",   // Initial Mode
            "S_Off",  // Final Mode
            "Agent",  // Functionality Type
            "S_Off",  // PrepareUpdate state
            "S_Off",  // PrepareRollback state
            "S_On"    // VerifyUpdate state
        });

        ret.stateMachines.push_back({
            "Agent_02",                                               // Name
            "/RB/VRTE/ServiceInstances/FlexibleSafety_MD_SMS_PSSI2",  // Service Instance Reference
            {                                                         // LookupTable
             {"2000", "S_Off", "S_On"},
             {"2001", "S_Off", "S_On"},
             {"2002", "S_On", "S_Calibrate"}},
            {// State Definitions
             "S_On", "S_Off", "S_Calibrate"},
            "S_Off",  // Initial Mode
            "S_Off",  // Final Mode
            "Agent",  // Functionality Type
            "S_Off",  // PrepareUpdate state
            "S_Off",  // PrepareRollback state
            "S_On"    // VerifyUpdate state
        });

        ret.addActionItemList("actionItemList_1", "Agent_01/S_Off", {"DefaultFG/Off", "PlatformFG/Off"});
        ret.addActionItemList("actionItemList_2", "Agent_01/S_On", {"DefaultFG/On", "PlatformFG/On"});
        ret.addActionItemList("actionItemList_3", "Agent_01/S_Calibrate",
                              {"DefaultFG/Calibrate", "SYNC", "PlatformFG/Calibrate"});
        ret.addActionItemList("actionItemList_4", "Agent_02/S_Off", {"FG1/Off", "FG2/Off", "FG3/Off"});
        ret.addActionItemList("actionItemList_5", "Agent_02/S_On", {"FG1/On", "FG2/On", "FG3/On"});
        ret.addActionItemList("actionItemList_6", "Agent_02/S_Calibrate",
                              {"FG1/Calibrate", "FG2/Calibrate", "FG3/Calibrate"});
        ret.addActionItemList("actionItemList_7", "Controller/S_Off",
                              {"MachineFG/Off", "Agent_01/stop", "Agent_02/stop"});
        ret.addActionItemList("actionItemList_8", "Controller/S_Startup",
                              {"MachineFG/Startup", "SYNC", "Agent_01/start", "Agent_02/start"});
        ret.addActionItemList("actionItemList_9", "Controller/S_Full", {"Agent_01/start", "SYNC", "Agent_02/start"});
        ret.addActionItemList("actionItemList_10", "Controller/S_Calibrate",
                              {"Agent_01/stop", "SYNC", "Agent_02/stop"});
        ret.addActionItemList("actionItemList_11", "Controller/S_AgentHasParameter", {"Agent_02/start/S_On"});
        ret.addActionItemList("actionItemList_12", "Controller/S_AgentRunningHasParameterCalibrate",
                              {"Agent_02/start/S_Calibrate"});
        ret.addActionItemList("actionItemList_13", "Controller/S_AgentNoParameter", {"Agent_02/start"});
        ret.addActionItemList("actionItemList_14", "Controller/S_AgentRunningNoParameter", {"Agent_02/start"});
        ret.addActionItemList("actionItemList_15", "Controller/S_RequestCanceled",
                              {"FG1/Calibrate", "SYNC", "FG2/Calibrate", "SYNC", "FG3/Calibrate", "SYNC", "FG1/On",
                               "SYNC", "FG2/On", "SYNC", "FG3/On"});

        return ret;
    }

    void addActionItemList(const bosch::vrte::stm::String&                           f_name,
                           const bosch::vrte::stm::String&                           f_affectedState,
                           const bosch::vrte::stm::Vector<bosch::vrte::stm::String>& f_actionItems,
                           const bosch::vrte::stm::String&                           f_timeoutValue = "30")
    {
        actionItemLists.push_back({f_name, f_affectedState, f_actionItems, f_timeoutValue});
    }
};
