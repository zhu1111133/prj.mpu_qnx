#include <sys/stat.h>
#include <sys/types.h>

#include <fcntl.h>
#include <unistd.h>

#include <algorithm>
#include <set>
#include <iostream>
#include <cstring>
#include <string>
#include <map>

#include "Slm2InnerXmlParser.h"

#include "prd_xml_string.hpp"

#include "log/Log.hpp"

using std::cout;
using std::cerr;
using std::endl;
using namespace prd;

std::map<std::string, std::string> type_map{
    {"dispctrl", "dispctrl_t"},
    {"lcm", "susd_controller_t"}
};

std::string Slm2InnerXmlParser::get_args(const Waitfor& waitfor)
{
    return waitfor.polltime + " " + waitfor.timeout + " " + waitfor.value;
}

bool Slm2InnerXmlParser::handle_waitfor_with_no_op(INode& node, const Waitfor& waitfor)
{
    bool handled = false;
    if (waitfor.type == WaitType::PATHNAME) {
        if (!node.arguments.empty())
            node.arguments.append(" ");
        node.arguments.append(get_args(waitfor));
        node.command = CHECK_PATH;
        node.oneshot = true;
        handled = true;
    }
    return handled;   
}

std::string Slm2InnerXmlParser::create_component_name_for_waitfor(const std::string& filename, const std::string& content)
{
    std::string name;
    if (filename.empty() || content.empty())
        return name;

    auto index = filename.find('.');
    if (index != std::string::npos) {
        name = filename.substr(0, index);
    }

    std::string component_name("__" + name + "_pathname");
    std::string path(content);
    std::replace(path.begin(), path.end(), '/', '_');
    component_name.append(path);
    return component_name;
}

void Slm2InnerXmlParser::create_component_for_waitfor(INode& base_node, const std::string& component, const Waitfor& waitfor)
{
    auto iter = std::find_if(nodes_.begin(), nodes_.end(), 
        [&component, &base_node](const Node& node)
        { 
            return component == node.component && base_node.mode == node.mode; 
        });    
    if (iter != nodes_.end())
        return;
    INode node{base_node.mode};
    node.filename = base_node.filename;
    node.component = component;
    node.command = CHECK_PATH; 
    node.arguments = get_args(waitfor);
    node.secpol_type = DEFAULT_TYPE;
    node.oneshot = true;
    append_node(node);
}

void Slm2InnerXmlParser::translate_waitfor_2_depend(INode& node, const Waitfor& waitfor)
{
    if (waitfor.type == WaitType::PATHNAME) {
        std::string dep_name = create_component_name_for_waitfor(node.filename, waitfor.value);
        prd::Dependency::Type type = prd::Dependency::Type::TERMINATED;
        prd::Dependency dep{dep_name, type};
        node.dependencies.push_back(dep);    
        create_component_for_waitfor(node, dep_name, waitfor);
    }
}

void Slm2InnerXmlParser::parse_from_slm_nodes(const SLMNodes& slm_nodes)
{
    INodes abandoned_nodes;
    for (auto& slm_node : slm_nodes) {
        INode node{slm_node.mode};
        node.filename = slm_node.filename;
        node.component = slm_node.component;
        node.command = slm_node.command;
        node.secpol_type = slm_node.secpol_type;
        node.arguments = slm_node.arguments;
        node.user_group = slm_node.user_group;
        node.environment = slm_node.environment;

        for (auto& depend : slm_node.dependencies) {
            prd::Dependency idepend{depend, prd::Dependency::Type::NOT_INIT};
            node.dependencies.push_back(idepend);
        }

        if (slm_node.repair == reinterpret_cast<const char*>(REPAIR_REPLACE)) {
            node.reset_level = prd::ResetLevel::SERVICE_ONLY;
        }

        // 2: default
        // 1: handling (indicate failing)
        // 0: handled (indicate successful)
        int handled = 2;
        for (auto& waitfor : slm_node.waitfors) {
            if (waitfor.type == WaitType::PATHNAME) {
                if (node.command == reinterpret_cast<const char*>(NO_OP)) {
                    bool success = handle_waitfor_with_no_op(node, waitfor);
                    if (!success) {
                        if (handled != 0)
                            handled = 1;
                    } else {
                        handled = 0;
                    }
                } else {
                    translate_waitfor_2_depend(node, waitfor);
                }
            } else if (waitfor.type == WaitType::EXITS) {
                node.oneshot = true;
            } else if (waitfor.type == WaitType::DELAY) {
                node.waitfor_delay_is_ignored = true;
            }
        }
        if (handled == 1) {
            abandoned_nodes.push_back(node);
        } else {
            append_node(node);
        }
    }

    for (auto& abandoned_node : abandoned_nodes) {
        for (auto& node : nodes_) {
            for (auto iter = node.dependencies.begin(); iter != node.dependencies.end(); ++iter) {
                if (iter->component_ == abandoned_node.component) {
                    iter = node.dependencies.erase(iter);
                    --iter;
                }
            }
        }
    }
}

