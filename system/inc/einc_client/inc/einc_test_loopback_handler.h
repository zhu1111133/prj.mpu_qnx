/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#ifndef _EINC_TEST_LOOPBACK_HANDLER_H_
#define _EINC_TEST_LOOPBACK_HANDLER_H_ /*PRQA S 5003 ++*/

#include <string>
#include <memory>
#include <sys/mman.h>
#include <fcntl.h>
#include <semaphore.h>
#include <vector>

#include "ara/com/types.h"

#include "com/bosch/wave3/einc/eincinterface_proxy.h"
#include "com/bosch/wave3/einc/eincinterface_common.h"

#include "einc_monitor_shared.h"
#include "einc_err_inject_shared.h"

namespace wave3 {
namespace einc {

class EincTestLoopbackHandler
{
public:
    explicit EincTestLoopbackHandler(const ara::com::InstanceIdentifier& inst_identifier);
    ~EincTestLoopbackHandler();

    bool findAndSubscribeEinc(int32_t test_num);
    void setCompareParam(int32_t payload_len);
    int32_t sendEincData(uint8_t dest, uint8_t msg_id, std::vector<uint8_t>& msg_data);
    void eventIncDataHandler();

    bool sendRecvEqual() const;

private:
    EincTestLoopbackHandler(const EincTestLoopbackHandler&);
    EincTestLoopbackHandler& operator=(const EincTestLoopbackHandler&);

    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> _einc_proxy;
    ara::com::InstanceIdentifier _inst_identifier;

    int32_t _test_num;
    int32_t _send_count;
    int32_t _send_payload_counter;
    int32_t _recv_count;
    int32_t _recv_payload_counter;
    int32_t _payload_len;
    int64_t _time_stamp_t1;
    int64_t _time_stamp_t2;
    std::vector<int64_t> delay_list;
};

}
}

#endif
