/**
 * @file hobot-irq-router.c
 *
 * @NO{S17E06C01}
 *
 * @ASIL{B}
 * @Requirement ID {SYSSW-SSR-S17E06C05-00006}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#define pr_fmt(fmt) "hobot-irq-router: " fmt

#include "osal_log_ctx.h"
#include "hobot-irq-router.h"

/**
 * @def ROUTER_SW_TRIG_REG_BASE
 * the base of router's trigger interrupt reg
*/
#define ROUTER_SW_TRIG_REG_BASE (0x4000)

/**
 * @def ROUTER_MAX_GROUP
 * the total number of router's group
*/
#define ROUTER_MAX_GROUP 4U

/**
 * @def ROUTER_MAX_INDEX
 * the max index of one router's group
*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	#define ROUTER_MAX_INDEX 2U
#else
	#define ROUTER_MAX_INDEX 16U
#endif

/**
 * @def ROUTER_SW_TRIG_REG_GAP
 * the gap of one group to next group's reg, e.g one group's reg length
*/
#define ROUTER_SW_TRIG_REG_GAP  (0x1000U)

/**
 * @def ROUTER_REG_LEN
 * the length of router's register
*/
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIB
	#define ROUTER_REG_LEN  (0x9030)
#else
	#define ROUTER_REG_LEN  (0x9034)
#endif

/**
 * @def ROUTER_DEVICE_TREE_IDX_NAME
 * define the property name of router device tree
*/
#define ROUTER_DEVICE_TREE_IDX_NAME "idx"

#define WRITE_READ_BACK_TRY_CNT (3U)

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static struct qnx_cdev irq_router_cdev;

static struct hobot_irq_router* router_array[ROUTER_SYS_MAX];

static void hobot_irq_router_write_and_read(u32 value, volatile void __iomem *addr)
{
	uint32_t read_val;
	uint32_t i;

	for (i = 0; i < WRITE_READ_BACK_TRY_CNT; i++) {
		writel(value, addr);

		read_val = readl(addr);
		if (read_val == value)
			return;
	}

	pr_err("Write 0x%pK, value 0x%x, but get 0x%x\n", addr, value, read_val);
	//dump_stack();
}

/**
 * @NO{S17E06C01I}
 * @ASIL{B}
 * @brief hobot irq router trigger software irq interface
 * provides the interface to other module to trigger specific software irq
 *
 * @param[in] sys: the router's subsys
 *		   range: [0, 11]; default: 0
 * @param[in] group: specific used which group in router
 *		     range: [0, 3]; default: 0
 * @param[in] index: specific which software to trigger in router's group
 *		     range: [0, 15]; default: 0
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read router_array: read router_array to get specific router struct
 * @data_updated None
 * @compatibility HW: hobot
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
hobot_irq_router_trig_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
				   uint32_t group, uint32_t index)
{
	struct hobot_irq_router *router;
	ulong flags;

	if (sys >= ROUTER_SYS_MAX) {
		pr_err("Sys %d too big.\n", sys);
		return -EINVAL;
	}

	router = router_array[sys];
	if (router == NULL) {
		pr_err("Router for sys %d not initialized!\n", sys);
		return -EINVAL;
	}

	/* Check group */
	if (group >= ROUTER_MAX_GROUP) {
		pr_err("Group %u too big.\n", group);
		return -EINVAL;
	}

	/* Check idx */
	if (index >= ROUTER_MAX_INDEX) {
		pr_err("Index %u too big.\n", index);
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&router->lock, &flags);
	/* Trigger interrupt */
	// coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	hobot_irq_router_write_and_read(1, router->router_base + ROUTER_SW_TRIG_REG_BASE +
		group * ROUTER_SW_TRIG_REG_GAP + index * 4U);
	osal_spin_unlock_irqrestore(&router->lock, &flags);

	return 0;

}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(hobot_irq_router_trig_sw_interrupt);

