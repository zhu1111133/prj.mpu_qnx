//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      hwmonitor_diag_proxy.hpp
/// @brief     Operational State Manager Project functions implementation
/// @copyright Robert Bosch GmbH 2018-2022
//
//=============================================================================

#ifndef HWMONITOR_DIAG_PROXY_H
#define HWMONITOR_DIAG_PROXY_H

#include "rb/diag/svi_soceventdata_proxy.h"
#include "Object.h"
/* ara-libs */
//#include "ara/core/future.h"
//#include "ara/core/string_view.h"
//#include "ara/core/string.h"
#include <vector>

namespace bosch{
namespace hwmonitor{
//namespace communication{

class CommuClient : public common::HWMObject // PRQA S 2118, 2614, 2616, 2617, 1800
{
public:
    CommuClient();
    ~CommuClient() override = default; /*PRQA S 0204 ++*/
    void setEventStatus(EventID_type eventId, EventStatus_type eventStatus);
private:
    //EventStatus_type m_last_eventStatus{EventStatus_type::FAULT_STATUS_MAXVALUE};
    std::shared_ptr<rb::diag::proxy::Svi_SocEventDataProxy> m_SocEventData_Proxy;
	DISABLE_COPY(CommuClient)
};



//}  // namespace communication
}  // namespace hwmonitor
}  // namespace bosch

#endif //HWMONITOR_DIAG_PROXY_H

