#include <libxml/tree.h>
#include <libxml/parser.h>

#include <iostream>

#include "prd/xml2_proxy/Xml2ProxyImpl.hpp"

namespace prd
{
namespace xml
{

const char* Xml2ProxyImpl::get_prop(const void *node, const char *name)
{
    const xmlNode *xml_node = reinterpret_cast<const xmlNode *>(node);

    auto prop = xmlGetProp(xml_node, reinterpret_cast<const xmlChar*>(name));
    return reinterpret_cast<const char*>(prop);
}

void* Xml2ProxyImpl::read_file(const char *url, const char *encoding, int options)
{
    return xmlReadFile(url, encoding, options); 
}

void* Xml2ProxyImpl::get_root_element_from(const void *doc)
{    
    return xmlDocGetRootElement(reinterpret_cast<const xmlDoc*>(doc));
}

void* Xml2ProxyImpl::get_doc_entity(const void *doc, const char *name)
{
    return xmlGetDocEntity(reinterpret_cast<const xmlDoc*>(doc), reinterpret_cast<const xmlChar*>(name));
}

void* Xml2ProxyImpl::parse_entity(const char *filename)
{
    return ::xmlParseEntity(filename);
}

void Xml2ProxyImpl::free_doc(void* doc)
{
    xmlFreeDoc(reinterpret_cast<xmlDoc*>(doc));
}

} // namespace xml

} // namespace prd
