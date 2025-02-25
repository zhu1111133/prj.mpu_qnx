#include "mocks/MockXml2Proxy.hpp"

namespace prd
{

// static
Xml2Proxy* Xml2ProxyFactory::create()
{
    return new testing::MockXml2Proxy();
}

}
