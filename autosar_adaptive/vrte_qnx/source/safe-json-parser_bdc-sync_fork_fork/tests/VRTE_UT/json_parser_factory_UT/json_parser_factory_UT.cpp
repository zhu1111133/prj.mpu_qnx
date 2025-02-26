/*=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.

// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
*/

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <tests/mocks/mock_json_parser.h>
#include <tests/mocks/mock_json_parser_base.h>
#include <tests/mocks/mock_json_storer.h>

#include <json/json_parser_array.cpp>
#include <json/json_parser_base.cpp>
#include <json/json_parser_factory.cpp>
#include <json/json_parser_keywords.cpp>
#include <json/json_parser_number.cpp>
#include <json/json_parser_object.cpp>
#include <json/json_parser_string.cpp>
#include <json/json_parser_value.cpp>
#include <json/json_parser_whitespace.cpp>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using namespace bosch::vrte::json;

class UnittestJsonParserFactory : public testing::Test
{
public:
    static void
    SetUpTestCase()
    { }

    static void
    TearDownTestCase()
    { }

    void
    SetUp() override
    { }

    void
    TearDown() override
    { }

    uint64_t m_memory[1024];
};

namespace json_parser_factory_ut
{
/// @page JsonParserFactoryUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: JsonParserFactory
///      :id: TS_UT_JSON_PARSER_FACTORY
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  The JsonParserItemFactory class together with its methods is tested.
///
/// @endverbatim
/// @}

/// @brief Create with success
///
/// **Test Result**: factory created successfully
TEST_F(UnittestJsonParserFactory, CreateWithSuccess)
{
    EXPECT_NO_THROW(JsonParserItemFactory factory(sizeof(m_memory), m_memory));
}

/// @brief Add extra and set old success
///
/// **Test Result**: adding extra char is success
TEST_F(UnittestJsonParserFactory, AddExtraAndSetOldSuccess)
{
    JsonParserItemFactory factory(sizeof(m_memory), m_memory);
    EXPECT_TRUE(factory.add_extra_char());
    EXPECT_TRUE(factory.set_old_memory(m_memory));
}

/// @brief Add extra failure
///
/// **Test Result**: adding extra char is failed
TEST_F(UnittestJsonParserFactory, AddExtraFailure)
{
    JsonParserItemFactory factory(0, m_memory);
    EXPECT_FALSE(factory.add_extra_char());
}

/// @brief Set old failure
///
/// **Test Result**: setting old memory is failed
TEST_F(UnittestJsonParserFactory, SetOldFailure)
{
    JsonParserItemFactory factory(sizeof(m_memory), m_memory);
    EXPECT_FALSE(factory.set_old_memory(m_memory));
}

/// @brief Check correct type
///
/// **Test Result**: Type checked correctly
TEST_F(UnittestJsonParserFactory, CheckCorrectType)
{
    JsonParserItemFactory factory(sizeof(m_memory), m_memory);
    JsonParserItemFactory factory_empty(0, m_memory);
    MockJsonStorer storer;
    MockJsonParser parser;
    for (int i = 0; i < 256; ++i)
    {
        JsonParserBaseItem* item = factory_empty.create(
            static_cast<char>(i), parser);
        EXPECT_EQ(nullptr, item);
        item = factory.create(static_cast<char>(i), parser);
        EXPECT_NE(nullptr, item);
        switch (static_cast<char>(i))
        {
            case ' ':
            case '\r':
            case '\n':
            case '\t':
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_EQ(0, strcmp("WHITE", item->c_str()));
                break;
            case '-':
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                break;
            case '"':
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_TRUE(item->is_string());
                break;
            case 't':
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                EXPECT_EQ(0, strcmp("true", item->c_str()));
                break;
            case 'f':
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                EXPECT_EQ(0, strcmp("false", item->c_str()));
                break;
            case 'n':
                EXPECT_TRUE(item->is_simple_type());
                EXPECT_FALSE(item->is_string());
                EXPECT_EQ(0, strcmp("null", item->c_str()));
                break;
            case '[':
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_TRUE(item->is_array());
                break;
            case '{':
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_TRUE(item->is_object());
                break;
            case JSON_VALUE_CHAR:  // special case : create value item
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_EQ(0, strcmp("VALUE", item->c_str()));
                break;
            default:
                EXPECT_FALSE(item->is_simple_type());
                EXPECT_EQ(0, strcmp("INVALID", item->c_str()));
                break;
        }
        EXPECT_TRUE(factory.set_old_memory(m_memory));
    }
}

}  // namespace json_parser_factory_ut

int
main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
