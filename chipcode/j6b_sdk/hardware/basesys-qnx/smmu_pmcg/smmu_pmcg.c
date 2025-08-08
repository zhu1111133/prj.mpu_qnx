#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>
//#include <err.h>
#include <debugfs.h>

#include "osal.h"
#include "smmu_pmcg.h"

//CD -- client driver
#define CDTAG "[SMMU_PMCG]"

#define SMMU_PMCG_EVCNTR0               0x0
#define SMMU_PMCG_EVCNTR(n, stride)     (SMMU_PMCG_EVCNTR0 + (n) * (stride))
#define SMMU_PMCG_EVTYPER0              0x400
#define SMMU_PMCG_EVTYPER(n)            (SMMU_PMCG_EVTYPER0 + (n) * 4)
#define SMMU_PMCG_SID_SPAN_SHIFT        29
#define SMMU_PMCG_SMR0                  0xA00
#define SMMU_PMCG_SMR(n)                (SMMU_PMCG_SMR0 + (n) * 4)
#define SMMU_PMCG_CNTENSET0             0xC00
#define SMMU_PMCG_CNTENCLR0             0xC20
#define SMMU_PMCG_INTENSET0             0xC40
#define SMMU_PMCG_INTENCLR0             0xC60
#define SMMU_PMCG_OVSCLR0               0xC80
#define SMMU_PMCG_OVSSET0               0xCC0
#define SMMU_PMCG_CFGR                  0xE00
#define SMMU_PMCG_CFGR_SID_FILTER_TYPE  BIT(23)
#define SMMU_PMCG_CFGR_MSI              BIT(21)
#define SMMU_PMCG_CFGR_RELOC_CTRS       BIT(20)
#define SMMU_PMCG_CFGR_SIZE             GENMASK(13, 8)
#define SMMU_PMCG_CFGR_NCTR             GENMASK(5, 0)
#define SMMU_PMCG_CR                    0xE04
#define SMMU_PMCG_CR_ENABLE             BIT(0)
#define SMMU_PMCG_IIDR                  0xE08
#define SMMU_PMCG_IIDR_PRODUCTID        GENMASK(31, 20)
#define SMMU_PMCG_IIDR_VARIANT          GENMASK(19, 16)
#define SMMU_PMCG_IIDR_REVISION         GENMASK(15, 12)
#define SMMU_PMCG_IIDR_IMPLEMENTER      GENMASK(11, 0)
#define SMMU_PMCG_CEID0                 0xE20
#define SMMU_PMCG_CEID1                 0xE28
#define SMMU_PMCG_IRQ_CTRL              0xE50
#define SMMU_PMCG_IRQ_CTRL_IRQEN        BIT(0)
#define SMMU_PMCG_IRQ_CFG0              0xE58
#define SMMU_PMCG_IRQ_CFG1              0xE60
#define SMMU_PMCG_IRQ_CFG2              0xE64

/* IMP-DEF ID registers */
#define SMMU_PMCG_PIDR0                 0xFE0
#define SMMU_PMCG_PIDR0_PART_0          GENMASK(7, 0)
#define SMMU_PMCG_PIDR1                 0xFE4
#define SMMU_PMCG_PIDR1_DES_0           GENMASK(7, 4)
#define SMMU_PMCG_PIDR1_PART_1          GENMASK(3, 0)
#define SMMU_PMCG_PIDR2                 0xFE8
#define SMMU_PMCG_PIDR2_REVISION        GENMASK(7, 4)
#define SMMU_PMCG_PIDR2_DES_1           GENMASK(2, 0)
#define SMMU_PMCG_PIDR3                 0xFEC
#define SMMU_PMCG_PIDR3_REVAND          GENMASK(7, 4)
#define SMMU_PMCG_PIDR4                 0xFD0
#define SMMU_PMCG_PIDR4_DES_2           GENMASK(3, 0)

/* MSI config fields */
#define MSI_CFG0_ADDR_MASK              GENMASK_ULL(51, 2)
#define MSI_CFG2_MEMATTR_DEVICE_nGnRE   0x1

