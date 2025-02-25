#include "SLMXmlPrinter.h"
#include <iostream>

using std::cout;
using std::cerr;
using std::endl;

void SLMXmlPrinter::print_waitfor(const std::string& key, const Waitfor& waitfor, std::string& output) const
{
    std::string wait_key(reinterpret_cast<const char*>(WAITFOR_WAIT));
    std::string polltime_key(reinterpret_cast<const char*>(WAITFOR_WAIT_POLLTIME));
    ATTRS attrs = {
        {polltime_key, "\"" + waitfor.polltime + ":" + waitfor.timeout + "\""}
    };

    if (waitfor.type == WaitType::PATHNAME) {
        std::string value("\"");
        value.append(reinterpret_cast<const char*>(WAITFOR_WAIT_PATHNAME));
        value.append("\"");
        attrs[wait_key] = value;
        print_string_with_attributes(key, waitfor.value, output, attrs);
    } else if (waitfor.type == WaitType::EXITS) {
        std::string value("\"");
        value.append(reinterpret_cast<const char*>(WAITFOR_WAIT_EXITS));
        value.append("\"");
        attrs[wait_key] = value;
        print_string_with_attributes(key, waitfor.value, output, attrs, true);
    } else if (waitfor.type == WaitType::DELAY) {
        attrs.clear();
        std::string value("\"");
        value.append(reinterpret_cast<const char*>(WAITFOR_WAIT_DELAY));
        value.append("\"");
        attrs[wait_key] = value;
        print_string_with_attributes(key, waitfor.value, output, attrs);
    }
}

void SLMXmlPrinter::print_customized(const SLMNode &slm_node, std::string &output) const
{
    for (auto& waitfor : slm_node.waitfors) {
        print_waitfor(reinterpret_cast<const char*>(WAITFOR), waitfor, output);
    }
    for (auto& depend : slm_node.dependencies) {
        print_string(reinterpret_cast<const char*>(prd::DEPEND), depend, output);
    }
}

void SLMXmlPrinter::print_all_nodes() const
{
    const SLMNode* pnode = NULL;
    for (auto& node : snode_getter_.get_nodes()) {
        if (!pnode || pnode->filename != node.filename)
            cout << node.filename << endl;
        std::string output;
        printer_.print_template(node, output);
        cout << output << endl;
        pnode = &node;
    }
}

void SLMXmlPrinter::print_string_with_attributes(
    const std::string &key,
    const std::string &value,
    std::string &output,
    const prd::xml::ATTRS &attrs,
    bool value_allow_empty) const
{
    xml_printer_.print_string_with_attributes(key, value, output, attrs, value_allow_empty);
}