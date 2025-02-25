#ifndef INCLUDE_PRD_XML2_PROXY_HPP_
#define INCLUDE_PRD_XML2_PROXY_HPP_

#include <string>

namespace prd
{

class Xml2Proxy
{
public:
    virtual ~Xml2Proxy() = default;

    /// @brief 
    /// @param node const xmlNodePtr
    /// @param name 
    /// @return
    virtual const char *get_prop(const void *node, const char *name) = 0;

	/// @brief 
	/// @param URL 
	/// @param encoding 
	/// @param options 
	/// @return xmlDocPtr
	virtual void* read_file(const char *url, const char *encoding, int options) = 0;

    /// @brief 
    /// @param doc xmlDocPtr
    /// @return xmlNodePtr
    virtual void* get_root_element_from(const void *doc) = 0;

    /// @brief 
    /// @param doc xmlNodePtr
    /// @param name 
    /// @return xmlEntityPtr
    virtual void* get_doc_entity(const void *doc, const char *name) = 0;

    /// @brief 
    /// @param filename 
    /// @return xmlDocPtr
    virtual void* parse_entity(const char *filename) = 0;

    /// @brief 
    /// @param doc xmlDocPtr
    /// @return 
    virtual void free_doc(void* doc) = 0;
};

class Xml2ProxyFactory
{
public:
    Xml2ProxyFactory() = delete;
    static Xml2Proxy* create();
};

} // namespace prd

#endif /* INCLUDE_PRD_XML2_PROXY_HPP_ */