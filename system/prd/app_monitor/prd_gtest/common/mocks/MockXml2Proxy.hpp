#ifndef _MOCK_XML_2_PROXY_HPP
#define _MOCK_XML_2_PROXY_HPP

#include "gmock/gmock.h"
#include "Xml2Proxy.hpp"

namespace prd
{
namespace testing
{

class MockXml2Proxy : public Xml2Proxy
{
public:
    MOCK_METHOD(const char*, get_prop, (const void* node, const char* name), (override));
    MOCK_METHOD(void*, read_file, (const char* URL, const char* encoding, int options), (override));
    MOCK_METHOD(void*, get_root_element_from, (const void* doc), (override));
    MOCK_METHOD(void*, get_doc_entity, (const void* doc, const char* name), (override));
    MOCK_METHOD(void*, parse_entity, (const char* filename), (override));
    MOCK_METHOD(void, free_doc, (void* doc), (override));
};

}

}

#endif /* _MOCK_XML_2_PROXY_HPP */
