#include "XmlPrinter.h"

void XmlPrinter::print_header(const std::string &header, std::string &output) const
{
    output.append("<component name=\"");
    output.append(header);
    output.append("\">\n");
}    

void XmlPrinter::print_string_with_attributes(
    const std::string &key,
    const std::string &value,
    std::string &output,
    const prd::xml::ATTRS &attrs,
    bool value_allow_empty) const
{
    if (value.empty() && !value_allow_empty)
        return;

    output.append("\t<");
    output.append(key);
    for (auto& attr : attrs) {
        output.append(" " + attr.first + "=" + "\"" + attr.second + "\"");
    }
    output.append(">");
    output.append(value);
    output.append("</");
    output.append(key);
    output.append(">\n");
}

void XmlPrinter::print_string(
    const std::string &key,
    const std::string &value,
    std::string &output) const
{
    print_string_with_attributes(key, value, output, prd::xml::ATTRS(), false);
}    
    
void XmlPrinter::print_bool(const std::string &key, bool value, std::string &output) const
{
    output.append("\t<");
    output.append(key);
    output.append(">"); 
    if (value) {
        output.append(prd::TRUE_STR);
    } else {
        output.append(prd::FALSE_STR);
    }
    output.append("</");
    output.append(key);
    output.append(">\n");         
}

void XmlPrinter::print_footer(std::string &output) const
{
    output.append("</component>\n");
}
