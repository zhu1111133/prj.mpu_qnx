#ifndef LCM_TESTER_LIBRARIES_INCLUDE_COMMAND_SET_HPP
#define LCM_TESTER_LIBRARIES_INCLUDE_COMMAND_SET_HPP

#include <cstdlib>
#include <cstdint>
#include <functional>
#include <map>
#include <tuple>
#include <utility>
#include "ara/core/variant.h"

#include "logging.hpp"

namespace stm
{
template<typename... Args>
using Variant = ara::core::Variant<Args...>;

// support 0~2 args
using ParamType = Variant<
    std::tuple<>,
    std::tuple<std::string>,
    std::tuple<std::string, std::string>
>;
namespace tester
{

template<template<typename> typename Cmd, typename Proxy>
auto createCmd(Proxy *proxy)
{
    return std::make_unique<Cmd<Proxy>>(proxy);
}

template<typename Proxy>
class ICommand
{
public:
    ICommand(Proxy *proxy)
    : _proxy{proxy}
    {}
    virtual ~ICommand() {}

    using ReturnT = typename Proxy::ReturnT;
    virtual ReturnT Set(ParamType args) = 0;
    virtual ReturnT Get() = 0;
protected:
    Proxy *_proxy;    
};

const std::string CmdType_Get{"get"};
const std::string CmdType_Set{"set"};

const std::string Cmd_Soc_Mode{"sys_mode"};
const std::string Cmd_Vm_State{"vm_state"};
const std::string Cmd_Ecu_State{"ecu_state"};
const std::string Cmd_Update_Session{"update_session"};
const std::string Cmd_Custom_Reset{"custom_reset"};
const std::string Cmd_Diag_Hard_Reset{"diag_hard_reset"};
const std::string Cmd_Diag_Soft_Reset{"diag_soft_reset"};
const std::string Cmd_Diag_Active{"diag_active"};
const std::string Cmd_Diag_Reset_Request{"diag_reset_request"};

template<typename Proxy>
class SetOnlyCmd : public ICommand<Proxy>
{
public:
    using ICommand<Proxy>::ICommand;
    using typename ICommand<Proxy>::ReturnT;

    ReturnT Get() final { return false; } // TODO:
};

template<typename Proxy>
class GetOnlyCmd : public ICommand<Proxy>
{
public:
    using ICommand<Proxy>::ICommand;
    using typename ICommand<Proxy>::ReturnT;
    

    ReturnT Set(ParamType) final { return false; } // TODO:
};

template<typename Proxy>
class SocModeCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;
    
    
    ReturnT Set(ParamType args) override
    {
        auto tuple_data = args.template get<std::tuple<std::string>>();
        if (tuple_data == nullptr) {
            stm::ScopedCout("") << "Format: sys_mode set [xx]";
            return false;  // TODO:
        }
        const std::string &sys_mode = std::get<0>(*tuple_data);
        return this->_proxy->SetSocMode(sys_mode);
    }
};

template<typename Proxy>
class VmStateCmd : public GetOnlyCmd<Proxy>
{
public:
    using GetOnlyCmd<Proxy>::GetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;

    ReturnT Get() override
    {
        return this->_proxy->GetVMState();
    }
};

template<typename Proxy>
class EcuStateCmd : public GetOnlyCmd<Proxy>
{
public:
    using GetOnlyCmd<Proxy>::GetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;

    ReturnT Get() override
    {
        return this->_proxy->GetECUState();
    }
};

template<typename Proxy>
class UpdateSessionCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;
    

    ReturnT Set(ParamType) override
    {
        return this->_proxy->RequestUpdateSessionForNextBoot();
    }
};

template<typename Proxy>
class CustomResetCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;
    

    ReturnT Set(ParamType) override
    {
        return this->_proxy->CustomResetRequest();
    }
};

