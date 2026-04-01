#ifndef IPCF_HAL_ERRNO_H
#define IPCF_HAL_ERRNO_H

#ifdef __cplusplus
extern "C" {
#endif

#define IPCF_HAL_E_OK               0
#define IPCF_HAL_E_NOK               1
#define IPCF_HAL_E_CONFIG_FAIL        2
#define IPCF_HAL_E_WRONG_CONFIGURATION 3
#define IPCF_HAL_E_NULL_POINTER       4
#define IPCF_HAL_E_PARAM_INVALID      5
#define IPCF_HAL_E_LENGTH_TOO_SMALL   6
#define IPCF_HAL_E_INIT_FAILED        7
#define IPCF_HAL_E_UNINIT             8
#define IPCF_HAL_E_BUFFER_OVERFLOW    9
#define IPCF_HAL_E_ALLOC_FAIL         10
#define IPCF_HAL_E_TIMEOUT            11
#define IPCF_HAL_E_REINIT             12
#define IPCF_HAL_E_BUSY               13
#define IPCF_HAL_E_CHANNEL_INVALID    14

#ifdef __cplusplus
}
#endif

#endif /* IPCF_HAL_ERRNO_H */
