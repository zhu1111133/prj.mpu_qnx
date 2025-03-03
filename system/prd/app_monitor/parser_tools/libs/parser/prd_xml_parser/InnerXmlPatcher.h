#ifndef _LIBS_PARSER_PRD_XML_PARSER_INNER_XML_PATCHER_H_
#define _LIBS_PARSER_PRD_XML_PARSER_INNER_XML_PATCHER_H_

#include <string>
#include <vector>
#include "slm2prd_transition_node.h"

class Slm2InnerXmlParser;

class InnerXmlPatcher
{
public:

    InnerXmlPatcher(Slm2InnerXmlParser& parser) : parser_(parser) {}

    void remove_oneshot_true();
    void remove_useless_components();
    void fix_dependencies();
    void remove_nonexist_dependencies();
    void add_dependencies_manually();
    void update_dependencies_manually();
    void add_oneshot_manually();
    void fix_reset_level_value();

    void fix_dev_mq_path_issue();

    void fix_filename_prefix_from_slm_to_prd();
    void fix_entity_name_prefix_from_slm_to_prd(Entities &entities);
private:
    bool prefix_slm2prd(const std::string &old_filename, std::string &new_filename);
    void error_handle();

    Slm2InnerXmlParser &parser_;  
};

#endif /* _LIBS_PARSER_PRD_XML_PARSER_INNER_XML_PATCHER_H_ */
