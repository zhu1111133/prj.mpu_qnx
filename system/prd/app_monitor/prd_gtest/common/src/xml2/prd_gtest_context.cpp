#include "prd_gtest_context.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "xml_parser/Parser.hpp"
#define private public
#define protected public
#include "prd/xml2_proxy/Xml2ProxyImpl.hpp"
#undef protected
#undef private
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"


namespace prd
{
bool TestHelper::load_configuration_impl(prd::node_parser::PrdCfgUtils &cfg_utils)
{
    xml::Xml2ProxyImpl *proxy = new xml::Xml2ProxyImpl();
    node_parser::XmlParser parser(proxy);
    prd::node_adjuster::NodeDepAdjuster adjuster;
    prd::node_adjuster::NodeChecker checker;    
    std::string config_path(NORMAL_XML_FULL_PATH_NAME);

    return cfg_utils.load_configuration(parser, adjuster, checker, config_path);    
}
}
