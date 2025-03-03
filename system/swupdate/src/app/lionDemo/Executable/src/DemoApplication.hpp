/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         src/app/lionDemo/Executable/src/DemoApplication.hpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#ifndef DEMOAPPLICATION_HPP
#define DEMOAPPLICATION_HPP

#include <Poco/Util/Application.h>
#include <Poco/Util/Option.h>
#include <Poco/Util/OptionSet.h>
#include <Poco/Util/HelpFormatter.h>
#include <iostream>

#include "Upgrader.hpp"

extern "C" {
#include "lion_ota_oemUpgrade_if.h"
};

using Poco::Util::Application;
using Poco::Util::Option;
using Poco::Util::OptionSet;
using Poco::Util::HelpFormatter;

class DemoApplication : public Application
{
protected:
    void initialize(Application& self) override;
    void uninitialize() override;
    void defineOptions(OptionSet& options) override;
    void handleHelp(const std::string& name, const std::string& value);
    int main(const std::vector<std::string>& args) override;

    void handleInterfaceTest(const std::string& name, const std::string& value);
    void handleUpgraderTest(const std::string& name, const std::string& value);
    void handleDebugTest(const std::string& name, const std::string& value);
    void handleOneCmdTool(const std::string& name, const std::string& value);

    int32_t interfacetest_upgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress) const;
    int32_t interfacetest_upgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result) const;

    static int32_t static_interfacetest_UpgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress);
    static int32_t static_interfacetest_UpgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result);

    void printMenu();
    inline const char* logComponentName() const { return "DemoApp"; }  // PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724

private:
    std::string m_cmd_line{""};
    std::atomic<bool> m_stopMain{false};

    static DemoApplication* instance;

    Upgrader m_upgrader;

};




#endif  //DEMOAPPLICATION_HPP
