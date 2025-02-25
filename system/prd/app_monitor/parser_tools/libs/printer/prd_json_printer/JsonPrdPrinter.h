#ifndef _LIBS_PRINTER_PRD_JSON_PRINTER_PRD_JSON_PRINTER_H_
#define _LIBS_PRINTER_PRD_JSON_PRINTER_PRD_JSON_PRINTER_H_

#include <string>
#include <map>

#include "prd_node.hpp"

#include "PrdPrinter.h"
#include "JsonPrinter.h"


typedef std::vector<std::string> Filenames;

class JsonPrdPrinter : public PrdPrinter<prd::PrdNode>
{
public:
    JsonPrdPrinter(prd::PrdNodes &nodes);

    virtual ~JsonPrdPrinter() {}

    void print_specified_services(const std::string &output_dir);

protected:
    void print_file_header(std::string &output) const;
    void print_file_footer(std::string &output) const;

    virtual void print_dep_header(std::string &output) const override;
    virtual void print_dep(const std::string &key, const prd::Dependency &dep, std::string &output) const override;
    virtual void print_dep_footer(std::string &output) const override;

    virtual void print_header(const std::string &header, std::string &output) const override;

    virtual void print_string_with_attributes(
        const std::string &key,
        const std::string &value,
        std::string &output,
        const prd::xml::ATTRS &attrs,
        bool value_allow_empty) const override { /* not used */ }

    virtual void print_string(
        const std::string &key,
        const std::string &value,
        std::string &output) const override;

    virtual void print_arguments(
        const std::string &value,
        std::string &output) const override;

    virtual void print_environment_header(std::string &output) const override;
    virtual void print_environment(const prd::Environment &environment, std::string& output) const override;
    virtual void print_environment_footer(std::string &output) const override;

    virtual void print_user_group(
        const std::string &value,
        std::string &output) const override;

    virtual void print_secpol_type(
        const std::string &value,
        std::string &output) const override;

    virtual void print_attempts(int32_t value, std::string& output) const override;


    virtual void print_bool(const std::string& key, bool value, std::string& output) const override;
    virtual void print_uint8_t(const std::string &key, uint8_t value, std::string &output) const override;
    virtual void print_uint32_t(const std::string &key, uint32_t value, std::string &output) const override;
    virtual void print_int32_t(const std::string &key, int32_t value, std::string &output) const override;
    virtual void print_int64_t(const std::string &key, int64_t value, std::string &output) const override;

    virtual void print_footer(std::string &output) const override;

private:
    bool prefix_prd2json(const std::string &old_filename, std::string &new_filename);

private:
    Printer<prd::PrdNode> printer_;
    JsonPrinter json_printer_;
    prd::PrdNodes &nodes_;
};

#endif /* _LIBS_PRINTER_PRD_JSON_PRINTER_PRD_JSON_PRINTER_H_ */
