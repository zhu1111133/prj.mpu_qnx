//
// Created by jinkai.shen on 23/2/10.
//

//Executable：Provides pcie invocation interfaces
//File

#include <unistd.h>

#ifdef __cplusplus
extern "C" {
#endif
/**
*The ep received the data sent by the rc.
*/
extern unsigned char* local_dma_buf;

/**
* rc sends data to ep.
*
* @param[in]       uint8_t *buffer_value
* @param[in]       uint32_t buffer_size
* @return =0 on success
*/
int pcie_transfer_sendtoep(uint8_t *buffer_value, uint32_t buffer_size);

/**
* init pcie.
*
* @param[in]       char pcie_mode[MAX_FILE_PATH]  ep or rc
* @param[in]       uint32_t buffer_size
* @return =0 on success
*/
int pcie_init(uint32_t buffer_size, char pcie_mode[MAX_FILE_PATH]);

/**
* uninit pcie.
*
* @param[in]
* @return =0 on success
*/
int pcie_uninit();

#ifdef __cplusplus
	}
#endif
