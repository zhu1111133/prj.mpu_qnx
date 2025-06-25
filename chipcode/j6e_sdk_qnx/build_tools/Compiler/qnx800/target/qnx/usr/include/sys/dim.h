/*
 * Copyright (c) 2024, BlackBerry Limited. All rights reserved.
 *
 * BlackBerry Limited and its licensors retain all intellectual property and
 * proprietary rights in and to this software and related documentation. Any
 * use, reproduction, disclosure or distribution of this software and related
 * documentation without an express license agreement from BlackBerry Limited
 * is strictly prohibited.
 */

#ifndef __DIM_H_INCLUDED
#define __DIM_H_INCLUDED

#include <stdint.h>
#include <errno.h>

/* flags are specified as bitwise OR of the following values */
#define DIM_IRQ_CONTIG       (1u << 0)     // allocate contiguous interrupts, ex: 8200, 8201, 8203 ...
/* for affinity and event input/output */
#define DIM_IRQ_TX           (1u << 1)     // Specify IRQ numbers to be allocated
#define DIM_IRQ_AFFINITY_TX  (1u << 2)     // Specify affinities to be set
#define DIM_IRQ_EVENTID_TX   (1u << 3)     // Specify eventIDs to be set
#define DIM_IRQ_RX           (1u << 4)     // Receive allocated IRQ numbers
#define DIM_IRQ_AFFINITY_RX  (1u << 5)     // Receive affinities
#define DIM_IRQ_EVENTID_RX   (1u << 6)     // Receive eventIDs
/* for IRQ query */
#define DIM_IRQ_FREE         (1u << 7)     // number of free IRQs
#define DIM_IRQ_ALLOCATED    (1u << 8)     // number of allocated IRQs
#define DIM_IRQ_TOTAL        (1u << 9)     // total number of IRQs (free + allocated)


/* x86 specific data/addr flags*/
/* flags are specified as bitwise OR of the following values */
#define DIM_MBI_RH              (1u << 0)     // redirection hint
#define DIM_MBI_DM              (1u << 1)     // destination mode
#define DIM_MBI_EDGE_MODE       (1u << 2)     // type of trigger mode
#define DIM_MBI_LEVEL_MODE      (1u << 3)     // type of trigger mode
#define DIM_MBI_LEVEL_ASSERT    (1u << 4)

typedef struct {
    uint64_t flags;    // platform specific flags

    uint8_t  dmode;    // delivery mode
    uint8_t  rsvd[7];
    /*
     * data field will contain IRQ number
     */
    uint32_t *data;
    /*
     * address field will contain CPU affinity for IRQ
     */
    uint64_t *addr;

} mbi_t;                   // message based interrupt

typedef struct {
    uint32_t        nirq;     // number of IRQs

    uint32_t        flags;
    /*
     * Pointer to an array of interrupts.
     * The caller must pre-allocate nirq sized array of uint32_t.
     */
    uint32_t        *irq_list;

    /*
     * Pointer to an array of CPU affinities.
     * The caller must pre-allocate nirq sized array of uint64_t.
     * The caller can specify affinities for IRQs, or else default
     * affinities will be assigned.
     * affinities_list values have 1:1 mapping with IRQs in the irq_list.
     * Either DIM_IRQ_AFFINITY_RX or DIM_IRQ_AFFINITY_TX flag must be set when
     * this buffer is being passed.
     *
     * This input is optional.
     */
    uint64_t        *affinity_list;

    /*
     * Pointer to an array of Event IDs.
     * The caller must pre-allocate nirq sized array of uint32_t.
     * evtid_list values have 1:1 mapping with IRQs in the irq_list.
     * DIM_IRQ_EVENTID_RX or DIM_IRQ_EVENTID_TX flag must be set when
     * this buffer is being passed.
     *
     * This input is optional.
     */
    uint32_t        *eventid_list;

    /*
     * Pointer to an array of vectors associated with MSI/MSI-X IRQs.
     * The called must pre-allocate nirq sized array of uint32_t.
     * vector_list values have 1:1 mapping with IRQs in the irq_list.
     * This field is only relevant for PCI devices on x86.
     */
    uint32_t        *vector_list;

    /* for platform specific addr/data fields */
    mbi_t           message;

    uint32_t        reserved[4];
} dim_intr_cfg_t;

/**
 * Allocate interrupts.
 *
 * @param devid     a unique device identification number
 * @param intr_cfg  a pointer to interrupt configuration structure.
 *                  nirq and pre-allocated irq_list buffer must be provided.
 *                  The call will return nirq IRQs in the irq_list and respective affinities
 *                  in the affinity_list if the DIM_IRQ_AFFINITY_RX flag is set.
 *                  Remaining fields of the intr_cfg are optional.
 * @return          EOK on success, an error code in case of failure
 */

errno_t dim_alloc_intr(const uint32_t devid, dim_intr_cfg_t *intr_cfg);

/**
 * Free allocated interrupts for a given device.
 *
 * @param intr_cfg  a pointer to interrupt configuration structure.
 *                  nirq and the list of IRQs to be freed must be provided.
 * @return          EOK on success, an error code in case of failure
 */

errno_t dim_free_intr(dim_intr_cfg_t *intr_cfg);


/**
 * Set IRQ affinity.
 *
 * @param intr_cfg  a pointer to interrupt configuration structure.
 *                  nirq, irq_list and affinity_list must be provided.
 * @return          EOK on success, an error code in case of failure
 */

errno_t dim_set_irq_affinity(dim_intr_cfg_t *intr_cfg);


/**
 * Get IRQ affinity.
 *
 * @param intr_cfg  a pointer to interrupt configuration structure.
 *                  nirq, irq_list and affinity_list must be provided.
 * @return          EOK on success, an error code in case of failure
 */

errno_t dim_get_irq_affinity(dim_intr_cfg_t *intr_cfg);


/**
 * Get number of available IRQs.
 * @param flag     flags (for future use)
 * @param nirqs    buffer to store number of available IRQs
 * @return         EOK on success, an error code in case of failure
 */

errno_t dim_avail_irq(uint32_t flags, uint32_t *nirqs);



#endif // __DIM_H_INCLUDED