/**
 * @NO{S17E06C01I}
 * @ASIL{B}
 * @brief hobot irq router clear software irq interface
 * provides the interface to other module to clear specific software irq
 *
 * @param[in] sys: the router's subsys
 *		   range: [0, 11]; default: 0
 * @param[in] group: specific used which group in router
 *		     range: [0, 3]; default: 0
 * @param[in] index: specific which software to clear in router's group
 *		     range: [0, 15]; default: 0
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read router_array: read router_array to get specific router struct
 * @data_updated None
 * @compatibility HW: hobot
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
hobot_irq_router_clear_sw_interrupt(enum hobot_irq_router_subsys_enum sys,
					uint32_t group, uint32_t index)
{
	struct hobot_irq_router *router;
	ulong flags;

	if (sys >= ROUTER_SYS_MAX) {
		pr_err("Sys %d too big.\n", sys);
		return -EINVAL;
	}

	router = router_array[sys];
	if (router == NULL) {
		pr_err("Router for sys %d not initialized!\n", sys);
		return -EINVAL;
	}

	/* Check group */
	if (group >= ROUTER_MAX_GROUP) {
		pr_err("Group %u too big.\n", group);
		return -EINVAL;
	}

	/* Check idx */
	if (index >= ROUTER_MAX_INDEX) {
		pr_err("Index %u too big.\n", index);
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&router->lock, &flags);
	/* Clear interrupt */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_01
	hobot_irq_router_write_and_read(0, router->router_base + ROUTER_SW_TRIG_REG_BASE +
		group * ROUTER_SW_TRIG_REG_GAP + index * 4U);
	osal_spin_unlock_irqrestore(&router->lock, &flags);

	return 0;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(hobot_irq_router_clear_sw_interrupt);

/**
 * @NO{S17E06C01I}
 * @ASIL{B}
 * @brief hobot irq router check software irq status interface
 * provides the interface to other module to check specific software irq status
 *
 * @param[in] sys: the router's subsys
 *		   range: [0, 11]; default: 0
 * @param[in] group: specific used which group in router
 *		     range: [0, 3]; default: 0
 * @param[in] index: specific which software to clear in router's group
 *		     range: [0, 15]; default: 0
 *
 * @retval "= 0": irq not triggered
  * @retval "= 1": irq triggered
 * @retval <0: failure
 *
 * @data_read router_array: read router_array to get specific router struct
 * @data_updated None
 * @compatibility HW: hobot
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],	## violation reason SYSSW_V_8.7_02
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
hobot_irq_router_check_sw_interrupt_status(enum hobot_irq_router_subsys_enum sys,
					uint32_t group, uint32_t index)
{
	struct hobot_irq_router *router;
	ulong flags;
	uint32_t status;

	if (sys >= ROUTER_SYS_MAX) {
		pr_err("Sys %d too big.\n", sys);
		return -EINVAL;
	}

	router = router_array[sys];
	if (router == NULL) {
		pr_err("Router for sys %d not initialized!\n", sys);
		return -EINVAL;
	}

	/* Check group */
	if (group >= ROUTER_MAX_GROUP) {
		pr_err("Group %u too big.\n", group);
		return -EINVAL;
	}

	/* Check idx */
	if (index >= ROUTER_MAX_INDEX) {
		pr_err("Index %u too big.\n", index);
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&router->lock, &flags);
	/* Clear interrupt */
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_02
	status = readl(router->router_base + ROUTER_SW_TRIG_REG_BASE +
			group * ROUTER_SW_TRIG_REG_GAP + index * 4U);
	osal_spin_unlock_irqrestore(&router->lock, &flags);

	return (int32_t)status;
}

//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
EXPORT_SYMBOL(hobot_irq_router_check_sw_interrupt_status);

static int32_t hobot_irq_router_open(struct inode *inodep, struct file *filp)
{
	return 0;
}

static int32_t hobot_irq_router_close(struct inode *inodep, struct file *filp)
{
    return 0;
}

static long hobot_irq_router_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	int32_t ret;
	irq_router_config_t config = {0};

	//coverity[misra_c_2012_rule_11_4_violation:SUPPRESS], ## violation reason SYSSW_V_11.4_01
	ret = copy_from_user(&config, (irq_router_config_t *)args, sizeof(irq_router_config_t));
	if (ret) {
		pr_err("Failed to copy from user\n");
		return ret;
	}

	switch (cmd) {
	case IRQROUTER_IOC_TRIG_SW_INT:
	    ret = hobot_irq_router_trig_sw_interrupt(config.sys, config.group, config.index);
	    break;

	case IRQROUTER_IOC_CLEAR_SW_INT:
	    ret = hobot_irq_router_clear_sw_interrupt(config.sys, config.group, config.index);
	    break;

	case IRQROUTER_IOC_CHECK_SW_INT:
	    ret = hobot_irq_router_check_sw_interrupt_status(config.sys, config.group, config.index);
	    break;

	default:
	    pr_err("Ioctl error cmd %d\n", cmd);
		return -EFAULT;
	}

	return ret;
}

