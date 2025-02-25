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

/// @file         src/app/lionDemo/Executable/src/DemoApplication.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       xqu7sgh
/// @version
/// @remarks

#include <functional>
#include "DemoApplication.hpp"
#include "logcontextcapturer.hpp"
#include <Poco/Util/ServerApplication.h>
#include "jsonpersistence.hpp"
#include "typesdefine.hpp"

using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;
using namespace std;
using namespace bosch::bsw;

DemoApplication* DemoApplication::instance = nullptr;

namespace
{
inline std::string result2Str(int32_t result)
{
    /* PRQA S 2328 EOF # RB_DEVIATION_PJ-W3_qacpp_2328 */
    static const Map<int32_t, std::string> result2StrMap{
        {0, "SUCCEED"},
        {1, "IDLE"},
        {2, "UPGRADING"},
        {3, "WRITEDONE"},
        {4, "BACKUP"},
        {-1, "FAILED"},
        {-2, "PATH_NOT_EXIST"},
        {-3, "PACKAGE_SIGN_FAILED"},
        {-4, "PACKAGE_UNZIP_FAILED"},
        {-5, "SPACE_NOT_ENOUGH"},
        {-6, "SET_PARTITION_FAILED"},
        {-7, "PATCH_FAILED"},
        {-8, "CONDITION_NOT_ENOUGH"},
        {-9, "CONGIF_FAILED"},
        {-10, "INTER_LOGIC_ERROR"},
        {-11, "ENTER_UPGRADE_FAILED"},
        {-12, "PACKAGE_TRANSFER_FAILED"},
        {-13, "ACTIVE_FAILED"},
        {-14, "ROLLBACK_FAILED"},
        {-15, "ROLLBACK_SUCCESS"},
        {-16, "EXIT_UPGRADE_FAILED"},

    };
    const auto& it = result2StrMap.find(result);
    if (it != result2StrMap.end()) {
        return it->second;
    }
    return "Unknown";
}
}  // namespace

void DemoApplication::defineOptions(OptionSet& options)
{
    Application::defineOptions(options);

    options.addOption(
        Option("help", "h", "Display help information")
            .required(false)
            .repeatable(false)
            .callback(Poco::Util::OptionCallback<DemoApplication>(this, &DemoApplication::handleHelp)));

    options.addOption(
        Option("interface-test", "i", "Run interface test")
            .required(false)
            .repeatable(false)
            .callback(Poco::Util::OptionCallback<DemoApplication>(this, &DemoApplication::handleInterfaceTest)));

    options.addOption(
        Option("upgrader-test", "u", "Run upgrader test")
            .required(false)
            .repeatable(false)
            .callback(Poco::Util::OptionCallback<DemoApplication>(this, &DemoApplication::handleUpgraderTest)));

    options.addOption(
        Option("one-cmd", "m", "one command tool trigger/getresult/reboot")
            .required(false)
            .repeatable(false)
            .argument("cmd")  // 设置选项接受一个参数，"cmd" 是参数的占位符
            .callback(Poco::Util::OptionCallback<DemoApplication>(this, &DemoApplication::handleOneCmdTool)));

    options.addOption(
        Option("config", "c", "change config")
            .required(false)
            .repeatable(false)
            .callback(Poco::Util::OptionCallback<DemoApplication>(this, &DemoApplication::handleDebugTest)));
}

void DemoApplication::handleHelp(const std::string& name, const std::string& value)
{
    std::ignore = name;
    std::ignore = value;

    HelpFormatter helpFormatter(options());
    helpFormatter.setCommand(commandName());
    helpFormatter.setUsage("OPTIONS");
    helpFormatter.setHeader("This is a demo command-line application.");
    helpFormatter.format(std::cout);
    stopOptionsProcessing();
}

