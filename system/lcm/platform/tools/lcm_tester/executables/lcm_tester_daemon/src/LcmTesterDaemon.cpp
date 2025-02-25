#include <chrono>
#include <thread>
#include <iostream>

#include "LcmTesterDaemon.hpp"
#include "sysmode_helper.hpp"

#include <ctime>
#include <iomanip>

#include "logging.hpp"

#define LOG_INFO stm::ScopedCout("")

namespace stm
{
namespace tester
{

const std::map<std::string, std::function<std::unique_ptr<ICommand<LcmTesterDaemon>>(LcmTesterDaemon*)>> g_command_factory
{
    {Cmd_Soc_Mode,          [](LcmTesterDaemon *tester){ return createCmd<SocModeCmd>(tester); }},         // sys_mode set xx 
    {Cmd_Vm_State,          [](LcmTesterDaemon *tester){ return createCmd<VmStateCmd>(tester); }},         // vm_state get 
    {Cmd_Ecu_State,         [](LcmTesterDaemon *tester){ return createCmd<EcuStateCmd>(tester); }},        // ecu_state get 
    {Cmd_Update_Session,    [](LcmTesterDaemon *tester){ return createCmd<UpdateSessionCmd>(tester); }},   // update_session set 
    {Cmd_Custom_Reset,      [](LcmTesterDaemon *tester){ return createCmd<CustomResetCmd>(tester); }},     // custom_reset set 
    {Cmd_Diag_Active,       [](LcmTesterDaemon *tester){ return createCmd<DiagActiveCmd>(tester); }},      // diag_active set 
};

LcmTesterDaemon::LcmTesterDaemon(const char *name, CBaseWorker *worker)
: CBaseServer(name, worker)
{
}

LcmTesterDaemon::~LcmTesterDaemon()
{
}

void printJson(const std::string &key, const std::string &value)
{
    stm::ScopedCout("") << "{'" << key << "' : '" << value << "'}";
}

bool LcmTesterDaemon::SetSocMode(const std::string &sys_mode)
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

bool LcmTesterDaemon::GetVMState()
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

bool LcmTesterDaemon::GetECUState()
{
    auto future = _core.GetECUState();
    if (ara::core::future_status::kReady == future.wait_for(std::chrono::seconds(3))) {
        auto res = future.get();
        std::string value = "["
            + CSysModeHelper::SysMode2Str(res.SysModes[0]) + "]";

        printJson(Cmd_Ecu_State, value);
        return true;
    } else {
        std::string value = "[Invalid]";
        printJson(Cmd_Ecu_State, value);
    }
    return false;
}

bool LcmTesterDaemon::RequestUpdateSessionForNextBoot()
{
    auto future = _core.RequestUpdateSessionForNextBoot();
    const auto& data = future.get();
    std::ignore = data;
    //if (data.stmerror == 0xFF) {
    //    printJson(Cmd_Update_Session, "Invalid");
    //    return false;
    //}
    printJson(Cmd_Update_Session, "OK");
    return true;
}

bool LcmTesterDaemon::CustomResetRequest()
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

bool LcmTesterDaemon::DiagActiveRequest()
{
    _core.DiagActiveRequest();
    printJson(Cmd_Diag_Active, "OK");
    return true;
}

void LcmTesterDaemon::Execute(const std::string &command_name, const std::string &command_type, ParamType args)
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

void LcmTesterDaemon::onOnline(const CFdbOnlineInfo &info)
{
    LOG_INFO << "server session up: " << info.mConnId << ", secure: " << info.mCtrlFlag;
    if (info.mFirstOrLast) {
    }
}

void LcmTesterDaemon::onOffline(const CFdbOnlineInfo &info)
{
    LOG_INFO << "server session shutdown: " << info.mConnId << ", secure: " << info.mCtrlFlag;
    if (info.mFirstOrLast) {
    }
}

void LcmTesterDaemon::onInvoke(CBaseJob::Ptr &msg_ref)
{
    auto msg = castToMessage<CFdbMessage*>(msg_ref);

    LOG_INFO << "onInvoke called, code: " << msg->code();

    switch (msg->code())
    {
        default:
        break;        
    }
}

void LcmTesterDaemon::onSubscribe(CBaseJob::Ptr &msg_ref)
{
    std::ignore = msg_ref;
    LOG_INFO << "onSubscribe called";
}

}  // namespace tester
}  // namespace stm