static long hobot_irq_router_unlocked_ioctl(struct file *filp, uint32_t cmd, ulong args)
{
	return hobot_irq_router_ioctl(filp, cmd, args);
}

/* irq_router file operations */
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS], ## violation reason SYSSW_V_8.9_02
static const struct file_operations fops = {
	.owner = THIS_MODULE,
	.open = hobot_irq_router_open,
	.release = hobot_irq_router_close,
	.unlocked_ioctl = hobot_irq_router_unlocked_ioctl,
	.compat_ioctl = hobot_irq_router_ioctl,
};

#if 0
static int32_t register_irq_router_device(uint32_t id)
{
	int32_t ret;
	char pathname[PATH_NAME_LEN];
	struct hobot_irq_router *router = router_array[id];

	ThreadCtl(_NTO_TCTL_IO, 0);
	router->dpp = dispatch_create();
	if (router->dpp == NULL) {
		pr_err("Unable to allocate dispatch handle\n");
		return -ENOMEM;
	}

	memset(&router->resmgr_attr, 0, sizeof(router->resmgr_attr));
	router->resmgr_attr.nparts_max = 1;
	router->resmgr_attr.msg_max_size = 2048;

	iofunc_func_init(_RESMGR_CONNECT_NFUNCS, &router->connect_funcs,
					_RESMGR_IO_NFUNCS, &router->io_funcs);
	router->connect_funcs.open = hobot_irq_router_open;
	router->io_funcs.devctl = hobot_irq_router_ioctl;
	router->io_funcs.close_ocb = hobot_irq_router_close;

	iofunc_attr_init(&router->iofunc_attr, S_IFNAM | 0666, 0, 0);
	router->iofunc_attr.nbytes = 2048;

	ret = snprintf(pathname, PATH_NAME_LEN, "/dev/irq_router%d", router->sys);
	if (ret <= 0) {
		pr_err("Pathname create failed\n");
		return -EINVAL;
	}

	router->id = resmgr_attach(router->dpp, &router->resmgr_attr, pathname, _FTYPE_ANY, 0,
				&router->connect_funcs, &router->io_funcs, &router->iofunc_attr);
	if (router->id < 0) {
		dispatch_destroy(router->dpp);
		pr_err("Unable to attach %s\n", pathname);
		return -ENODEV;
	}

	return 0;
}

static void irq_router_spin_init(uint32_t id)
{
	struct hobot_irq_router *router = router_array[id];

	osal_spin_init(&router->lock);
}

static int32_t irq_router_parse_hwi(uint32_t id)
{
	uint16_t hwi_off;
	unsigned reg_len;
	hwi_tag *tag_location;
	struct hobot_irq_router *router = router_array[id];

	hwi_off = hwi_find_device("irq_router", id);
	if (hwi_off != HWI_NULL_OFF) {
		tag_location = hwi_tag_find(hwi_off, HWI_TAG_NAME_location, NULL);
		if (tag_location != NULL) {
			//pr_dbg("Irq router%d phyaddr base:0x%lx\n", id, tag_location->location.base);
			reg_len = tag_location->location.len;
			router->router_base = (void *)mmap_device_io(reg_len,
						(uint64_t)tag_location->location.base);
			if (router->router_base == MAP_DEVICE_FAILED) {
				pr_err("Map device memory for physical address failed!!\n");
				return -EXIT_FAILURE;
			}
		}

		return 0;
	}

	return -ENODEV;
}

static int32_t alloc_irq_router(uint32_t id)
{
	struct hobot_irq_router *router = (struct hobot_irq_router *)malloc(sizeof(*router));
	if (router == NULL) {
		pr_err("Alloc memeory failed\n");
		return -ENOMEM;
	}
	memset((void *)router, 0, sizeof(*router));

	router->sys = id;
	if (router_array[router->sys] != NULL) {
		pr_err("router %d already register\n", router->sys);
		return -EINVAL;
	}
	router_array[router->sys] = router;

	return 0;
}

