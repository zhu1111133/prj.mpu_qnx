
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>

#include <getopt.h>
#include <iomanip>

#include <map>
#include <vector>
#include <string>
#include <algorithm>

#include <iostream>

#include <cstring>

#include "FlatbuffersParserHelper.hpp"
#include "prd/PrdEntityXmlParserHelper.hpp"

#include "common_path.h"

using namespace std;
using namespace prd;

ostream& operator<<(ostream &cout, Dependencies dependencies)
{
    cout << endl;
    for (auto& depend : dependencies) {
        cout << "  {";

        if (depend.type_ == Dependency::Type::RUNNING) {
            cout << "running, ";
        } else if (depend.type_ == Dependency::Type::TERMINATED){
            cout << "terminated, ";
        } else {
            cout << "unknown_dep_type, ";
        }

        if (depend.component_.empty()) {
            cout << "unknown_component_name";
        } else {
            cout << depend.component_;
        }
        cout << "}" << endl;
    }

    return cout; 
}

ostream& operator<<(ostream &cout, ResetLevel reset_level)
{
    if (reset_level == ResetLevel::SOC) {
        cout << "SOC";
    } else if (reset_level == ResetLevel::SERVICE_ONLY) {
        cout << "SERVICE_ONLY";
    } else if (reset_level == ResetLevel::NO_RST) {
        cout << "NO_RST";
    } else {
        cout << "unknown_reset_level";
    }

    return cout; 
}

ostream& operator<<(ostream &cout, LaunchedBy launched_by)
{
    if (launched_by == LaunchedBy::EM) {
        cout << "EM";
    } else if (launched_by == LaunchedBy::Others) {
        cout << "Others";
    } else {
        cout << "unknown_launched_by";
    }

    return cout; 
}

ostream& operator<<(ostream &cout, ShutdownType shutdown_type)
{
    if (shutdown_type == ShutdownType::SELF) {
        cout << "SELF";
    } else if (shutdown_type == ShutdownType::KILL) {
        cout << "KILL";
    } else {
        cout << "unknown_shutdown_type";
    }

    return cout; 
}

ostream& operator<<(ostream &cout, MonitorTimeout monitor_timeout)
{
    if (monitor_timeout == MonitorTimeout::MONITOR_PROCESS_DONE) {
        cout << "MONITOR_PROCESS_DONE";
    } else if (monitor_timeout == MonitorTimeout::COLLECT_ONCE) {
        cout << "COLLECT_ONCE";
    } else {
        cout << "unknown_monitor_timeout";
    }

    return cout; 
}

ostream& operator<<(ostream &cout, MonitorTimeoutAction monitor_timeout_action)
{
    if (monitor_timeout_action == MonitorTimeoutAction::NO_ACTION) {
        cout << "NO_ACTION";
    } else if (monitor_timeout_action == MonitorTimeoutAction::FOLLOW_RESET_LEVEL) {
        cout << "FOLLOW_RESET_LEVEL";
    } else {
        cout << "unknown_monitor_timeout_action";
    }

    return cout; 
}

ostream& operator<<(ostream &cout, prd::Limits limits)
{
    cout << "memory, heap, stack, cpu<" 
        << limits.memory
        << ","
        << limits.heap
        << ","    
        << limits.stack
        << ","    
        << limits.cpu
        << ">";

    return cout; 
}

ostream& operator<<(ostream &cout, prd::Environment::Clear clear)
{
    if (clear == prd::Environment::Clear::ALL) {
        cout << "all";
    } else if (clear == prd::Environment::Clear::NONE) {
        cout << "none";
    } else {
        cout << "unknown_clear_type";
    }

    return cout; 
}

ostream& operator<<(ostream &cout, prd::Environment environment)
{
    cout << "clear: " << environment.clear << ", \"" << environment.envvar << "\"";

    return cout; 
}


void nice_print_node(const prd::PrdNode &node)
{
    cout << std::boolalpha;
    cout << "component: [" << node.component << "]" << endl;
    cout << "command: [" << node.command << "]" << endl;
    cout << "arguments: [" << node.arguments << "]" << endl;
    cout << "environment: [" << node.environment << "]" << endl;
    cout << "oneshot: [" << node.oneshot << "]" << endl;
    cout << "dependencies: [" << node.dependencies << "]" << endl;
    cout << "attempts: [" << node.attempts << "]" << endl;
    cout << "reset_level: [" << node.reset_level << "]" << endl;
    cout << "launched_by: [" << node.launched_by << "]" << endl;
    cout << "shutdown_type: [" << node.shutdown_type << "]" << endl;
    cout << "monitored_keyword: [" << node.monitored_keyword << "]" << endl;
    cout << "monitor_timeout: [" << node.monitor_timeout << "]" << endl;
    cout << "monitor_timeout_action: [" << node.monitor_timeout_action << "]" << endl;
    cout << "runmask: [" << node.runmask << "]" << endl;
    cout << "user_group: [" << node.user_group << "]" << endl;
    cout << "secpol_type: [" << node.secpol_type << "]" << endl;
    cout << "priority: [" << node.priority << "]" << endl;
    cout << "sched_policy: [" << node.sched_policy << "]" << endl;
    cout << "enter: [" << node.enter << "]" << endl;
    cout << "exit: [" << node.exit << "]" << endl;
    cout << "limits: [" << node.limits << "]" << endl;
    cout << "============================" << endl;
}

