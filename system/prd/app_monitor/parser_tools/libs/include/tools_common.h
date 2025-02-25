#ifndef _LIBS_INCLUDE_TOOLS_COMMON_H_
#define _LIBS_INCLUDE_TOOLS_COMMON_H_

#include "xml_common.hpp"

using namespace prd::xml;

constexpr const char FILE_PRD_PREFIX[] = "PRD";
constexpr const int FILE_PRD_SUBPOS = sizeof(FILE_PRD_PREFIX) / sizeof(FILE_PRD_PREFIX[0]) - 1;
constexpr const char DOT_XML_POSTFIX[] = ".xml";

#endif /* _LIBS_INCLUDE_TOOLS_COMMON_H_ */
