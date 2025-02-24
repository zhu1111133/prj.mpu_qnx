#include <stdio.h>
#include <stdlib.h>

uint32 crc32(const void *data, size_t length);
int32 check_recv_crc(uint8 *buf, uint32 size);
void set_send_crc(uint8 *buf, size size);
void ChanRxCallback(void *arg, uint32 Instance, uint32 ChanId, void *buf, uint32 size);
void ChanTxErrCallback(void *arg, uint32 Instance, uint32 ChanId, void *buf);
void Ipc_CpuIpc0Chan0Handler_Irq(void);
static void Ipc_MemSet(const uint32 Start, uint8 DefaultVal, uint32 Size);
static void Ipc_ClearShm(Ipc_InstanceConfigType *pConfigPtr);
void Ipc_TestInit(uint8 mode);


/*ipc no mdma common func*/
static void Ipc_Send_Func(uint8 instanceId, uint8 chanId, uint32 size, uint32 send_num);
static void Ipc_Send_By_chan(uint8 instanceId, uint8 chanId, uint32 size);
static void Ipc_Recv_Func(uint8 instanceId);
static void Ipc_Poll_Recv_Func(uint8 instanceId);

/*ipc mdma common func*/
static void Ipc_Mdma_Send_Func(uint32 instanceId, uint32 chanId, uint32 size, uint32 send_num);
static void Ipc_Mdma_Send_By_chan(uint32 instanceId, uint32 chanId, uint32 size);
static void Ipc_Mdma_Recv_Func(uint32 instanceId, uint32 chanId, uint32 size);
static void Ipc_Mdma_Poll_Recv_Func(uint8 instanceId, uint8 chanId, uint32 size);