bool Slm2InnerXmlParser::is_conflicted(const INode& node1, const INode& node2)
{
    return node1.filename == node2.filename;
}

// used to track the created nodes which are dispersed
void Slm2InnerXmlParser::append_node(const INode& node)
{
    nodes_.push_back(node);
}

void Slm2InnerXmlParser::create_node_based_on(const MonitoredService& service, LaunchMode mode, Entities& entities)
{
    INode node{mode};
    // compose the name of PRD_xx.xml
    node.filename.append(FILE_PRD_PREFIX);
    node.filename.append("_");
    node.filename.append(service.uniq_name);
    if (mode == LaunchMode::RECOVERY)
        node.filename.append("Recovery");
    node.filename.append(".xml");
    
    entities.index.push_back(service.uniq_name);
    entities.map[service.uniq_name] = node.filename;

    node.component = service.uniq_name;
    size_t len = strlen(service.command);
    auto p_index = std::find(service.command, service.command + len, ' ');
    // no arguments
    if (p_index == service.command + len) {
        node.command = service.command;
    } else {
        size_t index = p_index - service.command;
        node.command = service.command;
        node.arguments = node.command.substr(index + 1);
        node.command = node.command.substr(0, index);
    }

    auto iter = std::find_if(type_map.begin(), type_map.end(), [&node](auto& type) { return type.first == node.component; });
    if (iter != type_map.end()) {
        node.secpol_type = iter->second;
    } else {
        node.secpol_type = DEFAULT_TYPE;        
    }

    node.reset_level = service.level;
    node.launched_by = service.from;
    if (node.launched_by == prd::LaunchedBy::EM) {
        cout << "(node.launched_by == prd::LaunchedBy::EM)[" << node.component
            << "], new node, which should be launched by Others, pls check why" << endl;
        // normal lcm launched by other while recovery lcm launched by EM
        // tool_parser_.error_handle();
        return;            
    }

    append_node(node);
}

void Slm2InnerXmlParser::update_with_monitored_info(LaunchMode mode, const MonitoredServices& services, Entities& entities)
{
    for (auto& service : services) {
        bool is_found = false;
        for (auto& node : nodes_) {
            // MUST component name and mode mode both matched
            if (node.component == service.uniq_name && node.mode == mode) {
                // cout << "[" << node.component << "] found" << endl;
                is_found = true;

                // configured in slm xml to be restarted
                if (node.reset_level != prd::ResetLevel::NO_RST) {
                    if (node.reset_level != service.level) {
                        cout << "reset level inconsistent between slm xml and MonitoredServices" << endl;
                        tool_parser_.error_handle();
                        return;
                    }
                }
                node.reset_level = service.level;
                node.launched_by = service.from;
                break;
            }
        }

        // create new node
        if (!is_found) {
            create_node_based_on(service, mode, entities);
        }
    }
}

