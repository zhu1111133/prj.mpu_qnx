/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
/* PRQA S 1-9999 EOF # test process, do not include any feature */

#ifndef _TESTASW_H_
#define _TESTASW_H_   /*PRQA S 5003 ++*/

/* Include std libraries */
#include <array>
#include <csignal>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "DiagType.h"
#include "rb/com/mwgw/event/eventreport_skeleton.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

class TestAsw : public rb::com::mwgw::event::skeleton::EventReportSkeleton
{
private:

    TestAsw(const ara::com::InstanceIdentifier& f_instance);
    TestAsw(const TestAsw&) = delete;
    TestAsw& operator=(const TestAsw&) = delete;
public:
    ~TestAsw();
    static TestAsw& getInstance();
    void receiveMsg(std::vector<FaultEventListItem>& data);
};

#endif
