/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#ifndef _EVM_DISPACTHER_H_
#define _EVM_DISPACTHER_H_

#include "gmock/gmock.h"

namespace Diag
{
namespace EvM
{

class evmDispacther
{
    using Cbk = std::function<void(const std::vector<uint8_t>&,int32_t)>;
    using MapCbk = std::map<std::tuple<uint8_t, uint8_t>, Cbk>;
public:
    static evmDispacther& getInstance();

    MOCK_METHOD(bool, dispatchMsg, (uint8_t src, uint8_t msg_id, std::vector<uint8_t> data, uint8_t msg_status));
    MOCK_METHOD(bool, sendIncMsg, (bool async, uint8_t dest, uint8_t msg_id, std::vector<uint8_t> msg_data));
    uint8_t registCallback(uint8_t src, uint8_t msg_type, Cbk cbk)
    {
        if(cbk)
        {
            std::vector<uint8_t> data = {1,2,3};
            int32_t msg_status = 0;
            cbk(data,msg_status);
        }
        return 0;
    }
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif  // _EVM_DISPACTHER_H_