void nice_print(const prd::PrdNodes &nodes)
{
    cout << "nice_print size: " << nodes.size() << endl;
    for(auto& node : nodes) {
        nice_print_node(node);
    }
}

bool operator==(const prd::Limits &left, const prd::Limits &right)
{
    return left.cpu == right.cpu
        && left.memory == right.memory
        && left.stack == right.stack
        && left.heap == right.heap
        ;
}

bool operator!=(const prd::Limits &left, const prd::Limits &right)
{
    return not operator==(left, right);
}

bool operator==(const prd::Dependencies &left, const prd::Dependencies &right)
{
    if (left.size() != right.size())
        return false;
    
    for (auto& left_dep : left) {
        auto right_iter = std::find_if(right.begin(), right.end(),
            [&left_dep] (auto &right_dep)
            {
                if (left_dep.component_ == right_dep.component_
                    && left_dep.type_ == right_dep.type_) {
                    return true; 
                }
                return false;
            });
        if (right_iter == right.end()) {
            return false;
        }
    }
    return true;
}

bool operator!=(const prd::Dependencies &left, const prd::Dependencies &right)
{
    return not operator==(left, right);
}

bool operator==(const std::vector<prd::Dependencies> &left, const std::vector<prd::Dependencies> &right)
{
    if (left.size() != right.size())
        return false;
    
    for (auto& left_deps : left) {
        auto right_iter = std::find_if(right.begin(), right.end(),
            [&left_deps] (auto &right_deps)
            {
                if (left_deps == right_deps) {
                    return true; 
                }
                return false;
            });
        if (right_iter == right.end()) {
            return false;
        }
    }
    return true;
}

bool operator!=(const std::vector<prd::Dependencies> &left, const std::vector<prd::Dependencies> &right)
{
    return not operator==(left, right);
}

bool operator==(const prd::Environment &left, const prd::Environment &right)
{
    return left.clear == right.clear
        && left.envvar == right.envvar;
}
bool operator!=(const prd::Environment &left, const prd::Environment &right)
{
    return not operator==(left, right);
}

bool operator==(const prd::PrdNode &left, const prd::PrdNode &right)
{
    return left.component == right.component
        && left.command == right.command
        && left.arguments == right.arguments
        && left.environment == right.environment
        && left.oneshot == right.oneshot
        && left.dependencies == right.dependencies
        && left.attempts == right.attempts
        && left.reset_level == right.reset_level
        && left.launched_by == right.launched_by
        && left.shutdown_type == right.shutdown_type
        && left.monitored_keyword == right.monitored_keyword
        && left.monitor_timeout == right.monitor_timeout
        && left.runmask == right.runmask
        && left.user_group == right.user_group
        && left.secpol_type == right.secpol_type
        && left.priority == right.priority
        && left.sched_policy == right.sched_policy
        && left.enter == right.enter
        && left.exit == right.exit
        && left.limits == right.limits
        ;
}

bool operator!=(const prd::PrdNode &left, const prd::PrdNode &right)
{
    return not operator==(left, right);
}

#define NICE_PRINT_NODE_DIFF(NODE_ITEM) \
do { \
    if (left.NODE_ITEM != right.NODE_ITEM) { \
        cout << #NODE_ITEM << ": [" << left.NODE_ITEM << "," << right.NODE_ITEM << "]" << endl; \
    } \
} while (0)

void nice_print_node_diff(const prd::PrdNode &left, const prd::PrdNode &right)
{
    cout << std::boolalpha;
    cout << "component" << ": [" << left.component << "]" << endl;    
    NICE_PRINT_NODE_DIFF(component);
    NICE_PRINT_NODE_DIFF(command);
    NICE_PRINT_NODE_DIFF(arguments);
    NICE_PRINT_NODE_DIFF(environment);
    NICE_PRINT_NODE_DIFF(oneshot);
    NICE_PRINT_NODE_DIFF(dependencies);
    NICE_PRINT_NODE_DIFF(attempts);
    NICE_PRINT_NODE_DIFF(reset_level);
    NICE_PRINT_NODE_DIFF(launched_by);
    NICE_PRINT_NODE_DIFF(shutdown_type);
    NICE_PRINT_NODE_DIFF(monitored_keyword);
    NICE_PRINT_NODE_DIFF(monitor_timeout);
    NICE_PRINT_NODE_DIFF(runmask);
    NICE_PRINT_NODE_DIFF(user_group);
    NICE_PRINT_NODE_DIFF(secpol_type);
    NICE_PRINT_NODE_DIFF(priority);
    NICE_PRINT_NODE_DIFF(enter);
    NICE_PRINT_NODE_DIFF(exit);
    NICE_PRINT_NODE_DIFF(limits);
    NICE_PRINT_NODE_DIFF(sched_policy);
}

