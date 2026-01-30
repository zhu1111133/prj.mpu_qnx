/**
 * @file: vio_mem.c
 * @
 * @NO{S09E05C01}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2019 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/
#ifdef __linux__
#include <asm/cacheflush.h>
#endif
#include "osal.h"
#include "vio_mem.h"
#include "vio_config.h"

#ifdef __QNX__
#include "ion_client.h"
#include "hb_mem_mgr.h"
#include "ion.h"
#endif

/**
 * Purpose: global point to struct ion_client
 * Value: NULL
 * Range: vio_mem.c
 * Attention: NA
 */
static struct ion_client *g_iclient;

static void free_vbuf(struct ion_client *iclient, struct ion_handle **ion_hdl,
	struct vbuf_info *info, u8 mmap, u32 is_contig);

struct vio_ion_priv {
	struct ion_handle *ion_hdl[HBN_LAYER_MAXIMUM][VIO_BUFFER_MAX_PLANES];
	struct ion_dma_buf_data ion_data[HBN_LAYER_MAXIMUM][VIO_BUFFER_MAX_PLANES];
};

#ifndef CONFIG_PCIE_HOBOT_EP_DEV_AI
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get ion client pointer;
 * @retval "!= NULL": success
 * @retval "== NULL": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason  SYSSW_V_8.7_02
struct ion_client *vio_get_ion_client(u32 dev_num)
{
	return g_iclient;
}
EXPORT_SYMBOL(vio_get_ion_client);
#endif

#ifdef ENABLE_QNX_SMMU
#define J6E_CIM0_BASE            0x37430000
#define J6E_CIM1_BASE            0x37630000
#define J6E_CIM4_BASE            0x37C30000
#define J6E_CIM_SIZE			 0x10000

#define J6E_ISP0_BASE			0x37440000
#define J6E_ISP1_BASE			0x37640000
#define J6E_ISP_SIZE			0x20000

#define J6E_PYM0_BASE			0x37470000
#define J6E_PYM1_BASE			0x37670000
#define J6E_PYM2_BASE			0x37C90000
#define J6E_PYM_SIZE			0x10000

#define J6E_YNR_BASE			0x37660000
#define J6E_YNR_SIZE			0x10000

#define J6E_STITCH_BASE			0x37c50000
#define J6E_STITCH_SIZE			0x10000

#define J6E_GDC_BASE			0x37C80000
#define J6E_GDC_SIZE			0x10000

