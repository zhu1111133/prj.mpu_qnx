#ifndef _LIBS_PRINTER_PRD_XML_PRINTER_PRD_XML_PRINTER_H_
#define _LIBS_PRINTER_PRD_XML_PRINTER_PRD_XML_PRINTER_H_

#include <fcntl.h>

#include <unistd.h>

#include <iostream>
#include <sstream>
#include <string>
#include <map>
#include <algorithm>

#include "xml_common.hpp"
#include "tools_common.h"

#include "slm2prd_transition_node.h"
#include "PrdPrinter.h"
#include "XmlPrinter.h"


using std::cout;
using std::cerr;
using std::endl;

template<typename NodeType>
class InnerXmlPrinter : public PrdPrinter<NodeType>
{
public:
    typedef std::vector<NodeType> Nodes;

    InnerXmlPrinter(const Nodes &nodes) 
    : PrdPrinter<NodeType>()
    , printer_(*this)
    , xml_printer_()
    , nodes_(nodes) {}

    virtual ~InnerXmlPrinter() {}

    bool print_node(const std::string &component_name, std::string &contents)
    {
        auto iter = std::find_if(nodes_.begin(), nodes_.end(), [&component_name](auto& node)
        {
            return component_name == node.component;
        });

        if (iter != nodes_.end()) {
            printer_.print_template(*iter, contents);
        } else {
            std::cerr << component_name << " not found !" << std::endl;
            return false;
        }        
        return true;
    }

    void print_specified_services(const std::string &output)
    {
        const NodeType* pnode = NULL;
        int fd = -1;

        for (auto& node : nodes_) {
            if (!pnode || pnode->filename != node.filename) {
                if (fd != -1)
                    close(fd);
                std::string full_filename(output);
                full_filename += "/";
                full_filename.append(node.filename);
                // cout << "--" << name << endl;
                fd = open(full_filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if (fd == -1) {
                    cerr << "full_filename: " << full_filename << " open failed" << endl;
                    exit(-1);
                }
            }
            if (fd == -1) {
                cerr << "fd  == -1" << endl;
                exit(-1);
            }

            std::string contents;
            printer_.print_template(node, contents);
            write(fd, contents.c_str(), contents.size());
            pnode = &node;
        }
        if (fd != -1)
            close(fd);
    }
    void generateEntityXml(const std::string &dir, const std::string &filename, Entities &entities)
    {
        std::ostringstream stream;
        stream << "<!DOCTYPE PRD_system [" << std::endl;
        for (auto& entity : entities.index) {
            stream << "    <!ENTITY " << entity << " SYSTEM '" << entities.map[entity] << "'>" << std::endl;
        }
        stream << "]>" << std::endl;
        stream << "<system>" << std::endl;
        for (const auto& entity : entities.index) {
            stream << "    &" << entity << ";" << std::endl;
        }
        stream << "</system>";
        
        // std::cout << stream.str() << std::endl;
        std::string full_name(dir + "/" + filename);
        int fd = open(full_name.c_str(), O_WRONLY | O_CREAT, 0644);
        if (fd == -1) {
            cout << full_name << " open failed" << endl;
            abort();
        }
        write(fd, stream.str().c_str(), stream.str().size());
    }
    virtual void print_header(const std::string &header, std::string &output) const override
    {
        xml_printer_.print_header(header, output);
    }

    virtual void print_string_with_attributes(
        const std::string &key,
        const std::string &value,
        std::string &output,
        const prd::xml::ATTRS &attrs,
        bool value_allow_empty = false) const override
    {
        xml_printer_.print_string_with_attributes(key, value, output, attrs, value_allow_empty);
    }

    virtual void print_string(
        const std::string &key,
        const std::string &value,
        std::string &output) const override
    {
        xml_printer_.print_string(key, value, output);
    }

    virtual void print_arguments(
        const std::string &value,
        std::string &output) const override
    {
        print_string(prd::ARGS, value, output);
    }

    virtual void print_user_group(
        const std::string &value,
        std::string &output) const override
    {
        print_string(prd::USER, value, output);
    }

    virtual void print_secpol_type(
        const std::string &value,
        std::string &output) const override
    {
        print_string(prd::TYPE, value, output);
    }

    virtual void print_attempts(int32_t value, std::string& output) const override
    {
        print_int32_t(prd::ATTEMPT, value, output);
    }

    virtual void print_environment_header(std::string &output) const override {}
    virtual void print_environment(const prd::Environment &environment, std::string& output) const override
    {
        std::string value;
        if (environment.clear == prd::Environment::Clear::ALL) {
            value = prd::ENVVAR_ATTR_CLEAR_ALL;
        } else if (environment.clear == prd::Environment::Clear::NONE) {
            value = prd::ENVVAR_ATTR_CLEAR_NONE;
        } else {
            this->error_handle();
        }
        std::string clear_attr{prd::ENVVAR_ATTR_CLEAR};
        ATTRS attrs{{clear_attr, value}};

        print_string_with_attributes(prd::ENVVAR, environment.envvar, output, attrs, true);
    }

    virtual void print_environment_footer(std::string &output) const override {}

    virtual void print_bool(const std::string &key, bool value, std::string &output) const override
    {
        xml_printer_.print_bool(key, value, output);
    }

    virtual void print_footer(std::string &output) const override
    {
        xml_printer_.print_footer(output);
    }
    virtual void print_uint8_t(const std::string &key, uint8_t value, std::string &output) const override {}
    virtual void print_uint32_t(const std::string &key, uint32_t value, std::string &output) const override {}
    virtual void print_int32_t(const std::string &key, int32_t value, std::string &output) const override {}
    virtual void print_int64_t(const std::string &key, int64_t value, std::string &output) const override {}

protected:
    virtual void print_dep_header(std::string &) const override {}
    virtual void print_dep(const std::string &key, const prd::Dependency &dep, std::string &output) const override
    {
        std::string value;
        if (dep.type_ == prd::Dependency::Type::RUNNING) {
            value = prd::DEP_TYPE_RUNNING;
        } else if (dep.type_ == prd::Dependency::Type::TERMINATED) {
            value = prd::DEP_TYPE_TERMINATED;
        } else {
            this->error_handle();
        } 
        std::string type_attr{prd::DEP_ATTR_TYPE};
        ATTRS attrs{{type_attr, value}};

        print_string_with_attributes(key, dep.component_, output, attrs);
    }

    virtual void print_dep_footer(std::string &) const override {}

private:
    Printer<NodeType> printer_;
    XmlPrinter xml_printer_;
    const Nodes &nodes_;
};

#endif /* _LIBS_PRINTER_PRD_XML_PRINTER_PRD_XML_PRINTER_H_ */
