/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2024 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

#ifndef EINC_DATA_HANDLER_H
#define EINC_DATA_HANDLER_H

#include "einc_log.h"
#include "einc_config.h"
#include "einc_task.h"

#include "einc_safety_handler.h"
#include "inc_protocol/inc_receiver.h"
#include "error/error_code.h"


namespace wave3 {
namespace einc {

class EincDataHandler : public platform::inc::inc_receiver
{
public:
    EincDataHandler() = default;
    ~EincDataHandler() = default;

    void onReceive(uint8_t node_id, uint8_t ch_id, int32_t data_status, const void* data_buffer, uint32_t data_size) override
    {
        std::string channel_name;
        EincConfig::getInstance()->getChannelName(ch_id, channel_name);

        if (channel_name.empty())
        {
            LOGE << "Recv EINC frame from invalid channel wit id = " << ara::log::HexFormat(ch_id);
        }
        else
        {   if (data_status != 0)
            {
                EincSafetyHandler::getInstance()->raiseSafetyError(data_status, node_id, ch_id);
            }
            EincConfig::getInstance()->setChannelStatus(ch_id, data_status);
            if (data_buffer != nullptr)
            {
                /*PRQA S 4117 EOF #The is false positive.*/
                const uint8_t* data = static_cast<const uint8_t*>(data_buffer);
                EincTask::getInstance()->sendEventIncData(ch_id,
                                                        node_id,
                                                        channel_name,
                                                        data[0], // note, use received frame as payload
                                                        &data[1],
                                                        data_size - 1,
                                                        data_status);
            }
            else
            {
                LOGE << "Recv Exception EINC frame from Node [" << ara::log::HexFormat(node_id)
                    << "] Channel : [" << ara::log::HexFormat(ch_id)
                    << "] data_status : " << ara::log::HexFormat(data_status);
            }
        }
    }
};

}
}

#endif // EINC_DATA_HANDLER_H
