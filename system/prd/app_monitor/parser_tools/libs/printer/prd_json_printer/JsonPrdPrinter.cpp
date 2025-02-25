#include <fcntl.h>

#include <unistd.h>

#include <iostream>
#include <sstream>

#include "prd_xml_string.hpp"
#include "JsonPrdPrinter.h"

using std::cout;
using std::cerr;
using std::endl;

JsonPrdPrinter::JsonPrdPrinter(prd::PrdNodes &nodes) 
    : PrdPrinter<prd::PrdNode>()
    , printer_(*this)
    , json_printer_(true)
    , nodes_(nodes)
{
    for (auto& node : nodes_) {
        std::string new_filename;
        bool succ = prefix_prd2json(node.filename, new_filename);
        if (succ) {
            node.filename = new_filename;
        }
    }
}
    
bool JsonPrdPrinter::prefix_prd2json(const std::string &old_filename, std::string &new_filename)
{
    // the length of PRD.xml is 7
    // .xml
    if (old_filename.substr(0, FILE_PRD_SUBPOS) == FILE_PRD_PREFIX
        && old_filename.length() > 7
        && old_filename.substr(old_filename.length()-4) == DOT_XML_POSTFIX) {
        
        new_filename.append("prd");
        new_filename.append(old_filename, FILE_PRD_SUBPOS, old_filename.length()-7);
        new_filename.append("_flatcfg.json");
    } else {
        cerr << "SUBPOS: " << FILE_PRD_SUBPOS << endl;
        cerr << "filename is not PREFIX as PRD: " << old_filename.substr(0, FILE_PRD_SUBPOS) << endl;
        cerr << "filename is not legal: " << old_filename << endl;
        error_handle();
        return false;
    }
    return true;
}

void JsonPrdPrinter::print_dep_header(std::string &output) const
{
    output.append(SEPERATOR_4);
    json_printer_.print_str_with_quotes(prd::DEPENDS, output);
    output.append(" : \n");
    output.append(SEPERATOR_4);
    output.append("[\n");
}

void JsonPrdPrinter::print_dep(const std::string &key, const prd::Dependency &dep, std::string &output) const
{
    output.append(SEPERATOR_6);
    output.append("{\n");

    output.append(SEPERATOR_4);
    print_string(prd::COMPONENT, dep.component_, output);
    
    if (dep.type_ == prd::Dependency::Type::RUNNING || dep.type_ == prd::Dependency::Type::TERMINATED) {
        output.append(SEPERATOR_4);
        print_uint8_t(prd::DEP_ATTR_TYPE, static_cast<uint8_t>(dep.type_), output);       
    } else {
        error_handle();
    }

    if (dep.type_ == prd::Dependency::Type::RUNNING) {
        output.append(SEPERATOR_4);
        print_uint8_t(prd::DEP_ATTR_STATE, static_cast<uint8_t>(dep.state_), output); 
    }

    // delete the last comma(,)
    json_printer_.print_nice(output);

    output.append(SEPERATOR_6);
    output.append("},\n");    
}

void JsonPrdPrinter::print_dep_footer(std::string &output) const
{
    // delete the last comma(,)
    json_printer_.print_nice(output);

    output.append(SEPERATOR_4);
    output.append("],\n"); 
}

void JsonPrdPrinter::print_file_header(std::string &output) const
{
    output.append("{\n");
    output.append(SEPERATOR_2);
    json_printer_.print_str_with_quotes(prd::COMPONENTS, output);
    output.append(" : [\n");
}

void JsonPrdPrinter::print_file_footer(std::string &output) const
{
    // delete the last comma(,)
    json_printer_.print_nice(output);
        
    output.append(SEPERATOR_2);
    output.append("]\n");
    output.append("}\n");
}

void JsonPrdPrinter::print_header(const std::string &header, std::string &output) const
{
    json_printer_.print_header(header, output);
}

void JsonPrdPrinter::print_string(
    const std::string& key,
    const std::string& value,
    std::string& output) const
{
    if (value.empty())
        return;

    json_printer_.print_string(key, value, output);
}

void JsonPrdPrinter::print_arguments(
    const std::string &value,
    std::string &output) const
{
    print_string(prd::ARGUMENTS, value, output);
}

void JsonPrdPrinter::print_environment_header(std::string &output) const
{
    output.append(SEPERATOR_4);
    json_printer_.print_str_with_quotes(prd::ENVIRONMENT, output);
    output.append(" : \n");

    output.append(SEPERATOR_4);
    output.append("{\n");
}

void JsonPrdPrinter::print_environment(const prd::Environment &environment, std::string& output) const
{
    output.append(SEPERATOR_4);
    print_string(prd::ENVVAR, environment.envvar, output);

    if (environment.clear == prd::Environment::Clear::ALL || environment.clear == prd::Environment::Clear::NONE) {
        output.append(SEPERATOR_4);
        print_uint8_t(prd::ENVVAR_ATTR_CLEAR, static_cast<uint8_t>(environment.clear), output);
    } else {
        error_handle();
    }
}

void JsonPrdPrinter::print_environment_footer(std::string &output) const
{
    // delete the last comma(,)
    json_printer_.print_nice(output);
        
    output.append(SEPERATOR_4);
    output.append("},\n");
}

void JsonPrdPrinter::print_user_group(
    const std::string &value,
    std::string &output) const
{
    print_string(prd::USER_GROUP, value, output);
}

void JsonPrdPrinter::print_secpol_type(
    const std::string &value,
    std::string &output) const
{
    print_string(prd::SECPOL_TYPE, value, output);
}

void JsonPrdPrinter::print_attempts(int32_t value, std::string& output) const
{
    print_int32_t(prd::ATTEMPTS, value, output);
}

void JsonPrdPrinter::print_bool(const std::string& key, bool value, std::string& output) const
{
    json_printer_.print_bool(key, value, output);
}

void JsonPrdPrinter::print_uint8_t(const std::string &key, uint8_t value, std::string &output) const
{
    json_printer_.print_numeric(key, value, output);
}

void JsonPrdPrinter::print_uint32_t(const std::string &key, uint32_t value, std::string &output) const
{
    json_printer_.print_numeric(key, value, output);
}

void JsonPrdPrinter::print_int32_t(const std::string &key, int32_t value, std::string &output) const
{
    json_printer_.print_numeric(key, value, output);
}

void JsonPrdPrinter::print_int64_t(const std::string &key, int64_t value, std::string &output) const
{
    json_printer_.print_numeric(key, value, output);
}

void JsonPrdPrinter::print_footer(std::string &output) const
{
    json_printer_.print_footer(output);
}

void JsonPrdPrinter::print_specified_services(const std::string &output_dir)
{
    const prd::PrdNode* pnode = NULL;
    int fd = -1;

    std::string content;

    for (auto& node : nodes_) {
        if (!pnode || pnode->filename != node.filename) {
            if (fd != -1) {
                print_file_footer(content);
                write(fd, content.c_str(), content.size());                
                close(fd);
                content.clear();
            }
            std::string full_filename(output_dir);
            full_filename.append(node.filename);
            // cout << "--" << name << endl;
            fd = open(full_filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd == -1) {
                cerr << "full_filename: " << full_filename << " open failed" << endl;
                exit(-1);
            }
            print_file_header(content);
        }
        if (fd == -1) {
            cerr << "fd  == -1" << endl;
            exit(-1);
        }

        printer_.print_template(node, content);
        pnode = &node;
    }
    
    if (fd != -1) {
        print_file_footer(content);
        write(fd, content.c_str(), content.size());         
        close(fd);
        content.clear();
    }
}
