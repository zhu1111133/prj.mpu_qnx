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
#include <aarch64/gic.h>
#include "board.h"

#define	GICD_PADDR          (0x29C00000)
#define	GICR_PADDR          (0x29C80000)
#define	GITS0_PADDR         (0x29C40000)
#define	GITS1_PADDR         (0x29C40000)
//coverity[HIS_VOCF:SUPPRESS] ## violation reason SYSSW_V_VOCF_04
//coverity[HIS_STMT:SUPPRESS] ## violation reason SYSSW_V_STMT_02
void init_intrinfo(void)
{
    static struct startup_intrinfo gic_v3_intr_lpi =
    {
        .vector_base     = 8192,
        .num_vectors     = 0, //patched based # supported by the GIC & nlpi parm
        .cascade_vector  = _NTO_INTR_SPARE,
        .cpu_intr_base   = 0,
        .cpu_intr_stride = 0,
        .flags           = 0,
        .id              = { 0, 0, &interrupt_id_gic_v3_lpi },
        .eoi             = { 0, 0, &interrupt_eoi_gic_v3_lpi_sr },
        .mask            = &interrupt_mask_gic_v3_lpi_direct,
        .unmask          = &interrupt_unmask_gic_v3_lpi_direct,
        .config          = NULL,
        .patch_data      = NULL,	/* set up at runtime */
    };

    static struct startup_intrinfo gic_v3_intr_lpi_msi =
    {
        .vector_base     = 8192,	// and patched based on number requested
        .num_vectors     = 0, //patched based # supported by the GIC & nlpi parm
        .cascade_vector  = _NTO_INTR_SPARE,
        .cpu_intr_base   = 0,
        .cpu_intr_stride = 0,
        .flags           = INTR_FLAG_MSI,
        .id              = { 0, 0, &interrupt_id_gic_v3_lpi },
        .eoi             = { 0, 0, &interrupt_eoi_gic_v3_lpi_sr },
        .mask            = &interrupt_mask_gic_v3_lpi_direct,
        .unmask          = &interrupt_unmask_gic_v3_lpi_direct,
        .config          = NULL,
        .patch_data      = NULL,	/* set up at runtime */
    };

    gic_v3_set_paddr(HOBOT_GICD_ADDR, HOBOT_GICR_ADDR, GITS0_PADDR);
    const unsigned num_lpis_as_msis = 256;
    const unsigned num_lpis = gic_v3_num_lpis();
    gic_v3_intr_lpi_msi.num_vectors = num_lpis_as_msis;
    gic_v3_intr_lpi.vector_base = gic_v3_intr_lpi_msi.vector_base + gic_v3_intr_lpi_msi.num_vectors;
    gic_v3_intr_lpi.num_vectors = (num_lpis - num_lpis_as_msis);

    /* Note: entries must be added in .vector_base ascending order */
    if (gic_v3_intr_lpi_msi.num_vectors > 0U)
    {
        const int r = gic_v3_lpi_add_entry(&gic_v3_intr_lpi_msi);
        kprintf("gic_v3_lpi_add_entry for vectors %u -> %u, %s\n",
                gic_v3_intr_lpi_msi.vector_base, gic_v3_intr_lpi_msi.vector_base + gic_v3_intr_lpi_msi.num_vectors - 1U,
                (r == 0) ? "Ok" : "Failed");
    }
    if (gic_v3_intr_lpi.num_vectors > 0U)
    {
        const int r = gic_v3_lpi_add_entry(&gic_v3_intr_lpi);
        kprintf("gic_v3_lpi_add_entry for vectors %u -> %u, %s\n",
                gic_v3_intr_lpi.vector_base, gic_v3_intr_lpi.vector_base + gic_v3_intr_lpi.num_vectors - 1U,
                (r == 0) ? "Ok" : "Failed");
    }
    gic_v3_its_set_dt_page_size(0, 65536);
    gic_v3_initialize();
}
