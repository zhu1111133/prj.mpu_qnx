#include "gtest/gtest.h"
#include <fstream>
#define private public
#include "config_reader.h"

#include "json/json_input_interface.h"
#include "json/json_input_istream.h"
#include "json/json_parser_interface.h"
#include <cstdlib>
namespace bosch
{
namespace vrte
{
namespace json
{
JsonParserImp s_jsonparserImp;
}
} // namespace vrte
} // namespace bosch

namespace ara
{
namespace com
{
namespace someip
{
namespace testing
{
class ConfigReaderTest : public ::testing::Test
{
public:
    ConfigReaderTest()
        : aa_config_local(std::make_shared<someip_config_s>()),
          sd_config_local(std::make_shared<someip_config_s>()),
          config_reader(aa_config_local, sd_config_local)
    {
    }

protected:
    std::shared_ptr<ara::com::someip::someip_config_s> aa_config_local;
    std::shared_ptr<ara::com::someip::someip_config_s> sd_config_local;
    ara::com::someip::config_reader config_reader{aa_config_local, sd_config_local};

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {
    }
};

///
/// @brief Tests that the return code on exit is correct when given config
/// file cannot be opened
///
/// Expected:
/// - int32_t return code on exit is equal to EXIT_FAILURE
///
TEST_F(ConfigReaderTest, LoadConfigFileCannotOpenFile)
{
    // Test Parameters
    ara::com::someip::e_config_app p_config_type = ara::com::someip::e_config_app::AA;
    ara::core::String p_file_path                = "no file";

    EXPECT_EXIT(config_reader.load_config_file(p_config_type, p_file_path),
                ::testing::ExitedWithCode(EXIT_FAILURE),
                "ConfigLoader::Open - Configuration file no file could not be opened.");
}

///
/// @brief Tests that the return code on exit is correct when given config
/// file is in an invalid format/file type
///
/// Expected:
/// - int32_t return code on exit is equal to EXIT_FAILURE
///
TEST_F(ConfigReaderTest, LoadConfigFileInvalidFormatFile)
{
    // Test Parameters
    ara::com::someip::e_config_app p_config_type = ara::com::someip::e_config_app::AA;
    ara::core::String p_file_path                = "invalid format";
    EXPECT_EXIT(config_reader.load_config_file(p_config_type, p_file_path),
                ::testing::ExitedWithCode(EXIT_FAILURE),
                "ConfigLoader::Open - Parser error 3 encountered");
}

///
/// @brief Tests that the return value provided is correct when given config
/// file is a valid config file
///
/// Expected:
/// - bool return_value is equal to true
///
TEST_F(ConfigReaderTest, LoadConfigFileValidConfigFile)
{
    // Test Parameters
    ara::com::someip::e_config_app p_config_type = ara::com::someip::e_config_app::AA;
    ara::core::String p_file_path                = "success";

    bool return_value = config_reader.load_config_file(p_config_type, p_file_path);
    EXPECT_EQ(true, return_value);
}

///
/// @brief Tests that the private member value _parsed is correct when calling
/// Parse() twice.
///
/// Expected:
/// - bool _parsed is equal to true twice
///
TEST_F(ConfigReaderTest, ParseTwice)
{
    // Test Parameters
    ara::com::someip::e_config_app p_config_type = ara::com::someip::e_config_app::AA;
    ara::core::String p_file_path                = "success";

    config_reader.Open(p_file_path);
    config_reader.Parse(p_config_type);
    EXPECT_EQ(true, config_reader._parsed);
    config_reader.Parse(p_config_type);
    EXPECT_EQ(true, config_reader._parsed);
}

///
/// @brief Tests that the return code on exit is correct when calling
/// Parse() without Open().
///
/// Expected:
/// - int32_t return code on exit is equal to EXIT_FAILURE
///
TEST_F(ConfigReaderTest, ParseWithNoFileOpen)
{
    // Test Parameters
    ara::com::someip::e_config_app p_config_type = ara::com::someip::e_config_app::AA;

    config_reader._strm.setTestType(2);
    EXPECT_EXIT(config_reader.Parse(p_config_type),
                ::testing::ExitedWithCode(EXIT_FAILURE),
                "ConfigLoader::Parse - stream is not open, call Open first.");
}

} // namespace testing
} // namespace someip
} // namespace com
} // namespace ara
