#ifndef UDS_DIAG_AND_COM_MANAGE_FUNC_H_
#define UDS_DIAG_AND_COM_MANAGE_FUNC_H_

#include "UdsServiceFrame.h"
#include "UdsServiceManage.h"


#define SA_SEED_SIZE 10
#define SA_KEY_SIZE  10


enum Uds_SecurityAccessState
{
    SA_UNINIT = 0,
    SA_INIT,
    SA_UNLOCKED
};

enum Uds_DiagSession
{
    DIAG_SESSION_DEFAULT = 1,
    DIAG_SESSION_PROGRAM = 2,
    DIAG_SESSION_EXTEND = 3,
};

class Uds_SM_DiagComManage : public Uds_ServiceManage
{
    public:
        uint8_t dcmm_sa_type;
        uint8_t dcmm_sa_curr_seed[SA_SEED_SIZE];
        uint8_t dcmm_sa_curr_key[SA_KEY_SIZE];
        uint8_t dcmm_sa_default_seed[SA_SEED_SIZE] = {0};

        Uds_SecurityAccessState dcmm_sa_state;

        void SetSAType(uint8_t sa_type) {dcmm_sa_type = sa_type;}
        void Decryption();

        Uds_SM_DiagComManage();
        ~Uds_SM_DiagComManage() {}
};

Uds_SM_DiagComManage::Uds_SM_DiagComManage()
    : Uds_ServiceManage()
{

}

void Uds_SM_DiagComManage::Decryption()
{
    if(memcmp(dcmm_sa_curr_seed, dcmm_sa_default_seed, SA_SEED_SIZE) == 0)
    {
        dcmm_sa_type = SA_UNLOCKED;
    }
    else
    {
        memset(dcmm_sa_curr_key, 0xEEu, SA_KEY_SIZE);       //TODO decrypt algorithm
    }
}



class Uds_SF_DiagComManage : public Uds_ServiceFrame
{
    public:
        Uds_SM_DiagComManage* dcmf_manager;

        Uds_SF_DiagComManage(Uds_SM_DiagComManage* manage);
        ~Uds_SF_DiagComManage() {}

        virtual void BuildServiceFrame() {};
        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size);

        void DiagSessionControl(uint8_t session);

        void EcuReset(uint8_t reset_type);

        void RequestSeed();
        void SendKey();


};

Uds_SF_DiagComManage::Uds_SF_DiagComManage(Uds_SM_DiagComManage* manage)
    : Uds_ServiceFrame(0x10, FT_REQ_FRAME, 2, 64), dcmf_manager(manage)
{

}

void Uds_SF_DiagComManage::DiagSessionControl(uint8_t session)
{
    sf_frame_state = FRAME_STATE_REQUESTED;
    sf_frame[0] = 0x10u;
    sf_frame[1] = session;
    sf_frame_size = 2;
}


void Uds_SF_DiagComManage::EcuReset(uint8_t reset_type)
{
    sf_frame_state = FRAME_STATE_REQUESTED;
    sf_frame[0] = 0x11u;
    sf_frame[1]= reset_type;
    sf_frame_size = 2;
}

void Uds_SF_DiagComManage::RequestSeed()
{
    sf_frame_state = FRAME_STATE_REQUESTED;
    sf_frame[0] = 0x27u;
    sf_frame[1] = dcmf_manager->dcmm_sa_type;
    sf_frame_size = 2;
}

void Uds_SF_DiagComManage::SendKey()
{
    sf_frame_state = FRAME_STATE_REQUESTED;
    sf_frame[0] = 0x27u;
    sf_frame[1] = dcmf_manager->dcmm_sa_type + 1;
    sf_frame_size = 2;
    memcpy(sf_frame + sf_header_size, dcmf_manager->dcmm_sa_curr_key, SA_KEY_SIZE);
    sf_frame_size += SA_KEY_SIZE;
}



void Uds_SF_DiagComManage::ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size)
{
    if(frame_size < 2) {return;}

    uint8_t sid = resp_frame[0] - 0x40u;

    switch(sid)
    {
        case 0x10u:
        {
            printf("diag session control success.\n");
            break;
        }

        case 0x11u:
        {
            printf("ecu reset success.\n");
            break;
        }

        case 0x27u:
        {
            if(frame_size != (SA_SEED_SIZE + 2)) {printf("invalid seed size.\n"); return;}
            if(resp_frame[1] == dcmf_manager->dcmm_sa_type)
            {
                memcpy(dcmf_manager->dcmm_sa_curr_seed, resp_frame + 2, frame_size - 2);
                
                dcmf_manager->Decryption();
            }
            else if(resp_frame[1] == dcmf_manager->dcmm_sa_type + 1)
            {
                dcmf_manager->dcmm_sa_state = SA_UNLOCKED;
            }
            else
            {
                break;
            }
        }

        default:
        {
            break;
        }
    }
}

#endif
