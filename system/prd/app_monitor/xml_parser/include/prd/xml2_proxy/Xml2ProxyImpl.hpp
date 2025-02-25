#include "Xml2Proxy.hpp"

namespace prd
{
namespace xml
{

class Xml2ProxyImpl : public Xml2Proxy
{
public:
    virtual ~Xml2ProxyImpl() = default;

    const char *get_prop(const void *node, const char *name) override;
    void* read_file(const char *url, const char *encoding, int options) override;  
    void* get_root_element_from(const void *doc) override;
    void* get_doc_entity(const void *doc, const char *name) override;
    void* parse_entity(const char *filename) override;
    void free_doc(void* doc) override;
private:
    Xml2ProxyImpl() = default;

    friend class prd::Xml2ProxyFactory;
};

} // namespace xml
} // namespace prd