static int32_t irq_router_init(uint32_t id)
{
	int32_t ret;

    ret = alloc_irq_router(id);
	if (ret) {
		pr_err("Alloc memeory failed\n");
		return ret;
	}

    ret = irq_router_parse_hwi(id);
	if (ret) {
		pr_err("Unable map register\n");
		return ret;
	}

	ret = register_irq_router_device(id);
	if (ret) {
		pr_err("Register irq router%d device failed\n", id);
		return ret;
	}

    irq_router_spin_init(id);

	return ret;
}

void *irq_router_thread(void *arg)
{
	int32_t ret;
    uint32_t id = *(uint32_t *)arg;
	dispatch_context_t *ctp;
	struct hobot_irq_router *router;

    ret = irq_router_init(id);
	if (ret) {
		pr_err("Irq router%d init failed\n", id);
		return NULL;
	}

    router = router_array[id];
	ctp = dispatch_context_alloc(router->dpp);
	while(1) {
		if (dispatch_block(ctp) == NULL) {
			return NULL;
		}
		dispatch_handler(ctp);
	}
}

int main(int argc, char **argv)
{
    uint32_t i = 0;
	irq_router_pthread_t irq_router_pthread[ROUTER_SYS_MAX];

    for (i = 0; i < ROUTER_SYS_MAX; i++) {
		irq_router_pthread[i].idx = i;
	    if (pthread_create(&irq_router_pthread[i].pthread, NULL, irq_router_thread, &irq_router_pthread[i].idx) != 0) {
		    pr_err("Create irq router%d thread error\n", i);
		    return -1;
	    }
    }

    for (i = 0; i < ROUTER_SYS_MAX; i++) {
	    pthread_join(irq_router_pthread[i].pthread, NULL);
        pr_info("Irq router%d threads exit\n", i);
    }

	return 0;
}
#endif

/**
 * @NO{S17E06C01U}
 * @ASIL{B}
 * @brief probe function for hobot interrupt router
 *
 * @param[in] pdev: the pointer of struct platform_device
 * @param[out] pdev: the pointer of struct platform_device
 *
 * @retval "= 0": success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated router_array: update router_array for specifying router struct
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_metric_violation:SUPPRESS], ## violation reason SYSSW_V_VOCF_05
static int32_t hobot_irq_router_probe(struct platform_device *pdev)
{
	struct hobot_irq_router *router;
	struct device_node *np = pdev->dev.of_node;
	int32_t ret;

	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_04
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS],	## violation reason 10_8_violation
	//coverity[misra_c_2012_directive_4_12_violation:SUPPRESS], ## violation reason SYSSW_V_4.12_01
	//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
	router = (struct hobot_irq_router *)malloc(sizeof(*router));;
	if (router == NULL) {
		pr_err("Alloc memeory failed\n");
		return -ENOMEM;
	}
	memset((void *)router, 0, sizeof(*router));

	ret = of_property_read_u32(np, ROUTER_DEVICE_TREE_IDX_NAME,
				   &router->sys);
	if (ret) {
		pr_err("Read subsys index failed\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(router);
		return -EINVAL;
	}

	if (router_array[router->sys] != NULL) {
		pr_err("router %d already register\n", router->sys);
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(router);
		return -EINVAL;
	}

	router->router_base = of_iomap(np, 0);
	if (router->router_base == NULL) {
		pr_err("unable map register\n");
		//coverity[misra_c_2012_rule_21_3_violation:SUPPRESS], ## violation reason SYSSW_V_21.3_01
		free(router);
		return -EINVAL;
	}

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	osal_spin_init(&router->lock);

	platform_set_drvdata(pdev, (void*)router);

	router_array[router->sys] = router;

	return 0;
}

int main(int argc, char **argv)
{
    int32_t ret;
	struct platform_device *pdev = NULL;

	pdev = qnx_drv_register_device(NULL, "hobot,irq-router", hobot_irq_router_probe);
	if (pdev != NULL) {
		pr_info("pdev->name:%s, node_name:%s\n", pdev->name, pdev->dev.of_node->name);
	} else {
		pr_err("Can not find irq-router device\n");
		return -1;
	}

	ret =  qnx_drv_register_ops(&irq_router_cdev, "irq_router", 0, &fops);
	if (ret) {
		pr_err("Failed Register char device irq_router");
		return -1;
	}

	while(1) {
		osal_msleep(1000);
	}

	//coverity[misra_c_2012_rule_2_1_violation:SUPPRESS], ## violation reason SYSSW_V_2.1_01
	return 0;
}

