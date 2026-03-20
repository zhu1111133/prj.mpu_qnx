#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "serialzers.hpp"
#include <vector>

namespace {

using bosch::bsw::swupdate::utl::Serialzers;
using bosch::bsw::swupdate::utl::Deserialzers;

TEST(SerialzersTest, DefaultConstructorCreatesValidSerializer)
{
    Serialzers serializer;
    
    // Should be able to serialize without crashing
    auto data = serializer.serialzeMsg();
    
    SUCCEED();
}

TEST(DeserialzersTest, ConstructorAndParseMsg)
{
    Deserialzers deserializer;
    const std::vector<unsigned char> testData = {0x01, 0x02, 0x03};
    
    // Should be able to parse without crashing
    bool result = deserializer.deserialzeMsg(testData);
    
    EXPECT_TRUE(result);
}

}  // namespace
