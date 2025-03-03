
#ifndef UDS_SERVICE_FRAME_H_
#define UDS_SERVICE_FRAME_H_

#define MAX_UDS_DATA_SIZE 4 * 1024
#define MAX_UDS_TRANSMIT_MSG_SIZE 4 * 1024 + 4
#define MAX_UDS_RECEIVE_MSG_SIZE 4 * 1024 + 4

enum Uds_FrameType
{
    FT_REQ_FRAME = 1,
    FT_RES_FRAME
};

#include <string.h>
#include <stdint.h>
#include <stdlib.h>

#include <stdio.h>

enum Uds_FrameState
{
    FRAME_STATE_UNINIT = 0,
    FRAME_STATE_REQUESTED,
    FRAME_STATE_PENDING
};

class Uds_ServiceFrame
{
    public:
        uint8_t sf_sid;
        uint8_t sf_frame_type;
        Uds_FrameState sf_frame_state;

        uint8_t* sf_frame;

        size_t sf_frame_size;
        size_t sf_header_size;

        Uds_ServiceFrame(uint8_t sid, uint8_t frame_type, size_t header_size, size_t max_frame_size);
        ~Uds_ServiceFrame();

        virtual void BuildServiceFrame() = 0; //unused
        virtual void ResetFrame() {};         //unused

        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size) {};

        uint8_t* GetFrame() {return sf_frame;}
        size_t GetFrameSize() {return sf_frame_size;}
        void SilentRequest() {sf_frame_state = FRAME_STATE_UNINIT;}

};


Uds_ServiceFrame::Uds_ServiceFrame(uint8_t sid, uint8_t frame_type, size_t header_size, size_t max_frame_size)
    : sf_sid(sid), sf_frame_type(frame_type), sf_header_size(header_size), sf_frame_state(FRAME_STATE_UNINIT)
{
    sf_frame = (uint8_t*)calloc(max_frame_size, sizeof(uint8_t));

    sf_frame[0] = (sf_frame_type == FT_REQ_FRAME) ? sid : sid + 0x40u;
    sf_frame_size = 1;
}

Uds_ServiceFrame::~Uds_ServiceFrame()
{
    if(sf_frame)
    {
        free(sf_frame);
        sf_frame = NULL;
    }
}






#endif