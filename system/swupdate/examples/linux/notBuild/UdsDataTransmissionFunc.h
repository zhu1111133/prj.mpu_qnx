#ifndef UDS_DATA_TRANSMISSION_H_
#define UDS_DATA_TRANSMISSION_H_

#define DATA_TRANSMISSION_MAX_DATA_SIZE 64
#define DATA_TRANSMISSION_HEADER_SIZE 3

#include "UdsServiceFrame.h"
#include "UdsServiceManage.h"

enum DataTransmissionState
{
    DTS_IDLE,
    DTS_WAIT_RESPONSE,
    DTS_SUCCESS,
    DTS_FAILED
};

class Uds_SM_DataTransmission : public Uds_ServiceManage
{
    public:
        uint16_t dtm_did;
        DataTransmissionState dtm_state = DTS_IDLE;
        Uds_SM_DataTransmission();
        ~Uds_SM_DataTransmission() {}
};

Uds_SM_DataTransmission::Uds_SM_DataTransmission()
    : Uds_ServiceManage()
{

}


class Uds_SF_DataTransmission : public Uds_ServiceFrame
{
    public:
        Uds_SM_DataTransmission* dtf_manager;
        Uds_SF_DataTransmission(Uds_SM_DataTransmission* manage);
        ~Uds_SF_DataTransmission() {}

        virtual void BuildServiceFrame() {};
        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size);

        void WriteDataByIdentifier(uint16_t did, const uint8_t* data, size_t size);
        void ReadDataByIdentifier(uint8_t did) {}


};


Uds_SF_DataTransmission::Uds_SF_DataTransmission(Uds_SM_DataTransmission* manage)
    : Uds_ServiceFrame(0x22u, FT_REQ_FRAME, DATA_TRANSMISSION_HEADER_SIZE, DATA_TRANSMISSION_MAX_DATA_SIZE), dtf_manager(manage)
{

}

void Uds_SF_DataTransmission::WriteDataByIdentifier(uint16_t did, const uint8_t* data, size_t size)
{
    dtf_manager->dtm_did = did;
    sf_frame[0] = 0x2Eu;
    sf_frame[1] = ((did & 0xFF00) >> 8);
    sf_frame[2] = (did & 0xFF);
    sf_frame_size = sf_header_size;

    memcpy(sf_frame + sf_frame_size, data, size);
    sf_frame_size += size;

    dtf_manager->dtm_state = DTS_WAIT_RESPONSE;

}

void Uds_SF_DataTransmission::ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size)
{
    if(frame_size < 3) {return;}

    switch((resp_frame[0] - 0x40))
    {
        case 0x2E:
        {
            uint16_t did = (resp_frame[1] << 8) + resp_frame[2];
            printf("Rcv response: %#04x.\n", did);

            break;
        }
        case 0x22:
        {
            break;
        }
        default:
        {
            break;
        }
    }
}

#endif