#include <sys/stat.h>
#include <sys/types.h>

#include <algorithm>
#include <iostream>

#include "tools_common.h"
#include "node.h"
#include "common_path.h"

#include "SLMXmlParser.h"
#include "SLMXmlPatcher.h"
#include "GetOptHelper.hpp"
#include "Xml2ProxyNs.hpp"
#include "prd/PrdEntityXmlParserHelper.hpp"
#include "InnerXmlPrinter.h"

void help()
{
    const char* helpMessage
        = "\n\nFixPrdXml tool\n"
        "Usage: \n"
        "   -h                Print this help message. \n"
        "   --"
        ARG_PRD_XML_ROOT_DIR
        "     Indicate the root directory for prd xml \n"         
        "   --"
        ARG_SLM_XML_ROOT_DIR
        "     Indicate the root directory for slm xml \n"        
        "   --"
        ARG_SLM_SYSTEM_CONFIG_PATH
        "     Indicate where to read the xml system config path. \n"
        "   --"
        ARG_SLM_COMPONENT_PATH
        "     Indicate where to read the xml components path \n"
        "   --"
        ARG_LAUNCH_MODE
        "     Indicate which mode to be updated - NORMAL/RECOVERY \n"
        "   --"
        ARG_PRD_XML_FILENAME
        "     Indicate which file to be updated \n"
                "   --"
        ARG_PRD_XML_COMPONENT_NAME
        "     Indicate which component to be updated \n";
    
    std::cout << helpMessage << std::endl;
    exit(-1);
}

bool update_prd_xml_file(const std::string &output_dir, const std::string &filename, const prd::PrdNodes &prd_nodes)
{
    prd::PrdNodes specified_nodes;

    std::copy_if(prd_nodes.begin(), prd_nodes.end(), std::back_inserter(specified_nodes), [&filename](auto& prd_node)
    {
        return prd_node.filename == filename;
    });

    if (specified_nodes.empty()) {
        return false;
    }
    InnerXmlPrinter<prd::PrdNode> printer(specified_nodes);
    printer.print_specified_services(output_dir);
    return true;
}

int main(int argc, char * const *argv)
{
    GetOptHelper get_opt_helper(help);
    get_opt_helper.getopt(argc, argv);

    if (get_opt_helper.get_prd_xml_root_dir().empty()
        || get_opt_helper.get_slm_xml_root_dir().empty()
        || get_opt_helper.get_slm_xml_system_config_dir().empty()
        || get_opt_helper.get_slm_xml_components_dir().empty()
        || get_opt_helper.get_launch_mode().empty()
        || get_opt_helper.get_prd_xml_filename().empty()
        || get_opt_helper.get_prd_xml_component_name().empty()) {
        help();
    }

    LaunchMode mode{LaunchMode::TOTAL_NUM};
    if (get_opt_helper.get_launch_mode() == "NORMAL") {
        mode = LaunchMode::NORMAL;
    } else if (get_opt_helper.get_launch_mode() == "RECOVERY") {
        mode = LaunchMode::RECOVERY;
    } else {
        help();
    }

    auto& prd_xml_filename{get_opt_helper.get_prd_xml_filename()};
    auto& component_name{get_opt_helper.get_prd_xml_component_name()};
    
    std::string slm_xml_system_config_dir = get_opt_helper.get_slm_xml_root_dir() + "/" + get_opt_helper.get_slm_xml_system_config_dir();
    std::string slm_xml_components_dir = get_opt_helper.get_slm_xml_root_dir() + "/" + get_opt_helper.get_slm_xml_components_dir();
    Xml2ProxyNs xml2_proxy_ns;
    SLMXmlParser slm_xml_parser(slm_xml_system_config_dir, slm_xml_components_dir, xml2_proxy_ns);

    slm_xml_parser.ParseThroughEntityXml(SLM_XML, LaunchMode::NORMAL);
    slm_xml_parser.ParseThroughEntityXml(SLM_RECOVERY_XML, LaunchMode::RECOVERY);

    // patch every necessary patches for the slm data
    SLMXmlPatcher patcher(slm_xml_parser);
    patcher.patch_command();
    patcher.patch_touch_cmd_with_waitfor();
    patcher.patch_waitfor_pathname_is_none();
    patcher.patch_command_is_none_without_waitfor();

    std::vector<std::string> xml_config_files{PRD_XML, PRD_RECOVERY_XML};
    constexpr uint32_t ARRAY_SIZE = static_cast<uint32_t>(LaunchMode::TOTAL_NUM);
    prd::PrdNodes nodes_set[ARRAY_SIZE]{};
    uint32_t index = 0;
    struct stat not_used;
    prd::Xml2Proxy *xml2_proxy = prd::Xml2ProxyFactory::create();
    for (auto& xml_config_file : xml_config_files) {
        std::string prd_xml_fullpath = get_opt_helper.get_prd_xml_root_dir();
        prd_xml_fullpath += "/";
        prd_xml_fullpath += xml_config_file;
        // std::cout << "prd_xml_fullpath: " << prd_xml_fullpath << std::endl;
        if (stat(prd_xml_fullpath.c_str(), &not_used) == 0) {
            prd::PrdNodes nodes;
            prd::xml::PrdEntityXmlParserHelper parser(get_opt_helper.get_prd_xml_root_dir(), nodes, *xml2_proxy);
            parser.ParseDocEntity(xml_config_file);
            nodes_set[index++] = nodes;
        }
    }
    delete xml2_proxy;

    auto& slm_nodes = slm_xml_parser.get_nodes();

    auto slm_iter = std::find_if(slm_nodes.begin(), slm_nodes.end(), [&component_name, mode](auto& node)
    {
        return node.component == component_name && node.mode == mode;
    });

    if (slm_iter == slm_nodes.end()) {
        std::cerr << "Error: Component[" << component_name << "] not existed in slm, pls check!" << std::endl;
        return -1;
    }

    auto& prd_nodes = nodes_set[static_cast<uint32_t>(mode)];
    auto prd_iter = std::find_if(prd_nodes.begin(), prd_nodes.end(),
        [&prd_xml_filename, &component_name,  mode](auto& node)
        {
            return node.filename == prd_xml_filename
                && node.component == component_name;
        });

    if (prd_iter == prd_nodes.end()) {
        std::cerr << "Error: Filename[" << prd_xml_filename << ", Component[" << component_name
            << "] not existed in prd, pls check!" << std::endl;
        return -1;
    }

    prd_iter->arguments = slm_iter->arguments;

    bool result = update_prd_xml_file(get_opt_helper.get_prd_xml_root_dir(), prd_xml_filename, prd_nodes);
    if (result) {
        std::cout << "update [" << prd_xml_filename << "] OK!" << std::endl;
    }
    return 0;
}
