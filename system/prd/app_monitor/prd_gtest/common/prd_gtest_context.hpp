#ifndef _COMMON_PRD_GTEST_CONTEXT_HPP
#define _COMMON_PRD_GTEST_CONTEXT_HPP
#include "gmock/gmock.h"
#include "node_parser/PrdCfgUtils.hpp"

#include <type_traits>

namespace prd
{
constexpr const char PROCESS_NAME[]{"prd_gtest"};

constexpr const char NORMAL_XML_DIR[]{TEST_CONFIGURATION_FILES_DIR};
constexpr const char NORMAL_XML_FILENAME[]{"prd.xml"};
constexpr const char NORMAL_XML_FULL_PATH_NAME[]{TEST_CONFIGURATION_FILES_DIR "/prd.xml"};
constexpr const char NORMAL_EMPTY_FILE_FULL_PATH_NAME[]{TEST_CONFIGURATION_FILES_DIR "/empty_file.bin"};

namespace node_parser
{
class PrdCfgUtils;
}

class TestHelper
{
public:
    /// @brief used to load real data from TARGET_PRD_CONFIG_FILES/prd.xml
    /// @param cfg_utils 
    /// @return 
    bool load_configuration(prd::node_parser::PrdCfgUtils &cfg_utils)
    {
        load_configuration_impl(cfg_utils);

        auto& rw_nodes = const_cast<prd::node_parser::Nodes&>(cfg_utils.get_nodes());
        for (auto& node : rw_nodes) {
            if (node.arguments.size() > prd::MAX_ARGUMENTS) {
                node.arguments.resize(prd::MAX_ARGUMENTS);
            }
            if (node.env_vars.size() > prd::MAX_ENV_VARIABLES) {
                node.env_vars.resize(prd::MAX_ENV_VARIABLES);
            }
        }
        return true;
    }

private:
    bool load_configuration_impl(prd::node_parser::PrdCfgUtils &cfg_utils);
};
}

using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;
using ::testing::Not;
using ::testing::IsEmpty;
using ::testing::Invoke;
using ::testing::_;
using ::testing::Unused;
using ::testing::NiceMock;

#endif // _COMMON_PRD_GTEST_CONTEXT_HPP
