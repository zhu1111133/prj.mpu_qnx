#ifndef UDS_UPLOAD_DOWNLOAD_FUNC_H_
#define UDS_UPLOAD_DOWNLOAD_FUNC_H_

#include "UdsServiceFrame.h"
#include "UdsServiceManage.h"

enum Uds_UploadDownloadState
{
    UPDN_UNINIT = 0,
    UPND_INIT,
    UPDN_REQUEST_DOWNLOAD,
    UPDN_TRANSFER_DATA
};

class Uds_SM_UploadDownload : public Uds_ServiceManage
{

    public:
        
        uint8_t updn_compress;
        uint8_t updn_encrypt;
        uint64_t updn_address;
        uint64_t updn_volume;
        uint8_t updn_addr_size;
        uint8_t updn_vol_size;

        uint64_t updn_max_block;
        uint64_t updn_curr_block;

        uint8_t updn_curr_counter;
        uint8_t updn_last_counter;
        Uds_UploadDownloadState updn_state;

        const uint8_t* updn_data_pointer;
        const uint8_t* updn_window_head;
        const uint8_t* updn_window_tail;
        size_t updn_data_size;
        size_t updn_rest_size;


        //Uds_SF_RequestDownload* updn_frame34;
        //Uds_SF_TransferData* updn_frame36;

        Uds_SM_UploadDownload();
        ~Uds_SM_UploadDownload() {}

        void SetDownloadParameter(uint8_t compress, uint8_t encrypt, uint64_t address, uint64_t volume, uint8_t addr_size, uint8_t vol_size)
        {
            updn_compress = compress;
            updn_encrypt = encrypt;
            updn_address = address;
            updn_volume = volume;
            updn_addr_size = addr_size;
            updn_vol_size = vol_size;
        }

        void AddDownloadData(const uint8_t* data, size_t size) 
        {
            updn_data_pointer = updn_window_head = updn_window_tail = data;
            updn_data_size = updn_rest_size = size;
            updn_last_counter = 0;
            updn_curr_counter = 1;
        }

        bool IsUpdateDone() {return updn_rest_size == 0;}

};

Uds_SM_UploadDownload::Uds_SM_UploadDownload()
    : Uds_ServiceManage(), updn_state(UPDN_UNINIT), updn_curr_block(8 * 1024)
{

}



class Uds_SF_RequestDownload : public Uds_ServiceFrame
{
    public:
        //uint8_t dl_compress;
        //uint8_t dl_encrypt;
        //uint64_t dl_address;
        //uint64_t dl_volume;

        //uint8_t dl_addr_size;
        //uint8_t dl_vol_size;


        Uds_SM_UploadDownload* dl_manager;

        Uds_SF_RequestDownload(Uds_SM_UploadDownload* dl_manager);
        ~Uds_SF_RequestDownload();

        virtual void BuildServiceFrame();
        virtual void ResetFrame() {};

        void RequestService();

        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size);
};

Uds_SF_RequestDownload::Uds_SF_RequestDownload(Uds_SM_UploadDownload* manage) : Uds_ServiceFrame(0x34u, FT_REQ_FRAME, 3, 19)
{
    //dl_compress = dl_manager->updn_compress;
    //dl_encrypt = dl_manager->updn_encrypt;
    //dl_address = dl_manager->updn_address;
    //dl_volume = dl_manager->updn_volume;
    //dl_addr_size = dl_manager->updn_addr_size;
    //dl_vol_size = dl_manager->updn_vol_size;

    dl_manager = manage;
}

Uds_SF_RequestDownload::~Uds_SF_RequestDownload()
{

}

void Uds_SF_RequestDownload::RequestService()
{
    sf_frame_state = FRAME_STATE_REQUESTED;
    BuildServiceFrame();
}



void Uds_SF_RequestDownload::BuildServiceFrame()
{
    sf_frame_size = 1;
    if(!dl_manager) {return;}
    sf_frame[sf_frame_size++] = (((dl_manager->updn_compress << 4) & 0xF0) + (dl_manager->updn_encrypt & 0xF));
    sf_frame[sf_frame_size++] = ((dl_manager->updn_addr_size << 4) & 0xF0) + (dl_manager->updn_vol_size & 0xF);

    for(int idx = 0; idx < dl_manager->updn_addr_size; idx++)
    {
        sf_frame[sf_frame_size++] = ((dl_manager->updn_address) >> ((dl_manager->updn_addr_size - idx - 1) * 8)) & 0xFFu;
    }

    for(int idx = 0; idx < dl_manager->updn_vol_size; idx++)
    {
        sf_frame[sf_frame_size++] = ((dl_manager->updn_volume) >> ((dl_manager->updn_vol_size - idx - 1) * 8)) & 0xFFu;
    }
}