void Slm2InnerXmlParser::merge_with_monitored_services_configuration(
    const MonitoredServices& normal_services,
    const MonitoredServices& recovery_services,
    Entities& normal_entities,
    Entities& recovery_entities)
{
    // handle normal mode
    update_with_monitored_info(LaunchMode::NORMAL, normal_services, normal_entities);

    // find out conflicted cases and fix
    for (const auto& service : recovery_services) {
        auto iter = std::find_if(normal_services.begin(), normal_services.end(), 
            [&service](auto const& normal_service) 
            { 
                return normal_service.uniq_name == service.uniq_name 
                    && normal_service.level == service.level
                    && normal_service.from == service.from;
            });

        // case1: found, configuration both same, no conflict
        if (iter != normal_services.end()) {
            continue;
        }

        auto normal_node_iter = std::find_if(nodes_.begin(), nodes_.end(),
            [&service](auto const& node)
            { 
                return service.uniq_name == node.component 
                    && node.mode == LaunchMode::NORMAL;
            });
        
        // case2: only recovery mode available, no conflict
        if (normal_node_iter == nodes_.end()) {
            continue;
        }

        auto recovery_node_iter =  std::find_if(nodes_.begin(), nodes_.end(),
            [&service](auto const& node)
            { 
                return service.uniq_name == node.component 
                    && node.mode == LaunchMode::RECOVERY;
            });
        
        // case3: need create new recovery node, no conflict
        if (recovery_node_iter == nodes_.end()) {
            continue;
        }

        bool conflicted = is_conflicted(*normal_node_iter, *recovery_node_iter);
        if (not conflicted) {
            continue;
        }
        // put all recovery components to new created xml file suffix Recovery
        for (auto& node : nodes_) {
            if (node.mode == LaunchMode::RECOVERY && node.filename == recovery_node_iter->filename) {
                node.filename.insert(node.filename.size() - strlen(".xml"), "Recovery");
            }
        }
    }

    // handle recovery mode
    update_with_monitored_info(LaunchMode::RECOVERY, recovery_services, recovery_entities);
}

void Slm2InnerXmlParser::set_keywords(LaunchMode mode)
{
    for (auto& monitored_keyword : g_keywords) {
        auto iter = std::find_if(nodes_.begin(), nodes_.end(),
            [mode, &monitored_keyword](auto& node)
            {
                return node.component == monitored_keyword.first && node.mode == mode;
            });
        if (iter != nodes_.end()) {
            iter->monitored_keyword = monitored_keyword.second;
        }
    } 
}
void Slm2InnerXmlParser::set_keywords()
{
   set_keywords(LaunchMode::NORMAL);
   set_keywords(LaunchMode::RECOVERY);
}

void Slm2InnerXmlParser::filter_nodes()
{
    if (not filter_)
        return;

    INodes filtered_nodes;

    for(auto& node : nodes_) {
        if (filter_(node)) {
            node.launched_by = prd::LaunchedBy::Others;
            filtered_nodes.push_back(node);
        }
    }
    nodes_ = std::move(filtered_nodes);
}

void Slm2InnerXmlParser::filter_entities(LaunchMode mode, Entities& entities)
{
    if (not filter_)
        return;    
    Entities filtered_entities;

    for(auto& entity : entities.index) {
        std::string& filename = entities.map[entity];
        auto iter = std::find_if(nodes_.begin(), nodes_.end(), 
            [mode, &filename](auto& node) 
            { 
                return filename == node.filename && mode == node.mode;
            });
        if (iter != nodes_.end()) {
            filtered_entities.index.push_back(entity);
            filtered_entities.map[entity] = filename;
        }
    }
    entities = std::move(filtered_entities);
}

void Slm2InnerXmlParser::ParseThroughEntityXml(const std::string &filename, LaunchMode mode)
{
    tool_parser_.ParseThroughEntityXml(filename, mode);
}

void Slm2InnerXmlParser::getEntitiesInfo(const std::string& filename, Entities& entities)
{
    tool_parser_.getEntitiesInfo(filename, entities);
}

bool Slm2InnerXmlParser::createNode(const std::string &filename, const std::string &component_name)
{
    node_.reset();
    node_.filename = filename;
    node_.component = component_name;
    node_.mode = tool_parser_.mode();
    return true;
}

