#include "JsonPrinter.h"
#include <fcntl.h>

#include <unistd.h>

#include <iostream>
#include <sstream>

using std::cout;
using std::cerr;
using std::endl;

void JsonPrinter::print_header(const std::string &header, std::string &output) const
{
    output.append(SEPERATOR_2);
    output.append("{\n");
    print_string(prd::COMPONENT, header, output);
}

void JsonPrinter::print_str_with_quotes(const std::string &value, std::string &output) const
{
    output.append("\"");
    output.append(value);
    output.append("\"");
}

void JsonPrinter::print_string(
    const std::string& key,
    const std::string& value,
    std::string& output) const
{
    if (value.empty())
        return;

    output.append(SEPERATOR_4);
    print_str_with_quotes(key, output);
    output.append(" : ");
    print_str_with_quotes(value, output);
    output.append(",\n");
}

void JsonPrinter::print_bool(const std::string& key, bool value, std::string& output) const
{
    output.append(SEPERATOR_4);
    print_str_with_quotes(key, output);
    output.append(" : ");

    if (value) {
        output.append(prd::TRUE_STR);
    } else {
        output.append(prd::FALSE_STR);
    }

    output.append(",\n");
}

void JsonPrinter::print_footer(std::string &output) const
{
    // delete the last comma(,)
    print_nice(output);
        
    output.append(SEPERATOR_2);
    output.append("},\n");
}

void JsonPrinter::print_nice(std::string &output) const
{
    if (nice_print_) {
        auto pos = output.rfind(",");
        if (pos != std::string::npos)
            output.erase(pos, 1);
    }
}
