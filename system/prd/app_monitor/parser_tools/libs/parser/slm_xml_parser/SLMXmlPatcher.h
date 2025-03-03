#ifndef _LIBS_PARSER_SLM_XML_PARSER_SLM_XML_PATCHER_H_
#define _LIBS_PARSER_SLM_XML_PARSER_SLM_XML_PATCHER_H_

#include <vector>
#include <string>

#include "node.h"
#include "SLMXmlParser.h"

static constexpr const char BIN_TOUCH[] = "/bin/touch";

class SLMXmlPatcher
{
public:
    typedef SLMNode::WaitType WaitType;
    SLMXmlPatcher(SLMXmlParser& parser) : parser_(parser) {}
    void patch_command();
    void patch_touch_cmd_with_waitfor();
    void patch_waitfor_pathname_is_none();
    void patch_command_is_none_without_waitfor();
    
private:
    ATTRS command_path_maps
    {
        {"mount", "/bin/mount"},
        {"touch", BIN_TOUCH},
        {"on", "/bin/on"}
    };
    SLMXmlParser& parser_;
};

#endif /* _LIBS_PARSER_SLM_XML_PARSER_SLM_XML_PATCHER_H_ */