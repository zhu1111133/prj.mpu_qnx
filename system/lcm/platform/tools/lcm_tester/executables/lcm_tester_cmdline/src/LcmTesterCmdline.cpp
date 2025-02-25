#include <chrono>
#include <thread>
#include <iostream>

#include "LcmTesterCmdline.hpp"
#include "sysmode_helper.hpp"

#include <ctime>
#include <iomanip>

#include "logging.hpp"

namespace stm
{
namespace tester
{

const std::map<std::string, std::function<std::unique_ptr<ICommand<LcmTesterCmdline>>(LcmTesterCmdline*)>> g_command_factory
{
    {Cmd_Soc_Mode,          [](LcmTesterCmdline *tester){ return createCmd<SocModeCmd>(tester); }},             // sys_mode set xx 
    {Cmd_Vm_State,          [](LcmTesterCmdline *tester){ return createCmd<VmStateCmd>(tester); }},             // vm_state get 
    {Cmd_Ecu_State,         [](LcmTesterCmdline *tester){ return createCmd<EcuStateCmd>(tester); }},            // ecu_state get 
    {Cmd_Update_Session,    [](LcmTesterCmdline *tester){ return createCmd<UpdateSessionCmd>(tester); }},       // update_session set 
    {Cmd_Custom_Reset,      [](LcmTesterCmdline *tester){ return createCmd<CustomResetCmd>(tester); }},         // custom_reset set 
    {Cmd_Diag_Active,       [](LcmTesterCmdline *tester){ return createCmd<DiagActiveCmd>(tester); }},          // diag_active set 
    {Cmd_Diag_Hard_Reset,   [](LcmTesterCmdline *tester){ return createCmd<RequestHardResetCmd>(tester); }},    // diag_hard_reset set 
    {Cmd_Diag_Soft_Reset,   [](LcmTesterCmdline *tester){ return createCmd<RequestSoftResetCmd>(tester); }},    // diag_soft_reset set 
};

LcmTesterCmdline::LcmTesterCmdline()
{
}

LcmTesterCmdline::~LcmTesterCmdline()
{
}

void printJson(const std::string &key, const std::string &value)
{
    stm::ScopedCout("") << "{\"" << key << "\" : \"" << value << "\"}";
}

void printJson(const std::string &key, const std::vector<std::string> &list)
{
    std::cout << "{\"" << key << "\" : [";
 
    std::string items;
    for (auto& item : list) {
        items += "\"" + item + "\",";
    }
    std::cout << items.substr(0, items.length()-1);

    stm::ScopedCout("") << "]}";
}

void printJson(const std::map<std::string, std::vector<std::string>> &list_map)
{
    std::cout << "{";
 
    std::string items;
    for(auto& pair : list_map) {
        items += "\"" + pair.first + "\":[";

        for (auto& item : pair.second) {
            items += "\"" + item + "\",";
        }
        items = items.substr(0, items.length()-1) + "],";
    }
    if (not items.empty()) {
        items = items.substr(0, items.length()-1);
    }
    std::cout << items;
    stm::ScopedCout("") << "}";
}

bool LcmTesterCmdline::SetSocMode(const std::string &sys_mode)
{
    ecu::SysModeType native_soc_mode;
    bool ret = ecu::SysModeType_String_To_Enum(sys_mode, native_soc_mode);
    if (ret == false) {
        printJson(Cmd_Soc_Mode, "Invalid");
        return false;
    }

    ara::sm::SysModeType ara_soc_mode = static_cast<ara::sm::SysModeType>(native_soc_mode);
    auto future = _core.SetSocMode(ara_soc_mode);
    if (ara::core::future_status::kReady == future.wait_for(std::chrono::seconds(3))) {
        ara::sm::SysModeType soc_mode_set_result = future.get();
        if (soc_mode_set_result == ara_soc_mode) {
            printJson(Cmd_Soc_Mode, sys_mode);
            return true;
        } else {
            printJson(Cmd_Soc_Mode, "Invalid");
            return false;
        }
    } else {
        printJson(Cmd_Soc_Mode, "Invalid");
        return false;
    }
    return true;
}

bool LcmTesterCmdline::GetVMState()
{
    auto future = _core.GetVMState();
    auto iter = g_nv_vm_state_2_str.find(future.get().cur_vm_state);
    if (iter != g_nv_vm_state_2_str.end()) {
        printJson(Cmd_Vm_State, iter->second);
        return true;
    }

    printJson(Cmd_Vm_State, "Invalid");
    return false;
}

bool LcmTesterCmdline::GetECUState()
{
    auto future = _core.GetECUState();
    if (ara::core::future_status::kReady == future.wait_for(std::chrono::seconds(3))) {
        auto res = future.get();
        std::vector<std::string> str_soc_modes;
        for (auto& sys_mode : res.SysModes) {
            str_soc_modes.push_back(CSysModeHelper::SysMode2Str(sys_mode));
        }
        std::map<std::string, std::vector<std::string>> list_map
        {
            {"soc", str_soc_modes}
        };

        printJson(list_map);
        return true;
    } else {
        std::map<std::string, std::vector<std::string>> list_map
        {
            {"soc", {"Invalid"}},
        };
        printJson(list_map);
    }
    return false;
}

bool LcmTesterCmdline::RequestUpdateSessionForNextBoot()
{
    auto future = _core.RequestUpdateSessionForNextBoot();
    const auto& data = future.get();
    //if (data.stmerror == 0xFF) {
    //    printJson(Cmd_Update_Session, "Invalid");
    //    return false;
    //}
    std::ignore = data;
    printJson(Cmd_Update_Session, "OK");
    return true;
}

bool LcmTesterCmdline::CustomResetRequest()
{
    auto future = _core.CustomResetRequest();

    const auto& data = future.get();
    if (data.reset_deley_time == std::numeric_limits<uint32_t>::max()) {
        printJson(Cmd_Custom_Reset, "Invalid");
        return false;
    }
    printJson(Cmd_Custom_Reset, "OK");
    return true;
}

bool LcmTesterCmdline::DiagActiveRequest()
{
    _core.DiagActiveRequest();
    printJson(Cmd_Diag_Active, "OK");
    return true;
}

bool LcmTesterCmdline::DiagEcuHardResetRequest()
{
    diagEcuResetRequest(true);
    printJson(Cmd_Diag_Hard_Reset, "OK");
    return true;
}

bool LcmTesterCmdline::DiagEcuSoftResetRequest()
{
    diagEcuResetRequest(false);
    printJson(Cmd_Diag_Soft_Reset, "OK");
    return true;
}

bool LcmTesterCmdline::diagEcuResetRequest(bool hard)
{
    std::ignore = hard;
    //_core.DiagEcuResetRequest(hard);
    return true;
}

void LcmTesterCmdline::Execute(const std::string &command_name, const std::string &command_type, ParamType args)
{
    auto iter = g_command_factory.find(command_name);
    if (iter == g_command_factory.end()) {
        printJson(command_name, "Invalid");
        return;
    }

    if (command_type != CmdType_Get && command_type != CmdType_Set) {
        printJson(command_name, "Invalid");
        return;
    }

    auto cmd_obj = iter->second(this);
    if (command_type == CmdType_Get) {
        cmd_obj->Get();
    } else {
        cmd_obj->Set(args);
    }
}

}  // namespace tester
}  // namespace stm
