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
#include "TestAsw.h"
#include "DiagLog.h"


TestAsw::TestAsw(const ara::com::InstanceIdentifier &f_instance)
    : rb::com::mwgw::event::skeleton::EventReportSkeleton::EventReportSkeleton(f_instance)
{
    DIAG_LOG_I << "TestAsw Construct called.";
    try
    {
        this->OfferService();
    }
    catch(...)
    {
        DIAG_LOG_E << "TestAsw: offerService got an excepetion";
    }
}

TestAsw::~TestAsw()
{
    DIAG_LOG_I << "TestAsw Desconstruct called.";
    this->StopOfferService();
}

TestAsw& TestAsw::getInstance()
{
    #ifdef VRTE_R2408
    ara::com::InstanceIdentifier fid("1");
    #else
    ara::com::InstanceIdentifier fid("event");
    #endif

    static TestAsw s_Instance(fid);
    return s_Instance;
}

void TestAsw::receiveMsg(std::vector<FaultEventListItem>& data)
{
    FaultEventListItem l_event_data;
    auto allocate_result = this->eventdata.Allocate();
    auto event_dt = std::move(allocate_result).Value();

    for(auto iter = data.begin();iter != data.end();iter++)
    {
        l_event_data.FAULTEVENT_ID = (*iter).FAULTEVENT_ID;
        l_event_data.FAULTEVENT_STATUS = (*iter).FAULTEVENT_STATUS;
        (*event_dt).push_back(l_event_data);
    }
    DIAG_LOG_I << "TestAsw send evevt list.";
    this->eventdata.Send(std::move(event_dt));
}
