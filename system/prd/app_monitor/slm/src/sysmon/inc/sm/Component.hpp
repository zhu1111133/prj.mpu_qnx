#ifndef SYSMON_COMPONENT_HPP_INCLUDED
#define SYSMON_COMPONENT_HPP_INCLUDED
#include <stdint.h>

#include <string>
#include <list>

#include "prd_node.hpp"

#include "utils/AppInstId.hpp"
#include "utils/PrimaryConfig.hpp"

namespace prd
{
namespace sm
{

class PidTracer;

class Component
{
public:
    enum class State : int8_t
    {
        NO_OPERATION = -1,
        GETTING_PID = 0,  /// get pid from system, not by EM
        STARTING = 1,      
        RUNNING = 2,
        TERMINATED = 3   
    };

    Component(
        const std::string &name,
        AppInstId app_id,
        State state,
        prd::ResetLevel level,
        prd::MonitorTimeout monitor_timeout,
        prd::MonitorTimeoutAction action)
        : name_(name)
        , app_id_(app_id)
        , state_(state)
        , level_(level)
        , monitor_timeout_(monitor_timeout)
        , action_(action)
    {}

    virtual ~Component() = default;

    /// @brief mark component to be not monitored
    virtual  void mark_unmonitored() = 0;

    virtual void do_handle_crashed(PidTracer &tracer) = 0;

    /// @brief not required to be monitored by user, but in a process chain
    ///        A->B, if B crashed, A will first be stopped, and be started
    ///        after B start up.
    ///        if A crashed, nothing happens. later if B crashed, only B will
    ///        be restarted, A is quite dead.
    /// @param tracer 
    /// @return 
    virtual bool handle_implicated_process_crashed(PidTracer &tracer) = 0;

    const std::string& name() const { return name_; }
    AppInstId app_id() const { return app_id_; }
    State state() const { return state_; }
    void set_state(State state) { state_ = state; }

    std::string state_str();

    prd::ResetLevel level() const { return level_; }

    prd::MonitorTimeout monitor_timeout() const { return monitor_timeout_; }
    prd::MonitorTimeoutAction monitor_timeout_action() const { return action_; }

    /// @brief debug interface
    /// @return return true if it is SelfComponent
    virtual bool is_self() = 0;
protected:
    bool check_in_exm(PidTracer &tracer);

    const std::string name_; // only allowed to be set at contructor
    const AppInstId app_id_; // only allowed to be set at contructor
    State state_;
    const prd::ResetLevel level_; // only allowed to be set at contructor
    const prd::MonitorTimeout monitor_timeout_;
    const prd::MonitorTimeoutAction action_;
};

template<typename SubClassT>
SubClassT* create(
    const std::string &name,
    AppInstId app_id,
    Component::State state,
    prd::ResetLevel level,
    prd::MonitorTimeout monitor_timeout,
    prd::MonitorTimeoutAction action)
{
    return new SubClassT(name, app_id, state, level, monitor_timeout, action);
}

class ExmComponent : public Component /*PRQA S 2541 ++ #RB_DEVIATION_PJ-W3_qacpp_2541*/
{
public:
    ExmComponent(
        const std::string &name,
        AppInstId app_id,
        State state,
        prd::ResetLevel level,
        prd::MonitorTimeout monitor_timeout,
        prd::MonitorTimeoutAction action)
        : Component(name, app_id, state, level, monitor_timeout, action) { }
    
    void do_service_restart(PidTracer &tracer);

    void mark_unmonitored() override;

    void do_handle_crashed(PidTracer &tracer) override;

    bool handle_implicated_process_crashed(PidTracer &tracer) override;

    bool is_self() override { return false; }

    ~ExmComponent() override = default;

    bool crashed_flag_{false};
private:
};

typedef std::list<ExmComponent*> ExmComponents;

class SelfComponent : public Component /*PRQA S 2541 ++ #RB_DEVIATION_PJ-W3_qacpp_2541*/
{
public:
    SelfComponent(
        const std::string &name,
        AppInstId app_id,
        State state,
        prd::ResetLevel level,
        prd::MonitorTimeout monitor_timeout,
        prd::MonitorTimeoutAction action)
        : Component(name, app_id, state, level, monitor_timeout, action)
    {}    
    ~SelfComponent() override = default;

    void do_handle_crashed(PidTracer &tracer) override;

    void mark_unmonitored() override;

    bool handle_implicated_process_crashed(PidTracer &tracer) override;

    bool is_self() override { return true; }

    pid_t pid() const { return pid_; }
    void set_pid(pid_t pid) { pid_ = pid; }

private:
    pid_t pid_ = -1;
};

typedef std::list<SelfComponent*> SelfComponents;


}  // namespace sm
}  // namespace prd

#endif // SYSMON_COMPONENT_HPP_INCLUDED