bool Slm2InnerXmlParser::handle_string(xmlNodePtr children, std::string& out)
{
    if (not children)
        return false;
        
    auto content = children->content;
    out = reinterpret_cast<const char*>(content);

    return true;
}

bool Slm2InnerXmlParser::handle_bool(xmlNodePtr children, bool& out)
{
    if (not children)
        return false;

    if (xmlStrcmp(children->content, reinterpret_cast<unsigned const char*>(prd::TRUE_STR)) == 0) {
        out = true;
    } else {
        out = false;
    }
    return true;
}

bool Slm2InnerXmlParser::handle_reset_level(xmlNodePtr children, prd::ResetLevel &reset_level)
{
    if (not children)
        return false;

    auto content = children->content;
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::RESET_LEVEL);
        return false;
    }

    if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::RESET_LEVEL_SOC)) == 0) {
        reset_level = prd::ResetLevel::SOC;
    } else if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::RESET_LEVEL_SERVICE_ONLY)) == 0) {
        reset_level = prd::ResetLevel::SERVICE_ONLY;
    } else if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::RESET_LEVEL_NO_RST)) == 0) {
        reset_level = prd::ResetLevel::NO_RST;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::RESET_LEVEL, content);
        return false;
    }

    return true;
}

bool Slm2InnerXmlParser::handle_launchedby(xmlNodePtr children, prd::LaunchedBy &launched_by)
{
    if (not children)
        return false;

    auto content = children->content;
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::LAUNCHEDBY);
        return false;
    }

    if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::LAUNCHEDBY_EM)) == 0) {
        launched_by = prd::LaunchedBy::EM;
    } else if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::LAUNCHEDBY_Others)) == 0) {
        launched_by = prd::LaunchedBy::Others;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::LAUNCHEDBY, content);
        return false;
    }

    return true;
}

bool Slm2InnerXmlParser::handle_monitor_timeout(xmlNodePtr children, MonitorTimeout& monitor_timeout)
{
    if (not children)
        return false;

    auto content = children->content;
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::MONITOR_TIMEOUT);
        return false;
    }

    if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::MONITOR_TIMEOUT_MONITOR_PROCESS_DONE)) == 0) {
        monitor_timeout = MonitorTimeout::MONITOR_PROCESS_DONE;
    } else if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::MONITOR_TIMEOUT_COLLECT_ONCE)) == 0) {
        monitor_timeout = MonitorTimeout::COLLECT_ONCE;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::MONITOR_TIMEOUT, content);
        return false;
    }

    return true;
}

bool Slm2InnerXmlParser::handle_monitor_timeout_action(xmlNodePtr children, MonitorTimeoutAction& action)
{
    if (not children)
        return false;

    auto content = children->content;
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::MONITOR_TIMEOUT);
        return false;
    }

    if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::MONITOR_TIMEOUT_ACTION_NO_ACTION)) == 0) {
        action = MonitorTimeoutAction::NO_ACTION;
    } else if (xmlStrcmp(content, reinterpret_cast<unsigned const char*>(prd::MONITOR_TIMEOUT_ACTION_FOLLOW_RESET_LEVEL)) == 0) {
        action = MonitorTimeoutAction::FOLLOW_RESET_LEVEL;
    } else {
        PRD_Log(Severity::WARN, "<%s> value unknown [%s], ignored", prd::MONITOR_TIMEOUT, content);
        return false;
    }

    return true;
}