#define ARG_INPUT_XML_PATH          "xml-path"
#define ARG_INPUT_FLATBUFFERS_DIR   "flatbuffers-dir"

void help()
{
    const char* helpMessage
        = "\n\nSanity check tool\n"
        "Usage: \n"
        "   -h                Print this help message. \n"
        "   --"
        ARG_INPUT_XML_PATH
        "     Indicate where to read the xml config path. \n"
        "   --"
        ARG_INPUT_FLATBUFFERS_DIR
        "     Indicate where to read the flatbuffers files \n";
    
    std::cout << helpMessage << std::endl;
    exit(-1);
}

int main(int argc, char * const *argv)
{   
    std::string xml_path;
    std::string prd_flatbuffers_dir;

    struct option long_options[] = 
    { 
        {ARG_INPUT_XML_PATH,            required_argument,      0, 0},
        {ARG_INPUT_FLATBUFFERS_DIR,     required_argument,      0, 0},
        {0, 0, 0, 0} 
    }; 

    bool stop_loop = false;
    int option_index = 0;
    bool result = true;

    while (!stop_loop) {
        int32_t const selection = getopt_long(argc, argv, "", long_options, &option_index);

        switch (selection)
        {
            // in long_options
            case 0:
            {
                if (std::string(ARG_INPUT_XML_PATH) == long_options[option_index].name) {
                    xml_path = optarg;
                } else if (std::string(ARG_INPUT_FLATBUFFERS_DIR) == long_options[option_index].name) {
                    prd_flatbuffers_dir = optarg;
                } else {
                    result = false;
                }
                break;
            }
            // Let subclass check if -1 is ok or not.
            case -1:
            {
                break;
            }
            // Let subclass check if it knows the argument.
            default:
            {
                result = false;
                break;
            }
        }

        if ((selection == -1) || (true != result))
        {
            stop_loop = true;
        }
    }
    if (result == false) {
        help();
    }

    if (prd_flatbuffers_dir.empty()
        || xml_path.empty()) {
            help();
    }

    std::string prd_fb_normal_dir = prd_flatbuffers_dir + "/normal";
    std::string prd_fb_recovery_dir = prd_flatbuffers_dir + "/recovery";

    typedef std::map<std::string, std::string> PathMap;
    PathMap path_map {
        {prd_fb_normal_dir, PRD_XML},
        {prd_fb_recovery_dir, PRD_RECOVERY_XML}
    };

    for (auto& item : path_map) {
        struct stat not_used;
        std::string prd_xml_fullpath = xml_path + "/" + item.second;
        if (stat(prd_xml_fullpath.c_str(), &not_used) != 0) {
            cout << "SantiyCheck: prd_xml_fullpath:" << prd_xml_fullpath << " not exist, ignored" << endl;
            continue;
        }

        prd::PrdNodes nodes_parsed_by_flat;
        prd::fbs::FlatbuffersParserHelper<prd::fbs::FlatbuffersParser> flat_parser_helper(item.first, nodes_parsed_by_flat);
        flat_parser_helper.parse();
        // nice_print(nodes_parsed_by_flat);

        prd::PrdNodes nodes_parsed_by_xml;
        std::unique_ptr<prd::Xml2Proxy> xml2_proxy{prd::Xml2ProxyFactory::create()};
        prd::xml::PrdEntityXmlParserHelper xml_parser_helper(xml_path, nodes_parsed_by_xml, *xml2_proxy);
        xml_parser_helper.ParseDocEntity(item.second);

        if (nodes_parsed_by_flat.size() != nodes_parsed_by_xml.size()) {
            cout << "size NOT matched" << endl;
            return -1;            
        }

        for (auto& flat_node : nodes_parsed_by_flat) {
            auto xml_iter = std::find_if(nodes_parsed_by_xml.begin(), nodes_parsed_by_xml.end(),
                [&flat_node] (auto &xml_node)
                {
                    if (flat_node.component == xml_node.component) {
                        return true; 
                    }
                    return false;
                });
            
            if (xml_iter != nodes_parsed_by_xml.end()) {
                if (flat_node != *xml_iter) {
                    cout << "NOT matched" << endl;
                    // nice_print_node(flat_node);
                    // nice_print_node(*xml_iter);
                    nice_print_node_diff(flat_node, *xml_iter);
                    return -1;
                }
            }
        }
        
        cout << "SantiyCheck: ======>> <" << item.second  << "> VS <flatbuffers> match OK" << endl;
    }
    return 0;
}