#define J6E_IDU0_BASE			0X37e70000
#define J6E_IDU1_BASE			0X37e80000
#define J6E_IDU_BASE			0x10000

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Create ion client in probe;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_ion_create(void)
{
	s32 ret = 0;
	struct ion_device *hb_ion_dev = NULL;
	static u64 vio_smmu_client_dev_info[][2] = {
		{J6E_CIM0_BASE, J6E_CIM_SIZE},
		{J6E_CIM1_BASE, J6E_CIM_SIZE},
		{J6E_CIM4_BASE, J6E_CIM_SIZE},
		{J6E_ISP0_BASE, J6E_ISP_SIZE},
		{J6E_ISP1_BASE, J6E_ISP_SIZE},
		{J6E_PYM0_BASE, J6E_PYM_SIZE},
		{J6E_PYM1_BASE, J6E_PYM_SIZE},
		{J6E_PYM2_BASE, J6E_PYM_SIZE},
		{J6E_YNR_BASE, J6E_YNR_SIZE},
		{J6E_STITCH_BASE, J6E_STITCH_SIZE},
		{J6E_GDC_BASE, J6E_GDC_SIZE},
		{J6E_IDU0_BASE, J6E_IDU_BASE},
		{J6E_IDU1_BASE, J6E_IDU_BASE},
	};
	static struct smmu_client *g_smmu_client;

	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev == NULL) {
		vio_err("%s: hb_ion_dev is null.\n", __func__);
		return -EFAULT;
	}

	size_t smmu_size = sizeof(vio_smmu_client_dev_info) / sizeof(vio_smmu_client_dev_info[0]);
	g_smmu_client = smmu_client_create(vio_smmu_client_dev_info, \
		(u32)smmu_size, HOBOT_SMMU_STATIC_MAPPING);
	if (IS_ERR_OR_NULL(g_smmu_client)) {
		vio_err("%s: smmu client create failed.\n", __func__);
		osal_free(hb_ion_dev);
		return -EFAULT;
	}

	struct smmu_fixed_map_entry fixed_entry[] = {
		{
			.fixed_vaddr = 0x20000000,
			.fixed_paddr = 0x400000000,
			.mapping_len = 0x68000000,
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
		{
			.fixed_vaddr = 0x90000000,
			.fixed_paddr = 0x800000000,
			.mapping_len = 0x50000000,
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			.iommu_port = IOMMU_READ | IOMMU_WRITE,
		},
	};

	ret = g_smmu_client->smmu_fixed_map(g_smmu_client, fixed_entry, sizeof(fixed_entry) / sizeof(fixed_entry[0]));
	if (ret < 0) {
		vio_err("%s: smmu fixed map failed, %d.\n", __func__, ret);
		smmu_client_destroy(g_smmu_client);
		osal_free(hb_ion_dev);
		return -EFAULT;
	}

	if (g_iclient == NULL) {
		g_iclient = ion_client_create(hb_ion_dev, "vio_driver_ion");
		if (IS_ERR((void *)g_iclient)) {
			vio_err("%s: ion client create failed.\n", __func__);
			smmu_client_destroy(g_smmu_client);
			osal_free(hb_ion_dev);
			return -EFAULT;
		}
		g_iclient->smmu = g_smmu_client;
	}
	osal_free(hb_ion_dev);

	return ret;
}
#else
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Create ion client in probe;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_ion_create(void)
{
	s32 ret = 0;
	struct ion_device *hb_ion_dev = NULL;

	hb_ion_dev = hobot_ion_get_ion_device();
	if (hb_ion_dev == NULL) {
		vio_err("%s: hb_ion_dev is null.\n", __func__);
		return -EFAULT;
	}

	if (g_iclient == NULL) {
		g_iclient = ion_client_create(hb_ion_dev, "vio_driver_ion");
		if (IS_ERR((void *)g_iclient)) {
			vio_err("%s: ion client create failed.\n", __func__);
			ret = -EFAULT;
		}
	}

	return ret;
}
#endif
/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free ion client;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void vio_ion_destroy(void)
{
	ion_client_destroy(g_iclient);
	g_iclient = NULL;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Alloc one buffer layer in vio frame by ion;
 * @param[in] *info: piont to struct vbuf_info instance;
 * @param[in] ionFlags: ion flag;
 * @param[in] mmap: 1 means map virsual address, 0 means ummap;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] **ion_hdl: store ion handle pointer;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
