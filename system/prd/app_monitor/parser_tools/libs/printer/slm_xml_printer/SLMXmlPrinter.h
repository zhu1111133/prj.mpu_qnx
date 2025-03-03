#ifndef _LIBS_PRINTER_SLM_XML_PRINTER_SLM_XML_PRINTER_H_
#define _LIBS_PRINTER_SLM_XML_PRINTER_SLM_XML_PRINTER_H_

#include <string>
#include <map>

#include "prd_xml_string.hpp"

#include "slm_node.h"
#include "PrdPrinter.h"
#include "XmlPrinter.h"

class SLMXmlPrinter : public PrintFormater<SLMNode>
{
public:
    typedef SLMNode::WaitType WaitType;
    typedef SLMNode::Waitfor Waitfor;
    SLMXmlPrinter(ISNodeGetter &snode_getter)
        : PrintFormater()
        , printer_(*this)
        , snode_getter_(snode_getter) {}

    void print_all_nodes() const;

    virtual ~SLMXmlPrinter() {}
private:
    virtual void print_customized(const SLMNode &node, std::string &output) const override;

    virtual void print_string_with_attributes(
        const std::string &key,
        const std::string &value,
        std::string &output,
        const prd::xml::ATTRS &attrs,
        bool value_allow_empty = false) const override;
    
    void print_waitfor(const std::string &key, const Waitfor &waitfor, std::string &output) const;
    Printer<SLMNode> printer_;
    XmlPrinter xml_printer_;
    ISNodeGetter &snode_getter_;
};

#endif /* _LIBS_PRINTER_SLM_XML_PRINTER_SLM_XML_PRINTER_H_ */