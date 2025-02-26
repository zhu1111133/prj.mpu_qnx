//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2042 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
/// @defgroup Port_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Port_UT
///     :id: TS_UT_Port
///     :status: accepted
///     :tests: SC_PIPC_TRANSPORT
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         Basic function test.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods
///         of the class (e.g. test case PortPair_equalOperator).
///         - **boundary testing**: not applicable. No superior nor inferior limits are involved.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///
///     .. doxygengroup:: Port_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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