#define SMMU_PMCG_DEFAULT_FILTER_SPAN   1
#define SMMU_PMCG_DEFAULT_FILTER_SID    GENMASK(31, 0)

#define SMMU_PMCG_MAX_COUNTERS          64
#define SMMU_PMCG_ARCH_MAX_EVENTS       128

#define SMMU_PMCG_PA_SHIFT              12

#define SMMU_PMCG_EVCNTR_RDONLY         BIT(0)
#define SMMU_PMCG_HARDEN_DISABLE        BIT(1)

#define MAX_SMMU_PMU_EVTS				4
#define SMMU_PMU_EVENT_NAME_LEN			32

static struct dentry *g_smmu_pmcg_debug_root = NULL;

struct smmu_pmu_t {
	struct dentry *debug_file;
	struct device *device;
	struct resource *smmu_pmcg_mem;
	void __iomem *reg_base;
	struct resource *smmu_pmcg_reloc_mem;
	void __iomem *reloc_base;
	uint32_t irq;
	uint32_t num_counters;
	uint64_t counter_mask;
	bool global_filter;
};

struct smmu_pmu_event_t {
	char event_name[SMMU_PMU_EVENT_NAME_LEN];
	uint32_t event_type;
	uint32_t counter_idx;
	uint64_t event_count;
	uint32_t irpt_flag;
};

static struct smmu_pmu_event_t smmu_pmu_event[MAX_SMMU_PMU_EVTS] = {
	{
		.event_name = "Clock cycle",
		.event_type = 0U | (SMMU_PMCG_DEFAULT_FILTER_SPAN << SMMU_PMCG_SID_SPAN_SHIFT),
		.counter_idx = 0U,
		.event_count = 0U,
		.irpt_flag = 0U,
	},
	{
		.event_name = "Translation or request",
		.event_type = 1U | (SMMU_PMCG_DEFAULT_FILTER_SPAN << SMMU_PMCG_SID_SPAN_SHIFT),
		.counter_idx = 0U,
		.event_count = 0U,
		.irpt_flag = 0U,
	},
	{
		.event_name = "TLB miss",
		.event_type = 2U | (SMMU_PMCG_DEFAULT_FILTER_SPAN << SMMU_PMCG_SID_SPAN_SHIFT),
		.counter_idx = 0U,
		.event_count = 0U,
		.irpt_flag = 0U,
	},
	{
		.event_name = "Translation table walk accesses",
		.event_type = 4U | (SMMU_PMCG_DEFAULT_FILTER_SPAN << SMMU_PMCG_SID_SPAN_SHIFT),
		.counter_idx = 0U,
		.event_count = 0U,
		.irpt_flag = 0U,
	},
};

static inline void smmu_pmu_enable(struct smmu_pmu_t *smmu_pmu)
{
	writel(SMMU_PMCG_IRQ_CTRL_IRQEN,
	       smmu_pmu->reg_base + SMMU_PMCG_IRQ_CTRL);
	writel(SMMU_PMCG_CR_ENABLE, smmu_pmu->reg_base + SMMU_PMCG_CR);
}

static inline void smmu_pmu_disable(struct smmu_pmu_t *smmu_pmu)
{
	writel(0, smmu_pmu->reg_base + SMMU_PMCG_CR);
	writel(0, smmu_pmu->reg_base + SMMU_PMCG_IRQ_CTRL);
}

static inline void smmu_pmu_counter_set_value(struct smmu_pmu_t *smmu_pmu,
					      u32 idx, u64 value)
{
	if (smmu_pmu->counter_mask & BIT(32))
		writeq(value, smmu_pmu->reloc_base + SMMU_PMCG_EVCNTR(idx, 8));
	else
		writel(value, smmu_pmu->reloc_base + SMMU_PMCG_EVCNTR(idx, 4));
}

static inline u64 smmu_pmu_counter_get_value(struct smmu_pmu_t *smmu_pmu, u32 idx)
{
	u64 value;

	if (smmu_pmu->counter_mask & BIT(32))
		value = readq(smmu_pmu->reloc_base + SMMU_PMCG_EVCNTR(idx, 8));
	else
		value = readl(smmu_pmu->reloc_base + SMMU_PMCG_EVCNTR(idx, 4));

	return value;
}

