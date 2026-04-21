#include <errno.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>

#include "osal.h"
#include "hb_mem_log.h"
#include "ion.h"


#define TAG "[HbmemServer]"

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hb_mem_cache_flush(struct ion_client *client, struct ion_phy_data *custom)
{
	int32_t ret = 0;
	struct ion_handle *handle;
    void *vaddr = NULL;

	MEMLOG(TRACE, "%s <%s:%d> phys=0x%llx, len=%llu [+]\n", TAG, __FUNCTION__, __LINE__,
		custom->paddr, custom->len);

	handle = ion_handle_get_by_id(client, (int32_t)custom->handle);
	if (IS_ERR(handle)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find ion handle(%ld).\n", TAG, __FUNCTION__, __LINE__, PTR_ERR(handle));
		ret = (int32_t)PTR_ERR(handle);
	} else {
		if ((handle->buffer->flags & (uint64_t)ION_FLAG_CACHED) == 0UL) {
			MEMLOG(WARN, "%s <%s:%d> Buffer is non-cached.\n", TAG, __FUNCTION__, __LINE__);
		} else if ((custom->paddr < handle->buffer->priv_phys) ||
			(custom->paddr >= (handle->buffer->priv_phys + handle->buffer->size)) ||
			((custom->paddr + custom->len - 1ULL) < handle->buffer->priv_phys) ||
			((custom->paddr + custom->len - 1ULL) >= (handle->buffer->priv_phys + handle->buffer->size))) {
			MEMLOG(ERR, "%s <%s:%d> Invalid paddr=0x%lx and len=%lu. " "Correct range is paddr=0x%lx and len=%lu\n",
				TAG, __FUNCTION__, __LINE__, custom->paddr, custom->len, handle->buffer->priv_phys, handle->buffer->size);
			ret = -EINVAL;
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
            vaddr = handle->buffer->vaddr + (custom->paddr - handle->buffer->priv_phys);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			CACHE_FLUSH(&client->dev->cinfo, vaddr, custom->paddr, custom->len);
		}
		ion_handle_put(handle);
	}

	MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __FUNCTION__, __LINE__);

	return ret;
}

//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t hb_mem_cache_invalidate(struct ion_client *client, struct ion_phy_data *custom)
{
	int32_t ret = 0;
	struct ion_handle *handle;
    void *vaddr = NULL;

	MEMLOG(TRACE, "%s <%s:%d> phys=0x%llx, len=%llu [+]\n", TAG, __FUNCTION__, __LINE__,
		custom->paddr, custom->len);

	handle = ion_handle_get_by_id(client, (int32_t)custom->handle);
	if (IS_ERR(handle)) {
		MEMLOG(ERR, "%s <%s:%d> Fail to find ion handle(%ld).\n", TAG, __FUNCTION__, __LINE__, PTR_ERR(handle));
		ret = (int32_t)PTR_ERR(handle);
	} else {
		if ((handle->buffer->flags & (uint64_t)ION_FLAG_CACHED) == 0UL) {
			MEMLOG(WARN, "%s <%s:%d> Buffer is non-cached.\n", TAG, __FUNCTION__, __LINE__);
		} else if ((custom->paddr < handle->buffer->priv_phys) ||
			(custom->paddr >= (handle->buffer->priv_phys + handle->buffer->size)) ||
			((custom->paddr + custom->len - 1ULL) < handle->buffer->priv_phys) ||
			((custom->paddr + custom->len - 1ULL) >= (handle->buffer->priv_phys + handle->buffer->size))) {
			MEMLOG(ERR, "%s <%s:%d> Invalid paddr=0x%lx and len=%lu. " "Correct range is paddr=0x%lx and len=%lu\n",
				TAG, __FUNCTION__, __LINE__, custom->paddr, custom->len, handle->buffer->priv_phys, handle->buffer->size);
			ret = -EINVAL;
		} else {
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
            vaddr = handle->buffer->vaddr + (custom->paddr - handle->buffer->priv_phys);
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
			CACHE_INVAL(&client->dev->cinfo, vaddr, custom->paddr, custom->len);
		}
		ion_handle_put(handle);
	}

	MEMLOG(TRACE, "%s <%s:%d> [-]\n", TAG, __FUNCTION__, __LINE__);

	return ret;
}
