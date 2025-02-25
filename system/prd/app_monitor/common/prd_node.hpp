#ifndef INCLUDE_PRD_NODE_HPP_
#define INCLUDE_PRD_NODE_HPP_

#include <vector>
#include <string>
#include <map>
#include <type_traits>
#include <limits>

namespace prd
{
/// @brief maximum number of arguments
constexpr uint32_t MAX_ARGUMENTS = 60U;

/// @brief maximum number of env variables
constexpr uint32_t MAX_ENV_VARIABLES = 80U;
/// @brief maximum number of env variables. 1 additional environment
///        PRD_CRASHED=1
constexpr uint32_t MAX_EFFECTIVE_ENV_VARIABLES = MAX_ENV_VARIABLES + 1U;

static constexpr uint32_t DEFAULT_PROCESS_ENTER_TIMEOUT_MS = 2000U; 
static constexpr uint32_t DEFAULT_PROCESS_EXIT_TIMEOUT_MS = 2000U; 

template<typename T, std::enable_if_t<std::is_enum<T>::value, bool> = true>
inline int32_t to_int32(T value)
{
    return static_cast<int32_t>(value);
}

template<typename T, typename ReturnT = typename std::underlying_type<T>::type>
inline constexpr ReturnT enum_2_int(T const value)
{
    return static_cast<ReturnT>(value);
}

struct Dependency
{
    enum class Type: uint8_t
    {
        RUNNING = 0,
        TERMINATED,
        NOT_INIT
    };
    enum class State: uint8_t
    {
        STATELESS,
        SESSION
    };
    Dependency(const std::string &component, Type type, State state=State::STATELESS)
        : component_(component)
        , type_(type)
        , state_(state) {}

    uint32_t index_{std::numeric_limits<uint32_t>::max()};
    std::string component_;
    Type type_{Type::NOT_INIT};
    State state_{State::STATELESS};
    void reset()
    {
        type_ = Type::NOT_INIT;
        component_.clear();
    }
};
typedef std::vector<Dependency> Dependencies;
typedef std::vector<Dependency*> DependenciesPtr;

/// @brief the reset level existed in process configure file means that process should be monitored.
enum class ResetLevel : uint8_t
{
    SOC,
    SERVICE_ONLY,
    NO_RST /// keep it as the last element
};

enum class LaunchedBy : uint8_t
{
    EM,
    Others /// keep it as the last element
};

enum class MonitorTimeout : uint8_t
{
    MONITOR_PROCESS_DONE,   /// default: when monitor process timeout, trigger the action defined in enum MonitorTimeoutAction
    COLLECT_ONCE            /// only collect once, if monitor failed, trigger the aciton immediately
};

enum class MonitorTimeoutAction : uint8_t
{
    NO_ACTION = 0,
    FOLLOW_RESET_LEVEL,

    // FORCE_RESET_SOC
};

/// @brief process limits info. We assume that a negative value means "unconfigured". 
struct Limits
{
    Limits() = default;
    ~Limits() = default;

    Limits(const Limits&) = default;
    
    Limits& operator=(const Limits&) = default;
    
    int64_t memory{-1};
    int64_t heap{-1};
    int64_t stack{-1};
    int64_t cpu{-1};
};

enum class ShutdownType : uint8_t
{
    SELF = 0,
    KILL,
};

struct Environment
{
    /// @brief inherit the enviroment of exmd or not
    enum class Clear : uint8_t
    {
        ALL = 0,    // default action
        NONE,       // support dynamically env value acquisition at runtime
    };

    std::string envvar;
    Clear clear{Clear::ALL};

    void reset()
    {
        envvar.clear();
        clear = Clear::ALL;
    }
};

typedef std::vector<std::string> Environments;
typedef std::map<std::string, std::string> EnvironmentMap;

struct PrdNode
{
    std::string filename;
    std::string component;
    uint32_t index{std::numeric_limits<uint32_t>::max()};
	std::string command;
    std::string arguments;
    Environment environment;
    bool oneshot{false};
    Dependencies dependencies;
    int32_t attempts{0};
    ResetLevel reset_level{ResetLevel::NO_RST};
    LaunchedBy launched_by{LaunchedBy::EM};
    std::string monitored_keyword;
    MonitorTimeout monitor_timeout{MonitorTimeout::MONITOR_PROCESS_DONE};
    MonitorTimeoutAction monitor_timeout_action{MonitorTimeoutAction::NO_ACTION};
    ShutdownType shutdown_type{ShutdownType::SELF};

    uint32_t runmask{0};
    std::string user_group;
    std::string secpol_type;
    int32_t priority{-1};
    int32_t sched_policy;
    int32_t enter{DEFAULT_PROCESS_ENTER_TIMEOUT_MS};
    int32_t exit{DEFAULT_PROCESS_EXIT_TIMEOUT_MS};
    Limits limits;

    void reset()
    {
        filename.clear();
        component.clear();
        index = std::numeric_limits<uint32_t>::max();
        command.clear();
        arguments.clear();
        environment.reset();
        oneshot = false;
        dependencies.clear();
        attempts = 0;
        reset_level = ResetLevel::NO_RST;
        launched_by = LaunchedBy::EM;
        monitored_keyword.clear();
        monitor_timeout = MonitorTimeout::MONITOR_PROCESS_DONE;
        monitor_timeout_action = MonitorTimeoutAction::NO_ACTION;
        shutdown_type = ShutdownType::SELF;
        runmask = 0;
        user_group.clear();
        secpol_type.clear();
        priority = -1;
        sched_policy = -1;
        enter = DEFAULT_PROCESS_ENTER_TIMEOUT_MS;
        exit = DEFAULT_PROCESS_ENTER_TIMEOUT_MS;

        limits.memory = -1;
        limits.heap = -1;
        limits.stack = -1;
        limits.cpu = -1;
    }
};

typedef std::vector<PrdNode> PrdNodes;


} // namespace prd

#endif /* _INCLUDE_PRD_NODE_HPP_ */