static inline void smmu_pmu_counter_enable(struct smmu_pmu_t *smmu_pmu, u32 idx)
{
	writeq(BIT(idx), smmu_pmu->reg_base + SMMU_PMCG_CNTENSET0);
}

static inline void smmu_pmu_counter_disable(struct smmu_pmu_t *smmu_pmu, u32 idx)
{
	writeq(BIT(idx), smmu_pmu->reg_base + SMMU_PMCG_CNTENCLR0);
}

static inline void smmu_pmu_interrupt_enable(struct smmu_pmu_t *smmu_pmu, u32 idx)
{
	writeq(BIT(idx), smmu_pmu->reg_base + SMMU_PMCG_INTENSET0);
}

static inline void smmu_pmu_interrupt_disable(struct smmu_pmu_t *smmu_pmu,
					      u32 idx)
{
	writeq(BIT(idx), smmu_pmu->reg_base + SMMU_PMCG_INTENCLR0);
}

static inline void smmu_pmu_set_evtyper(struct smmu_pmu_t *smmu_pmu, u32 idx,
					u32 val)
{
	writel(val, smmu_pmu->reg_base + SMMU_PMCG_EVTYPER(idx));
}

static inline void smmu_pmu_set_smr(struct smmu_pmu_t *smmu_pmu, u32 idx, u32 val)
{
	writel(val, smmu_pmu->reg_base + SMMU_PMCG_SMR(idx));
}

static int debug_smmu_pmcg_set(void *data, u64 val)
{
	struct smmu_pmu_t *smmu_pmu = data;
	int32_t i = 0;

	if (val == 0UL) {
		//disable pmcg
		osal_pr_info("%s: disable pmcg\n", smmu_pmu->device->of_node->full_name);
		smmu_pmu_disable(smmu_pmu);
		for (i = 0; i < MAX_SMMU_PMU_EVTS; i++) {
			smmu_pmu_counter_disable(smmu_pmu, i);
			smmu_pmu_event[i].event_count = 0;
			smmu_pmu_event[i].irpt_flag = 0U;
		}
		writeq(0xFFFFFFFF, smmu_pmu->reg_base + SMMU_PMCG_INTENCLR0);
	} else if (val == 1UL) {
		//enable pmcg
		osal_pr_info("%s: enable pmcg\n", smmu_pmu->device->of_node->full_name);
		smmu_pmu_disable(smmu_pmu);
		for (i = 0; i < MAX_SMMU_PMU_EVTS; i++) {
			//smmu_pmu_interrupt_disable(smmu_pmu, i);
			smmu_pmu_counter_set_value(smmu_pmu, i, 0);

			// cfg sid filter, match all sid
			osal_pr_info("ready to write smr 0x%lx\n", SMMU_PMCG_DEFAULT_FILTER_SID);
			smmu_pmu_set_smr(smmu_pmu, i, SMMU_PMCG_DEFAULT_FILTER_SID);
			osal_pr_info("ready to write event type 0x%x\n", smmu_pmu_event[i].event_type);
			smmu_pmu_set_evtyper(smmu_pmu, i, smmu_pmu_event[i].event_type);
		}

		/* for (i = 0; i < MAX_SMMU_PMU_EVTS; i++) {
			smmu_pmu_counter_enable(smmu_pmu, i);
			smmu_pmu_interrupt_enable(smmu_pmu, i);
		} */
		writeq(GENMASK(3, 0), smmu_pmu->reg_base + SMMU_PMCG_CNTENSET0);
		//writeq(GENMASK(3, 0), smmu_pmu->reg_base + SMMU_PMCG_INTENSET0);

		smmu_pmu_enable(smmu_pmu);
	} else {
		//invalid paramters
		osal_pr_err("invalid input val:%ld, should only be 0 and 1\n", val);
		return -EINVAL;
	}

	return 0;
}

