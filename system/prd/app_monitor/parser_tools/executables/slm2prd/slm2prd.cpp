
#include <sys/stat.h>
#include <sys/types.h>

#include "tools_common.h"
#include "node.h"

#include "common_path.h"

#include "SLMXmlParser.h"
#include "SLMXmlPatcher.h"
#include "SLMXmlPrinter.h"

#include "Slm2InnerXmlParser.h"
#include "InnerXmlPatcher.h"
#include "InnerXmlPrinter.h"
#include <iostream>

constexpr const char OUTPUT_DIR[] = OUTPUT_SLM2PRD_DIR;

constexpr const char SLM_XML_INPUT_DIR[] = INPUT_SLM_XML_DIR;

int main(int argc, const char**argv)
{
    mkdir(OUTPUT_DIR, 0755);

#if 0
    {
        // used to verify the result
        Slm2InnerXmlParser verifier(OUTPUT_DIR);
        verifier.ParseThroughEntityXml(PRD_XML, LaunchMode::NORMAL);
        verifier.ParseThroughEntityXml(PRD_RECOVERY_XML, LaunchMode::RECOVERY);
        Entities verifier_entities;
        verifier.getEntitiesInfo(PRD_XML, verifier_entities);
        verifier.getEntitiesInfo(PRD_RECOVERY_XML, verifier_entities);
        std::cout << "verify done" << std::endl;
        return 0;
    }
#endif
    prd::Xml2Proxy *xml2_proxy = prd::Xml2ProxyFactory::create();

    // 1. get slm xml data from normal and recovery
    SLMXmlParser slm_xml_parser(SLM_XML_INPUT_DIR, SLM_XML_INPUT_DIR, *xml2_proxy);
    slm_xml_parser.ParseThroughEntityXml(SLM_XML, LaunchMode::NORMAL);
    slm_xml_parser.ParseThroughEntityXml(SLM_RECOVERY_XML, LaunchMode::RECOVERY);

    // 1.1. patch every necessary patches for the slm data
    SLMXmlPatcher patcher(slm_xml_parser);
    patcher.patch_command();
    patcher.patch_touch_cmd_with_waitfor();
    patcher.patch_waitfor_pathname_is_none();
    patcher.patch_command_is_none_without_waitfor();

#if 0   // INFO: maybe not work anymore - 2023/6/10
    // 1.2. print slm xml data
    {
        SLMXmlPrinter printer(slm_xml_parser);
        printer.print_all_nodes();
    }
#endif
    Slm2InnerXmlParser inner_xml_parser(SLM_XML_INPUT_DIR, *xml2_proxy);
    // 2. translate slm xml format to inner xml format
    inner_xml_parser.parse_from_slm_nodes(slm_xml_parser.get_nodes());

    // 2.1 used to generate prd.xml / prd_recovery.xml later
    // As MonitoredServices may create new xml file, generate in print stage
    Entities normal_entities;
    inner_xml_parser.getEntitiesInfo(SLM_XML, normal_entities);
    Entities recovery_entities;
    inner_xml_parser.getEntitiesInfo(SLM_RECOVERY_XML, recovery_entities);

    // 2.2 append reset level and launch by info
    inner_xml_parser.merge_with_monitored_services_configuration(g_monitored_services, g_monitored_recovery_services, normal_entities, recovery_entities);

    // 2.3 if filter only monitored services out
#if (MONITOR_ONLY_ENABLED == 1)
    inner_xml_parser.set_filter([](const INode& node) { return node.reset_level != ResetLevel::NO_RST; });
    inner_xml_parser.filter_nodes();
#endif

    // 2.4. set monitored service search monitored_keywords
    inner_xml_parser.set_keywords();

    // 2.5. patch every necessary patches for the prd data
    InnerXmlPatcher inner_xml_patcher(inner_xml_parser);

    // translate prefix from SLM to PRD as the data is read from slm xml files
    inner_xml_patcher.fix_filename_prefix_from_slm_to_prd();
    inner_xml_patcher.fix_entity_name_prefix_from_slm_to_prd(normal_entities);
    inner_xml_patcher.fix_entity_name_prefix_from_slm_to_prd(recovery_entities);

#if (MONITOR_ONLY_ENABLED == 1)
    inner_xml_patcher.remove_oneshot_true();
#endif
    inner_xml_patcher.remove_useless_components();
    inner_xml_patcher.fix_dependencies();
    inner_xml_patcher.remove_nonexist_dependencies();
    inner_xml_patcher.add_dependencies_manually();
    inner_xml_patcher.add_oneshot_manually();
    inner_xml_patcher.fix_reset_level_value();

    // for some guy who depend on the file created in his own process, through
    // 1. add_dependencies_manually() to update the dependent items from process name
    //    to the specified file
    // 2. for the specified file, not depended by the process, but reverse the relationship,
    //    depend on the process running
    // 3. for the process itself, remove the depend on the specified file
    inner_xml_patcher.update_dependencies_manually();

    inner_xml_patcher.fix_dev_mq_path_issue();

#if (MONITOR_ONLY_ENABLED == 1)
    inner_xml_parser.filter_entities(LaunchMode::NORMAL, normal_entities);
    inner_xml_parser.filter_entities(LaunchMode::RECOVERY, recovery_entities);
#endif

#if 1
    // 3. print inner xml data
    {
        InnerXmlPrinter<INode> printer(inner_xml_parser.get_nodes());
        printer.print_specified_services(OUTPUT_DIR);

        printer.generateEntityXml(OUTPUT_DIR, PRD_XML, normal_entities);
        printer.generateEntityXml(OUTPUT_DIR, PRD_RECOVERY_XML, recovery_entities);
    }
#endif

    delete xml2_proxy;
    return 0;
}
