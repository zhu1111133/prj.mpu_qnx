
#include <getopt.h>
#include <iostream>

#include "GetOptHelper.hpp"

void GetOptHelper::help()
{
    help_();
}

void GetOptHelper::getopt(int argc, char * const *argv)
{
    struct option long_options[] = 
    { 
        {ARG_PRD_XML_ROOT_DIR,          required_argument,      0, 0},
        {ARG_SLM_XML_ROOT_DIR,          required_argument,      0, 0},
        {ARG_SLM_SYSTEM_CONFIG_PATH,    required_argument,      0, 0},
        {ARG_SLM_COMPONENT_PATH,        required_argument,      0, 0},
        {ARG_LAUNCH_MODE,               required_argument,      0, 0},
        {ARG_PRD_XML_FILENAME,          required_argument,      0, 0},
        {ARG_PRD_XML_COMPONENT_NAME,    required_argument,      0, 0},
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
                if (std::string(ARG_PRD_XML_ROOT_DIR) == long_options[option_index].name) {
                    prd_xml_root_dir = optarg;
                } else if (std::string(ARG_SLM_XML_ROOT_DIR) == long_options[option_index].name) {
                    slm_xml_root_dir = optarg;
                } else if (std::string(ARG_SLM_SYSTEM_CONFIG_PATH) == long_options[option_index].name) {
                    slm_xml_system_config_dir = optarg;
                } else if (std::string(ARG_SLM_COMPONENT_PATH) == long_options[option_index].name) {
                    slm_xml_components_dir = optarg;
                } else if (std::string(ARG_LAUNCH_MODE) == long_options[option_index].name) {
                    launch_mode = optarg;
                } else if (std::string(ARG_PRD_XML_FILENAME) == long_options[option_index].name) {
                    prd_xml_filename = optarg;
                } else if (std::string(ARG_PRD_XML_COMPONENT_NAME) == long_options[option_index].name) {
                    prd_xml_component_name = optarg;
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
}