#include <cstring>
#include <libxml/tree.h>

#include "prd/PrdEntityXmlParserHelper.hpp"

#include "log/Log.hpp"

#include "prd_xml_string.hpp"
#include "prd/PrdNodeHandlerHelper.hpp"

namespace prd
{
namespace xml
{

bool PrdEntityXmlParserHelper::ParseDocEntity(const std::string &filename)
{
    return parser_.ParseDocEntity(filename);
}

bool PrdEntityXmlParserHelper::createNode(const std::string &filename, const std::string &component_name)
{
    tmp_node_.reset();
    tmp_node_.filename = filename;
    tmp_node_.component = component_name;
    return true;
}

bool PrdEntityXmlParserHelper::buildNode(void *xml_node_ptr)
{
    xmlNodePtr children = reinterpret_cast<xmlNodePtr>(xml_node_ptr);
    if (children == nullptr)
        return false;

    auto grandchildren = children->children;
    const char *content = nullptr;
    if (grandchildren) {
        content = reinterpret_cast<const char*>(grandchildren->content);
    }

    const char *name = reinterpret_cast<const char*>(children->name);

    if (strcmp(name, prd::COMMAND) == 0) {
        return PrdNodeHandlerHelper::handle_string(content, tmp_node_.command);
    } else if (strcmp(name, prd::ARGS) == 0) {
        return PrdNodeHandlerHelper::handle_string(content, tmp_node_.arguments);
    } else if (strcmp(name, prd::ENVVAR) == 0) {
        auto envvar_attr = proxy_.get_prop(children, prd::ENVVAR_ATTR_CLEAR);
        return PrdNodeHandlerHelper::handle_environment(envvar_attr, content, tmp_node_.environment);
    } else if (strcmp(name, prd::ONESHOT) == 0) {
        return PrdNodeHandlerHelper::handle_bool(content, tmp_node_.oneshot);
    } else if (strcmp(name, prd::DEPEND) == 0) {
        auto attr_type = proxy_.get_prop(children, prd::DEP_ATTR_TYPE);
        auto attr_state = proxy_.get_prop(children, prd::DEP_ATTR_STATE);
        return PrdNodeHandlerHelper::handle_dependencies(attr_type, attr_state, content, tmp_node_.dependencies);
    } else if (strcmp(name, prd::ATTEMPT) == 0) {
        return PrdNodeHandlerHelper::handle_int32_t(content, tmp_node_.attempts);
    } else if (strcmp(name, prd::RESET_LEVEL) == 0) {
        return PrdNodeHandlerHelper::handle_reset_level(content, tmp_node_.reset_level);
    } else if (strcmp(name, prd::LAUNCHEDBY) == 0) {
        return PrdNodeHandlerHelper::handle_launchedby(content, tmp_node_.launched_by);
    }  else if (strcmp(name, prd::SHUTDOWN_TYPE) == 0) {
        return PrdNodeHandlerHelper::handle_shutdown_type(content, tmp_node_.shutdown_type);
    } else if (strcmp(name, prd::MONITORED_KEYWORD) == 0) {
        return PrdNodeHandlerHelper::handle_string(content, tmp_node_.monitored_keyword);                        
    } else if (strcmp(name, prd::MONITOR_TIMEOUT) == 0) {
        return PrdNodeHandlerHelper::handle_monitor_timeout(content, tmp_node_.monitor_timeout);                        
    } else if (strcmp(name, prd::MONITOR_TIMEOUT_ACTION) == 0) {
        return PrdNodeHandlerHelper::handle_monitor_timeout_action(content, tmp_node_.monitor_timeout_action);                        
    } else if (strcmp(name, prd::RUNMASK) == 0) {
        return PrdNodeHandlerHelper::handle_uint32_t(content, tmp_node_.runmask);
    } else if (strcmp(name, prd::USER) == 0) {
        return PrdNodeHandlerHelper::handle_string(content, tmp_node_.user_group);
    } else if (strcmp(name, prd::TYPE) == 0) {
        return PrdNodeHandlerHelper::handle_string(content, tmp_node_.secpol_type);
    } else if (strcmp(name, prd::PRIORITY) == 0) {
        return PrdNodeHandlerHelper::handle_int32_t(content, tmp_node_.priority);
    }  else if (strcmp(name, prd::POLICY_SCHED) == 0) {
        return PrdNodeHandlerHelper::handle_sched_policy(content, tmp_node_.sched_policy);
    } else if (strcmp(name, prd::ENTER) == 0) {
        return PrdNodeHandlerHelper::handle_int32_t(content, tmp_node_.enter);
    }else if (strcmp(name, prd::EXIT) == 0) {
        return PrdNodeHandlerHelper::handle_int32_t(content, tmp_node_.exit);
    } else if (strcmp(name, prd::MEMORY) == 0) {
        return PrdNodeHandlerHelper::handle_int64_t(content, tmp_node_.limits.memory);
    } else if (strcmp(name, prd::HEAP) == 0) {
        return PrdNodeHandlerHelper::handle_int64_t(content, tmp_node_.limits.heap);
    } else if (strcmp(name, prd::STACK) == 0) {
        return PrdNodeHandlerHelper::handle_int64_t(content, tmp_node_.limits.stack);
    } else if (strcmp(name, prd::CPU) == 0) {
        return PrdNodeHandlerHelper::handle_int64_t(content, tmp_node_.limits.cpu);
    }

    return false;
}

bool PrdEntityXmlParserHelper::finishNode()
{
    if (!tmp_node_.command.empty()) {
        nodes_.push_back(tmp_node_);
        return true;
    }
    return false;
}

} // namespace xml
} // namespace prd
