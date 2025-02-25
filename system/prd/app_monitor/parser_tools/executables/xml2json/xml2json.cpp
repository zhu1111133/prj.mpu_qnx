
#include <getopt.h>

#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <iostream>

#include "prd/PrdEntityXmlParserHelper.hpp"
#include "JsonPrdPrinter.h"

#include "common_path.h"

using namespace std;

class Helper final : public prd::xml::PrdEntityXmlParserHelper
{
public:    
    Helper(const std::string &dir, prd::PrdNodes &nodes, prd::Xml2Proxy &xml2_proxy)
    : prd::xml::PrdEntityXmlParserHelper(dir, nodes, xml2_proxy)
    {

    }
protected:
    virtual bool createNode(const std::string &filename, const std::string &component_name) override
    {
        return prd::xml::PrdEntityXmlParserHelper::createNode(filename, component_name);
    } 
};

#define ARG_INPUT_XML_PATH          "xml-path"
#define ARG_OUTPUT_JSON_DIR         "json-dir"

void help()
{
    const char* helpMessage
        = "\n\nXML2JSON tool\n"
        "Usage: \n"
        "   -h                Print this help message. \n"
        "   --"
        ARG_INPUT_XML_PATH
        "     Indicate where to read the xml config path. \n"
        "   --"
        ARG_OUTPUT_JSON_DIR
        "     Indicate where to generate the json files \n";
    
    std::cout << helpMessage << std::endl;
    exit(-1);
}

int main(int argc, char * const *argv)
{
    std::string xml_path;
    std::string prd_json_dir;

    struct option long_options[] = 
    { 
        {ARG_INPUT_XML_PATH,        required_argument,      0, 0},
        {ARG_OUTPUT_JSON_DIR,       required_argument,      0, 0},
        {0, 0, 0, 0} 
    }; 

    bool stop_loop = false;
    int option_index = 0;
    bool result = true;

    while (!stop_loop) {
        int32_t const selection = getopt_long(argc, argv, "", long_options, &option_index);

        switch (selection)
        {
            // in long_options
            case 0:
            {
                if (std::string(ARG_INPUT_XML_PATH) == long_options[option_index].name) {
                    xml_path = optarg;
                } else if (std::string(ARG_OUTPUT_JSON_DIR) == long_options[option_index].name) {
                    prd_json_dir = optarg;
                } else {
                    result = false;
                }
                break;
            }
            // Let subclass check if -1 is ok or not.
            case -1:
            {
                break;
            }
            // Let subclass check if it knows the argument.
            default:
            {
                result = false;
                break;
            }
        }

        if ((selection == -1) || (true != result))
        {
            stop_loop = true;
        }
    }

    if (result == false) {
        help();
    }

    if (prd_json_dir.empty()
        || xml_path.empty()) {
            help();
    }

    std::string json_normal_dir = prd_json_dir + "/normal/";
    std::string json_recovery_dir = prd_json_dir + "/recovery/";

    mkdir(prd_json_dir.c_str(), 0755);
    mkdir(json_normal_dir.c_str(), 0755);
    mkdir(json_recovery_dir.c_str(), 0755);

    prd::Xml2Proxy *xml2_proxy = prd::Xml2ProxyFactory::create();

    struct stat not_used;
    // normal
    {
        std::string prd_xml_fullpath = xml_path;
        prd_xml_fullpath += "/";
        prd_xml_fullpath += PRD_XML;
        // cout << "prd_xml_fullpath: " << prd_xml_fullpath << endl;
        if (stat(prd_xml_fullpath.c_str(), &not_used) == 0) {
            prd::PrdNodes nodes;
            Helper parser(xml_path, nodes, *xml2_proxy);
            parser.ParseDocEntity(PRD_XML);
            
            JsonPrdPrinter json_printer(nodes);
            json_printer.print_specified_services(json_normal_dir);
        }
    }

    // recovery
    {
        std::string prd_xml_fullpath = xml_path;
        prd_xml_fullpath += PRD_RECOVERY_XML;
        if (stat(prd_xml_fullpath.c_str(), &not_used) == 0) {        
            prd::PrdNodes nodes;
            Helper parser(xml_path, nodes, *xml2_proxy);
            parser.ParseDocEntity(PRD_RECOVERY_XML);

            JsonPrdPrinter json_printer(nodes);
            json_printer.print_specified_services(json_recovery_dir);
        }
    }

    delete xml2_proxy;
    std::cout << "tranlsate from xml to json.. done" << std::endl;
    return 0;
}
