#include "Xml2Proxy.hpp"
#include <string>

class Xml2ProxyNs : public prd::Xml2Proxy
{
public:
    Xml2ProxyNs() = default;
    virtual ~Xml2ProxyNs() = default;

    const char *get_prop(const void *node, const char *name) override;
    void* read_file(const char *url, const char *encoding, int options) override;  
    void* get_root_element_from(const void *doc) override;
    void* get_doc_entity(const void *doc, const char *name) override;
    void* parse_entity(const char *filename) override;
    void free_doc(void* doc) override;
private:
    void get_content(const std::string &filename, std::string &content);    
};

