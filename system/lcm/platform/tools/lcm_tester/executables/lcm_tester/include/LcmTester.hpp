#ifndef LCM_TESTER_HPP
#define LCM_TESTER_HPP

#include <csignal>
#include <cstdlib>
#include <cstdint>
#include <functional>

#include "global_config.hpp"
#include "utilitymacros.hpp"
#include "EventLoop.hpp"
#include "LcmCore.hpp"
#include "CommandSet.hpp"
#include "CommandParser.hpp"

#include "ecu_state/EcuState_Enum.hpp"
#include "ara/sm/impl_type_diagresettype.h"

namespace stm
{
namespace tester
{

class LcmTester
{
  public:
    using ReturnT = bool;

    LcmTester();
    ~LcmTester();
    void Init();
    void Run();

    void Shutdown();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(LcmTester);

    bool SetSocMode(const std::string &sys_mode);
    bool DiagResetRequest(const std::string &reset_Type);

    bool GetVMState();
    bool GetECUState();

    bool RequestUpdateSessionForNextBoot();
    bool CustomResetRequest();

    bool DiagActiveRequest();

    template<typename T1, typename T2, typename... Args>
    void Execute(const std::tuple<T1, T2, Args...> &full_cmd)
    {
        auto parser = CreateCommandParser(this);
        parser->Execute(full_cmd);
    }

    void Execute(const std::string &command_name, const std::string &command_type, ParamType args);
    ara::sm::diagResetType Str2ResetType(const std::string& f_ResetStr);
private:
    msg_loop::EventLoop _event_loop;
    LcmCore _core;
};

}  // namespace tester
}  // namespace stm

#endif // LCM_TESTER_HPP
