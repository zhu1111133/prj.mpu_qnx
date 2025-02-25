#ifndef UDS_SECURITY_ACCESS_H_
#define UDS_SECURITY_ACCESS_H_


#include "UdsServiceFrame.h"
#include "UdsServiceManage.h"

#define SA_SEED_SIZE 16
#define SA_KEY_SIZE  16

enum Uds_SecurityAccessState
{
    SA_UNINIT = 0,
    SA_INIT,

    SA_UNLOCKED
};


class Uds_SM_SecurityAccess : public Uds_ServiceManage
{
    public:
        uint8_t sam_sa_type;
        uint8_t sam_curr_seed[SA_SEED_SIZE];
        uint8_t sam_curr_key[SA_KEY_SIZE];
        Uds_SecurityAccessState sam_state;

        Uds_SM_SecurityAccess(uint8_t sa_type);
        ~Uds_SM_SecurityAccess() {}
        void Decryption() {memset(sam_curr_key, 0x00u, SA_KEY_SIZE);}

        //void UnlockEcu();

};

Uds_SM_SecurityAccess::Uds_SM_SecurityAccess(uint8_t sa_type)
    : sam_sa_type(sa_type), sam_state(SA_UNINIT)
{

}








class Uds_SF_SecurityAccess : public Uds_ServiceFrame
{
    public:
        uint8_t saf_ssid;
        Uds_SM_SecurityAccess* saf_manager;

        Uds_SF_SecurityAccess(Uds_SM_SecurityAccess* manage);
        ~Uds_SF_SecurityAccess() {};

        virtual void BuildServiceFrame() {};
        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size);

        void RequestSeed();
        void SendKey();
};

Uds_SF_SecurityAccess::Uds_SF_SecurityAccess(Uds_SM_SecurityAccess* manage)
    : Uds_ServiceFrame(0x27u, FT_REQ_FRAME, 2, 32), saf_manager(manage)
{

}

void Uds_SF_SecurityAccess::RequestSeed()
{
    sf_frame[1] = saf_manager->sam_sa_type;
    sf_frame_size = 2;
}

void Uds_SF_SecurityAccess::SendKey()
{
    sf_frame[1] = saf_manager->sam_sa_type + 1;
    sf_frame_size = sf_header_size;

    for(int idx = 0; idx < SA_KEY_SIZE; idx++)
    {
        sf_frame[sf_frame_size++] = saf_manager->sam_curr_key[idx]; 
    }
}

void Uds_SF_SecurityAccess::ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size)
{
    if(frame_size < 2)
    {
        return;
    }

    if(resp_frame[2] == saf_manager->sam_sa_type)
    {
        for(int idx = 2; idx < frame_size; idx++)
        {
            saf_manager->sam_curr_seed[idx - 2] = resp_frame[idx];
        }

        printf("The seed of target: ");
        for(int idx = 0; idx < SA_SEED_SIZE; idx++)
        {
            printf("%02x ", saf_manager->sam_curr_seed[idx]);
        }
        printf("\n");
    }
    else if(resp_frame[2] == saf_manager->sam_sa_type + 1)
    {
        saf_manager->sam_state = SA_UNLOCKED;
    }
    else
    {
    }
}
#endif