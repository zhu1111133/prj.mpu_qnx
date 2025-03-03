#include <libxml/tree.h>
#include <libxml/parser.h>
#include <fstream>
#include <sstream>
#include <string>
#include <iostream>

#include "Xml2ProxyNs.hpp"

static constexpr char XML_NS_BEGIN[]{"<root xmlns:SLM=\"namespace\">"};
static constexpr char XML_NS_END[]{"</root>"};

const char* Xml2ProxyNs::get_prop(const void *node, const char *name)
{
    const xmlNode *xml_node = reinterpret_cast<const xmlNode *>(node);

    auto prop = xmlGetProp(xml_node, reinterpret_cast<const xmlChar*>(name));
    return reinterpret_cast<const char*>(prop);
}

void Xml2ProxyNs::get_content(const std::string &filename, std::string &content)
{
    std::ifstream file(filename);

    if (file.is_open()) {
        std::stringstream buffer;
        buffer << file.rdbuf();
        file.close();

        content = buffer.str();
    }
}

void* Xml2ProxyNs::read_file(const char *url, const char *encoding, int options)
{
    std::string content;
    get_content(url, content);
    if (not content.empty()) {
        auto index = content.find("<SLM:system>");
        if (index == std::string::npos) {
            return nullptr;
        }
        content.insert(index, XML_NS_BEGIN);
        content += XML_NS_END;
        return ::xmlReadMemory(content.c_str(), content.size(), "noname.xml", encoding, options);
    }
    return nullptr; 
}

void* Xml2ProxyNs::get_root_element_from(const void *doc)
{    
    auto root = xmlDocGetRootElement(reinterpret_cast<const xmlDoc*>(doc));
    if (root != nullptr) {
        return root->children;
    }
    return nullptr;
}

void* Xml2ProxyNs::get_doc_entity(const void *doc, const char *name)
{
    return xmlGetDocEntity(reinterpret_cast<const xmlDoc*>(doc), reinterpret_cast<const xmlChar*>(name));
}

void* Xml2ProxyNs::parse_entity(const char *filename)
{
    std::string content;
    get_content(filename, content);
    if (not content.empty()) {
        content = XML_NS_BEGIN + content + XML_NS_END;
        return ::xmlReadMemory(content.c_str(), content.size(), "noname.xml", nullptr, 0);
    }    
    return nullptr;    
}

void Xml2ProxyNs::free_doc(void* doc)
{
    xmlFreeDoc(reinterpret_cast<xmlDoc*>(doc));
}