template<typename Proxy>
class DiagActiveCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;
    

    ReturnT Set(ParamType) override
    {
        return this->_proxy->DiagActiveRequest();
    }
};

template<typename Proxy>
class DiagResetRequestCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;
    
    
    ReturnT Set(ParamType args) override
    {
        auto tuple_data = args.template get<std::tuple<std::string>>();
        if (tuple_data == nullptr) {
            stm::ScopedCout("") << "Format: diag reset set [xx]";
            return false;  // TODO:
        }
        const std::string &reset_type = std::get<0>(*tuple_data);
        stm::ScopedCout("") << "Format: diag reset_type: " << reset_type;
        return this->_proxy->DiagResetRequest(reset_type);
    }
};

template<typename Proxy>
class RequestHardResetCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;

    ReturnT Set(ParamType) override
    {
        return this->_proxy->DiagEcuHardResetRequest();
    }
};

template<typename Proxy>
class RequestSoftResetCmd : public SetOnlyCmd<Proxy>
{
public:
    using SetOnlyCmd<Proxy>::SetOnlyCmd;
    using typename ICommand<Proxy>::ReturnT;

    ReturnT Set(ParamType) override
    {
        return this->_proxy->DiagEcuSoftResetRequest();
    }
};

}  // namespace tester

using FullCommandType = Variant<
    std::tuple<std::string, std::string>,                   // get/set xx
    std::tuple<std::string, std::string, std::string>       // set xx yy
>;

const std::string Arg_Soc_Mode_On{"On"};
const std::string Arg_Soc_Mode_HOL{"HOL"};
const std::string Arg_Soc_Mode_HIL{"HIL"};
const std::string Arg_Soc_Mode_SWUpdate{"SWUpdate"};
const std::string Arg_Soc_Mode_DV{"DV"};
const std::string Arg_Soc_Mode_CF{"CF"};
const std::string Arg_Soc_Mode_EOL{"EOL"};
const std::string Arg_Soc_Mode_RCM{"RCM"};
const std::string Arg_HardReset{"1101"};
const std::string Arg_SoftReset{"1103"};

const std::tuple<std::string, std::string> FullCmd_Set_Soc_Mode
{
    tester::Cmd_Soc_Mode, tester::CmdType_Set
};

inline auto g_func_FullCmd_Set_Soc_Mode_With(const std::string &sys_mode)
{
    return std::make_tuple(std::get<0>(FullCmd_Set_Soc_Mode), std::get<1>(FullCmd_Set_Soc_Mode), sys_mode);
}

const std::tuple<std::string, std::string> FullCmd_Set_Diag_Reset_Reuqest
{
    tester::Cmd_Diag_Reset_Request, tester::CmdType_Set
};

inline auto g_FullCmd_Set_Diag_Reset_Request_With(const std::string &resetTpye)
{
    return std::make_tuple(std::get<0>(FullCmd_Set_Diag_Reset_Reuqest), std::get<1>(FullCmd_Set_Diag_Reset_Reuqest), resetTpye);
}

const std::tuple<std::string, std::string> g_FullCmd_Set_Update_Session
{
    tester::Cmd_Update_Session, tester::CmdType_Set
};

const std::tuple<std::string, std::string> g_FullCmd_Set_Custom_Reset
{
    tester::Cmd_Custom_Reset, tester::CmdType_Set
};

const std::tuple<std::string, std::string> g_FullCmd_Set_Diag_Active
{
    tester::Cmd_Diag_Active, tester::CmdType_Set
};

const std::tuple<std::string, std::string> g_FullCmd_Get_Vm_State
{
    tester::Cmd_Vm_State, tester::CmdType_Get
};

const std::tuple<std::string, std::string> g_FullCmd_Get_Ecu_State
{
    tester::Cmd_Ecu_State, tester::CmdType_Get
};

}  // namespace stm

#endif // LCM_TESTER_LIBRARIES_INCLUDE_COMMAND_SET_HPP
