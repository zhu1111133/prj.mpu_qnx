#ifndef _LIBS_PRINTER_BASE_PRINTER_PRINTER_H_
#define _LIBS_PRINTER_BASE_PRINTER_PRINTER_H_

#include <stdint.h>

#include <string>
#include <map>
#include <iostream>

#include "xml_common.hpp"

#include "prd_node.hpp"
#include "prd_xml_string.hpp"

template<typename NodeType>
class PrintFormater
{
public:    
    virtual void print_header(const std::string &header, std::string &output) const = 0;

    virtual void print_string_with_attributes(
        const std::string &key,
        const std::string &value,
        std::string &output,
        const prd::xml::ATTRS &attrs,
        bool value_allow_empty) const = 0;

    virtual void print_string(
        const std::string &key,
        const std::string &value,
        std::string &output) const = 0;

    virtual void print_arguments(
        const std::string &value,
        std::string &output) const = 0;

    virtual void print_environment_header(std::string &output) const = 0;
    virtual void print_environment(const prd::Environment &environment, std::string& output) const = 0;
    virtual void print_environment_footer(std::string &output) const = 0;

    virtual void print_user_group(
        const std::string &value,
        std::string &output) const = 0;

    virtual void print_secpol_type(
        const std::string &value,
        std::string &output) const = 0;

    virtual void print_bool(const std::string &key, bool value, std::string &output) const = 0;
    virtual void print_uint8_t(const std::string &key, uint8_t value, std::string &output) const = 0;
    virtual void print_uint32_t(const std::string &key, uint32_t value, std::string &output) const = 0;
    virtual void print_int32_t(const std::string &key, int32_t value, std::string &output) const = 0;
    virtual void print_int64_t(const std::string &key, int64_t value, std::string &output) const = 0;
    
    virtual void print_customized(const NodeType &node, std::string &output) const = 0;

    virtual void print_footer(std::string &output) const = 0;

protected:
    void error_handle() const
    {
        abort(); // trigger compile error if xml is not in good format
    }    
};

template<typename NodeType>
class Printer
{
public:
    Printer(PrintFormater<NodeType> &formater)
    : formater_(formater) {}

    virtual ~Printer() = default;

    /// @brief fix the format in base class
    /// @param node 
    /// @param output 
    void print_template(const NodeType &node, std::string &output) const
    {
        formater_.print_header(node.component, output);

        formater_.print_string(prd::COMMAND, node.command, output);       
        formater_.print_arguments(node.arguments, output);

        formater_.print_environment_header(output);
        formater_.print_environment(node.environment, output);
        formater_.print_environment_footer(output);

        formater_.print_customized(node, output);

        formater_.print_user_group(node.user_group, output);
        formater_.print_secpol_type(node.secpol_type, output);

        formater_.print_footer(output);
    }
private:
    PrintFormater<NodeType> &formater_;    
};

#endif /* _LIBS_PRINTER_BASE_PRINTER_PRINTER_H_ */