static int debug_smmu_pmcg_get(void *data, u64 *val)
{
	struct smmu_pmu_t *smmu_pmu = data;
	int32_t i = 0;
	uint64_t event_count = 0;

	for (i = 0; i < MAX_SMMU_PMU_EVTS; i++) {
		if (smmu_pmu_event[i].irpt_flag != 0U) {
			event_count = smmu_pmu_event[i].event_count + smmu_pmu_counter_get_value(smmu_pmu, i);
		} else {
			event_count = smmu_pmu_counter_get_value(smmu_pmu, i);
		}
		osal_pr_info("event:%s counters:%ld\n", smmu_pmu_event[i].event_name, event_count);
	}

	return 0;
}

DEFINE_SIMPLE_ATTRIBUTE(debug_smmp_pmcg_fops, debug_smmu_pmcg_get,
			debug_smmu_pmcg_set, "%llu\n");

static irqreturn_t smmu_pmu_handle_irq(int32_t irq, void *dev_id)
{
	struct smmu_pmu_t *smmu_pmu = (struct smmu_pmu_t *) dev_id;
	uint64_t ovsr;
	int32_t i = 0;

	ovsr = readq(smmu_pmu->reloc_base + SMMU_PMCG_OVSSET0);
	if (ovsr == 0UL)
		return IRQ_NONE;

	writeq(ovsr, smmu_pmu->reloc_base + SMMU_PMCG_OVSCLR0);
	osal_pr_info("receive interrupt\n");

	for (i = 0; i < MAX_SMMU_PMU_EVTS; i++) {
		if ((ovsr & (1U << (uint32_t)i)) != 0U) {
			smmu_pmu_event[i].event_count += 0xFFFFFFFF;
			smmu_pmu_event[i].irpt_flag++;
			osal_pr_info("%s overflow\n", smmu_pmu_event[i].event_name);
		}
	}

	return IRQ_HANDLED;
}

static void smmu_pmu_reset(struct smmu_pmu_t *smmu_pmu)
{
	uint64_t counter_present_mask = GENMASK_ULL(smmu_pmu->num_counters - 1, 0);

	smmu_pmu_disable(smmu_pmu);

	/* Disable counter and interrupt */
	writeq(counter_present_mask,
		       smmu_pmu->reg_base + SMMU_PMCG_CNTENCLR0);
	writeq(counter_present_mask,
		       smmu_pmu->reg_base + SMMU_PMCG_INTENCLR0);
	writeq(counter_present_mask,
		       smmu_pmu->reloc_base + SMMU_PMCG_OVSCLR0);
}

