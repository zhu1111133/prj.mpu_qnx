/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/transport/Port.hpp"
#include "pipc/transport/PtmpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"
#undef private

#include <functional>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace transport;
using namespace ::testing;

namespace test
{
namespace transport_ut
{
/**
 * @brief Basic function test.
 */
class T_Port_UT : public ::testing::Test
{
public:
    T_Port_UT()
    {
        port1 = 1U;
        port2 = 2U;
        port3 = 3U;
    }

    Port port1, port2, port3;
};

TEST_F(T_Port_UT, PortPair_equalOperator)
{
    // compare 2 PortPair instances with the same ports
    PortPair pair1{port1, port2};
    PortPair pair2{port1, port2};
    EXPECT_EQ((pair1 == pair2), true);

    // compare 2 PortPair instances with different ports
    PortPair pair3{port1, port3};
    EXPECT_EQ((pair1 == pair3), false);
}

TEST_F(T_Port_UT, PtmpLayer_Header_equalOperator)
{
    // compare 2 PtmpLayer::Header instances with the same ports
    PtmpLayer::Header header1{port1, port2};
    PtmpLayer::Header header2{port1, port2};
    EXPECT_EQ((header1 == header2), true);

    // compare 2 PtmpLayer::Header instances with different ports
    PtmpLayer::Header header3{port1, port3};
    EXPECT_EQ((header1 == header3), false);
}

TEST_F(T_Port_UT, PtmpLayer_init)
{
    PtmpLayer ptmpLayer;
    ptmpLayer.init(port1);
    EXPECT_EQ(ptmpLayer.getSrcPort(), port1);
}

TEST_F(T_Port_UT, PtpLayer_Header_equalOperator)
{
    // compare 2 PtpLayer::Header instances with the same ports
    PtpLayer::Header header1{port1, port2};
    PtpLayer::Header header2{port1, port2};
    EXPECT_EQ((header1 == header2), true);

    // compare 2 PtpLayer::Header instances with different ports
    PtpLayer::Header header3{port1, port3};
    EXPECT_EQ((header1 == header3), false);
}

TEST_F(T_Port_UT, PtpLayer_DataHeader_equalOperator)
{
    // compare 2 PtpLayer::DataHeader instances with the same port
    PtpLayer::DataHeader dataHeader1{port1};
    PtpLayer::DataHeader dataHeader2{port1};
    EXPECT_EQ((dataHeader1 == dataHeader2), true);

    // compare 2 PtpLayer::DataHeader instances with different port
    PtpLayer::DataHeader dataHeader3{port3};
    EXPECT_EQ((dataHeader1 == dataHeader3), false);
}

TEST_F(T_Port_UT, PtpLayer_equalOperator)
{
    // compare 2 PtpLayer instances with the same ports
    PtpLayer ptpLayer1, ptpLayer2;
    ptpLayer1.init(port1, port2);
    ptpLayer2.init(port1, port2);
    EXPECT_EQ((ptpLayer1 == ptpLayer2), true);

    // compare 2 PtpLayer instances with different ports
    PtpLayer ptpLayer3;
    ptpLayer3.init(port1, port3);
    EXPECT_EQ((ptpLayer1 == ptpLayer3), false);
}

TEST_F(T_Port_UT, PtpLayer_prepare_DataHeader)
{
    PtpLayer ptpLayer;
    ptpLayer.init(port1, port2);

    PtpLayer::DataHeader dataHeader;
    ptpLayer.prepare(dataHeader);

    // check if dstPort was inserted ok in the DataHeader
    EXPECT_EQ(GetPort(dataHeader.dstPort), ptpLayer.getDstPort());
}

} // namespace transport_ut
} // namespace test
