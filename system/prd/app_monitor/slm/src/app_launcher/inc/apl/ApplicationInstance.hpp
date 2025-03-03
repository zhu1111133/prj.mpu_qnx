#ifndef APPLICATIONINSTANCE_HPP_
#define APPLICATIONINSTANCE_HPP_

#include <set>
#include <functional>

#include "node_parser/node.hpp"

#include "apl/IApplicationInstance.hpp"
#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "apl/IProcess.hpp"
#include "utils/ITimeoutNotificator.hpp"

#include "apl/IOperation.hpp"
#include "utils/AppInstId.hpp"

namespace prd
{

namespace utils
{
class ITimeoutServer;
class ITimeoutNotificator;
}

class IAppInstanceLauncher;

namespace apl
{

class ApplicationInstance : public IApplicationInstance
{
public:
    enum class State : uint8_t
    {
        IDLE = 0,       // not started / crashed wait to restart / restart attempts exhaustion
        STARTING,       // not yet spawned
        INITIALIZING,   // spawned, still not report running
        RUNNING,        // spawned, report running
        TERMINATING,    // terminating
        ERROR           // the same as IDLE, but explicitly indicate that app is totally died (no chance to restart) detected by itself
    };

    static const char* state_to_string(const State state);

    ApplicationInstance(
        AppInstId app_id,
        IAppInstanceLauncher &apl,
        utils::ITimeoutNotificator &timeout_notificator,
        const node_parser::Node &node);
    ~ApplicationInstance() noexcept override
    {
        const uint32_t unused = 0;
        static_cast<void>(unused);
    }    
    
    ApplicationInstance(const ApplicationInstance&) = delete;
    ApplicationInstance& operator=(const ApplicationInstance&) = delete;
    
    /// @brief initialize() call after ctor before other APIs
    /// @return     
    bool init();

    State get_state() const;
    std::string get_appname() const;

    bool initiate_start(IOperation& operation) override;
    bool initiate_stop(IOperation& operation) override;

    bool do_change_state(
        const State reported_state,
        const IProcess::AppTermState term_status,
        IOperation& operation);

    void timeout_notification(IOperation& operation);

    AppInstId get_appid() const;

    /// @brief if prd crashed and restarted, then oneshot apps should be ignored
    ///        in the dependency chain.
    void remove_dependencies_on_oneshot_apps();

    /// @brief do something when app is terminated truly(no restart)
    void do_truly_terminate_with_error();

    void set_app_crashed_notificator(IAppInstanceLauncherNotificator *app_crashed_notificator);

    void set_state_initializing_for_self_node();

private:

    enum class DoActionType : uint8_t
    {
        READY = 0,      // dependencies are all satisfied
        NOT_YET_READY,  // not all are stisfied but still has the oppotunity
        NEVER           // known exactly that action will never be done
    };

    bool initiate_start_operation(IOperation& operation);

    bool initiate_start_internal(IOperation& operation);

    bool initiate_stop_internal(
        const IOperation::Type previous_operation_type,
        IOperation& operation);

    /// @brief called when dependencies fulfilled
    /// @param operation 
    /// @return 
    bool initialize_if_possible_internal(IOperation& operation);


    bool change_state_to_running(IOperation& operation);
    bool change_state_to_terminating(const IOperation& operation);
    bool change_state_to_idle_or_error(
        const IProcess::AppTermState term_status,
        IOperation& operation);

    void set_state_starting_if_possible();
    DoActionType set_state_initializing_if_possible();
    DoActionType can_terminate(const IOperation& operation);

    bool terminate_if_possible(IOperation& operation, const IOperation::Type previous_operation_type);

    static bool one_shot_process_is_terminated(const bool oneshot, const bool is_self_terminated, const State state);

    /// @brief get all resolvers execpt the ERROR state ones
    /// @param all_resolvers 
    void get_all_resolvers_recursively(std::set<ApplicationInstance*> &all_resolvers) const;
    
    void cancel_pending_resolvers();

    void cancel_pending_launch_process(IOperation& operation);

    const AppInstId app_id_;
    IAppInstanceLauncher &apl_;
    utils::ITimeoutNotificator &timeout_notificator_;
    const node_parser::Node &node_;

    struct DependencyWithAppInst
    {
        DependencyWithAppInst(ApplicationInstance *app, Dependency::Type type)
            : app_(app)
            , type_(type) {}
        
        DependencyWithAppInst(const DependencyWithAppInst &inst) = delete;
        DependencyWithAppInst(DependencyWithAppInst &&inst) = default;

        DependencyWithAppInst& operator=(const DependencyWithAppInst&) = delete;
        DependencyWithAppInst& operator=(DependencyWithAppInst&&) = delete;

        ~DependencyWithAppInst() = default;

        ApplicationInstance *app_;
        Dependency::Type type_;
    };

    std::vector<DependencyWithAppInst> dependency_with_insts_{};

    std::vector<DependencyWithAppInst> resolver_with_insts_{};
    std::vector<DependencyWithAppInst> session_resolver_with_insts_{};

    State state_;
    bool is_self_terminated_; // [resolvers] can count on this flag to decide whether ready to run

    bool currently_being_restarted_; // used in launch timeout scenario by now
    IAppInstanceLauncherNotificator *app_crashed_notificator_{nullptr};
};
}
}

#endif
