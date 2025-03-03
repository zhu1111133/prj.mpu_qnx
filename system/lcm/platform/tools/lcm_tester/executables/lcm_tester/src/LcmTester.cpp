#include <chrono>
#include <thread>
#include <iostream>
#include <ctime>
#include <iomanip>

#include "LcmTester.hpp"
#include "sysmode_helper.hpp"

#include "logging.hpp"

#define LOG_TAG "Lcm_Tester"
#define LOG_ERROR stm::ScopedCout(LOG_TAG)
#define LOG_INFO stm::ScopedCout(LOG_TAG)
#define log_info stm::ScopedCout("")

namespace stm
{
namespace tester
{

const std::map<std::string, std::function<std::unique_ptr<ICommand<LcmTester>>(LcmTester*)>> g_command_factory
{
    {Cmd_Soc_Mode,          [](LcmTester *tester){ return createCmd<SocModeCmd>(tester); }},         // sys_mode set xx 
    {Cmd_Vm_State,          [](LcmTester *tester){ return createCmd<VmStateCmd>(tester); }},         // vm_state get 
    {Cmd_Ecu_State,         [](LcmTester *tester){ return createCmd<EcuStateCmd>(tester); }},        // ecu_state get 
    {Cmd_Update_Session,    [](LcmTester *tester){ return createCmd<UpdateSessionCmd>(tester); }},   // update_session set 
    {Cmd_Custom_Reset,      [](LcmTester *tester){ return createCmd<CustomResetCmd>(tester); }},     // custom_reset set 
    {Cmd_Diag_Active,       [](LcmTester *tester){ return createCmd<DiagActiveCmd>(tester); }},      // diag_active set 
};

LcmTester::LcmTester()
: _event_loop{"lcm_tester"}
{
}

LcmTester::~LcmTester()
{
}

void LcmTester::Init()
{
    _core.InitReceivers();
}

void LcmTester::Run()
{
    _event_loop.Start();
}

void LcmTester::Shutdown()
{
    _event_loop.Stop();
}

bool LcmTester::SetSocMode(const std::string &sys_mode)
{
    ecu::SysModeType native_soc_mode;
    bool ret = ecu::SysModeType_String_To_Enum(sys_mode, native_soc_mode);
    if (ret == false) {
        LOG_ERROR << "[" << sys_mode << "] is NOT valid, pls check";
        return false;
    }

    ara::sm::SysModeType ara_soc_mode = static_cast<ara::sm::SysModeType>(native_soc_mode);
    LOG_INFO << "SetSocMode: " << sys_mode;

    auto future = _core.SetSocMode(ara_soc_mode);
    if (ara::core::future_status::kReady == future.wait_for(std::chrono::seconds(3))) {
        ara::sm::SysModeType soc_mode_set_result = future.get();
        if (soc_mode_set_result == ara_soc_mode) {
            LOG_INFO << ">>>>>Set SysMode : " << sys_mode << " ::success";
            return true;
        } else {
            LOG_ERROR << ">>>>>>Set SysMode : " << sys_mode << " ::failure";
            return false;
        }
    } else {
        LOG_ERROR << ">>>>>>Set SysMode : " << sys_mode << " ::timeout";
        return false;
    }
    return true;
}

bool LcmTester::GetVMState()
{
    LOG_INFO << "------------------- " ;
    LOG_INFO << "Get VM State"         ;
    LOG_INFO << "------------------- " ;
    auto future = _core.GetVMState();
    auto iter = g_nv_vm_state_2_str.find(future.get().cur_vm_state);
    if (iter != g_nv_vm_state_2_str.end()) {
        LOG_INFO << "Cur VM State : " << iter->second;
        return true;
    }

    LOG_ERROR << "Cur VM State : Invalid";
    return false;
}

bool LcmTester::GetECUState()
{
    LOG_INFO << "------------------- " ;
    LOG_INFO << "Get ECU Mode"      ;
    LOG_INFO << "------------------- " ;

    auto future = _core.GetECUState();
    if (ara::core::future_status::kReady == future.wait_for(std::chrono::seconds(3))) {
        LOG_INFO << "Get ECU Mode ok";
        auto res = future.get();
        LOG_INFO << "master SOC mode : "<< CSysModeHelper::SysMode2Str(res.SysModes[0]);
        LOG_INFO << "------------------- " ;

        return true;
    } else {
        LOG_ERROR << "error: Get ECU State timeout";
    }
    return false;
}

bool LcmTester::RequestUpdateSessionForNextBoot()
{
    log_info << " RequestUpdateSessionForNextBoot";

    auto future = _core.RequestUpdateSessionForNextBoot();
    //const auto& data = future.get();
    //if (data.stmerror == 0xFF) {
    //    LOG_ERROR << "RequestUpdateSessionForNextBoot failed";
    //    return false;
    //}
    return true;
}

bool LcmTester::CustomResetRequest()
{   
    LOG_INFO << "------------------- " ;
    LOG_INFO << "Custom Reset Request ";
    LOG_INFO << "------------------- " ;

    auto future = _core.CustomResetRequest();

    const auto& data = future.get();
    if (data.reset_deley_time == std::numeric_limits<uint32_t>::max()) {
        LOG_ERROR << "CustomResetRequest failed";
        return false;
    }
    return true;
}

bool LcmTester::DiagActiveRequest()
{
    log_info << " DiagActiveRequest";
    _core.DiagActiveRequest();
    return true;
}

void LcmTester::Execute(const std::string &command_name, const std::string &command_type, ParamType args)
{
    auto iter = g_command_factory.find(command_name);
    if (iter == g_command_factory.end()) {
        LOG_ERROR << "cmd:[" << command_name << "] NOT supported, pls check";
        return;
    }

    if (command_type != CmdType_Get && command_type != CmdType_Set) {
        LOG_ERROR << "cmd type(set/get), [" << command_type << "] NOT supported, pls check";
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
