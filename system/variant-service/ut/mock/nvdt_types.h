/*
 * Copyright (c) 2016-2022, NVIDIA CORPORATION. All rights reserved.
 *
 * NVIDIA Corporation and its licensors retain all intellectual property
 * and proprietary rights in and to this software and related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA Corporation is strictly prohibited.
 */

#ifndef INCLUDED_NVDT_TYPES_H
#define INCLUDED_NVDT_TYPES_H

#include <inttypes.h>
#include <errno.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <limits.h>

#if defined(__cplusplus)
extern "C"
{
#endif

/* Error code enum */
typedef enum {
    NVDT_SUCCESS = 0,     /* No error in DT parsing */
    NVDT_ERR_NOTFOUND = 0x0F,
    /* The requested node or property does not exist */
    NVDT_ERR_EXISTS = 0x33,
    /* Attemped to create a node or property which
     * already exists */
    NVDT_ERR_NOSPACE = 0x3C,
    /* Operation needed to expand the device
     * tree, but its buffer did not have sufficient space to
     * contain the expanded tree. Use fdt_open_into() to move the
     * device tree to a buffer with more space. */
    NVDT_ERR_BADOFFSET = 0x55,
    /* Function was passed a structure block
     * offset which is out-of-bounds, or which points to an
     * unsuitable part of the structure for the operation. */
    NVDT_ERR_BADPATH = 0x5A,
    /* Function was passed a badly formatted path
     * (e.g. missing a leading / for a function which requires an
     * absolute path) */
    NVDT_ERR_BADPHANDLE = 0x66,
    /* Function was passed an invalid phandle
     * value.  phandle values of 0 and -1 are not permitted. */
    NVDT_ERR_BADSTATE = 0x69,
    /* Function was passed an incomplete device
     * tree created by the sequential-write functions, which is
     * not sufficiently complete for the requested operation. */
    NVDT_ERR_TRUNCATED = 0x96,
    /* Structure block of the given device tree
     * ends without an FDT_END tag. */
    NVDT_ERR_BADMAGIC = 0x99,
    /* Given "device tree" appears not to be a
     * device tree at all - it is missing the flattened device
     * tree magic number. */
    NVDT_ERR_BADVERSION = 0xA5,
    /* Given device tree has a version which
     * can't be handled by the requested operation.  For
     * read-write functions, this may mean that fdt_open_into() is
     * required to convert the tree to the expected version. */
    NVDT_ERR_BADSTRUCTURE = 0xAA,
    /* Given device tree has a corrupt
     * structure block or other serious error (e.g. misnested
     * nodes, or subnodes preceding properties). */
    NVDT_ERR_BADLAYOUT = 0xC3,
    /* For read-write functions, the given
     * device tree has it's sub-blocks in an order that the
     * function can't handle (memory reserve map, then structure,
     * then strings).  Use fdt_open_into() to reorganize the tree
     * into a form suitable for the read-write operations. */
    NVDT_ERR_INTERNAL = 0xCC,
    /* Internal error should not happen, this error return
     * when error come from NVDT function inside. */
    NVDT_NO_DTB = 0xF0,
    /* DTB not found */
    NVDT_NO_NODE = 0xFF,
    /* node not found */
    NVDT_NO_NEXT_NODE = 0x303,
    /* sub-node or next node not found */
    NVDT_NO_PROP = 0x30C,
    /* node has no property */
    NVDT_MMAP_ERROR = 0x330,
    /* mmap error */
    NVDT_NULL_PTR = 0x33F,
    /* is NULL */
    NVDT_DISABLED = 0x356,
    /* node is disabled */
    NVDT_INVALID = 0x359,
    /* node has invalid number of properties */
    NVDT_ERROR = 0x365,
    /* DT parsing error */
    NVDT_REPORT_GVS_ERROR = 0x36A, /*Report FATAL error due to DT parsing*/
} nvdt_error;

/* This struct is for base addresses at physical & virtual */
struct nvdt_base {
    const void *base_node; /* pointer of nvdt base node */
    uint32_t idx_offset; /* offset of pbase, size and vbase */
    uint32_t *pbase; /* List of Physical base addresses */
    uint32_t *size; /* Size to map */
    uintptr_t *vbase; /* List of Virtual base addresses */
    uint32_t num_base; /* Number of regs */
};

/* This struct represents a single tuple */
struct nv_prod_tuple {
    uint32_t index; /* Address base index */
    uint32_t addr;  /* offset address*/
    uint32_t mask;  /* mask */
    uint32_t val;   /* value */
};

/* This struct is for each named prod */
struct nv_tegra_prod {
    const char *name; /* name of prod tuple node */
    uint32_t name_offset; /* offset of name */
    struct nv_prod_tuple *prod_tuple;
    uint32_t prod_tuple_offset; /* offest of prod_tuple */
    uint32_t count; /* number of prod_tuple*/
    bool boot_init; /* set for prods with "nvidia,prod-boot-init" property */
};

/*
 * This struct is for the complete prod list. Settings apply to all the
 * named prods.
 */
struct nv_tegra_prod_list {
    const void *prod_node; /* pointer of prod-settings node */
    struct nv_tegra_prod *tegra_prod;
    uint32_t tegra_prod_offset; /* offest of tegra_prod */
    uint32_t num; /* number of tegra_prod*/
    uint32_t n_prod_cells; /* number of cells in each tuple */
};

/* Type of property data enum */
typedef enum {
    /** Property type as string */
    NVDT_PROP_STRING = 0,
    /** Property type as integer */
    NVDT_PROP_INTEGER = 0x0F,
} nvdt_prop_type;

/* Type of boolean */
typedef enum {
    /** Property type as string */
    NVDT_FALSE = 0,
    /** Property type as integer */
    NVDT_TRUE = 0x0F,
} nvdt_boolean;

/*
 * This struct is for batch reading of properties
 */
typedef struct nvdt_props_batch_type {
    /** Name of the property */
    const char *name;
    /**
     * if prop_type is NVDT_PROP_STRING , this is max length of string
     * if prop_type is NVDT_PROP_INTEGER, max value of property */
    uint32_t max;
    /** Type of property, NVDT_PROP_STRING or NVDT_PROP_INTEGER */
    nvdt_prop_type prop_type;
    /** data pointer to read DT property needs to be stored
     * if prop_type is NVDT_PROP_STRING , store to data_str
     * if prop_type is NVDT_PROP_INTEGER, store to data_int  */
    union {
        char *data_str;
        uint32_t *data_int;
    };
    /**
     * if prop_type is NVDT_PROP_STRING , String to be compared with property
     * if prop_type is NVDT_PROP_INTEGER, unused, NULL for default */
    const char *cmp_str;
    /** Data length for comparison
     * if prop_type is NVDT_PROP_STRING , this is length of string to be compared between read property and cmp_str
     * if prop_type is NVDT_PROP_INTEGER, this is count of integer element to be compared with read property */
    uint32_t *cmp_len;
    /** Information parameter which says property is optional or not.
      * If this is true and property not present, skip processing it and move to next entry in the batch.
      * If this is false and property not present, return error NVDT_NO_PROP. */
    bool is_option;
    /** DT node to read from */
    const void **dt;
} nvdt_props_batch;

#if defined(__cplusplus)
}
#endif

#endif // INCLUDED_NVDT_TYPES_H