#include "prd_gtest_context.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "flatbuffers_parser/Parser.hpp"

#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"


namespace prd
{
bool TestHelper::load_configuration_impl(prd::node_parser::PrdCfgUtils &cfg_utils)
{
    node_parser::FlatBuffersParser parser;
    prd::node_adjuster::NodeDepAdjuster adjuster;
    prd::node_adjuster::NodeChecker checker;    
    std::string config_path(NORMAL_XML_DIR);

    return cfg_utils.load_configuration(parser, adjuster, checker, config_path);    
}
}
