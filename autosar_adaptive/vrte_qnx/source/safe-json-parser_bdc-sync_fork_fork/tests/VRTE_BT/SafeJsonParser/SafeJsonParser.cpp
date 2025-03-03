#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <istream>
#include <dlfcn.h>

#include <json/json_parser_interface.h>
#include <json/json_input_interface.h>
#include "json_storer_counter_stub.h"
#include "json_test_script.h"

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;

class JsonInputMemory : public bosch::vrte::json::JsonInputInterface
{
public:
    JsonInputMemory() : m_memory(nullptr), m_pos(0U), m_endpos(0) {}
    void set_text(const char* memory)
    {
        m_memory = memory;
        m_pos = 0U;
        m_endpos = strlen(m_memory);
    }
    bool getc_implementation(char& c) noexcept override
    {
        if (m_pos == m_endpos)
        {
            return false;
        }
        else
        {
            c = m_memory[m_pos++];
            return true;
        }
    }

private:
    const char* m_memory;
    size_t m_pos;
    size_t m_endpos;
};

class MallocMock
{
public:
    MOCK_METHOD1(Malloc, void(size_t));
};

static MallocMock _malloc_mock;

class JsonQualificationTest : public testing::Test
{
public:
    static constexpr const size_t MAX_BYTES = 4096;
    static void SetUpTestCase() {}
    static void TearDownTestCase() {}
    void SetUp() override
    {
        m_storer.reset_counters();
        m_json_parser = bosch::vrte::json::JsonParserInterface::create_parser(sizeof(m_memory), m_memory, m_storer);
    }
    void TearDown() override
    {
        Mock::VerifyAndClearExpectations(&_malloc_mock);
        delete m_json_parser;
    }
    JsonInputMemory m_json_input;
    bosch::vrte::json::JsonStorerCounterStub m_storer;
    char m_memory[MAX_BYTES];
    bosch::vrte::json::JsonParserInterface* m_json_parser;
};

static void* (*original_malloc_function)(size_t) = nullptr;
static bool enable_malloc_mock = false;

static void connect_to_clib()
{
    if (nullptr == original_malloc_function)
    {
        *((void**)&original_malloc_function) = dlsym(RTLD_NEXT, "malloc");
        if (nullptr == original_malloc_function)
        {
            _exit(-1); // sorry, clib has a bug !
        }
    }
}

void* malloc(size_t size)
{
    connect_to_clib();
    if (enable_malloc_mock)
    {
        // avoid recursive calls
        enable_malloc_mock = false;
        _malloc_mock.Malloc(size);
        enable_malloc_mock = true;
    }
    return original_malloc_function(size);
}

TEST_F(JsonQualificationTest, requirement_211675)
{
    m_json_input.set_text("{}");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"value\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : true , \"string\" : \"value\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));

    EXPECT_EQ(2U, m_storer.AddStringToObjectCallerCounter);
    EXPECT_EQ(1U, m_storer.AddBoolToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211687)
{
    m_json_input.set_text("");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("\"value\" : true");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));
}

TEST_F(JsonQualificationTest, requirement_211677)
{
    m_json_input.set_text("{ \"value\" : \"\\\"\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\\\\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\/\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\b\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\f\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\n\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\r\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\t\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\u20ac\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \"\\y\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));
    EXPECT_EQ(9U, m_storer.AddStringToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211688)
{
    m_json_input.set_text("{ \"string\" : \"\\u20ac\\u20AC\\u20aC\\u20Ac\\u0054\\u0045\\u0053\\u0054\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"string\" : \"\\u0123\\u4567\\u89aA\\ubBcC\\udDeE\\u00fF\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"string\" : \"\\u012g\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));
    EXPECT_EQ(2U, m_storer.AddStringToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211679)
{
    m_json_input.set_text("{ \"value\" : \"string\" }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 1234 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : {} }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : [] }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : true}");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : false}");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : null}");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));

    EXPECT_EQ(1U, m_storer.AddStringToObjectCallerCounter);
    EXPECT_EQ(1U, m_storer.AddInt32ToObjectCallerCounter);
    EXPECT_EQ(1U, m_storer.CreateAndEnterSubnodeObjectToObjectCallerCounter);
    EXPECT_EQ(1U, m_storer.CreateAndEnterSubnodeArrayToObjectCallerCounter);
    EXPECT_EQ(2U, m_storer.AddBoolToObjectCallerCounter);
    EXPECT_EQ(1U, m_storer.AddNullToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211681)
{
    m_json_input.set_text("{ \"value\" : 0 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : -0 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 1 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : -1 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345. }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345.012 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345.345 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345.678e12 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345.910E12 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345e+12 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 12345e-12 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 0.0E-5 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));

    m_json_input.set_text("{ \"value\" : 0. }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 01000 }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : 1E- }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));

    EXPECT_EQ(6U, m_storer.AddInt32ToObjectCallerCounter);
    EXPECT_EQ(8U, m_storer.AddDoubleToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211683)
{
    m_json_input.set_text("{ \"value\" : [] }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : [ 1 ] }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : [ 1 , \"test\" ] }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : [ 1 , \"test\", true ] }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));

    m_json_input.set_text("{ \"value\" : [ 1  \"test\" ] }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_PARSE_ERROR, m_json_parser->parse(m_json_input, 16));

    EXPECT_EQ(5U, m_storer.CreateAndEnterSubnodeArrayToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211685)
{
    m_json_input.set_text("{ \"value\" :         true }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \r true }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \n true }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \t true }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    m_json_input.set_text("{ \"value\" : \t\t\n\n\r\r   true }");
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));

    EXPECT_EQ(5U, m_storer.AddBoolToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_217653)
{
    // check for too deep calls
    m_json_input.set_text("{ \"value\" :  [ true ] }");
    // only call hierarchy of one allowed, two needed
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_CALL_ERROR, m_json_parser->parse(m_json_input, 1));
}

TEST_F(JsonQualificationTest, requirement_211649)
{
    // check for not using malloc in json library
    EXPECT_CALL(_malloc_mock, Malloc(_)).Times(1);
    enable_malloc_mock = true;
    // for testing working malloc mock , try to create some data
    char* x = (char*)malloc(1000*sizeof(char));
    delete[] x;
    // parse complex script
    m_json_input.set_text(Ascii_example_6);
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_NO_ERROR, m_json_parser->parse(m_json_input, 16));
    enable_malloc_mock = false;
    EXPECT_EQ(8423U, m_storer.AddStringToObjectCallerCounter);
}

TEST_F(JsonQualificationTest, requirement_211692)
{
    // check for out of used memory

    delete m_json_parser;
    // create parser with too small memory
    m_json_parser = bosch::vrte::json::JsonParserInterface::create_parser(128, m_memory, m_storer);
    // big string
    m_json_input.set_text("{ \"value\" : "
                          "\"value0123234324324343243232432432432432432432012323432432434324323243243243243243243201232"
                          "343243243432432324324324324324324320123234324324343243232432432432432432432\" }");
    m_json_parser->parse(m_json_input, 16);
    EXPECT_EQ(bosch::vrte::json::JsonError::JSON_OUT_OF_MEMORY, m_json_parser->parse(m_json_input, 16));
}

#ifndef __THROW
#define __THROW
#endif

extern "C"
{
    void exit(int) __THROW __attribute__((__noreturn__));
}

void exit(int) __THROW { _exit(0); }
