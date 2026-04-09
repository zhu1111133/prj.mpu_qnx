#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "serialzers.hpp"
#include <vector>

namespace {

using bosch::bsw::UInt8;
using bosch::bsw::UInt16;
using bosch::bsw::swupdate::utl::Deserialzers;
using bosch::bsw::swupdate::utl::Serialzers;

class TestDeserialzers : public Deserialzers {
public:
    using Deserialzers::getValue;
};

TEST(SerialzersTest, SetValueSerializesInBigEndianOrder)
{
    Serialzers s;
    const UInt16 value = 0x0102U;
    s.setValue(value);

    const auto data = s.serialzeMsg();

    ASSERT_EQ(data.size(), sizeof(UInt16));
    EXPECT_EQ(data[0], 0x01U);
    EXPECT_EQ(data[1], 0x02U);
}

TEST(DeserialzersTest, GetValueDeserializesFromBigEndianBuffer)
{
    TestDeserialzers d;
    const std::vector<UInt8> buf = {0x01U, 0x02U};
    d.deserialzeMsg(buf);

    UInt16 value = 0;
    ASSERT_TRUE(d.getValue(value));
    EXPECT_EQ(value, 0x0102U);
}

}  // namespace
