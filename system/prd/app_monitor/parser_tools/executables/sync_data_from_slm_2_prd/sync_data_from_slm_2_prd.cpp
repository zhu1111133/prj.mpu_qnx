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

class Item
{
public:
    Item(std::string _filename, std::string _component, std::string _prd_arguments, std::string _slm_arguments, LaunchMode _mode)
    : filename(_filename)
    , component(_component)
    , prd_arguments(_prd_arguments)
    , slm_arguments(_slm_arguments)
    , mode(_mode)
    {

    }
    Item(const Item&) = default;

    const std::string filename;
    const std::string component;
    const std::string prd_arguments;
    const std::string slm_arguments;
    const LaunchMode mode;
};

void help()
{
    const char* helpMessage
        = "\n\nSyncXmlData tool\n"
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
        "     Indicate where to read the xml components path \n";
    
    std::cout << helpMessage << std::endl;
    exit(-1);
}

int main(int argc, char * const *argv)
{
    GetOptHelper get_opt_helper(help);
    get_opt_helper.getopt(argc, argv);

    if (get_opt_helper.get_prd_xml_root_dir().empty()
        || get_opt_helper.get_slm_xml_root_dir().empty()
        || get_opt_helper.get_slm_xml_system_config_dir().empty()
        || get_opt_helper.get_slm_xml_components_dir().empty()) {
        help();
    }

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

#if 0   // INFO: maybe not work anymore - 2023/6/10
    // print slm xml data
    {
        SLMXmlPrinter printer(slm_xml_parser);
        printer.print_all_nodes();
    }
#endif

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

    auto& slm_nodes = slm_xml_parser.get_nodes();

    // for (auto& slm_node : slm_nodes) {
    //     std::cout << "slm[" << slm_node.component << "] - " << slm_node.command << " " << slm_node.arguments << std::endl;
    // }

    // for (index = 0; index < ARRAY_SIZE; ++index) {
    //     auto& prd_nodes = nodes_set[index];
    //     for (auto& prd_node : prd_nodes) {
    //         std::cout << "prd[" << prd_node.component << "] - " << prd_node.command << " " << prd_node.arguments << std::endl;
    //     }
    // }

    std::vector<Item> items;
    for (index = 0; index < ARRAY_SIZE; ++index) {
        auto& prd_nodes = nodes_set[index];
        for (auto& prd_node : prd_nodes) {
            auto iter = std::find_if(slm_nodes.begin(), slm_nodes.end(), [&prd_node, index](auto& slm_node)
            { 
                return slm_node.component == prd_node.component 
                    && index == static_cast<uint32_t>(slm_node.mode)
                    && prd_node.reset_level == prd::ResetLevel::SERVICE_ONLY;
            });

            if (iter != slm_nodes.end()) {
                if (iter->arguments == prd_node.arguments) {
                    // std::cout << "prd[" << prd_node.component << "] - " << prd_node.command << " " << prd_node.arguments << std::endl;
                    // std::cout << "slm[" << iter->component << "] - " << iter->command << " " << iter->arguments << std::endl;
                } else {
                    Item item(prd_node.filename, prd_node.component, prd_node.arguments, iter->arguments, iter->mode);
                    items.push_back(item);
                }
            } else {
                // component not in slm but in startup.sh / ifs which are not treated as error
                // std::cout << "not in slm, prd[" << prd_node.component << "] - " << prd_node.command << " " << prd_node.arguments << std::endl;
            }
            continue;
        }
    }

    delete xml2_proxy;

    if (items.empty()) {
        std::cout << "<argumens> are both same in prd and slm xml configurations!" << std::endl;
        return 0;
    }

#if 1
    std::vector<Item> filtered_items{items};
#else
    std::vector<Item> filtered_items;
    for (auto& item : items) {
        auto iter = std::find_if(filtered_items.begin(), filtered_items.end(), [&item](auto& filtered_item)
        {
            return item.filename == filtered_item.filename 
                && item.mode != filtered_item.mode;
        });
        if (iter == filtered_items.end()) {
            filtered_items.push_back(item);
        }
    }
#endif

    std::cout << "prd xml repository: " << get_opt_helper.get_prd_xml_root_dir() << std::endl;
    for (auto& filtered_item : filtered_items) {
        std::cout << "<" << Node::get_launch_mode_helper(filtered_item.mode) << "> mode, " << filtered_item.filename;
        std::cout << ", Component[" << filtered_item.component << "] has different options: " << std::endl;
        std::cout << "prd arguments: [" << filtered_item.prd_arguments << "]" << std::endl;
        std::cout << "slm arguments: [" << filtered_item.slm_arguments << "]" << std::endl;
        std::cout << "copy -- " << Node::get_launch_mode_helper(filtered_item.mode) << " "
            << filtered_item.filename << " "
            << filtered_item.component << " --"
            << std::endl << std::endl;
    }
    return 0;
}
