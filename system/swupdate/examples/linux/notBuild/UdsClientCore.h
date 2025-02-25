#ifndef _UDS_CLIENT_CORE_
#define _UDS_CLIENT_CORE_

#include "UdsServiceFrame.h"
#include "UdsServiceManage.h"
#include <map>

#include "doipmessagerequest.hpp"
// #include "tcprequest.hpp"
using bosch::bsw::swupdate::doip::MasterMcuDoipMessageRequest;
using bosch::bsw::swupdate::doip::DoipDestMcuType::DOIP_MASTER_MCU;
using bosch::bsw::swupdate::doip::TcpRequest;


class Uds_DiagClientCore
{
    public:
        Uds_DiagClientCore(MasterMcuDoipMessageRequest* doip_node) {dcc_doip_node = doip_node;}
        ~Uds_DiagClientCore() {}
        void RegisterService(uint8_t sid, Uds_ServiceManage* manage, Uds_ServiceFrame* frame) {dcc_manage_table[sid] = manage; dcc_frame_table[sid] = frame;}

        Uds_ServiceManage*& GetManage(uint8_t sid) {return dcc_manage_table.at(sid);}
        Uds_ServiceFrame*& GetFrame(uint8_t sid) {return dcc_frame_table.at(sid);}

        void Receiver(const uint8_t* data, size_t size);
        void Receiver()
        {
            uint8_t resp_data[32];
            dcc_doip_node->recvUds(resp_data, 32);
            Receiver(resp_data, 32);
        }

        void Sender(uint8_t sid)
        {
            uint8_t* tx_msg = (dcc_frame_table.at(sid))->GetFrame();
            size_t tx_msg_size = (dcc_frame_table.at(sid))->GetFrameSize();

            dcc_doip_node->sendUds(tx_msg, tx_msg_size);

            printf("Tx: ");
            for(int i = 0; i < 5; i++)
            {
                printf("%02X ", tx_msg[i]);
            }
            printf("... ");
            for(int i = tx_msg_size - 5; i < tx_msg_size; i++)
            {
                printf("%02X ", tx_msg[i]);
            }
            printf("\n");
        }
    private:
        std::map<uint8_t, Uds_ServiceManage*> dcc_manage_table;
        std::map<uint8_t, Uds_ServiceFrame*> dcc_frame_table;

        MasterMcuDoipMessageRequest* dcc_doip_node;
};


void Uds_DiagClientCore::Receiver(const uint8_t* data, size_t size)
{
    if(size < 1) {return;}
    if(data[0] ==  0x7Fu)
    {
        if(size < 3) {return;}
        uint8_t sid = data[1];
        uint8_t nrc = data[2];
        if(nrc == 0x78u) {(dcc_frame_table.at(sid))->sf_frame_state = FRAME_STATE_PENDING; return;}
        else
        {
            (dcc_frame_table.at(sid))->sf_frame_state = FRAME_STATE_UNINIT;
            return;
        }
    }
    else
    {
        uint8_t sid = data[0] - 0x40u;
        //printf("sid = (%02x).\n", sid);
        (dcc_frame_table.at(sid))->ProcessPositiveResponse(data, size);
        (dcc_frame_table.at(sid))->sf_frame_state = FRAME_STATE_UNINIT;
    }
}

#endif