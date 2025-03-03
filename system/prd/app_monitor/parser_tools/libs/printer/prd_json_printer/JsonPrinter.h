#ifndef _LIBS_PRINTER_PRD_JSON_PRINTER_JSON_PRINTER_H_
#define _LIBS_PRINTER_PRD_JSON_PRINTER_JSON_PRINTER_H_

#include <stdint.h>

#include <string>
#include <map>

#include "printer.h"

#include "prd_node.hpp"

static constexpr const char SEPERATOR_2[] = "  ";
static constexpr const char SEPERATOR_4[] = "    ";
static constexpr const char SEPERATOR_6[] = "      ";

class JsonPrinter final
{
public:
    JsonPrinter(bool nice_print)
        : nice_print_(nice_print) {}

    ~JsonPrinter() {}

    void print_header(const std::string &header, std::string &output) const;

    void print_string(
        const std::string &key,
        const std::string &value,
        std::string &output) const;
        
    void print_bool(const std::string& key, bool value, std::string& output) const;

    template<typename Type>
    void print_numeric(const std::string &key, Type value, std::string &output) const
    {
        output.append(SEPERATOR_4);
        print_str_with_quotes(key, output);
        output.append(" : ");
        output.append(std::to_string(value));
        output.append(",\n");        
    }

    void print_footer(std::string &output) const;

    void print_nice(std::string &output) const;

    void print_str_with_quotes(const std::string &value, std::string &output) const;

private:        
    bool nice_print_;
}; 

#endif /* _LIBS_PRINTER_PRD_JSON_PRINTER_JSON_PRINTER_H_ */
