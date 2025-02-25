#include <cstdio>
#include <unistd.h>
#include <dirent.h>

#include "SLMXmlParser.h"
#include "node.h"

#include "log/Log.hpp"

using namespace prd;

SLMXmlParser::SLMXmlParser(
    const std::string &system_config_dir,
    const std::string &components_dir,
    const std::string& xmlfiles_collect_reg,
    prd::Xml2Proxy &xml2_proxy)
    : tool_parser_(*this, system_config_dir, components_dir, xmlfiles_collect_reg, xml2_proxy)
    , node_(LaunchMode::NORMAL)
{
}

SLMXmlParser::SLMXmlParser(
    const std::string &system_config_dir,
    const std::string &components_dir,
    prd::Xml2Proxy &xml2_proxy)
    : tool_parser_(*this, system_config_dir, components_dir, xml2_proxy)
    , node_(LaunchMode::NORMAL)
{
}

void SLMXmlParser::ParseThroughEntityXml(const std::string &filename, LaunchMode mode)
{
    tool_parser_.ParseThroughEntityXml(filename, mode);
}

void SLMXmlParser::handle_string(xmlNodePtr children, std::string& item)
{
   if (children) {
        auto content = children->content;
        if (xmlStrcmp(content, NONE) == 0) {
            item.clear();
            return;
        }
        item = reinterpret_cast<const char*>(content);
    }
}

void SLMXmlParser::get_waitfor_polltime(xmlNodePtr children, std::string& poll, std::string& timeout)
{
    poll.clear();
    timeout.clear();

    xmlChar *wait = xmlGetProp(children, WAITFOR_WAIT);

    if (!wait)
        return;
    if (xmlStrcmp(wait, WAITFOR_WAIT_PATHNAME) == 0 
        || xmlStrcmp(wait, WAITFOR_WAIT_EXITS) == 0) {
        xmlChar *polltime = xmlGetProp(children, WAITFOR_WAIT_POLLTIME);
        poll = DEFAULT_POLLTIME;
        timeout = DEFAULT_TIMEOUT;
        if (polltime) {
            std::string time(reinterpret_cast<const char*>(polltime));
            auto index = time.find(":");
            if (index != std::string::npos) {
                poll = time.substr(0, index);
                timeout = time.substr(index+1);    
            }
        }
    }
}

void SLMXmlParser::handle_deps(xmlNodePtr parent, std::vector<std::string>& dependencies)
{
    if (parent && parent->type == XML_ELEMENT_NODE && xmlStrcmp(parent->name, reinterpret_cast<unsigned const char*>(prd::DEPEND)) == 0) {
        std::string dep;
        handle_string(parent->children, dep);
        if (!dep.empty())
            dependencies.push_back(dep);
    }
}

bool SLMXmlParser::handle_environment(xmlNodePtr parent, prd::Environment &environment)
{
    if (not parent)
        return false;

    const xmlChar *prop = xmlGetProp(parent, reinterpret_cast<unsigned const char*>(prd::ENVVAR_ATTR_CLEAR));
    // it's OK to have no type attr as the default value is clear="none" for slm
    if (!prop) {
        PRD_Log(Severity::DEBUG, "<envvar> has no type attr, ignored");
        environment.clear = Environment::Clear::NONE;
    } else {
        if (xmlStrcmp(prop, reinterpret_cast<unsigned const char*>(prd::ENVVAR_ATTR_CLEAR_ALL)) == 0) {
            environment.clear = Environment::Clear::ALL;
        } else if (xmlStrcmp(prop, reinterpret_cast<unsigned const char*>(prd::ENVVAR_ATTR_CLEAR_NONE)) == 0) {
            environment.clear = Environment::Clear::NONE;
        } else {
            PRD_Log(Severity::WARN, "<envvar> type attr is not supported as [%s], ignored", prop);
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

void SLMXmlParser::handle_waitfors(xmlNodePtr parent, std::vector<Waitfor>& waitfors)
{
    if (parent && parent->type == XML_ELEMENT_NODE && xmlStrcmp(parent->name, WAITFOR) == 0) {
        Waitfor item;
        xmlChar *wait = xmlGetProp(parent, WAITFOR_WAIT);
        if (!wait)
            return;
        if (xmlStrcmp(wait, WAITFOR_WAIT_PATHNAME) == 0) {
            item.type = WaitType::PATHNAME;
            get_waitfor_polltime(parent, item.polltime, item.timeout);
            handle_string(parent->children, item.value);
        } else if (xmlStrcmp(wait, WAITFOR_WAIT_EXITS) == 0) {
            item.type = WaitType::EXITS;
            get_waitfor_polltime(parent, item.polltime, item.timeout);
        } else if (xmlStrcmp(wait, WAITFOR_WAIT_DELAY) == 0) {
            item.type = WaitType::DELAY;
            if (parent->children) {
                const char *polltime = reinterpret_cast<const char*>(parent->children->content);
                item.polltime = polltime;
                item.timeout = polltime;
                item.value = polltime;
            }
        } else {
            return;
        }
        waitfors.push_back(item);
    }
}

bool SLMXmlParser::createNode(const std::string &filename, const std::string &component_name)
{
    node_.reset();
    node_.filename = filename;
    node_.component = component_name;
    node_.mode = tool_parser_.mode();
    return true;
}

bool SLMXmlParser::buildNode(void *xml_node_ptr)
{
    xmlNodePtr children = reinterpret_cast<xmlNodePtr>(xml_node_ptr);

    if (children == nullptr)
        return false;

    if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::COMMAND)) == 0) {
        handle_string(children->children, node_.command);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::ARGS)) == 0) { 
        handle_string(children->children, node_.arguments);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::TYPE)) == 0) {
        handle_string(children->children, node_.secpol_type);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::ENVVAR)) == 0) {
        handle_environment(children, node_.environment);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::USER)) == 0) {
        handle_string(children->children, node_.user_group);
    } else if (xmlStrcmp(children->name, WAITFOR) == 0) {
        handle_waitfors(children, node_.waitfors);
    } else if (xmlStrcmp(children->name, reinterpret_cast<unsigned const char*>(prd::DEPEND)) == 0) {
        handle_deps(children, node_.dependencies);
    } else if (xmlStrcmp(children->name, REPAIR) == 0) {
        handle_string(children->children, node_.repair);
    }

    return true;
}

bool SLMXmlParser::finishNode()
{
    if (!node_.command.empty()) {
        nodes_.push_back(node_);
        return true;
    }
    return false;
}
