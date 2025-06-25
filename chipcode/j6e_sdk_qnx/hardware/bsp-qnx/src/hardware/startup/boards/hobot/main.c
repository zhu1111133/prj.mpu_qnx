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
#include "startup.h"
#include "board.h"
#include "hobot_startup.h"
#include "hobot_j6e.h"

//extern void init_board(void);
//extern void wdt_enable(void);
//extern void init_clocks(void);
//extern uint32_t aarch64_midr(void);
//extern void board_mmu_enable();
//extern void board_mmu_disable();

//extern uint8_t detect_ram;
//extern uint8_t max_cpus_cluster0;

//extern struct callout_rtn reboot_psci_smc;
//const struct callout_slot callouts[] = {
//    {(unsigned)CALLOUT_SLOT(reboot, _psci_smc)},
//};

char *hobot_machine_string;

/*
 * main()
 *  Startup program executing out of RAM
 *
 * 1. It gathers information about the system and places it in a structure
 *    called the system page. The kernel references this structure to
 *    determine everything it needs to know about the system. This structure
 *    is also available to user programs (read only if protection is on)
 *    via _syspage->.
 *
 * 2. It (optionally) turns on the MMU and starts the next program
 *    in the image file system.
 */
int main(const int argc, char **const argv, const char **const envv) {
    const struct callout_slot callouts[] = {
        {
            .offset  = (unsigned int)offsetof(struct callout_entry, reboot),
            .callout = &reboot_psci_smc
        },
    };
    const struct debug_device debug_devices_uart[] = {
        {   .name = "8250",
            .defaults = {
                [0] = HOBOT_DEBUG_PORT,
                [1] = NULL
            },
            .init = init_8250_32b,
            .put = put_8250_32b,
            .callouts = {
                [DEBUG_DISPLAY_CHAR] = &display_char_8250_32b,
                [DEBUG_POLL_KEY] = &poll_key_8250_32b,
                [DEBUG_BREAK_DETECT] = &break_detect_8250_32b,
            }
        },
    };

    int  opt = 0;
    uint32_t options = 0;
    uint32_t  wdt_timeout = HORIZON_WDT_USE_DEFAULT;

    add_callout_array(callouts, (unsigned int)sizeof(callouts));
    init_board_early();

    /*
     * Initialize debugging output
     */
    select_debug(debug_devices_uart, (unsigned int)sizeof(debug_devices_uart));
    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS] ## violation reason SYSSW_V_4.7_01 
    while ((opt = getopt(argc, argv, COMMON_OPTIONS_STRING "W:")) != -1) {
        switch (opt) {
            case (int)'W':
                options |= HORIZON_WDT_ENABLE;
                if (optarg != NULL) {
                    /* unit is ms, mimum is 5ms */
                    //coverity[misra_c_2012_rule_22_9_violation:SUPPRESS] ## violation reason SYSSW_V_22.9_01 
                    //coverity[misra_c_2012_rule_22_8_violation:SUPPRESS] ## violation reason SYSSW_V_22.8_01 
                    //coverity[misra_c_2012_directive_4_7_violation:SUPPRESS]  ## violation reason SYSSW_V_4.7_01 
                    wdt_timeout = (uint32_t)strtoul(optarg, &optarg, 0);
                }
                break;
            default:
                handle_common_option(opt);
                break;
        }
    }

    if ((options & HORIZON_WDT_ENABLE)) {
        horizon_wdt_enable(wdt_timeout);
    }

    init_board();

    init_raminfo();

    /*
     * Remove RAM used by modules in the image
     */
    alloc_ram(shdr->ram_paddr, shdr->ram_size, 1);

	kprintf("cpu_freq:%d\n", cpu_freq);

    /* Enable Hypervisor if requested (and possible) */
    hypervisor_init(0);

    /*
     * Initialize SMP
     */
    init_smp();
    if (shdr->flags1 & (uint32_t)STARTUP_HDR_FLAGS1_VIRTUAL) {
        board_mmu_enable();
        init_mmu();
    }

    init_intrinfo();
    init_qtime();
    //init_cacheattr();
    init_cpuinfo();
    //init_hwinfo();

    add_typed_string(_CS_MACHINE, HOBOT_BOARD_NAME);

    /*
     * Load bootstrap executables in the image file system and Initialise
     * various syspage pointers. This must be the _last_ initialisatnion done
     * before transferring control to the next program.
     */
    init_system_private();
    board_mmu_disable();

    /*
     * This is handy for debugging a new version of the startup program.
     * Commenting this line out will save a great deal of code.
     */
    //print_syspage();
	//print_system_private();
    return 0;
}