void DemoApplication::handleUpgraderTest(const std::string& name, const std::string& value)
{
    std::ignore = name;
    DebugL << value;
    std::ignore = value;
    m_upgrader.start();

    while (!m_stopMain) {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}
void DemoApplication::handleInterfaceTest(const std::string& name, const std::string& value)
{
    std::ignore = name;
    std::ignore = value;

    instance = this;

    while (m_stopMain.load() == false && cin.good()) {
        printMenu();
        cout << "> ";
        getline(cin, m_cmd_line);

        try {
            if (m_cmd_line == "1" || m_cmd_line == "/init") {
                int32_t result = lionOtaOemInit();
                cout << "lionOtaOemInit result: " << result << endl;
            }
            else if (m_cmd_line == "2" || m_cmd_line == "/deinit") {
                int32_t result = lionOtaOemDeinit();
                cout << "lionOtaOemDeinit result: " << result << endl;
            }
            else if (m_cmd_line == "3" || m_cmd_line == "/registerProgressCb") {
                int32_t result = lionOtaRegisterUpgradeProgressCallback(&DemoApplication::static_interfacetest_UpgradeProgressCallback);
                cout << "lionOtaRegisterUpgradeProgressCallback result: " << result << endl;
            }
            else if (m_cmd_line == "4" || m_cmd_line == "/unregisterProgressCb") {
                int32_t result = lionOtaUnregisterUpgradeProgressCallback(&DemoApplication::static_interfacetest_UpgradeProgressCallback);
                cout << "lionOtaUnregisterUpgradeProgressCallback result: " << result << endl;
            }
            else if (m_cmd_line == "5" || m_cmd_line == "/registerResultCb") {
                int32_t result = lionOtaRegisterUpgradeResultCallback(&DemoApplication::static_interfacetest_UpgradeResultCallback);
                cout << "lionOtaRegisterUpgradeResultCallback result: " << result << endl;
            }
            else if (m_cmd_line == "6" || m_cmd_line == "/unregisterResultCb") {
                int32_t result = lionOtaUnregisterUpgradeResultCallback(&DemoApplication::static_interfacetest_UpgradeResultCallback);
                cout << "lionOtaUnregisterUpgradeResultCallback result: " << result << endl;
            }
            else if (m_cmd_line == "7" || m_cmd_line == "/upgrade") {
                ADM_SYSI4UCL_OEM_ECU_ID_T ecuId = {1, 2, 3, 4};
                char zipPath[256] = {"/ota/update.zip"};
                char rsaPath[256] = {"/ota/update.rsa"};

                ADM_SYSI4UCL_IMAGE_INFO_T imageInfoArray[2];
                imageInfoArray[0].imagePath = (int8_t*)zipPath;
                imageInfoArray[0].eType = ADM_SYSI4UCL_IMAGE_TYPE_ZIP;

                imageInfoArray[1].imagePath = (int8_t*)rsaPath;
                imageInfoArray[1].eType = ADM_SYSI4UCL_IMAGE_TYPE_RSA;

                int32_t result = lionOtaDoUpgrade(&ecuId, imageInfoArray, 2);
                cout << "lionOtaDoUpgrade result: " << result << endl;
            }
            else if (m_cmd_line == "8" || m_cmd_line == "/progress") {
                ADM_SYSI4UCL_OEM_ECU_ID_T ecuId = {1, 2, 3, 4};
                int32_t progress = 0;
                int32_t result = lionOtaGetUpgradeProgress(&ecuId, &progress);
                cout << "lionOtaGetUpgradeProgress result: " << result << ", progress: " << progress << "%" << endl;
            }
            else if (m_cmd_line == "9" || m_cmd_line == "/result") {
                ADM_SYSI4UCL_OEM_ECU_ID_T ecuId = {1, 2, 3, 4};
                int32_t upgradeResult = 0;
                int32_t result = lionOtaGetUpgradeResult(&ecuId, &upgradeResult);
                cout << "lionOtaGetUpgradeResult result: " << result << ", upgrade result: " << upgradeResult << "(" << result2Str(upgradeResult) << ")" << endl;
            }
            else if (m_cmd_line == "10" || m_cmd_line == "/getSlot") {
                int32_t result = lionOtaGetCurrentSlot();
                cout << "lionOtaGetCurrentSlot result: " << result << endl;
            }
            else if (m_cmd_line == "11" || m_cmd_line == "/setSlot") {
                bool result = lionOtaSetChangeSectionSlot();
                cout << "lionOtaSetChangeSectionSlot result: " << result << endl;
            }
            else if (m_cmd_line == "12" || m_cmd_line == "/reboot") {
                lionOtaUpdateAndReboot();
                cout << "lionOtaUpdateAndReboot called" << endl;
            }
            else if (m_cmd_line == "13" || m_cmd_line == "/readDID") {
                ADM_SYSI4UCL_OEM_ECU_ID_T ecuId = {1, 2, 3, 4};
                int8_t data[256] = {0};
                const uint32_t dataLen = sizeof(data);
                cout << "input hex did: ";
                string did_str;
                getline(cin, did_str);
                if (did_str.substr(0, 2) == "0x") {
                    did_str = did_str.substr(2);
                }

                int32_t did = 0;
                try {
                    did = stoi(did_str, nullptr, 16);
                }
                catch (const std::exception& ex) {
                    std::cerr << "invalid input: " << ex.what() << std::endl;
                }
                int32_t result = lionOtaDidRead(&ecuId, did, data, dataLen);
                cout << "lionOtaDidRead result: " << result << ", data: " << data << endl;
            }
            else if (m_cmd_line == "0" || m_cmd_line == "/exit") {
                int32_t result = lionOtaOemDeinit();
                cout << "lionOtaDidRead result: " << result << endl;
                m_stopMain = true;
            }
            else {
                cerr << "Invalid action" << endl;
            }
        }
        catch (const exception& ex) {
            cerr << "Exception: " << ex.what() << endl;
        }

        cout << "\n---------------------------------------------------------------" << endl;
    }
}

int DemoApplication::main(const std::vector<std::string>& args)
{
    bosch::bsw::swupdate::utl::ThreadHelper::setThreadName("app");
    if (args.empty()) {
    }
    return Application::EXIT_OK;
}

void DemoApplication::initialize(Application& self)
{
    Application::initialize(self);
}
void DemoApplication::printMenu()
{
    cout << "1. init ECU" << endl;
    cout << "2. deinit ECU" << endl;
    cout << "3. register progress callback" << endl;
    cout << "4. deregister progress callback" << endl;
    cout << "5. register result callback" << endl;
    cout << "6. deregister result callback" << endl;
    cout << "7. upgrade" << endl;
    cout << "8. get progress" << endl;
    cout << "9. get result" << endl;
    cout << "10. get current boot chain" << endl;
    cout << "11. rollback boot chain(this would switch boot chain and rollback current boot chain)" << endl;
    cout << "12. activate and reboot" << endl;
    cout << "13. read did" << endl;
    cout << "0.  exit" << endl;
}

int32_t DemoApplication::interfacetest_upgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress) const
{
    if (pstEcuId) {
        cout << "Upgrade progress for ECU ID " << pstEcuId->requestId << " :, progress : " << progress << "%"
             << ", response_id : " << pstEcuId->responseId << ", function_id : " << pstEcuId->functionId << ", sw_did : " << pstEcuId->swDid << endl;
    }
    return 0;
}

