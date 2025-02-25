#ifndef _LIBS_PRINTER_XML_PRINTER_XML_PRINTER_H_
#define _LIBS_PRINTER_XML_PRINTER_XML_PRINTER_H_

#include <string>
#include <map>

#include "printer.h"

class XmlPrinter final
{
public:
    XmlPrinter() = default;
    ~XmlPrinter() {}

    void print_header(const std::string &header, std::string &output) const;

    void print_string_with_attributes(
        const std::string &key,
        const std::string &value,
        std::string &output,
        const prd::xml::ATTRS &attrs,
        bool value_allow_empty = false) const;

    void print_string(
        const std::string &key,
        const std::string &value,
        std::string &output) const;
        
    void print_bool(const std::string &key, bool value, std::string &output) const;

    void print_footer(std::string &output) const;
};

#endif /* _LIBS_PRINTER_XML_PRINTER_XML_PRINTER_H_ */