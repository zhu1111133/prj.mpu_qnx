#ifndef LCM_TESTER_EXECUTABLES_LCM_TESTER_CMDLINE_INCLUDE_LCM_TESTER_CMDLINE_HPP
#define LCM_TESTER_EXECUTABLES_LCM_TESTER_CMDLINE_INCLUDE_LCM_TESTER_CMDLINE_HPP

#include <csignal>
#include <cstdlib>
#include <cstdint>
#include <functional>

#include "global_config.hpp"
#include "utilitymacros.hpp"
#include "LcmCore.hpp"
#include "CommandSet.hpp"
#include "CommandParser.hpp"

#include "ecu_state/EcuState_Enum.hpp"

namespace stm
{
namespace tester
{

class LcmTesterCmdline
{
  public:
    using ReturnT = bool;

    LcmTesterCmdline();
    ~LcmTesterCmdline();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(LcmTesterCmdline);

    bool SetSocMode(const std::string &sys_mode);
    bool GetVMState();
    bool GetECUState();

    bool RequestUpdateSessionForNextBoot();
    bool CustomResetRequest();

    bool DiagActiveRequest();

    bool DiagEcuHardResetRequest();
    bool DiagEcuSoftResetRequest();


    template <typename T, std::size_t... I>
    auto arrayToTupleImpl(const T arr, std::index_sequence<I...>)
    {
        return std::make_tuple(arr[I]...);
    }
    template <std::size_t N, typename T>
    auto arrayToTuple(const T arr)
    {
        return arrayToTupleImpl(arr, std::make_index_sequence<N>{});
    }

    template <std::size_t N>
    void Execute(char *argv[])
    {
        auto full_cmd = arrayToTuple<N>(argv);

        auto parser = CreateCommandParser(this);
        parser->Execute(full_cmd);
    }
    void Execute(const std::string &command_name, const std::string &command_type, ParamType args);

private:
    bool diagEcuResetRequest(bool hard);
private:
    LcmCore _core;
};

}  // namespace tester
}  // namespace stm

#endif // LCM_TESTER_EXECUTABLES_LCM_TESTER_CMDLINE_INCLUDE_LCM_TESTER_CMDLINE_HPP