int32_t DemoApplication::interfacetest_upgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result) const
{
    if (pstEcuId) {
        cout << "Upgrade result for ECU ID " << pstEcuId->requestId << ":, result : " << result << "(" << result2Str(result) << "), response_id : " << pstEcuId->responseId << ", function_id : " << pstEcuId->functionId << ", sw_did : " << pstEcuId->swDid << endl;
    }
    return 0;
}
int32_t DemoApplication::static_interfacetest_UpgradeResultCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const int32_t result)
{
    if (instance) {
        return instance->interfacetest_upgradeResultCallback(pstEcuId, result);
    }
    return -1;
}
int32_t DemoApplication::static_interfacetest_UpgradeProgressCallback(const ADM_SYSI4UCL_OEM_ECU_ID_T* pstEcuId, const uint32_t progress)
{
    if (instance) {
        return instance->interfacetest_upgradeProgressCallback(pstEcuId, progress);
    }
    return -1;
}

void DemoApplication::uninitialize()
{
    m_stopMain = true;

    m_upgrader.stop();
    Application::uninitialize();
}

void DemoApplication::handleDebugTest(const string& name, const string& _value)
{
    std::ignore = name;
    std::ignore = _value;

    Persistence::Ptr otaClientPer = std::make_shared<JsonPersistence>(String("/ota/bsw/persist/ota.db"));
    std::string cmd_line;
    while (cin.good() && m_stopMain == false) {
        cout << "1.Set Skip Check Vehicle Condition ON" << endl;
        cout << "2.Set Skip Check Vehicle Condition OFF" << endl;
        cout << "0.exit" << endl;
        cout << "> please input action number:" << endl;

        try {
            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                const String FLAG{"SkipCheckVehicleConditionForTestField"};
                otaClientPer->StoreValue(FLAG, static_cast<UInt16>(1));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    cout << "-------------------------------------------------------------" << endl;
                    cout << "Current Status: Skip Check Vehicle Condition ON" << endl;
                    cout << "-------------------------------------------------------------" << endl;
                }
                else {
                    cout << "-------------------------------------------------------------" << endl;
                    cout << "Current Status: Can't Skip Check Vehicle Condition (3km/h,P) OFF" << endl;
                    cout << "-------------------------------------------------------------" << endl;
                }
            }
            else if (cmd_line == "2") {
                const String FLAG{"SkipCheckVehicleConditionForTestField"};
                otaClientPer->StoreValue(FLAG, static_cast<UInt16>(0));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    cout << "-------------------------------------------------------------" << endl;
                    cout << "Current Status: Skip Check Vehicle Condition ON" << endl;
                    cout << "-------------------------------------------------------------" << endl;
                }
                else {
                    cout << "-------------------------------------------------------------" << endl;
                    cout << "Current Status: Can't Skip Check Vehicle Condition (3km/h,P) OFF" << endl;
                    cout << "-------------------------------------------------------------" << endl;
                }
            }
            else if (cmd_line == "0") {
                return;
            }
            else {
            }
        }
        catch (std::exception& ex) {
            cout << ex.what() << endl;
        }
    }
}

void DemoApplication::handleOneCmdTool(const string& name, const string& value)
{
    if (name != "one-cmd")
        return;

    if (value == "trigger") {
        m_upgrader.start();
        m_upgrader.getResult();
        m_upgrader.stop();
    }

    if (value == "getresult") {
        m_upgrader.getResult();
        m_upgrader.stop();
    }

    if (value == "reboot") {
        m_upgrader.reboot();
    }
}
