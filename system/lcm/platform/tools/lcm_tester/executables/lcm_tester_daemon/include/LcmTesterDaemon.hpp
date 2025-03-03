#ifndef LCM_TESTER_EXECUTABLES_LCM_TESTER_DAEMON_INCLUDE_LCM_TESTER_DAEMON_HPP
#define LCM_TESTER_EXECUTABLES_LCM_TESTER_DAEMON_INCLUDE_LCM_TESTER_DAEMON_HPP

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

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wtype-limits"
#include "fdbus.h"
#pragma GCC diagnostic pop


using namespace ipc::fdbus;
namespace stm
{
namespace tester
{

class LcmTesterDaemon : public CBaseServer
{
  public:
    using ReturnT = bool;

    LcmTesterDaemon(const char *name, CBaseWorker *worker);
    ~LcmTesterDaemon();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(LcmTesterDaemon);

    template <std::size_t N>
    void Execute(char *argv[])
    {
        auto full_cmd = arrayToTuple<N>(argv);

        auto parser = CreateCommandParser(this);
        parser->Execute(full_cmd);
    }
    void Execute(const std::string &command_name, const std::string &command_type, ParamType args);
    bool SetSocMode(const std::string &sys_mode);
    bool GetVMState();
    bool GetECUState();

    bool RequestUpdateSessionForNextBoot();
    bool CustomResetRequest();

    bool DiagActiveRequest();

private:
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

    void onOnline(const CFdbOnlineInfo &info) override;
    void onOffline(const CFdbOnlineInfo &info) override;
    void onInvoke(CBaseJob::Ptr &msg_ref) override;
    void onSubscribe(CBaseJob::Ptr &msg_ref) override;

private:
    LcmCore _core;
};

}  // namespace tester
}  // namespace stm

#endif // LCM_TESTER_EXECUTABLES_LCM_TESTER_DAEMON_INCLUDE_LCM_TESTER_DAEMON_HPP
