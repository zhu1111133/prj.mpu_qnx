#include <iostream>
#include <gtest/gtest.h>

#include "prd_gtest_context.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "utils/PrdFdbus.h"

prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

int main(int argc, char **argv)
{
    {
        prd::TestHelper helper;
        helper.load_configuration(g_prd_cfg_utils);
    }

    g_prd_cfg_utils.size();
    g_prd_cfg_utils.config_file();

    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
















