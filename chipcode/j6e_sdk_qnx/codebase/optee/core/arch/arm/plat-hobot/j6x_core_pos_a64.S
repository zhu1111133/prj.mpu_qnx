/* SPDX-License-Identifier: BSD-2-Clause */
/*
 * Copyright (c) 2014, Linaro Limited
 */

#include <asm.S>
#include <arm.h>

/* core_pos = (cluster_id * max_cpus_per_cluster) + core_id */
FUNC get_core_pos_mpidr , :
	mov	x3, x0

	/* Extract individual affinity fields from MPIDR */
	ubfx	x0, x3, #MPIDR_AFF0_SHIFT, #MPIDR_AFFINITY_BITS
	ubfx	x1, x3, #MPIDR_AFF1_SHIFT, #MPIDR_AFFINITY_BITS
	ubfx	x2, x3, #MPIDR_AFF2_SHIFT, #MPIDR_AFFINITY_BITS

	/* Compute linear position */
	add	x1, x1, x2, LSL #(CFG_CORE_CLUSTER_SHIFT)
	add x0, x0, x1, LSL #(CFG_CORE_THREAD_SHIFT) 
	ret
END_FUNC get_core_pos_mpidr