bool Slm2InnerXmlParser::handle_dep(xmlNodePtr parent, prd::Dependencies &dependencies)
{
    if (not parent)
        return false;

    const xmlChar *prop = xmlGetProp(parent, reinterpret_cast<unsigned const char*>(prd::DEP_ATTR_TYPE));
    if (!prop) {
        PRD_Log(Severity::WARN, "<depend> has no type attr, ignored");
        return false;
    }

    prd::Dependency::Type depType = prd::Dependency::Type::RUNNING;

    if (xmlStrcmp(prop, reinterpret_cast<unsigned const char*>(prd::DEP_TYPE_RUNNING)) == 0) {
        depType = prd::Dependency::Type::RUNNING;
    } else if (xmlStrcmp(prop, reinterpret_cast<unsigned const char*>(prd::DEP_TYPE_TERMINATED)) == 0) {
        depType = prd::Dependency::Type::TERMINATED;
    } else {
        PRD_Log(Severity::WARN, "<depend> type attr is not defined as [%s], ignored", prop);
        return false;
    }

    xmlNodePtr children = parent->children;

    if (!children)
        return false;

    auto content = children->content;
    if (!content) {
        PRD_Log(Severity::WARN, "<%s> content empty, ignored", prd::DEP_ATTR_TYPE);
        return false;
    }

    std::string component{reinterpret_cast<const char*>(content)};

    prd::Dependency dep{component, depType};
    dependencies.push_back(dep);

    return true;
}

bool Slm2InnerXmlParser::handle_environment(xmlNodePtr parent, prd::Environment &environment)
{
    if (not parent)
        return false;

    const xmlChar *prop = xmlGetProp(parent, reinterpret_cast<unsigned const char*>(prd::ENVVAR_ATTR_CLEAR));
    // it's OK to have no type attr as the default value is clear="all"
    if (!prop) {
        PRD_Log(Severity::DEBUG, "<envvar> has no type attr, ignored");
        environment.clear = Environment::Clear::ALL;
    } else {
        if (xmlStrcmp(prop, reinterpret_cast<unsigned const char*>(prd::ENVVAR_ATTR_CLEAR_ALL)) == 0) {
            environment.clear = Environment::Clear::ALL;
        } else if (xmlStrcmp(prop, reinterpret_cast<unsigned const char*>(prd::ENVVAR_ATTR_CLEAR_NONE)) == 0) {
            environment.clear = Environment::Clear::NONE;
        } else {
            PRD_Log(Severity::WARN, "<envvar> type attr is not defined as [%s], ignored", prop);
            return false;
        }
    }

    xmlNodePtr children = parent->children;

    // it's OK if no explicit env variables exist as we could use clear="none" to inherit the ones from exmd
    if (!children)
        return true;
    auto content = children->content;
    if (!content) {
        return true;
    }

    environment.envvar = reinterpret_cast<const char*>(content);

    return true;
}

bool Slm2InnerXmlParser::buildNode(void *xml_node_ptr)
{
    xmlNodePtr children = reinterpret_cast<xmlNodePtr>(xml_node_ptr);
    if (children == nullptr)
        return false;

    if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::COMMAND)) == 0) {
        auto child = children->children;
        if (!child) {
            return false;
        }
        handle_string(child, node_.command);
    }

    if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::COMMAND)) == 0) {
        return handle_string(children->children, node_.command);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::USER)) == 0) {
        return handle_string(children->children, node_.user_group);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::TYPE)) == 0) {
        return handle_string(children->children, node_.secpol_type);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::ONESHOT)) == 0) {
        return handle_bool(children->children, node_.oneshot);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::RESET_LEVEL)) == 0) {
        return handle_reset_level(children->children, node_.reset_level);                                                   
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::LAUNCHEDBY)) == 0) {
        return handle_launchedby(children->children, node_.launched_by);                        
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::MONITORED_KEYWORD)) == 0) {
        return handle_string(children->children, node_.monitored_keyword);                        
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::MONITOR_TIMEOUT)) == 0) {
        return handle_monitor_timeout(children->children, node_.monitor_timeout);                        
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::MONITOR_TIMEOUT_ACTION)) == 0) {
        return handle_monitor_timeout_action(children->children, node_.monitor_timeout_action);                        
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::ENVVAR)) == 0) {
        return handle_environment(children, node_.environment);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::ARGS)) == 0) {
        return handle_string(children->children, node_.arguments);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::DEPEND)) == 0) {
        return handle_dep(children, node_.dependencies);
    }

    return false;
}

bool Slm2InnerXmlParser::finishNode()
{
    if (!node_.command.empty()) {
        nodes_.push_back(node_);
        // test code: only print component name && command
        // cout << "component: " << node_.component << ", command: " << node_.command << endl;
        return true;
    }
    return false;
}
