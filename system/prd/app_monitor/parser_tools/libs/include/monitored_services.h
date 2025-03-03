#ifndef _MONITORED_SERVICES_H_
#define _MONITORED_SERVICES_H_

#include <vector>
#include <map>

#include "tools_common.h"
#include "prd_node.hpp"

struct MonitoredService
{
    // used as component name to generate process info xml file
    const char* uniq_name;
    // run command when process crashed, continue to monitor the created process
    // later which means that 'launch process' MUST be part of the command, or 
    // timeout will be triggered, and the command will be run for several times
    // which is not as expected.
    const char* command;
    prd::ResetLevel level;
    prd::LaunchedBy from;
};

typedef std::vector<MonitoredService> MonitoredServices;
extern MonitoredServices g_monitored_services;
extern MonitoredServices g_monitored_recovery_services;

typedef std::map<std::string, std::string> KeywordMap;
extern KeywordMap g_keywords;

// compatible for projects exist
using namespace prd;

#endif //_MONITORED_SERVICES_H_