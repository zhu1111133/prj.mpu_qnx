/* optee_log/bitops.h
 *
 * Copyright 2022 horizon
 * Author: root
 */

#ifndef SRC_HARDWARE_OPTEE_OPTEE_LOG_BITOPS_H_
#define SRC_HARDWARE_OPTEE_OPTEE_LOG_BITOPS_H_

void clear_bit(int nr, volatile unsigned long *p);
int test_and_set_bit(int nr, volatile unsigned long *p);

#endif // SRC_HARDWARE_OPTEE_OPTEE_LOG_BITOPS_H_
