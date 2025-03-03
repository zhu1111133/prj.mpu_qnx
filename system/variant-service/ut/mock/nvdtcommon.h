/*
 * Copyright (c) 2015-2023, NVIDIA CORPORATION. All rights reserved.
 *
 * NVIDIA Corporation and its licensors retain all intellectual property
 * and proprietary rights in and to this software and related documentation
 * and any modifications thereto.  Any use, reproduction, disclosure or
 * distribution of this software and related documentation without an express
 * license agreement from NVIDIA Corporation is strictly prohibited.
 */

#ifndef INCLUDED_NVDTCOMMON_H
#define INCLUDED_NVDTCOMMON_H

#include <errno.h>
#include <stdbool.h>
#include "nvdt_types.h"

extern int nvdt_mock;

/** @defgroup nvdt_group NVDT Library API
 *
 * The NVDT library provides interfaces for retrieving device node data
 * and setting prod-settings node data to system register from DTB.
 * @ingroup qnx_lib_group
 * @{
 */

#if defined(__cplusplus)
extern "C"
{
#endif

/**
 * @brief Map all the base addresses in the "reg" properties of
 *      the given startnode and returns reg_base with their physical addresses,
 *      virtual addresses and sizes.
 *
 * @param[in] startnode Valid pointer to the node from where to start search.
 * @param[out] reg_base Pointer to the array to store list of base addresses.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_NO_PROP If "reg" property is not found.
 * - NVDT_INVALID If the argument node or reg tuple is invalid.
 * - NVDT_ERROR On other errors.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: PROCMGR_AID_MEM_PHYS
 * - API Group
 *   - Init: Yes
 *   - Runtime: No
 *   - De-Init: No
 */
nvdt_error nvdt_map_regs_with_node(const void *startnode,
    struct nvdt_base **reg_base);

/**
 * @brief Unmaps all the base addresses mapped by nvdt_map_regs_with_node()
 *
 * @param[in] reg_base Pointer to the list returned by nvdt_map_regs_with_node().
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_INVALID If the argument reg_base is invalid.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: No
 *   - De-Init: No
 */
nvdt_error nvdt_unmap_regs(struct nvdt_base **reg_base);

/**
 * @brief Get the string that contains error message for a given error code
 *
 * @param[in] err_num Error code.
 *
 * @return
 * - String that contains error message.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const char *nvdt_error_string(nvdt_error err_num);

/*****************************************************************
 * API FOR TEGRA PROD SETTINGS
 *****************************************************************/

/**
 * @brief Get the complete tegra_prod_list from the prod-settings node
 *
 * @param[in] nvdt_node Valid node pointer to get tegra_prod_list.
 * @param[out] tegra_prod_list Pointer to the tegra_prod_list.
 *          The value pointed by this arg is allocated
 *          with the size for the list.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_NO_NODE If there is no "prod-settings" node
 *              OR if it is disabled
 *              OR the node has no subnodes
 *              OR no valid subnode is found.
 * - NVDT_INVALID If tegra_prod_list is NULL
 *              OR prod_list count is out of range
 *              OR tuple cell format is invalid.
 * - NVDT_ERROR All other errors.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_prod_get_tegra_prod_list(const void *nvdt_node,
    struct nv_tegra_prod_list **tegra_prod_list);

/**
 * @brief Set all the tuples found with a given name from tegra_prod_list
 *        to system register
 *
 * @param[in] vbase Array of virtual bases.
 *     The address in the tuples is added to this base.
 * @param[in] num_vbase Number of base addresses in the array.
 * @param[in] name Name of the prod setting to set.
 * @param[in] tegra_prod_list Prod settings list.
 *
 * @return
 * - NVDT_SUCCESS On Success.
 * - NVDT_INVALID If arguments are invalid.
 * - NVDT_NO_NODE If it cannot find node have prod name.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_prod_set_by_name(const uintptr_t *vbase,
                uint32_t num_vbase, const char *name,
                const struct nv_tegra_prod_list *tegra_prod_list);

/**
 * @brief Set a tuple matching index, offset and mask from tegra_prod_list
 *        found with a given name to system register
 *
 * @param[in] vbase Array of virtual bases.
 *                  The address in the tuples is added to this base.
 * @param[in] num_vbase Number of base addresses in the array.
 * @param[in] name The name of tegra prod need to set.
 * @param[in] tegra_prod_list Prod settings list.
 * @param[in] index Index of base address.
 * @param[in] offset Offset of the register.
 * @param[in] mask Mask field on given register.
 *
 * @return
 * - NVDT_SUCCESS On Success.
 * - NVDT_INVALID If arguments are invalid.
 * - NVDT_NO_NODE If it cannot find node have prod name.
 * - NVDT_ERR_NOTFOUND If it cannot find tuple matched with index, offset & mask
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_prod_set_by_name_partially(const uintptr_t *vbase,
            uint32_t num_vbase, const char *name,
            const struct nv_tegra_prod_list *tegra_prod_list,
            uint32_t index, uint32_t offset, uint32_t mask);

/**
 * @brief Releases all the memory used by the prod-settings list
 *
 * @param[in] tegra_prod_list Pointer to the prod-settings list.
 *
 * @return
 * - NVDT_SUCCESS On Success.
 * - NVDT_INVALID If arguments are invalid.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_prod_release(struct nv_tegra_prod_list **tegra_prod_list);

/**
 * @brief Open and map initialized node entry list from shared buffer
 *
 * @param void
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_ERR_INTERNAL If it is failed at getting shared buffer.
 *
 * @pre None
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: No
 *   - De-Init: No
 */
nvdt_error nvdt_open(void)
{
    if(nvdt_mock == 10) return NVDT_NO_NODE;
    return NVDT_SUCCESS;
}

/**
 * @brief Unmap and close shared buffer mapped by nvdt_open()
 *
 * @param void
 *
 * @return
 * - void.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: No
 *   - De-Init: Yes
 */
void nvdt_close(void);

/**
 * @brief Get the region start address and size for a given node and index
 *
 * @param[in] nvdt_node Valid pointer to the node entry.
 * @param[in] index Index of the region to be queried.
 * @param[out] addr Pointer to store the start of the region.
 * @param[out] size Pointer to store the size of the region.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - -NVDT_ERR_BADOFFSET If nvdt_node, addr or size are null.
 * - -NVDT_ERR_BADSTRUCTURE If nvdt_node have no reg info.
 * - -NVDT_ERR_NOTFOUND If queried index doesn't exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_read_reg_prop_by_index(const void *nvdt_node, uint32_t index,
        uintptr_t *addr, size_t *size);

/**
 * @brief Get the pointer to subnode of a given name in the given node
 *      The node returned by this API is the first node
 *      that is encountered during tree traversal at first sub level.
 *      If the Device Tree has more than one node with the same name,
 *      the application should use the node name in conjunction
 *      with some other Device Tree property to find the intended node.
 *
 * @param[in] nvdt_node Valid pointer to the node entry whose subnode has
 *                      to be searched.
 * @param[in] name Name of the subnode to search.
 *
 * @return
 * - Pointer to the subnode on success.
 * - If nvdt_node is NULL, return root node of node entry list.
 * - NULL If queried name doesn't exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_get_subnode_by_name(const void *nvdt_node,
                                    const char *name);

/**
 * @brief Get the pointer to next subnode of a given subnode
 *
 * @param[in] nvdt_node Valid pointer to the node entry whose subnode has
 *                      to be searched.
 * @param[in] curr_child_node Pointer to the current child node.
 *
 * @return
 * - Pointer to the next subnode on success.
 * - NULL If the subnode with queried name doesn’t exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
void *nvdt_get_next_child_node(const void *parent_node,
                                const void *curr_child_node);

/**
 * @brief Get the count number of subnode in a given node
 *
 * @param[in] nvdt_node Valid pointer to the node entry in which subnode has
 *                      to be searched.
 *
 * @return
 * - The number of subnode.
 * - If nvdt_node is NULL, return the numer of subnode under root node
 * - 0 If there is no subnode of a given node.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
uint32_t nvdt_subnode_entry_count(const void *nvdt_node);

/**
 * @brief Get the index of a given string in the property mentioned
 *
 * @param[in] nvdt_node Valid pointer to the node entry whose subnode has
 *                      to be searched.
 * @param[in] prop_name Property name to look for the string.
 * @param[in] str_name String whose index needs to be returned.
 * @param[out] index Pointer to store the index to the string.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - -NVDT_ERR_NOTFOUND If string doesn't exist or other errors within
 *                      retrieving index with str_name.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_get_index_by_string(const void *nvdt_node, const char *prop_name,
                        const char *str_name, uint32_t *index);

/**
 * @brief Get the array of values from the property of a given name
 *
 * @param[in] nvdt_node Valid pointer to the node entry whose property
 *            has to be parsed.
 * @param[in] name Name of the property to read from.
 * @param[out] array_addr Pointer to the array to store values.
 * @param[in] array_size Size of the array to fill values.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_ERR_NOTFOUND If the property with the given name doesn't exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_read_prop_array_by_name(const void *nvdt_node, const char *name,
    uint32_t *array_addr, uint32_t array_size);

/**
 * @brief Get the phandle and clk_id of a given node and index
 *
 * @param[in] nvdt_node Valid pointer to the node entry.
 * @param[in] index Index of the clock entry to be queried.
 * @param[out] phandle Pointer to store the phandle of clock entry.
 * @param[out] clk_id Pointer to store the clk_id of the clock entry.
 *          If clk_id is present for the given index,
 *          it shall be read into this field else no update at parameter.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - -NVDT_ERR_NOTFOUND If queried index doesn't exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_read_clock_info_by_index(const void *nvdt_node, uint32_t index,
        uint32_t *phandle, uint32_t *clk_id);

/**
 * @brief Get the phandle and pcie controller id of a given node and index
 *
 * @param[in] nvdt_node Valid pointer to the node entry.
 * @param[in] index Index of the ctrl_id entry to be queried.
 * @param[out] phandle Pointer to store the phandle of ctrl_id entry.
 * @param[out] clk_id Pointer to store the ctrl_id of the ctrl_id entry.
 *          If ctrl_id is present for the given index,
 *          it is read into this field else no update at parameter.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - -NVDT_ERR_NOTFOUND If queried index doesn't exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_read_pcie_controller_id_info_by_index(const void *nvdt_node,
        uint32_t index, uint32_t *phandle, uint32_t *ctrl_id);

/**
 * @brief Return the phandle and reset info of a given node and index
 *
 * @param[in] nvdt_node Valid pointer to the node entry.
 * @param[in] index Index of the reset_info entry to be queried.
 * @param[out] phandle Pointer to store the phandle of reset_info entry.
 * @param[out] reset_info Pointer to store the reset_info
 *          of the reset_info entry.
 *          If reset_info is present for the given index,
 *          it is read into this field else no update at parameter.
 *
 * @return
 * - NVDT_SUCCESS On success
 * - -NVDT_ERR_NOTFOUND If queried index doesn't exist
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_read_reset_info_by_index(const void *nvdt_node, uint32_t index,
        uint32_t *phandle, uint32_t *reset_info);

/**
 * @brief Get the FDT offset of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to query offset.
 *
 * @return
 * - Valid offset value on success.
 * - -NVDT_ERR_BADOFFSET If there is no matching node with a given node.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_get_node_offset(const void *nvdt_node);

/**
 * @brief Find the node to have the given compatible string
 *        starting from a given node
 *        If multiple nodes have the given compatible string,
 *        return the nearest node from a given node.
 *
 * @param[in] startnode Valid pointer to the node to start searching from.
 *                      If startnode is NULL, start searching from root node
 * @param[in] compatible Compatible string to match.
 *                       It can have multiple entries separated by ":".
 *
 * @return
 * - Valid DT node on success
 * - NULL If there is no node with the compatible string
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_node_by_compatible(const void *startnode,
    const char *compatible);

/**
 * @brief Find the node of a given phandle
 *
 * @param[in] phandle Phandle to search for node.
 *
 * @return
 * - Pointer to the node with matching phandle on success.
 * - NULL If there is no node with matching phandle.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_node_by_phandle(uint32_t phandle);

/**
 * @brief Get the name of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get name.
 *
 * @return
 * - Name of a given node on success.
 * - NULL If queried name doesn't exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const char *nvdt_get_node_name(const void *nvdt_node);

/**
 * @brief Get the property of a given node and matching name
 *
 * If properties are integer,
 * they should be converted into little endian integer with nv_be_u32().
 *
 * @param[in] nvdt_node Valid pointer to the node to get the property of.
 * @param[in] name Name of the property to search for.
 * @param[out] lenp Pointer to store the property length.
 *
 * @return
 * - Pointer to store the property data on success.
 * - NULL If there is no matching property.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_node_get_prop(const void *nvdt_node,
    const char *name, uint32_t *lenp)
    {
        return "0";
    }

/**
 * @brief Get the phandle of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get phandle.
 *
 * @return
 * - Phandle of a given node on success.
 * - 0 If the node has no phandle or NULL at nvdt_node.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
uint32_t nvdt_phandle_by_node(const void *nvdt_node);

/**
 * @brief Get the parent node of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node of which parent node is queried.
 *
 * @return
 * - Pointer to the parent node of a given node on success.
 * - NULL If a given node has no parent node.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_get_parent_node(const void *nvdt_node);

/**
 * @brief Get the count of properties of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to count properties.
 *
 * @return
 * - Count of properties with a given node on success.
 * - 0 If a given node has no properties.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
uint32_t nvdt_node_props_count(const void *nvdt_node);

/**
 * @brief Get the first <address,size> tuple in "reg" property of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get <address,size>
 *            tuple in "reg" property.
 * @param[out] addr Pointer to store addresses in tuples.
 * @param[out] size Pointer to store sizes in tuples.
 *
 * @return
 * - NVDT_SUCCESS If the specified addr and/or size is read successfully.
 * - -NVDT_ERR_NOTFOUND If a given node have no "reg" property.
 *                      If addr or size are NULL.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_read_regs_by_node(const void *nvdt_node, uintptr_t *addr,
        uintptr_t *size);

/**
 * @brief Get the array value of a given prop name and index with a given node

 * @param[in] nvdt_node Valid pointer to the node to get property.
 * @param[in] name Name of the prop to locate.
 * @param[out] array_addr Pointer to store properties.
 * @param[in] array_size Number of elements in the array.
 * @param[in] index Starting index of array to read properties.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_ERR_NOTFOUND If the property have name does not exist.
 * - NVDT_INVALID If the array_size is bigger than property array
 *                in a given node or invalid parameter.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_read_prop_array_by_index(const void *nvdt_node, const char *name,
        uint32_t *array_addr, uint32_t array_size, uint32_t index);

/**
 * @brief Get <address, size> tuples from "reg" field of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get property.
 * @param[in] tupple_num The tupple number to read.
 * @param[out] addr Pointer to store the address field.
 *          This field should be large enough to store
 *          the address value of size (address-cells * 4) bytes.
 * @param[out] size Pointer to store the size field.
 *          This field should be large enough to store
 *          the size value of size (size-cells * 4) bytes.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_NULL_PTR If a given nvdt_node is NULL, tupple_num is 0, addr or size
 *                 is NULL.
 * - NVDT_NO_PROP If a given nvdt_node has no register tuple.
 * - NVDT_ERROR If there is other errors within
 *              retrieving register tuple data.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_get_reg_tupple_by_node(const void *nvdt_node,
    uint32_t tupple_num, uint32_t *addr, uint32_t *size);

/**
 * @brief Checks if property exist for a given node and property name
 *
 * @param[in] nvdt_node Valid pointer to the node under which property exist.
 * @param[in] name Name of the property to search for.
 *
 * @return
 * - true If property exist.
 * - false If property does not exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
bool nvdt_node_prop_exist(const void *nvdt_node, const char *name);

/**
 * @brief Get the pointer to a node at given path
 *
 * @param[in] path Path of the node to be searched.
 *          This path can be an absolute path (starting with '/') or
 *          it can be a path relative to an alias (does not start with '/').
 *          Path cannot exceed 250 characters.
 *
 * @return
 * - Pointer to the node at given path on success.
 * - NULL If the node with a given path doesn’t exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_get_node_by_path(const char *path)
{
    return nullptr;
}

/**
 * @brief Get the alias of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get the alias of.
 *
 * @return
 * - Alias string on success.
 * - NULL If node does not have an alias.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const char *nvdt_node_get_alias(const void *nvdt_node);

/**
 * @brief Get the id value encoded in alias of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get the alias of.
 * @param[out] id Id value encoded in alias.
 *
 * @return
 * - 0 On success.
 * - -1 If node does not have an alias or an id value encoded in it.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_node_get_id_from_alias(const void *nvdt_node, uint64_t *id);

/**
 * @brief Get the next node after a given node
 *
 * @param[in] nvdt_node Valid pointer to the node search for next node.
 *
 * @return
 * - Pointer to the next node after a given node on success.
 * - If nvdt_node is NULL, return root node.
 * - NULL If the next node does not exist.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const void *nvdt_next_node_entry(const void *nvdt_node);

/**
 * @brief Get the compatible of a given node
 *
 * @param[in] nvdt_node Valid pointer to the node to get compatible string.
 *
 * @return
 * - Pointer to the comaptible string.
 * - NULL If there is no compatible of a given node.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
const char *nvdt_get_compatible(const void *nvdt_node);

/**
 * @brief Checks if a given node is enabled
 *
 * If status property of node is “okay” or status property does not exist,
 * it assumes as enabled.
 * Otherwise, it assumes as disabled.
 *
 * @param[in] nvdt_node Valid pointer to the node to check status
 *
 * @return
 * - 1 If node is enabled.
 * - 0 If node is disabled.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
int32_t nvdt_node_is_status_okay(const void *nvdt_node);

/**
 * @brief Get the properties from given typed structure
 *
 * Parse all properties defined at typed structure nvdt_props_batch,
 * the integer typed data is converted with nv_be_u32().
 *
 * @param[in] count count of properties to read and store from props.
 * @param[in,out] props typed structure to store properties with nvdt_props_batch.
 *
 * @return
 * - NVDT_SUCCESS On success.
 * - NVDT_NULL_PTR If there is NULL node/property at nvdt_props_batch.
 * - NVDT_NO_PROP If there is mismatched property compare to cmp_str.
 * - NVDT_ERROR Otherwise.
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
nvdt_error nvdt_get_props_batch(uint32_t count, nvdt_props_batch* props);

/*****************************************************************
 * SOME COMMONLY USED FUNCTIONS WITH DT
 *****************************************************************/
/**
 * @brief Get the little endian integer from a given big endian integer
 *
 * @param[in] val Big endian 32bit unsigned integer.
 *
 * @return
 * - Little endian 32bit unsigned integer.
 *
 * @pre nvdt_open() shall be success
 *
 * @usage
 * - Allowed context for the API call
 *   - Thread-safe: Yes
 *     - N/A
 *   - Interrupt handler: Yes
 *   - Signal handler: Yes
 *   - Re-entrant: No
 *   - Async/Sync: Sync
 * - Required privileges: None
 * - API Group
 *   - Init: Yes
 *   - Runtime: Yes
 *   - De-Init: No
 */
uint32_t nv_be_u32(uint32_t val);

/** @} */

#if defined(__cplusplus)
}
#endif

#endif // INCLUDED_NVDTCOMMON_H