static s32 alloc_vbuf(struct ion_client *iclient, struct ion_handle **ion_hdl,
	struct vbuf_info *info, u32 ionHeapMask,
	u32 ionFlags, u8 mmap, u8 is_contig)
{
	s32 ret = 0;
	u32 i, j;
	size_t size, planeSize;
	u32 plane_count;
	struct vbuf_attr *buf_attr;

	if (info->planeSize[VIO_META_PLANE] > 0u) {
		ion_hdl[VIO_META_PLANE] = ion_alloc(iclient,
			info->planeSize[VIO_META_PLANE], PAGE_SIZE,
			ionHeapMask, ionFlags);
		if (IS_ERR(ion_hdl[VIO_META_PLANE])) {
			vio_err("%s: metadata buf failed\n", __func__);
			return -EFAULT;
		}
		ret = ion_phys(iclient, ion_hdl[VIO_META_PLANE]->id,
			&info->paddr[VIO_META_PLANE], (size_t*)&info->planeSize[VIO_META_PLANE]);
		if (ret != 0) {
			vio_err("%s: meta ion_phys failed, ret = %d\n", __func__, ret);
			ion_free(iclient, ion_hdl[VIO_META_PLANE]);
			return -EFAULT;
		}

		info->share_id[VIO_META_PLANE] = ion_hdl[VIO_META_PLANE]->share_id;
		//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
		info->addr[VIO_META_PLANE] = ion_map_kernel(iclient, ion_hdl[VIO_META_PLANE]);
	}

	buf_attr = &info->buf_attr;
	plane_count = buf_attr->planecount;
	if (is_contig == 1u) {
		planeSize = info->planeSize[0];
		for (i = 1u; i < plane_count; i++)
			info->planeSize[0] += info->planeSize[i];
		plane_count = 1u;
	}

	for (i = 0; i < plane_count; i++) {
		ion_hdl[i] = ion_alloc(iclient,
					info->planeSize[i], PAGE_SIZE,
					ionHeapMask, ionFlags);
		if (IS_ERR(ion_hdl[i])) {
			vio_err("%s: failed\n", __func__);
			for (j = 0u; j < i; j++)
				ion_free(iclient, ion_hdl[j]);

			if (ion_hdl[VIO_META_PLANE] != NULL)
				ion_free(iclient, ion_hdl[VIO_META_PLANE]);
			return -EFAULT;
		}
		size = info->planeSize[i];
		info->share_id[i] = ion_hdl[i]->share_id;
		ret = ion_phys(iclient, ion_hdl[i]->id, &info->paddr[i], &size);
		if (ret != 0) {
			vio_err("%s: ion_phys failed, ret = %d\n", __func__, ret);
			for (j = 0u; j < i; j++)
				ion_free(iclient, ion_hdl[j]);

			if (ion_hdl[VIO_META_PLANE] != NULL)
				ion_free(iclient, ion_hdl[VIO_META_PLANE]);
			return -EFAULT;
		}

		if (mmap == 1u)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
			info->addr[i] = ion_map_kernel(iclient, ion_hdl[i]);

		vio_dbg("%s: paddr[%d] = 0x%llx addr[%d] = 0x%pK reqsize = %lld, active size = %ld\n",/*PRQA S 0685,1294*/
				__func__, i, info->paddr[i], i, info->addr[i], info->planeSize[i], size);
	}

	if (is_contig == 1u) {
		info->planeSize[0] = planeSize;
		for (i = 1u; i < buf_attr->planecount; i++) {
			info->paddr[i] = info->paddr[i - 1u] + info->planeSize[i - 1u];
			if (mmap == 1u)
				//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS],	## violation reason SYSSW_V_18.4_01
				info->addr[i] = info->addr[i - 1u] + info->planeSize[i - 1u];
		}
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Check whether vio buffer information is valid or not;
 * @param[in] *buffer: point to struct vio_buffer instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static s32 vio_buffer_check(struct vio_buffer *vbuf)
{
	u32 i, j;
	struct vbuf_group_info *vgroup_info;
	struct vbuf_attr *buf_attr;

	vgroup_info = &vbuf->vgroup_info;
	if (vgroup_info->bit_map == 0u) {
		vio_err("[F%d] %s: invalid parameter bitmap = 0\n",
			vgroup_info->index, __func__);
		return -EFAULT;
	}

	for (i = 0u; i < HBN_LAYER_MAXIMUM; i++) {
		if ((((u32)1u << i) & vgroup_info->bit_map) == 0u)
			continue;

		buf_attr = &vgroup_info->info[i].buf_attr;
		if (buf_attr->planecount >= VIO_BUFFER_MAX_PLANES
			|| buf_attr->planecount == 0u) {
			vio_err("[F%d] %s: L%d invalid parameter plane count %d\n",
				vgroup_info->index, __func__, i, buf_attr->planecount);
			return -EFAULT;
		}

		for (j = 0u; j < buf_attr->planecount; j++) {
			if (vgroup_info->info[i].planeSize[j] == 0u) {
				vio_err("[F%d] %s: L%d P%d invalid parameter plansize = 0\n",
					vgroup_info->index, __func__, i, j);
				return -EFAULT;
			}
		}
	}

	return 0;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Alloc all buffer layers in vio frame by ion;
 * @param[in] *buffer: point to struct vio_buffer instance;
 * @param[in] buf_type_mask: buffer type;
 * @param[in] mmap: 1 means map virsual address, 0 means ummap;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_ion_alloc(struct vio_buffer *vbuf)
{
	s32 ret = 0;
	u32 i, j;
	u32 m_ionFlags, m_ionHeapMask;
	s32 port;
	struct ion_client *iclient;
	struct vbuf_group_info *vgroup_info;
	struct vio_ion_priv *ion_priv;

	if (vbuf == NULL) {
		vio_err("%s: vbuf is NULL\n", __func__);
		return -EFAULT;
	}

	if (vbuf->ion_alloced == 1u)
		return ret;

	ret = vio_buffer_check(vbuf);
	if (ret < 0)
		return ret;

	vbuf->ion_priv = osal_kzalloc(sizeof(struct vio_ion_priv), OSAL_KMALLOC_ATOMIC);
	if (vbuf->ion_priv == NULL) {
		vio_err("%s: ion_priv osal_kzalloc failed\n", __func__);
		return -ENOMEM;
	}

	iclient = vio_get_ion_client(vbuf->vgroup_info.dev_num);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	ion_priv = (struct vio_ion_priv *)vbuf->ion_priv;
	vgroup_info = &vbuf->vgroup_info;
	m_ionFlags = hbmem_flag_to_ion_flag(vgroup_info->flags, &m_ionHeapMask, &port);
	if (vgroup_info->vbuf_type_mask != 0u)
		m_ionFlags = (m_ionFlags & (~(VIO_ION_MEM_TYPE_MASK << VIO_ION_MEM_TYPE_BIT_SHIFT)))
						| (vgroup_info->vbuf_type_mask << VIO_ION_MEM_TYPE_BIT_SHIFT);

#ifdef __QNX__
	m_ionHeapMask = ION_HEAP_CMA_RESERVED_MASK;
#else
	m_ionHeapMask = ION_HEAP_TYPE_CMA_RESERVED_MASK;
#endif

	if (vbuf->ion_cached == 1u)
		m_ionFlags |= (u32)ION_FLAG_CACHED | (u32)ION_FLAG_CACHED_NEEDS_SYNC;

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if (((u32)1u << i & vgroup_info->bit_map) == 0u)
			continue;

		ret = alloc_vbuf(iclient, ion_priv->ion_hdl[i],
				&vgroup_info->info[i], m_ionHeapMask, m_ionFlags,
				vbuf->ion_mmap, (u8)vgroup_info->is_contig);
		if (ret < 0) {
			vio_err("[F%d] %s: L%d failed\n", vgroup_info->index, __func__, i);
			for (j = 0u; j < i; j++) {
				if (((u32)1u << j & vgroup_info->bit_map) == 0u)
					continue;
				free_vbuf(iclient, ion_priv->ion_hdl[j],
					&vgroup_info->info[j], vbuf->ion_mmap, vgroup_info->is_contig);
			}
			osal_kfree(vbuf->ion_priv);
			vbuf->ion_priv = NULL;
			return ret;
		}

		if (vgroup_info->metadata_en == 1u && vbuf->metadata == NULL)
			vbuf->metadata = vgroup_info->info[i].addr[VIO_META_PLANE];
		vio_dbg("[F%d] %s: [L%d] done", vgroup_info->index, __func__, i);/*PRQA S 0685,1294*/
	}

	vbuf->ion_alloced = 1;
	vio_dbg("%s: m_ionFlags = 0x%x", __func__, m_ionFlags);/*PRQA S 0685,1294*/

	return ret;
}
EXPORT_SYMBOL(vio_ion_alloc);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Sync cache data to ddr;
 * @param[in] *buffer: point to struct vio_buffer instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
void vio_ion_sync_for_device(const struct vio_buffer *vbuf)
{
	u32 i, j;
	u64 paddr;
	u32 plane_count;
	size_t length;
	const struct vbuf_group_info *vgroup_info;
#if defined(__linux__)
	struct device dev = {0};
#endif

	vgroup_info = &vbuf->vgroup_info;
	if (vbuf->ion_cachesync == 1u) {
		for (i = 0u; i < HBN_LAYER_MAXIMUM; i++) {
			if ((((u32)1u << i) & vgroup_info->bit_map) == 0u)
				continue;
			plane_count = vgroup_info->info[i].buf_attr.planecount;
			if (vgroup_info->is_contig)
				plane_count = 1u;

			for (j = 0u; j < plane_count; j++) {
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				paddr = vgroup_info->info[i].paddr[j];
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				length =vgroup_info->info[i].planeSize[j];
#if defined(__linux__)
				dma_sync_single_for_device(&dev, paddr, length, DMA_TO_DEVICE);
#elif defined(__QNX__)
				// FIXME
#endif
			}
			vio_dbg("%s\n", __func__);/*PRQA S 0685,1294*/
		}
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Sync ddr data to cache;
 * @param[in] *buffer: point to struct vio_buffer instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
void vio_ion_sync_for_cpu(const struct vio_buffer *vbuf)
{
	u32 i, j;
	u64 paddr;
	u32 plane_count;
	size_t length;
	const struct vbuf_group_info *vgroup_info;
#if defined(__linux__)
	struct device dev = {0};
#endif

	vgroup_info = &vbuf->vgroup_info;
	if (vbuf->ion_cachesync == 1u) {
		for (i = 0u; i < HBN_LAYER_MAXIMUM; i++) {
			if ((((u32)1u << i) & vgroup_info->bit_map) == 0u)
				continue;

			plane_count = vgroup_info->info[i].buf_attr.planecount;
			if (vgroup_info->is_contig)
				plane_count = 1u;

			for (j = 0u; j < plane_count; j++) {
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				paddr = vgroup_info->info[i].paddr[j];
				//coverity[misra_c_2012_rule_2_2_violation:SUPPRESS], ## violation reason SYSSW_V_2.2_01
				length =vgroup_info->info[i].planeSize[j];
#if defined(__linux__)
				dma_sync_single_for_device(&dev, paddr, length, DMA_FROM_DEVICE);
#elif defined(__QNX__)
				// FIXME
#endif
			}
			vio_dbg("%s\n", __func__);/*PRQA S 0685,1294*/
		}
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Transfer ion share id to ion handle instance;
 * @param[in] *ion_id: ion share id
 * @param[in] plane_num: plane count;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] **ion_handle: store ion handle pointer;
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static s32 vio_ion_handle_by_id(struct ion_client *iclient,
	struct ion_handle **ion_hdl, s32 *ion_id, u32 plane_num)
{
	u32 i, j;
	s32 ret = 0;

	for (i = 0; i < plane_num; i++) {
		if (ion_hdl[i] != NULL) {
			vio_warn("%s: ion_handle[%d] != NULL, ignore import", __func__, i);
			continue;
		}
		ion_hdl[i] = ion_import_dma_buf_with_shareid(iclient, ion_id[i]);
		if (IS_ERR(ion_hdl[i])) {
			vio_err("%s failed ion_fd[%d] %d\n", __func__, i, ion_id[i]);
			for (j = 0u; j < i; j++)
				ion_free(iclient, ion_hdl[j]);
			ret = -EFAULT;
			break;
		}
		vio_dbg("%s: fd[%d] %d ion_handle[%d] 0x%pK\n", __func__, i, ion_id[i], i, ion_hdl[i]);
	}

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free alloced ion buffer of one layer in vio frame instance;
 * @param[in] *info: piont to struct vbuf_info instance;
 * @param[in] **ion_hdl: point to struct ion_handle array;
 * @param[in] mmap:1 means mapped, 0 means ummapped;
 * @retval {*}
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
static void free_vbuf(struct ion_client *iclient, struct ion_handle **ion_hdl,
	struct vbuf_info *info, u8 mmap, u32 is_contig)
{
	u32 i;
	u32 plane_count;
	struct vbuf_attr *buf_attr;

	buf_attr = &info->buf_attr;
	plane_count = buf_attr->planecount;
	if (is_contig == 1u)
		plane_count = 1;

	for (i = 0; i < plane_count; i++) {
		if (ion_hdl[i] != NULL) {
			if (mmap == 1u)
				ion_unmap_kernel(iclient, ion_hdl[i]);
			ion_free(iclient, ion_hdl[i]);
			ion_hdl[i] = NULL;
		}
	}

	if (ion_hdl[VIO_META_PLANE] != NULL) {
		ion_unmap_kernel(iclient, ion_hdl[VIO_META_PLANE]);
		ion_free(iclient, ion_hdl[VIO_META_PLANE]);
		ion_hdl[VIO_META_PLANE] = NULL;
	}
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Get ion handle by ion id and store ion handle in vio frame instance;
 * @param[in] *vbuf: point to struct vio_buffer instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
s32 vio_handle_ext_buffer(struct vio_buffer *vbuf)
{
	s32 ret = 0;
	u32 i, j;
	u32 plane_count;
	struct vbuf_group_info *vgroup_info;
	struct vio_ion_priv *ion_priv;
	struct ion_client *iclient;

	if (vbuf->ion_priv == NULL) {
		vbuf->ion_priv = osal_kzalloc(sizeof(struct vio_ion_priv), OSAL_KMALLOC_ATOMIC);
		if (vbuf->ion_priv == NULL) {
			vio_err("%s: ion_priv osal_kzalloc failed\n", __func__);
			return -ENOMEM;
		}
	}

	iclient = vio_get_ion_client(vbuf->vgroup_info.dev_num);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	ion_priv = (struct vio_ion_priv *)vbuf->ion_priv;
	vgroup_info = &vbuf->vgroup_info;
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if (((u32)1u << i & vgroup_info->bit_map) == 0u)
			continue;

		plane_count = vgroup_info->info[i].buf_attr.planecount;
		if (vgroup_info->is_contig == 1u)
			plane_count = 1;

		ret = vio_ion_handle_by_id(iclient, ion_priv->ion_hdl[i],
			vgroup_info->info[i].share_id, plane_count);
		if (ret < 0) {
			vio_err("[F%d] %s: L%d failed ret %d\n", vgroup_info->index, __func__, i, ret);
			for (j = 0u; j < i; j++) {
				if (((u32)1u << j & vgroup_info->bit_map) == 0u)
					continue;
				free_vbuf(iclient, ion_priv->ion_hdl[j],
					&vgroup_info->info[j], 0, vgroup_info->is_contig);
			}
			osal_kfree(vbuf->ion_priv);
			vbuf->ion_priv = NULL;
			return ret;
		}
	}
	vbuf->ion_alloced = 1u;
	vio_dbg("[F%d] %s: bit_map 0x%x done\n", vgroup_info->index, __func__, vgroup_info->bit_map);

	return ret;
}

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Free all alloced ion buffer in vio frame instance;
 * @param[in] *vbuf: point to struct vio_buffer instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_ion_free(struct vio_buffer *vbuf)
{
	u32 i;
	struct vbuf_group_info *vgroup_info;
	struct vio_ion_priv *ion_priv;
	struct ion_client *iclient;

	if (vbuf == NULL) {
		vio_err("%s: vbuf is NULL\n", __func__);
		return;
	}

	if (vbuf->ion_alloced == 0u) {
		vio_dbg("%s: vio buffer not alloc or already free\n", __func__);
		return;
	}

	iclient = vio_get_ion_client(vbuf->vgroup_info.dev_num);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	ion_priv = (struct vio_ion_priv *)vbuf->ion_priv;
	vgroup_info = &vbuf->vgroup_info;
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((((u32)1u << i) & vgroup_info->bit_map) == 0u)
			continue;
		free_vbuf(iclient, ion_priv->ion_hdl[i],
			&vgroup_info->info[i], vbuf->ion_mmap, vgroup_info->is_contig);
		vio_dbg("[F%d] %s: L%d free done\n", vgroup_info->index,  __func__, i);/*PRQA S 0685,1294*/
	}
	osal_kfree(vbuf->ion_priv);
	vbuf->ion_priv = NULL;
	vbuf->ion_alloced = 0;
	vbuf->ion_cached = 0;
	vbuf->ion_mmap = 0;
	vio_dbg("[F%d] %s: done\n", vgroup_info->index,  __func__);/*PRQA S 0685,1294*/
}
EXPORT_SYMBOL(vio_ion_free);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Iommu map vio_buffer
 * @param[in] *iommu_dev: point to structe device instance;
 * @param[in] *vbuf: point to struct vio_buffer instance;
 * @retval "= 0": success
 * @retval "< 0": failure
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS]
s32 vio_iommu_map(void *iommu_dev, struct vio_buffer *vbuf)
{
	s32 ret = 0;
	u32 i, j, k;
	u32 plane_count;
	struct vbuf_group_info *vgroup_info;
	struct vbuf_attr *buf_attr;
	struct vio_ion_priv *ion_priv;
	struct ion_client *iclient;

	if (vbuf == NULL) {
		vio_err("%s: vbuf is NULL\n", __func__);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (vbuf->ion_alloced == 0u) {
		vio_err("%s: vio buffer not alloc or free\n", __func__);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	if (vbuf->ion_iommu_map == 1u) {
		vio_err("%s: vio buffer double iommu map\n", __func__);
		ret = -EFAULT;
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
		goto err;
	}

	iclient = vio_get_ion_client(vbuf->vgroup_info.dev_num);
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	ion_priv = (struct vio_ion_priv *)vbuf->ion_priv;
	vgroup_info = &vbuf->vgroup_info;
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if (((u32)1u << i & vgroup_info->bit_map) == 0u)
			continue;
		buf_attr = &vgroup_info->info[i].buf_attr;
		plane_count = buf_attr->planecount;
		if (vgroup_info->is_contig == 1u)
			plane_count = 1;

		for (j = 0u; j < plane_count; j++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
			ret = ion_iommu_map_ion_handle(iommu_dev, &ion_priv->ion_data[i][j],
								iclient, ion_priv->ion_hdl[i][j],
								//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS],  ## violation reason SYSSW_V_10.1_01
								IOMMU_READ | IOMMU_WRITE);
			if (ret < 0) {
				vio_err("[F%d] %s: Failed to map ion handle.", vgroup_info->index, __func__);
				for (k = 0u; k < j; k++)
					//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
					ion_iommu_unmap_ion_handle(iommu_dev, &ion_priv->ion_data[i][k]);
				//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS],  ## violation reason SYSSW_V_15.1_01
				goto unmap;
			}

			vbuf->iommu_paddr[i][j] = (u32)ion_priv->ion_data[i][j].dma_addr;
			vio_dbg("[F%d] %s: phaddr = 0x%llx, map_addr 0x%llx\n", vgroup_info->index,
					__func__, vgroup_info->info[i].paddr[j], ion_priv->ion_data[i][j].dma_addr);
		}

		if (vgroup_info->is_contig == 1u) {
			for (j = 1u; j < buf_attr->planecount; j++) {
				vbuf->iommu_paddr[i][j] = vbuf->iommu_paddr[i][j - 1u] +
					(u32)vgroup_info->info[i].planeSize[j - 1u];
			}
		}
	}
	vbuf->ion_iommu_map = 1;

	return ret;
unmap:
	for (k = 0u; k < i; k++) {
		if (((u32)1u << k & vgroup_info->bit_map) == 0u)
			continue;
		buf_attr = &vgroup_info->info[k].buf_attr;
		plane_count = buf_attr->planecount;
		if (vgroup_info->is_contig)
			plane_count = 1;
		for (j = 0u; j < plane_count; j++)
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
			ion_iommu_unmap_ion_handle(iommu_dev, &ion_priv->ion_data[k][j]);
	}
err:
	return ret;
}
EXPORT_SYMBOL(vio_iommu_map);/*PRQA S 0605,0307*/

/**
 * @NO{S09E05C01}
 * @ASIL{B}
 * @brief Iommu ummap vio_buffer
 * @param[in] *iommu_dev: point to structe device instance;
 * @param[in] *buffer: point to struct vio_buffer instance;
 * @retval None
 * @param[out] None
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void vio_iommu_unmap(void *iommu_dev, struct vio_buffer *vbuf)
{
	u32 i, j;
	u32 plane_count;
	struct vbuf_group_info *vgroup_info;
	struct vbuf_attr *buf_attr;
	struct vio_ion_priv *ion_priv;

	if (vbuf == NULL) {
		vio_err("%s: vbuf is NULL\n", __func__);
		return;
	}

	if (vbuf->ion_alloced == 0u) {
		vio_dbg("%s: vio buffer not alloc or free\n", __func__);
		return;
	}

	if (vbuf->ion_iommu_map == 0u) {
		vio_dbg("%s: vio buffer not iommu map\n", __func__);
		return;
	}

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
	ion_priv = (struct vio_ion_priv *)vbuf->ion_priv;
	vgroup_info = &vbuf->vgroup_info;
	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((((u32)1u << i) & vgroup_info->bit_map) == 0u)
			continue;
		buf_attr = &vgroup_info->info[i].buf_attr;
		plane_count = buf_attr->planecount;
		if (vgroup_info->is_contig)
			plane_count = 1u;

		for (j = 0u; j < plane_count; j++) {
			//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS],  ## violation reason SYSSW_V_11.5_02
			ion_iommu_unmap_ion_handle(iommu_dev, &ion_priv->ion_data[i][j]);
			vio_dbg("%s: iommu_addr 0x%x iommu unmap done\n", __func__, vbuf->iommu_paddr[i][j]);
		}
	}
	vbuf->ion_iommu_map = 0;
}
EXPORT_SYMBOL(vio_iommu_unmap);/*PRQA S 0605,0307*/
