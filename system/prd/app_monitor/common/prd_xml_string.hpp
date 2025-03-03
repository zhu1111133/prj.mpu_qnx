#ifndef _INCLUDE_PRD_XML_STRING_HPP_
#define _INCLUDE_PRD_XML_STRING_HPP_

namespace prd
{
static constexpr const char COMPONENT[]        = "component";
static constexpr const char COMPONENT_ATTR_NAME[]          = "name";

static constexpr const char COMMAND[]          = "command";

static constexpr const char ARGUMENTS[]        = "arguments";  // used in json
static constexpr const char ARGS[]             = "args";       // used in xml

static constexpr const char ENVIRONMENT[]           = "environment"; // used in json

static constexpr const char ENVVAR[]           = "envvar";
static constexpr const char ENVVAR_ATTR_CLEAR[]            =  "clear";
static constexpr const char ENVVAR_ATTR_CLEAR_NONE[]       =  "none";
static constexpr const char ENVVAR_ATTR_CLEAR_ALL[]        =  "all";


static constexpr const char ONESHOT[]          = "oneshot";


static constexpr const char DEPEND[]           = "depend";
static constexpr const char DEP_ATTR_TYPE[]                = "type";
static constexpr const char DEP_TYPE_RUNNING[]             = "running";
static constexpr const char DEP_TYPE_TERMINATED[]          = "terminated";

static constexpr const char DEP_ATTR_STATE[]                = "state";
static constexpr const char DEP_STATE_SESSION[]             = "session";
static constexpr const char DEP_STATE_STATELESS[]           = "stateless";


static constexpr const char ATTEMPTS[]         = "attempts";   // used in json
static constexpr const char ATTEMPT[]          = "attempt";    // used in xml


static constexpr const char RESET_LEVEL[]      = "reset_level";
static constexpr const char RESET_LEVEL_SOC[]              =  "SOC";
static constexpr const char RESET_LEVEL_SERVICE_ONLY[]     =  "SERVICE_ONLY";
static constexpr const char RESET_LEVEL_NO_RST[]           =  "NO_RST";


static constexpr const char LAUNCHEDBY[]       = "launched_by";
static constexpr const char LAUNCHEDBY_EM[]                = "EM";
static constexpr const char LAUNCHEDBY_Others[]            = "Others"; 


static constexpr const char MONITORED_KEYWORD[]= "monitored_keyword";


static constexpr const char MONITOR_TIMEOUT[]  = "monitor_timeout";
static constexpr const char MONITOR_TIMEOUT_MONITOR_PROCESS_DONE[]      = "MONITOR_PROCESS_DONE";
static constexpr const char MONITOR_TIMEOUT_COLLECT_ONCE[]              = "COLLECT_ONCE";



static constexpr const char MONITOR_TIMEOUT_ACTION[]  = "monitor_timeout_action";
static constexpr const char MONITOR_TIMEOUT_ACTION_NO_ACTION[]            = "NO_ACTION";
static constexpr const char MONITOR_TIMEOUT_ACTION_FOLLOW_RESET_LEVEL[]   = "FOLLOW_RESET_LEVEL";


static constexpr const char RUNMASK[]          = "runmask";


static constexpr const char USER_GROUP[]       = "user_group";     // used in json
static constexpr const char USER[]             = "user";           // used in xml


static constexpr const char SECPOL_TYPE[]      = "secpol_type";    // used in json
static constexpr const char TYPE[]             = "type";           // used in xml


static constexpr const char PRIORITY[]         = "priority";

static constexpr const char POLICY_SCHED[]           = "policy";
static constexpr const char POLICY_SCHED_FIFO[]      = "SCHED_FIFO";
static constexpr const char POLICY_SCHED_RR[]        = "SCHED_RR";
static constexpr const char POLICY_SCHED_OTHER[]     = "SCHED_OTHER";


static constexpr const char ENTER[]            = "enter";
static constexpr const char EXIT[]             = "exit";
static constexpr const char MEMORY[]           = "memory";
static constexpr const char HEAP[]             = "heap";
static constexpr const char STACK[]            = "stack";
static constexpr const char CPU[]              = "cpu";

static constexpr const char TRUE_STR[] =  "true";
static constexpr const char FALSE_STR[] =  "false";

static constexpr const char COMPONENTS[]        = "components";
static constexpr const char DEPENDS[]           = "depends";

static constexpr const char SHUTDOWN_TYPE[]         = "shutdown_type";
static constexpr const char SHUTDOWN_TYPE_SELF[]    = "SELF";
static constexpr const char SHUTDOWN_TYPE_KILL[]    = "KILL";


} // namespace prd

#endif /* _INCLUDE_PRD_XML_STRING_HPP_ */
