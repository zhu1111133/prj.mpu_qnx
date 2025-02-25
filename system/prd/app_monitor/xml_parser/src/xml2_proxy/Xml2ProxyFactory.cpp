#include "prd/xml2_proxy/Xml2ProxyImpl.hpp"

namespace prd
{

// static
Xml2Proxy* Xml2ProxyFactory::create()
{
    return new xml::Xml2ProxyImpl();
}

} // namespace prd
