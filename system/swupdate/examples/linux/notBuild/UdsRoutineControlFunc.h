#ifndef UDS_ROUTINE_CONTROL_FUNC_H_
#define UDS_ROUTINE_CONTROL_FUNC_H_

#include "UdsServiceFrame.h"
#include "UdsServiceManage.h"


class Uds_SM_RoutineControl : public Uds_ServiceManage
{
    public:
        Uds_SM_RoutineControl();
        ~Uds_SM_RoutineControl() {}

        uint8_t rcm_curr_resp_data[64];
        size_t rcm_curr_resp_size;
};

Uds_SM_RoutineControl::Uds_SM_RoutineControl() : Uds_ServiceManage()
{

}

class Uds_SF_RoutineControl : public Uds_ServiceFrame
{
    public:
        uint8_t rcf_ssid;
        uint16_t rcf_rid;
        Uds_SM_RoutineControl* rcf_manager;

        Uds_SF_RoutineControl(Uds_SM_RoutineControl* manage);
        ~Uds_SF_RoutineControl() {}

        virtual void BuildServiceFrame() {}
        virtual void ResetFrame() {}

        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size);

        void RoutineControl(uint8_t ssid, uint16_t rid, const uint8_t* data, uint8_t size);
};

Uds_SF_RoutineControl::Uds_SF_RoutineControl(Uds_SM_RoutineControl* manage)
    : Uds_ServiceFrame(0x31u, FT_REQ_FRAME, 4, 64), rcf_manager(manage)
{

}


void Uds_SF_RoutineControl::ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size)
{

    if(frame_size < 4) {return;}

    uint8_t ssid = resp_frame[1];
    uint16_t rid = ((uint16_t)resp_frame[2] << 8) + resp_frame[3];

    if(ssid != rcf_ssid || rid != rcf_rid) {return;}

    memcpy(rcf_manager->rcm_curr_resp_data, resp_frame + 4, frame_size - 4);
    rcf_manager->rcm_curr_resp_size = frame_size - 4;
    printf("Srv $31 return: ");
    for(int i = 0; i < rcf_manager->rcm_curr_resp_size; i++)
    {
        printf("%02X ", rcf_manager->rcm_curr_resp_data[i]);
    }
    printf("\n");
    //furture process
}

void Uds_SF_RoutineControl::RoutineControl(uint8_t ssid, uint16_t rid, const uint8_t* data, uint8_t size)
{
    rcf_rid = rid;
    rcf_ssid = ssid;
    sf_frame_state = FRAME_STATE_REQUESTED;

    sf_frame[1] = ssid;
    sf_frame[2] = (rid & 0xFF00u) >> 8;
    sf_frame[3] = rid & 0xFFu;
    sf_frame_size = sf_header_size;

    for(int idx = 0; idx < size; idx++)
    {
        sf_frame[sf_frame_size++] = data[idx];
    }
}

#endif
