#include <common.h>
#include <dm.h>
#include <fdtdec.h>
#include <mapmem.h>
#include <asm/io.h>
// #include <libfdt.h>
#include <lantinhv_dump.h>

static int32_t lantinhv_log_parse(struct lantinhv_log_cfg *cfg)
{
	const void *fdt = gd->fdt_blob;
	int node, region_node;
	fdt_addr_t base_addr;
	fdt_size_t region_size;
	u32 val;

	node = fdt_node_offset_by_compatible(fdt, -1, "hobot,lantinhv_log");
	if (node < 0) {
		printf("Failed to find lantinhv_log node\n");
		return -1;
	}

	region_node = fdtdec_lookup_phandle(fdt, node, "memory-region");
	if (region_node < 0) {
		printf("Failed to find memory-region\n");
		return -1;
	}

	base_addr = fdtdec_get_addr_size_auto_noparent(
					fdt, region_node, "reg", 0, &region_size, false);
	if (base_addr == FDT_ADDR_T_NONE) {
		printf("Failed to get memory-region base/size\n");
		return -EINVAL;
	}

	cfg->base = base_addr;
	cfg->size = region_size;

	val = fdtdec_get_uint(fdt, node, "log_shm_offset", ~0U);
	if (val == ~0U) {
		printf("Failed to parse log_server_shm_offset\n");
		return -1;
	}
	cfg->log_paddr = cfg->base + val;

	val = fdtdec_get_uint(fdt, node, "log_shm_size", ~0U);
	if (val == ~0U) {
		printf("Failed to parse log_server_shm_size\n");
		return -1;
	}
	cfg->log_size = val;

	val = fdtdec_get_uint(fdt, node, "vcpu_context_shm_offset", ~0U);
	if (val == ~0U) {
		printf("Failed to parse vcpu_context_shm_offset\n");
		return -1;
	}
	cfg->vcpu_context_paddr = cfg->base + val;

	val = fdtdec_get_uint(fdt, node, "vcpu_context_shm_size", ~0U);
	if (val == ~0U) {
		printf("Failed to parse vcpu_context_shm_size\n");
		return -1;
	}
	cfg->vcpu_context_size = val;

	printf("lantinhv resrved: base=0x%llx size=0x%llx\n", cfg->base, cfg->size);
	printf("lantinhv log: paddr=0x%llx size=0x%x\n", cfg->log_paddr, cfg->log_size);
	printf("lantinhv vm vcpu context: paddr=0x%llx size=0x%x\n", cfg->vcpu_context_paddr,
                cfg->vcpu_context_size);

	return 0;
}

static struct lantinhv_log_cfg log_cfg = {0};

int32_t lantinhv_dump_get_vcpu_context(uint8_t **buf_addr, uint32_t *len)
{
	int err;

	if (log_cfg.base == 0ULL) {
		err = lantinhv_log_parse(&log_cfg);
		if (err) {
			printf("Failed to parse lantinhv log dts cfg\n");
			return -1;
		}
	}

	*buf_addr = (uint8_t *)log_cfg.vcpu_context_paddr;
	*len = (uint32_t)log_cfg.vcpu_context_size;

	return 0;
}

int32_t lantinhv_dump_get_log(uint8_t **buf_addr, uint32_t *len)
{
	int err;

	if (log_cfg.base == 0ULL) {
		err = lantinhv_log_parse(&log_cfg);
		if (err) {
			printf("Failed to parse lantinhv log dts cfg\n");
			return -1;
		}
	}

	*buf_addr = (uint8_t *)log_cfg.log_paddr;
	*len = (uint32_t)log_cfg.log_size;

	return 0;
}
