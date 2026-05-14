#ifndef API_DRIVE_H
#define API_DRIVE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

int otaGetPartition(uint8_t* active);
int otaSetPartition(uint8_t active);
int otaInitLib(void);
int otaDeinitLib(void);

#ifdef __cplusplus
}
#endif

#endif
