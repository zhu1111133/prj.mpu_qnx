#include <sys/stat.h>
#include <sys/types.h>

#include <algorithm>
#include <iostream>

#include "tools_common.h"
#include "node.h"
#include "common_path.h"

#include "GetOptHelper.hpp"
#include "prd/PrdEntityXmlParserHelper.hpp"
#include "InnerXmlPrinter.h"

void help()
{
    const char* helpMessage
        = "\n\nNodeInfoPrinter tool - xml, fbs format will be supported oneday\n"
        "Usage: \n"
        "   -h                Print this help message. \n"
        "   --"
        ARG_PRD_XML_ROOT_DIR
        "     Indicate the root directory for prd xml \n"
        "   --"
        ARG_LAUNCH_MODE
        "     Indicate which mode to be printed - NORMAL/RECOVERY \n"
        "   --"
        ARG_PRD_XML_COMPONENT_NAME
        "     Indicate which component to be printed \n";
    
    std::cout << helpMessage << std::endl;
    exit(-1);
}

int main(int argc, char * const *argv)
{
    GetOptHelper get_opt_helper(help);
    get_opt_helper.getopt(argc, argv);

    if (get_opt_helper.get_prd_xml_root_dir().empty()
        || get_opt_helper.get_launch_mode().empty()
        || get_opt_helper.get_prd_xml_component_name().empty()) {
        help();
    }

    std::string prd_xml_filename;
    if (get_opt_helper.get_launch_mode() == "NORMAL") {     
        prd_xml_filename = PRD_XML;
    } else if (get_opt_helper.get_launch_mode() == "RECOVERY") {
        prd_xml_filename = PRD_RECOVERY_XML;
    } else {
        help();
    }

    std::string prd_xml_fullpath = get_opt_helper.get_prd_xml_root_dir();
    prd_xml_fullpath += "/";
    prd_xml_fullpath += prd_xml_filename;
    // std::cout << "prd_xml_fullpath: " << prd_xml_fullpath << std::endl;
    struct stat not_used;
    prd::PrdNodes nodes;
    if (stat(prd_xml_fullpath.c_str(), &not_used) == 0) {
        prd::Xml2Proxy *xml2_proxy = prd::Xml2ProxyFactory::create();
        prd::xml::PrdEntityXmlParserHelper parser(get_opt_helper.get_prd_xml_root_dir(), nodes, *xml2_proxy);
        parser.ParseDocEntity(prd_xml_filename);
        delete xml2_proxy;
    } else {
        std::cerr << prd_xml_filename << " not found in path[" << get_opt_helper.get_prd_xml_root_dir() << "] !" << std::endl;
        return -1;
    }

    // print
    auto& component_name{get_opt_helper.get_prd_xml_component_name()};
    InnerXmlPrinter<prd::PrdNode> printer{nodes};
    std::string content;
    bool result = printer.print_node(component_name, content);
    if (result) {
        std::cout << content << std::endl;
    }
    return 0;
}
