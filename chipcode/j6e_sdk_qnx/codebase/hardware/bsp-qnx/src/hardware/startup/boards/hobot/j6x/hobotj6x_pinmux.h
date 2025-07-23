/*
 * Copyright 2024, BlackBerry Limited.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * This file may contain contributions from others, either as
 * contributors under the License or as licensors under other terms.
 * Please review this entire file for other proprietary rights or license
 * notices, as well as the QNX Development Suite License Guide at
 * http://licensing.qnx.com/license-guide/ for other information.
 * $
 */

#ifndef HOBOT_J6X_PINMUX_H_
#define HOBOT_J6X_PINMUX_H_

#include <stdint.h>

#define REG_SIZE                        (4)

#define DS_SHIFT                        (0)
#define IE_SHIFT                        (4)
#define PD_SHIFT                        (5)
#define PU_SHIFT                        (6)
#define ST_SHIFT                        (7)

#define FUNC_SHIFT                      (0)

#define FUNC_0                          (0)
#define FUNC_1                          (1)
#define FUNC_2                          (2)
#define FUNC_3                          (3)

#define OFF                             (0)
#define ON                              (1)

#define POWER_MODE_3_V_3                (0)
#define POWER_MODE_1_V_8                (3)

#define DS_0                            (0)
#define DS_1                            (1)
#define DS_2                            (2)
#define DS_3                            (3)
#define DS_4                            (4)
#define DS_5                            (5)
#define DS_6                            (6)
#define DS_7                            (7)
#define DS_8                            (8)
#define DS_9                            (9)
#define DS_10                           (10)
#define DS_11                           (11)
#define DS_12                           (12)
#define DS_13                           (13)
#define DS_14                           (14)
#define DS_15                           (15)

struct pinreg {
    uint32_t func;
    uint32_t st;
    uint32_t pu;
    uint32_t pd;
    uint32_t ie;
    uint32_t ds;
    uintptr_t pmux_addr;
    uintptr_t pconf_addr;
};
#endif  // HOBOT_J6X_PINMUX_H_