int32_t smmu_pmcg_probe(struct platform_device *pdev)
{
	struct smmu_pmu_t *smmu_pmu;
	uint32_t cfgr, reg_size;
	uint32_t irq;
	int32_t ret = 0;

	smmu_pmu = (struct smmu_pmu_t *)osal_kzalloc(sizeof(struct smmu_pmu_t), 0);
	if (smmu_pmu == NULL) {
		osal_pr_err("Not enough memory for smmu pmcg device.\n");
		return -ENOMEM;
	}
	smmu_pmu->device = &pdev->dev;

	//获取dts中的寄存器资源
	smmu_pmu->smmu_pmcg_mem = platform_get_resource(pdev, IORESOURCE_MEM, 0);
	if (smmu_pmu->smmu_pmcg_mem == NULL) {
		osal_pr_err("failed to get memory resource\n");
		return -ENOENT;
	}
	//coverity[misra_c_2012_rule_11_6_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	smmu_pmu->reg_base = (void *)mmap_device_io(resource_size(smmu_pmu->smmu_pmcg_mem), smmu_pmu->smmu_pmcg_mem->start);
	if (smmu_pmu->reg_base == NULL) {		// check return val.
		osal_pr_err("failed to ioremap address region\n");
		return -ENOENT;
	}
	osal_pr_info("%s: mem0 base: 0x%lx\n", pdev->dev.of_node->full_name,
			smmu_pmu->smmu_pmcg_mem->start);

	//解析寄存器，将关键信息保存到结构体中
	cfgr = readl(smmu_pmu->reg_base + SMMU_PMCG_CFGR);
	if (cfgr & SMMU_PMCG_CFGR_RELOC_CTRS) {
		smmu_pmu->smmu_pmcg_reloc_mem = platform_get_resource(pdev, IORESOURCE_MEM, 1);
		if (smmu_pmu->smmu_pmcg_reloc_mem == NULL) {
			osal_pr_err("failed to get memory resource\n");
			return -ENOENT;
		}
		osal_pr_info("%s: mem1 base: 0x%lx\n", pdev->dev.of_node->full_name,
			smmu_pmu->smmu_pmcg_reloc_mem->start);

		smmu_pmu->reloc_base = (void *)mmap_device_io(resource_size(smmu_pmu->smmu_pmcg_reloc_mem),
					smmu_pmu->smmu_pmcg_reloc_mem->start);
		if (smmu_pmu->reloc_base == NULL) {		// check return val.
			osal_pr_err("failed to ioremap reloc address region\n");
			return -ENOENT;
		}
	} else {
		smmu_pmu->reloc_base = smmu_pmu->reg_base;
	}

	//初始化中断
	irq = platform_get_irq(pdev, 0);
	if (irq < 0) {
		osal_pr_err("Failed to get smmu_pmcg_irq(%d)", irq);
		return -ENOENT;
	}
	smmu_pmu->irq = (uint32_t)irq;

	smmu_pmu_reset(smmu_pmu);

	ret = devm_request_irq(&pdev->dev, smmu_pmu->irq,
			smmu_pmu_handle_irq, IRQF_TRIGGER_HIGH, pdev->dev.of_node->full_name, smmu_pmu);
	if (ret != 0) {
		osal_pr_err("failed to install register interrupt handler\n");
		return ret;
	}

	smmu_pmu->num_counters = ((SMMU_PMCG_CFGR_NCTR & cfgr) >> 0U) + 1;
	smmu_pmu->global_filter = !!(cfgr & SMMU_PMCG_CFGR_SID_FILTER_TYPE);
	reg_size = ((SMMU_PMCG_CFGR_SIZE & cfgr) >> 8U);
	smmu_pmu->counter_mask = GENMASK_ULL(reg_size, 0);

	osal_pr_info("%s: num_counters:%d, counter_mask:0x%lx\n",
			pdev->dev.of_node->full_name, smmu_pmu->num_counters, smmu_pmu->counter_mask);

	platform_set_drvdata(pdev, (void *)smmu_pmu);

	//初始化sysfs
	smmu_pmu->debug_file = debugfs_create_file(pdev->dev.of_node->full_name, 0664,
					g_smmu_pmcg_debug_root, smmu_pmu,
					&debug_smmp_pmcg_fops);
	if (smmu_pmu->debug_file == NULL) {
		osal_pr_err("Failed to create heap debugfs at all_heap_info\n");
	}

	return 0;
}

static void *smmu_pmcg_probe_thread(void *arg)
{
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "arm,smmu-v3-pmcg", smmu_pmcg_probe);
	if (pdev != NULL) {
		osal_pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->full_name);
	}
	return NULL;
}

int32_t hobot_smmu_pmcg_module_init(void)
{
	int32_t ret = 0;
	pthread_t tmp_tid;

	g_smmu_pmcg_debug_root = debugfs_create_dir("smmu_pmcg", NULL);
	if (g_smmu_pmcg_debug_root == NULL) {
		osal_pr_info("smmu_pmcg: failed to create debugfs root directory.\n");
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		return -EFAULT;
	}

	ret = pthread_create(&tmp_tid, NULL, (void*(*)(void*))smmu_pmcg_probe_thread, NULL);
	if (ret != 0) {
		osal_pr_err("Can not probe smmu pmcg.\n");
		return ret;
	}

	return ret;
}

int main(int argc, char *argv[])
{
    int ret = 0;

	osal_pr_info("----------- init smmu pmcg ------------\n");
	ThreadCtl( _NTO_TCTL_IO_LEVEL, (void*)_NTO_IO_LEVEL_1 );

	ret = hobot_smmu_pmcg_module_init();
	if (ret != 0) {
		osal_pr_err("smmu pmcg init error\n");
		return -1;
	}
	osal_pr_info("----------- init smmu pmcg done------------\n");

	while(1) {
		osal_msleep(1000);
	}

	return ret;
}