void Uds_SF_RequestDownload::ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size)
{
    // services related check
        if(frame_size < 2)
        {
            //invalid data size
            return;
        }

        uint8_t max_num_block_lens = (resp_frame[1] >> 4) & 0xF;
        uint64_t max_block_lens = 0;
        for(int idx = 0; idx < max_num_block_lens; idx++)
        {
            max_block_lens += (resp_frame[2 + idx] << ((max_num_block_lens - idx - 1) * 8));
        }

        printf("The size of max block is %ld.\n", max_block_lens);
        dl_manager->updn_max_block = max_block_lens;
        dl_manager->updn_state = UPDN_TRANSFER_DATA;
}


/****************************************************************************************************************************/

class Uds_SF_TransferData : public Uds_ServiceFrame
{
    public:
        Uds_SF_TransferData(Uds_SM_UploadDownload* manage);
        ~Uds_SF_TransferData() {}

        uint8_t txd_counter;
        Uds_SM_UploadDownload* txd_manager;

        virtual void BuildServiceFrame();
        //virtual void ResetFrame();

        void RequestService();
        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size);
};


Uds_SF_TransferData::Uds_SF_TransferData(Uds_SM_UploadDownload* manage) : Uds_ServiceFrame(0x36u, FT_REQ_FRAME, 2, 1024 * 4 * 4)
{
    txd_manager = manage;
    txd_counter = 1;
}

void Uds_SF_TransferData::RequestService()
{
    sf_frame_state = FRAME_STATE_REQUESTED;

    if(txd_manager->updn_rest_size == 0) {printf("All data has been send.\n"); return;}

    if(txd_manager->updn_curr_counter == txd_manager->updn_last_counter) {printf("Resend data.\n"); return;}

    sf_frame[1] = txd_manager->updn_curr_counter;
    txd_manager->updn_last_counter = txd_manager->updn_curr_counter;

    if(txd_manager->updn_rest_size > (txd_manager->updn_curr_block - 2))
    {
        memcpy(sf_frame + sf_header_size, txd_manager->updn_window_head, txd_manager->updn_curr_block);
        txd_manager->updn_window_head += (txd_manager->updn_curr_block - 2);
        txd_manager->updn_rest_size -= (txd_manager->updn_curr_block - 2);
        sf_frame_size = txd_manager->updn_curr_block;
    }
    else
    {
        memcpy(sf_frame + sf_header_size, txd_manager->updn_window_head, txd_manager->updn_rest_size);
        txd_manager->updn_window_head += txd_manager->updn_rest_size;
        sf_frame_size = 2 + txd_manager->updn_rest_size;
        txd_manager->updn_rest_size = 0;
    }
}


void Uds_SF_TransferData::BuildServiceFrame()
{

}

void Uds_SF_TransferData::ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size)
{
    // services related check
    if(frame_size < 2)
    {
        //invalid data size
        return;
    }

    printf("receive counter: %d.\n", resp_frame[1]);
    if(resp_frame[1] == txd_manager->updn_curr_counter)
    {
        txd_manager->updn_curr_counter++;
    }

    for(int i = 2; i < frame_size; i++)
    {
        printf("%02x ", resp_frame[i]);
    }
    printf("\n");
}


class Uds_SF_TransferExitService : public Uds_ServiceFrame
{
    public:
        Uds_SM_UploadDownload* te_manager;

        Uds_SF_TransferExitService(Uds_SM_UploadDownload* manage);
        ~Uds_SF_TransferExitService() { }
        virtual void BuildServiceFrame() { }
        //virtual void ResetFrame();

        void RequestService(const uint8_t* data, size_t size);
        virtual void ProcessPositiveResponse(const uint8_t* resp_frame, size_t frame_size) {printf("$37 response.\n");}
};

Uds_SF_TransferExitService::Uds_SF_TransferExitService(Uds_SM_UploadDownload* manage)
    : Uds_ServiceFrame(0x37, FT_REQ_FRAME, 1, 64), te_manager(manage)
{

}

void Uds_SF_TransferExitService::RequestService(const uint8_t* data, size_t size)
{
    memcpy(sf_frame + sf_header_size, data, size);
    sf_frame_size = 1 + size;
}




/**********************************************************************************************************/





#endif