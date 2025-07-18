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

/*
 * Update syspage RAM section
 */
#include "startup.h"
#include "board.h"

void init_raminfo(void)
{
    add_ram(HOBOT_SDRAM_BASE, HOBOT_STARTUP_SDRAM_SIZE);

#ifdef  HOBOT_RESERVE_RAM
    struct mem_region *rsv = NULL;
    for (int i = 0; i < HOBOT_RESERVE_RAM_SIZE ; i++) {
        rsv = &mem_rsvd[i];
        if (rsv->size == 0) break;

        alloc_ram(rsv->paddr, rsv->size, 1);
        as_add_containing(rsv->paddr, rsv->paddr + rsv->size - 1, AS_ATTR_DEV, rsv->name, "ram");
    }
#endif
}
