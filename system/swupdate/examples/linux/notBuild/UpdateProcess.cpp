#include "UdsClientCore.h"

#include "UdsRoutineControlFunc.h"
#include "UdsDiagAndComManageFunc.h"

#include "UdsUploadDownFunc.h"

#include "UdsDataTransmissionFunc.h"

#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

static const String TARGET_IP_MASTER_MCU {"10.43.0.147"};

uint8_t data_xf184[19] = {0x17, 0x02, 0x11, 0x4F, 0x54, 0x41, 0x30, 0x30, 0x31, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20};
uint8_t data_xff00[9] = {0x44, 0x80, 0x0f, 0x00, 0x00, 0x00, 0xc6, 0x00, 0x00};


const char* data;
uint32_t data_size;

MasterMcuDoipMessageRequest masterMcuDoipMessageRequest;
Uds_DiagClientCore core(&masterMcuDoipMessageRequest);

Uds_SM_RoutineControl rcm;
Uds_SF_RoutineControl rcf (&rcm);

Uds_SM_DiagComManage dcm;
Uds_SF_DiagComManage dcf(&dcm);

Uds_SM_UploadDownload updnm;
Uds_SF_RequestDownload rd(&updnm);
Uds_SF_TransferData td(&updnm);
Uds_SF_TransferExitService te(&updnm);

Uds_SM_DataTransmission dtm;
Uds_SF_DataTransmission dtf(&dtm);


void LoadUpdateFile(const char* file)
{
    data = NULL;
    int fd = open(file, O_RDONLY);
    if(fd < 0) {printf("open file failed.\n"); return;}

    data_size = lseek(fd, 0, SEEK_END);

    data = (const char*)mmap(NULL, data_size, PROT_READ, MAP_SHARED, fd, 0);
    if(!data) {printf("map data failed.\n"); return;}
    printf("load data: %d.\n", data_size);

    close(fd);
}

void UnloadUpdateFile()
{
    munmap((void*)data, data_size);
    data = NULL;
    data_size = 0;

}

void InitServices()
{
    masterMcuDoipMessageRequest.connectUds();
    printf("connect to remote success.\n");

    core.RegisterService(0x10u, &dcm, &dcf);
    core.RegisterService(0x11u, &dcm, &dcf);

    dcm.SetSAType(0x11);
    core.RegisterService(0x27u, &dcm, &dcf);

    core.RegisterService(0x2Eu, &dtm, &dtf);

    core.RegisterService(0x31u, &rcm, &rcf);

    updnm.SetDownloadParameter(0x00, 0x00, 0x800F0000, data_size, 4, 4);
    core.RegisterService(0x34, &updnm, &rd);

    updnm.AddDownloadData((const uint8_t*)data, data_size);
    core.RegisterService(0x36, &updnm, &td);

    core.RegisterService(0x37, &updnm, &te);
}

void EnterProgrammingSession()
{
    ((Uds_SF_DiagComManage*)(core.GetFrame(0x10)))->DiagSessionControl(0x02);
    core.Sender(0x10);

    while(((Uds_SF_DiagComManage*)(core.GetFrame(0x10)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $10 02.\n");
        core.Receiver();
    }
}

void EcuUnlock()
{
    ((Uds_SF_DiagComManage*)(core.GetFrame(0x27)))->RequestSeed();
    core.Sender(0x27);

    while(((Uds_SF_DiagComManage*)(core.GetFrame(0x27)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $27 11.\n");
        core.Receiver();
    }

    ((Uds_SF_DiagComManage*)(core.GetFrame(0x27)))->SendKey();
    core.Sender(0x27);
    while(((Uds_SF_DiagComManage*)(core.GetFrame(0x27)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $27 12.\n");
        core.Receiver();
    }
}

void WriteDataByIdentifier_xF184()
{
    ((Uds_SF_DataTransmission*)(core.GetFrame(0x2E)))->WriteDataByIdentifier(0xf184, data_xf184, 19);
    core.Sender(0x2E);

    while(((Uds_SF_DataTransmission*)(core.GetFrame(0x2E)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $2E F1 84.\n");
        core.Receiver();
    }
}

void RoutineControl_xFF00()
{
    ((Uds_SF_RoutineControl*)(core.GetFrame(0x31)))->RoutineControl(0x01, 0xFF00, data_xff00, 9);
    core.Sender(0x31);

    while(((Uds_SF_RoutineControl*)(core.GetFrame(0x31))) ->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $31 FF 00.\n");
        core.Receiver();
    }
}

void RequestDownload()
{
    ((Uds_SF_RequestDownload*)(core.GetFrame(0x34)))->RequestService();
    core.Sender(0x34);

    while(((Uds_SF_RequestDownload*)(core.GetFrame(0x34)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $34.\n");
        core.Receiver();
    }
}
void TransferData()
{

    while(!updnm.IsUpdateDone())
    {
        ((Uds_SF_TransferData*)(core.GetFrame(0x36)))->RequestService();
        core.Sender(0x36);

        while(((Uds_SF_TransferData*)(core.GetFrame(0x36)))->sf_frame_state != FRAME_STATE_UNINIT)
        {
            core.Receiver();
        }
    }

}



void RequestTransferExit()
{

    ((Uds_SF_TransferExitService*)(core.GetFrame(0x37)))->RequestService(NULL, 0);
    core.Sender(0x37);

    while(((Uds_SF_TransferExitService*)(core.GetFrame(0x37)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $37.\n");
        core.Receiver();
    }
}

void RoutineControl_xDD02()
{
    ((Uds_SF_RoutineControl*)(core.GetFrame(0x31)))->RoutineControl(0x01, 0xDD02, NULL, 0);
    core.Sender(0x31);

    while(((Uds_SF_RoutineControl*)(core.GetFrame(0x31))) ->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $31 DD 02.\n");
        core.Receiver();
    }
}

void RoutineControl_xFF01()
{

    ((Uds_SF_RoutineControl*)(core.GetFrame(0x31)))->RoutineControl(0x01, 0xFF01, NULL, 0);
    core.Sender(0x31);

    while(((Uds_SF_RoutineControl*)(core.GetFrame(0x31))) ->sf_frame_state != FRAME_STATE_UNINIT)
    {
        printf("RX: $31 ff 01.\n");
        core.Receiver();
    }
}

void EcuReset()
{
    ((Uds_SF_DiagComManage*)(core.GetFrame(0x11)))->EcuReset(0x01);
    core.Sender(0x11);

    while(((Uds_SF_DiagComManage*)(core.GetFrame(0x11)))->sf_frame_state != FRAME_STATE_UNINIT)
    {
        core.Receiver();
    }
}

int main()
{


    LoadUpdateFile("./test_app");

    InitServices();
    EnterProgrammingSession();

    EcuUnlock();
    WriteDataByIdentifier_xF184();
    RoutineControl_xFF00();
    
    RequestDownload();
    TransferData();
    RequestTransferExit();

    RoutineControl_xDD02();
    RoutineControl_xFF01();
    EcuReset();

    UnloadUpdateFile();

}