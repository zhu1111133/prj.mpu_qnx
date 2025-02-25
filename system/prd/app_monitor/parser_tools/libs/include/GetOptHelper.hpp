#ifndef _GETOPT_HELPER_HPP_
#define _GETOPT_HELPER_HPP_
#include <string>
#include <functional>

#define ARG_PRD_XML_ROOT_DIR            "prd-xml-root-dir"
#define ARG_SLM_XML_ROOT_DIR            "slm-xml-root-dir"
#define ARG_SLM_SYSTEM_CONFIG_PATH      "slm-system-config-path"
#define ARG_SLM_COMPONENT_PATH          "slm-component-path"
#define ARG_LAUNCH_MODE                 "launch-mode"
#define ARG_PRD_XML_FILENAME            "prd-xml-filename"
#define ARG_PRD_XML_COMPONENT_NAME      "prd-xml-component-name"

class GetOptHelper
{
public:
    GetOptHelper(std::function<void()> help)
    : help_(help)
    {
    }

    ~GetOptHelper() = default;
    
    void getopt(int argc, char * const *argv);

    const std::string& get_prd_xml_root_dir() { return prd_xml_root_dir; }
    const std::string& get_slm_xml_root_dir() { return slm_xml_root_dir; }
    const std::string& get_slm_xml_system_config_dir() { return slm_xml_system_config_dir; }
    const std::string& get_slm_xml_components_dir() { return slm_xml_components_dir; }
    const std::string& get_launch_mode() { return launch_mode; }
    const std::string& get_prd_xml_filename() { return prd_xml_filename; }
    const std::string& get_prd_xml_component_name() { return prd_xml_component_name; }

private:
    void help();

    std::function<void()> help_;
    std::string prd_xml_root_dir;
    std::string slm_xml_root_dir;
    std::string slm_xml_system_config_dir;
    std::string slm_xml_components_dir;     
    std::string launch_mode;     
    std::string prd_xml_filename;     
    std::string prd_xml_component_name;     
};


#endif //_GETOPT_HELPER_HPP_
