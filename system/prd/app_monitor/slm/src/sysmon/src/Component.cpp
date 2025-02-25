#include <map>
#include <algorithm>

#include "log/Log.hpp"

#include "sm/Component.hpp"
#include "sm/PidTracer.hpp"

#define STATE(type) {Component::State::type, #type}

namespace prd
{
namespace sm
{

void ExmComponent::mark_unmonitored()
{
    state_ = Component::State::TERMINATED;
}

bool Component::check_in_exm(PidTracer &tracer)
{
    auto& components = tracer.exm_container_;
    const auto iter = std::find_if(components.begin(), components.end(),
        [this](const Component *component) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        { 
            return name_ == component->name(); 
        });

    if (iter == components.end()) {
        return false;
    }

    return true;
}

void ExmComponent::do_service_restart(PidTracer &tracer)
{
    PRD_Log(Severity::INFO, "ExmComponent::do_service_restart app_id:%u", app_id_);

    state_ = Component::State::STARTING;

    if (!check_in_exm(tracer)) {
        return;
    }

    tracer.do_start_app(app_id_);
}

void ExmComponent::do_handle_crashed(PidTracer &tracer)
{
    PRD_Log(Severity::INFO, "ExmComponent::do_handle_crashed app_id:%u", app_id_);

    state_ = Component::State::STARTING;   

    if (!check_in_exm(tracer)) {
        PRD_Log(Severity::ERROR, "ExmComponent::do_handle_crashed cur component why not in exm container?");
        // take error as handled
        return;
    }

    const bool handled = tracer.do_prehandle_crashed_process(app_id_);
    if (not handled) {
        tracer.do_trigger_process_crashed_app();
    }
}

bool ExmComponent::handle_implicated_process_crashed(PidTracer &tracer)
{
    mark_unmonitored();

    // means that implicated process crashed, no chance to participate in
    // the restart process-chain procedure which may happen in the future.
    tracer.handle_implicated_process_crashed(app_id_);

    return true;
}

void SelfComponent::mark_unmonitored()
{
    state_  = Component::State::TERMINATED;
    pid_ = -1;
}

void SelfComponent::do_handle_crashed(PidTracer &tracer)
{
    PRD_Log(Severity::INFO, "SelfComponent::do_handle_crashed app_id:%u", app_id_);

    // expect it was in running
    const Component::State old_state = state_;

    state_ = Component::State::STARTING;
    pid_ = -1;

    if (check_in_exm(tracer)) {
        PRD_Log(Severity::ERROR, "SelfComponent::do_handle_crashed cur component why in exm container?");
    } else {
        ExmComponent *component =
            create<ExmComponent>(
                name_,
                app_id_,
                old_state,
                level_,
                monitor_timeout_,
                action_);
        component->crashed_flag_ = true;
            
        auto& components = tracer.exm_container_;      
        components.push_back(component);
    }

    tracer.do_report_exm_app_terminated(app_id_);
}

bool SelfComponent::handle_implicated_process_crashed(PidTracer &tracer)
{
    // expect it was in running
    const Component::State old_state = state_;

    mark_unmonitored();

    if (check_in_exm(tracer)) {
        PRD_Log(Severity::ERROR, "SelfComponent::handle_implicated_process_crashed cur component why in exm container?");
    } else {
        ExmComponent *component =
            create<ExmComponent>(
                name_,
                app_id_,
                old_state,
                level_,
                monitor_timeout_,
                action_);
        component->crashed_flag_ = true;      
        auto& components = tracer.exm_container_;      
        components.push_back(component);
    }

    tracer.do_report_exm_app_terminated(app_id_);
    return true;
}

static const std::map<Component::State, std::string> stateMap{
    STATE(NO_OPERATION),
    STATE(GETTING_PID),
    STATE(STARTING),
    STATE(RUNNING),
    STATE(TERMINATED)
};

std::string Component::state_str()
{
    const auto iter = std::find_if(stateMap.begin(), stateMap.end(),
        [this](const std::pair<Component::State, std::string> &item) -> bool /*PRQA S 1724 ++ #RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            return item.first == state_;
        });

    if (iter != stateMap.end()) {
        return iter->second;
    }

    return "unknown";
}

}  // namespace sm
}  // namespace prd
